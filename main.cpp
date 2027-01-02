// https://github.com/202030481266/cp-algorithm-vs
// C++20+. With local headers, export via: python tools/cp.py export
// CP-STL index: cp-stl/docs/usage/README.md
// Uncomment only what this problem needs; VS and tools/cp.py know these paths.
// #include "data_structures/fenwick.hpp"
// #include "graph/shortest_path.hpp"
// #include "math/combinatorics.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cassert>
#include <chrono>
#include <cmath>
#include <complex>
#include <concepts>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <functional>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <ranges>
#include <set>
#include <span>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using ld = long double;

template<typename T, typename U = T>
using pr = pair<T, U>;
template<typename T>
using vec = vector<T>;
using pii = pr<int>;
using pll = pr<ll>;
using vi = vec<int>;
using vl = vec<ll>;
using vii = vec<vi>;
using vll = vec<vl>;
using vp = vec<pii>;
using vpp = vec<vp>;
template<typename T>
using minpq = priority_queue<T, vec<T>, greater<T>>;

// Pass ordinary container variables to all/rall; each expands to two iterators.
#define all(x) std::begin(x), std::end(x)
#define rall(x) std::rbegin(x), std::rend(x)
#define sz(x) static_cast<int>(std::size(x))

template<typename T, typename U>
bool chmin(T& a, const U& b) {
    if (b < a) { a = b; return true; }
    return false;
}
template<typename T, typename U>
bool chmax(T& a, const U& b) {
    if (a < b) { a = b; return true; }
    return false;
}

// Answer output: print(a); print(a, ','); prints a flat range without brackets.
template<ranges::input_range R>
    requires requires(ranges::range_reference_t<R> x) { cout << x; }
void print(R&& a, char separator = ' ', char ending = '\n') {
    bool first = true;
    for (auto&& x : a) {
        if (!first) cout << separator;
        cout << x;
        first = false;
    }
    cout << ending;
}

namespace cp_debug {
template<typename T>
struct IsOptional : false_type {};
template<typename T>
struct IsOptional<optional<T>> : true_type {};
template<typename T>
struct IsVariant : false_type {};
template<typename... T>
struct IsVariant<variant<T...>> : true_type {};

template<typename T>
concept PairLike = requires(T x) { x.first; x.second; };
template<typename T>
concept StackLike = requires(T x) { x.top(); x.pop(); x.empty(); };
template<typename T>
concept QueueLike = requires(T x) { x.front(); x.pop(); x.empty(); };

inline void text(string_view value, char quote = '"') {
    cerr << quote;
    for (char c : value) {
        switch (c) {
        case '\\': cerr << "\\\\"; break;
        case '\n': cerr << "\\n"; break;
        case '\r': cerr << "\\r"; break;
        case '\t': cerr << "\\t"; break;
        case '\0': cerr << "\\0"; break;
        default:
            if (c == quote) cerr << '\\';
            cerr << c;
        }
    }
    cerr << quote;
}

// One recursive entry point avoids overload-order problems with nested types.
template<typename T>
void write(T&& value) {
    using U = remove_cvref_t<T>;
    if constexpr (is_same_v<U, bool> || is_same_v<U, vector<bool>::reference>) {
        cerr << (value ? "true" : "false");
    } else if constexpr (is_same_v<U, char>) {
        text(string_view(&value, 1), '\'');
    } else if constexpr (is_array_v<U> && is_same_v<remove_cv_t<remove_extent_t<U>>, char>) {
        const auto last = find(begin(value), end(value), '\0');
        text(string_view(value, static_cast<size_t>(last - begin(value))));
    } else if constexpr (is_same_v<U, string> || is_same_v<U, string_view>) {
        text(value);
    } else if constexpr (is_same_v<U, char*> || is_same_v<U, const char*>) {
        if (value) text(value);
        else cerr << "nullptr";
    } else if constexpr (IsOptional<U>::value) {
        if (value) { cerr << "Some("; write(*value); cerr << ')'; }
        else cerr << "None";
    } else if constexpr (IsVariant<U>::value) {
        if (value.valueless_by_exception()) cerr << "Variant(valueless)";
        else {
            cerr << "Variant(";
            visit([](auto&& x) { write(std::forward<decltype(x)>(x)); }, value);
            cerr << ')';
        }
    } else if constexpr (is_same_v<U, monostate>) {
        cerr << "monostate";
    } else if constexpr (PairLike<T>) {
        cerr << '{'; write(value.first); cerr << ", "; write(value.second); cerr << '}';
    } else if constexpr (StackLike<U> || QueueLike<U>) {
        // Show pop order using a copy; the original adaptor is unchanged.
        auto copy = value;
        cerr << '{';
        bool first = true;
        while (!copy.empty()) {
            if (!first) cerr << ", ";
            if constexpr (StackLike<U>) write(copy.top());
            else write(copy.front());
            copy.pop();
            first = false;
        }
        cerr << '}';
    } else if constexpr (ranges::input_range<T>) {
        cerr << '{';
        bool first = true;
        for (auto&& x : value) {
            if (!first) cerr << ", ";
            write(std::forward<decltype(x)>(x));
            first = false;
        }
        cerr << '}';
    } else if constexpr (requires { typename tuple_size<U>::type; }) {
        cerr << '(';
        apply([](auto&&... x) {
            [[maybe_unused]] size_t index = 0;
            ((cerr << (index++ ? ", " : ""), write(std::forward<decltype(x)>(x))), ...);
        }, value);
        cerr << ')';
    } else if constexpr (requires { cerr << value; }) {
        cerr << value;  // Numbers, bitset, complex, and custom operator<<.
    } else {
        static_assert(is_void_v<U>, "debug: provide operator<<(ostream&, const T&) for this type");
    }
}

inline void header(const char* file, int line, const char* names) {
    string_view filename(file);
    const auto slash = filename.find_last_of("/\\");
    if (slash != string_view::npos) filename.remove_prefix(slash + 1);
    cerr << '[' << filename << ':' << line << "] [" << names << "] = [";
}

template<typename... T>
void values(T&&... value) {
    [[maybe_unused]] size_t index = 0;
    ((cerr << (index++ ? ", " : ""), write(std::forward<T>(value))), ...);
}

template<ranges::input_range R>
void matrix(const char* file, int line, const char* name, R&& rows) {
    header(file, line, name);
    cerr << '\n';
    for (auto&& row : rows) {
        cerr << "  ";
        write(std::forward<decltype(row)>(row));
        cerr << '\n';
    }
    cerr << "]\n";
}
}  // namespace cp_debug

// Uncomment before the macro definitions below when needed.
#define MULTI_CASE_INPUT
// #define NO_DEBUG
// LOCAL_FILE is set in VS project properties for local file debugging.

#if !defined(ONLINE_JUDGE) && !defined(NO_DEBUG)
#define debug(...) do { \
    cp_debug::header(__FILE__, __LINE__, "" #__VA_ARGS__); \
    cp_debug::values(__VA_ARGS__); \
    std::cerr << "]\n"; \
} while (false)
#define debug_matrix(...) do { cp_debug::matrix(__FILE__, __LINE__, "" #__VA_ARGS__, (__VA_ARGS__)); } while (false)
#else
#define debug(...) ((void)0)
#define debug_matrix(...) ((void)0)
#endif

inline constexpr int MAXN = 300005;
inline constexpr int INF = 0x3f3f3f3f;
inline constexpr ll LLINF = 0x3f3f3f3f3f3f3f3fLL;
inline constexpr int MOD_197 = 1'000'000'007;
inline constexpr int MOD_998 = 998'244'353;
inline constexpr int MAXB = 30;

void solve() {
    int n, need[3]{ 0 };
    cin >> n >> need[0] >> need[1] >> need[2];
    vi a(n);
    for (int& v : a) cin >> v;
    const ll m = (accumulate(a.begin(), a.end(), 0LL) - 1) / 2;
    sort(a.begin(), a.end());
    vi ans[3];
    for (int round = 0; round < 2; ++round) {
        int sz = (int)a.size();
        vector<ll> pre(sz + 1);
        for (int i = 0; i < sz; ++i) pre[i + 1] = pre[i] + a[i];
        int id = -1;
        for (int j = 0; j < 3; ++j) {
            if (!ans[j].empty()) continue;
            if (a.back() + pre[need[j] - 1] > m) continue;
            if (id == -1 || need[j] > need[id]) id = j;
        }
        if (id == -1) {
            cout << "NO\n";
            return;
        }
        int left = need[id];
        ll sum = 0;
        vi rest;
        rest.reserve(sz - left);
        ans[id].reserve(left);
        for (int i = sz - 1; i >= 0; --i) {
            if (left > 0 && i >= left - 1 && sum + a[i] + pre[left - 1] <= m) {
                ans[id].push_back(a[i]);
                sum += a[i];
                --left;
            }
            else {
                rest.push_back(a[i]);
            }
        }
        reverse(rest.begin(), rest.end());
        a.swap(rest);
    }
    if (accumulate(a.begin(), a.end(), 0LL) > m) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    for (auto& group : ans) {
        if (group.empty()) group = move(a);
        for (int i = 0; i < (int)group.size(); ++i) {
            if (i) cout << ' ';
            cout << group[i];
        }
        cout << '\n';
    }
}

int main() {
#ifdef LOCAL_FILE
    if (!freopen("data/input.txt", "r", stdin)) {
        perror("data/input.txt");
        return 1;
    }
    if (!freopen("data/output.txt", "w", stdout)) {
        perror("data/output.txt");
        return 1;
    }
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
#ifdef MULTI_CASE_INPUT
    if (!(cin >> t) || t < 0) return 0;
#endif
    while (t--) solve();
    return 0;
}
