// LeetCode 2053. 数组中第 K 个独一无二的字符串
// https://leetcode.cn/problems/kth-distinct-string-in-an-array/
// Submit only the code between the two markers; the rest runs it locally.
// Local input uses LeetCode's test case format: one value per line.
#include "leetcode.h"
#include "string/trie.hpp"

// ---- LeetCode submission begins ----
class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        cp::Trie tree;
        for (string& s : arr) tree.insert(s);
        for (string& s : arr) {
            if (tree.count(s) == 1) {
                --k;
                if (k == 0) return s;
            }
        }
        return "";
    }
};
// ---- LeetCode submission ends ----

int main() {
    return lc::run_solution(&Solution::kthDistinct);
}
