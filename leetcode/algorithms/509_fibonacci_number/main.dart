class FibonacciNumber {
  /**
   * Naive Recursion
   *
   * Complexities:
   *   n - `n`
   *   - Time Complexity: O(φⁿ) ≈ O(1.618ⁿ)
   *   - Space Complexity: O(n)
   */
  int fib(int n) {
    if (n < 2) {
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
  int solution1(int n) => n < 2 ? n : fib(n - 1) + fib(n - 2);

  /**
   * Solution 2
   * 
   * Iterative DP (Space-Optimized)
   *
   * Complexities:
   *   n - `n`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(1)
   */
  int solution2(int n) {
    var a = 0;
    var b = 1;

    for (var i = 0; i < n; i++) {
      final next = a + b;
      a = b;
      b = next;
    }

    return a;
  }

  /**
   * Solution 3
   * 
   * Top-Down DP (Memoization)
   *
   * Complexities:
   *   n - `n`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  int solution3(int n) {
    final memo = List<int?>.filled(n + 1, null);

    int go(int k) {
      if (k < 2) {
        return k;
      }

      return memo[k] ??= go(k - 1) + go(k - 2);
    }

    return go(n);
  }

  /**
   * Solution 4
   * 
   * Fast Doubling
   *
   * Complexities:
   *   n - `n`
   *   - Time Complexity: O(logⁿ)
   *   - Space Complexity: O(logⁿ)
   */
  int solution4(int n) => _pair(n).$1;

  (int, int) _pair(int n) {
    if (n == 0) {
      return (0, 1);
    }

    final (a, b) = _pair(n >> 1);
    final c = a * (2 * b - a);
    final d = a * a + b * b;

    return n.isOdd ? (d, c + d) : (c, d);
  }
}
