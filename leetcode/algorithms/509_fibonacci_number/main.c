#include <math.h>   // sqrt, pow, round
#include <string.h> // memset

/**
 * Naive Recursion
 * 
 * Complexities:
 *   n - `n`
 *   - Time Complexity: O(φⁿ) ≈ O(1.618ⁿ)
 *   - Space Complexity: O(n)
 */
int fib(int n) {
    if (n == 0) {
        return 0;
    }

    if (n == 1) {
        return 1;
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
static int memo[31];

static int helper(int n) {
    if (n < 2) {
        return n;
    }

    if (memo[n] != -1) {
        return memo[n];
    }

    return memo[n] = helper(n - 1) + helper(n - 2);
}

int solution2(int n) {
    memset(memo, -1, sizeof(memo));

    return helper(n);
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
    if (n < 2) {
        return n;
    }

    int prev = 0, cur = 1;
    for (int i = 2; i <= n; i++) {
        int next = prev + cur;
        prev = cur;
        cur = next;
    }

    return cur;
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
static void mul(long long a[2][2], long long b[2][2]) {
    long long r[2][2] = {
        {a[0][0] * b[0][0] + a[0][1] * b[1][0], a[0][0] * b[0][1] + a[0][1] * b[1][1]},
        {a[1][0] * b[0][0] + a[1][1] * b[1][0], a[1][0] * b[0][1] + a[1][1] * b[1][1]},
    };

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            a[i][j] = r[i][j];
        }
    }
}

int solution4(int n) {
    long long res[2][2]  = {{1, 0}, {0, 1}};
    long long base[2][2] = {{1, 1}, {1, 0}};

    while (n > 0) {
        if (n & 1) {
            mul(res, base);
        }

        mul(base, base);
        n >>= 1;
    }

    return (int)res[0][1];
}

/**
 * Solution 5
 * 
 * Binet's Formula
 * 
 * Complexities:
 *   - Time Complexity: O(1)
 *   - Space Complexity: O(1)
 */
int solution5(int n) {
    double phi = (1.0 + sqrt(5.0)) / 2.0;
    return (int)round(pow(phi, n) / sqrt(5.0));
}
