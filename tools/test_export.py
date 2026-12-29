"""Regression checks for full-program and LeetCode submissions."""
from pathlib import Path
import tempfile
import unittest

from export_submission import expand_submission
from fetch_problem import Problem, leetcode_main, parse_target

ROOT = Path(__file__).resolve().parents[1]


class ExportTests(unittest.TestCase):
    def setUp(self):
        checks = ROOT / "build/checks"
        checks.mkdir(parents=True, exist_ok=True)
        self.temp = tempfile.TemporaryDirectory(prefix="export 中文-", dir=checks)
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        (self.root / "value.hpp").write_text("#pragma once\ninline int value() { return 7; }\n", encoding="utf-8")
        self.source = self.root / "main.cpp"
        self.output = self.root / "out.cpp"

    def test_conditional_includes_keep_guards_at_each_site(self):
        self.source.write_text('#if 0\n#include "value.hpp"\n#endif\n#include "value.hpp"\n'
                               '#include "value.hpp"\n', encoding="utf-8")
        self.assertEqual(expand_submission(self.source, self.output, [self.root], self.root), 1)
        text = self.output.read_text(encoding="utf-8")
        self.assertEqual(text.count("inline int value()"), 3)
        self.assertEqual(text.count("#ifndef CP_EXPANDED_"), 3)
        self.assertNotIn("#pragma once", text)

    def test_missing_header_preserves_previous_output(self):
        self.source.write_text('#include "missing.hpp"\n', encoding="utf-8")
        self.output.write_bytes(b"old export")
        with self.assertRaises(ValueError):
            expand_submission(self.source, self.output, [self.root], self.root)
        self.assertEqual(self.output.read_bytes(), b"old export")

    def test_refuses_to_overwrite_source_or_dependency(self):
        self.source.write_text('#include "value.hpp"\n', encoding="utf-8")
        header = self.root / "value.hpp"
        for path in (self.source, header):
            before = path.read_bytes()
            with self.assertRaises(ValueError):
                expand_submission(self.source, path, [self.root], self.root)
            self.assertEqual(path.read_bytes(), before)

    def test_relative_and_angle_local_includes(self):
        folder = self.root / "sub"
        folder.mkdir()
        (folder / "parent.hpp").write_text('#pragma once\n#include "../value.hpp"\n', encoding="utf-8")
        self.source.write_text('#include <sub/parent.hpp>\n#include <iostream>\n', encoding="utf-8")
        self.assertEqual(expand_submission(self.source, self.output, [self.root], self.root), 2)
        text = self.output.read_text(encoding="utf-8")
        self.assertIn("inline int value()", text)
        self.assertIn("#include <iostream>", text)

    def test_leetcode_keeps_dependencies_but_not_the_local_judge(self):
        problem = Problem(parse_target("lc/demo"))
        code = leetcode_main(problem, 'class Solution { public: int solve() { return value(); } };',
                             {"name": "solve"})
        code = code.replace('#include "leetcode.h"', '#include "leetcode.h"\n#include <vector>\n'
                            '#if 1\n#include "value.hpp"\n#endif')
        self.source.write_text(code, encoding="utf-8-sig")
        self.assertEqual(expand_submission(self.source, self.output, [ROOT / "include"], ROOT), 1)
        text = self.output.read_text(encoding="utf-8")
        self.assertIn("#include <vector>", text)
        self.assertIn("#if 1", text)
        self.assertLess(text.index("inline int value()"), text.index("class Solution"))
        for local in ("leetcode.h", "struct ListNode", "struct TreeNode", "lc::", "int main(", "submission begins"):
            self.assertNotIn(local, text)
        self.assertEqual(self.source.read_text(encoding="utf-8-sig"), code)

    def test_leetcode_design_class_and_in_block_include(self):
        problem = Problem(parse_target("lc/demo"))
        code = leetcode_main(problem, '#include "value.hpp"\nclass Cache { int size = value(); };',
                             {"classname": "Cache"})
        self.source.write_text(code, encoding="utf-8")
        expand_submission(self.source, self.output, [ROOT / "include"], ROOT)
        text = self.output.read_text(encoding="utf-8")
        self.assertIn("inline int value()", text)
        self.assertIn("class Cache", text)
        self.assertNotIn("run_design", text)
        self.assertNotIn("int main(", text)

    def test_invalid_leetcode_markers_preserve_previous_output(self):
        begin = "// ---- LeetCode submission begins ----\n"
        end = "// ---- LeetCode submission ends ----\n"
        self.output.write_bytes(b"old export")
        for markers in ("", begin, end, end + begin, begin + begin + end, begin + end + end):
            with self.subTest(markers=markers), self.assertRaisesRegex(ValueError, "LeetCode"):
                self.source.write_text('#include "leetcode.h"\n' + markers + 'int main() {}\n', encoding="utf-8")
                expand_submission(self.source, self.output, [ROOT / "include"], ROOT)
            self.assertEqual(self.output.read_bytes(), b"old export")

    def test_ordinary_source_keeps_main_even_with_leetcode_metadata(self):
        (self.root / "data").mkdir()
        (self.root / "data/problem.json").write_text('{"platform":"leetcode"}', encoding="utf-8")
        self.source.write_text('#include "value.hpp"\nint main() { return value(); }\n', encoding="utf-8")
        expand_submission(self.source, self.output, [self.root], self.root)
        self.assertIn("int main() { return value(); }", self.output.read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
