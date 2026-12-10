#include <array>   // std::array
#include <utility> // std::exchange
#include <vector>  // std::vector
using namespace std;

class FibonacciNumber {
public:
    /**
     * Naive Recursion
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(φⁿ) ≈ O(1.618ⁿ)
     *   - Space Complexity: O(n)
     */
    int fib(int n) {
        if (n <= 1) {
            return n;
        }

        return fib(n - 1) + fib(n - 2);
    }


    // Solution
    /**
     * Solution 1
     * 
     * Naive Recursion
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(φⁿ) ≈ O(1.618ⁿ)
     *   - Space Complexity: O(n)
     */
    int solution1(int n) {
        if (n < 2) {
            return n;
        }

        return solution1(n - 1) + solution1(n - 2);
    }

    /**
     * Solution 2
     *
     * Top-down DP (Memoization)
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(n)
     */
    int helper(int n, std::vector<int>& memo) {
        if (n < 2) {
            return n;
        }

        if (memo[n] != -1) {
            return memo[n];
        }

        return memo[n] = helper(n - 1, memo) + helper(n - 2, memo);
    }

    int solution2(int n) {
        vector<int> memo(n + 1, -1);

        return helper(n, memo);
    }

    /**
     * Solution 3
     *
     * Bottom-up DP with Two Variables
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(logⁿ)
     *   - Space Complexity: O(1)
     */
    int solution3(int n) {
        int prev = 0, cur = 1;

        for (int i = 0; i < n; ++i) {
            prev = exchange(cur, prev + cur);
        }

        return prev;
    }

    /**
     * Solution 4
     *
     * Matrix Exponentiation
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(n)
     */
    using Mat = array<array<long long, 2>, 2>;

    static Mat mul(const Mat& a, const Mat& b) {
        return {{
            {a[0][0] * b[0][0] + a[0][1] * b[1][0], a[0][0] * b[0][1] + a[0][1] * b[1][1]},
            {a[1][0] * b[0][0] + a[1][1] * b[1][0], a[1][0] * b[0][1] + a[1][1] * b[1][1]},
        }};
    }

    int solution4(int n) {
        Mat res  = {{{1, 0}, {0, 1}}};
        Mat base = {{{1, 1}, {1, 0}}};

        while (n > 0) {
            if (n & 1) {
                res = mul(res, base);
            }

            base = mul(base, base);
            n >>= 1;
        }

        return static_cast<int>(res[0][1]);
    }

    /**
     * Solution 5
     *
     * Compile-time Lookup Table
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(n)
     */
    array<int, 31> makeTable() {
        array<int, 31> t{};
        t[1] = 1;

        for (int i = 2; i < 31; ++i) {
            t[i] = t[i - 1] + t[i - 2];
        }

        return t;
    }

    array<int, 31> FIB = makeTable();

    int solution5(int n) {
        return FIB[n];
    }
};
