class FibonacciNumber {
    /**
     * Naive Recursion
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(φⁿ) ≈ O(1.618ⁿ)
     *   - Space Complexity: O(n)
     */
    public int fib(int n) {
        if (n == 0) {
            return 0;
        } else if (n == 1) {
            return 1;
        } else {
            return fib(n - 1) + fib(n - 2);
        }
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
    public int solution1(int n) {
        if (n < 2) {
            return n;
        }

        return fib(n - 1) + fib(n - 2);
    }

    /**
     * Solution 2
     * 
     * Bottom-Up DP (Space-Optimized Iteration)
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    public int solution2(int n) {
        if (n < 2) {
            return n;
        }

        int prev = 0, curr = 1;

        for (int i = 2; i <= n; i++) {
            int next = prev + curr;
            prev = curr;
            curr = next;
        }

        return curr;
    }

    /**
     * Solution 3
     * 
     * Bottom-Up DP (Tabulation)
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(n)
     */
    public int solution3(int n) {
        if (n < 2) {
            return n;
        }

        int[] dp = new int[n + 1];
        dp[1] = 1;

        for (int i = 2; i <= n; i++) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }

        return dp[n];
    }

    /**
     * Solution 4
     * 
     * Top-Down DP (Memoization)
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(n)
     */
    private final int[] memo = new int[31];

    public int solution4(int n) {
        if (n < 2) {
            return n;
        }

        if (memo[n] != 0) {
            return memo[n];
        }

        return memo[n] = fib(n - 1) + fib(n - 2);
    }

    /**
     * Solution 5
     * 
     * Fast Doubling
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(logⁿ)
     *   - Space Complexity: O(logⁿ)
     */
    public int solution5(int n) {
        return (int) fibPair(n)[0];
    }

    private long[] fibPair(int n) {
        if (n == 0) {
            return new long[] { 0, 1 };
        }

        long[] p = fibPair(n / 2);
        long a = p[0], b = p[1];
        long c = a * (2 * b - a);
        long d = a * a + b * b;

        return (n % 2 == 0) ? new long[] { c, d } : new long[] { d, c + d };
    }

    /**
     * Solution 6
     * 
     * Binet's Formula (Closed Form)
     *
     * Complexities:
     *   n - `n`
     *   - Time Complexity: O(1)
     *   - Space Complexity: O(1)
     */
    public int solution6(int n) {
        double phi = (1 + Math.sqrt(5)) / 2;
        return (int) Math.round(Math.pow(phi, n) / Math.sqrt(5));
    }

}
