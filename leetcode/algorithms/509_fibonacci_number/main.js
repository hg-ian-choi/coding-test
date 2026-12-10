/**
 * Naive Recursion
 *
 * Complexities:
 *   n - `n`
 *   - Time Complexity: O(φⁿ) ≈ O(1.618ⁿ)
 *   - Space Complexity: O(n)
 */
/**
 * @param {number} n
 * @return {number}
 */
var fib = function (n) {
  if (n === 0) {
    return 0;
  } else if (n === 1) {
    return 1;
  } else {
    return fib(n - 1) + fib(n - 2);
  }
};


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
var solution1 = function (n) {
  if (n < 2) {
    return n;
  }

  return solution1(n - 1) + solution1(n - 2);
};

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
var solution2 = function (n) {
  const memo = new Map();

  const dp = (k) => {
    if (k < 2) {
      return k;
    }

    if (memo.has(k)) {
      return memo.get(k);
    }

    const value = dp(k - 1) + dp(k - 2);

    memo.set(k, value);

    return value;
  };

  return dp(n);
};

/**
 * Solution 3
 *
 * Bottom-up DP (Tabulation)
 *
 * Complexities:
 *   n - `n`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
var solution3 = function (n) {
  if (n < 2) {
    return n;
  }

  const dp = new Array(n + 1);
  dp[0] = 0;
  dp[1] = 1;

  for (let i = 2; i <= n; i++) {
    dp[i] = dp[i - 1] + dp[i - 2];
  }

  return dp[n];
};

/**
 * Solution 4
 *
 * Space-Optimized Iteration (Two Variables)
 *
 * Complexities:
 *   n - `n`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
var solution4 = function (n) {
  let prev = 0;
  let curr = 1;

  if (n === 0) {
    return 0;
  }

  for (let i = 2; i <= n; i++) {
    [prev, curr] = [curr, prev + curr];
  }

  return curr;
};

/**
 * Solution 5
 *
 * Matrix Exponentiation
 *
 * Complexities:
 *   n - `n`
 *   - Time Complexity: O(logⁿ)
 *   - Space Complexity: O(1)
 */
var solution5 = function (n) {
  if (n < 2) {
    return n;
  }

  const multiply = (A, B) => [
    [
      A[0][0] * B[0][0] + A[0][1] * B[1][0],
      A[0][0] * B[0][1] + A[0][1] * B[1][1],
    ],
    [
      A[1][0] * B[0][0] + A[1][1] * B[1][0],
      A[1][0] * B[0][1] + A[1][1] * B[1][1],
    ],
  ];

  let result = [
    [1, 0],
    [0, 1],
  ];
  let base = [
    [1, 1],
    [1, 0],
  ];
  let power = n;

  while (power > 0) {
    if (power & 1) {
      result = multiply(result, base);
    }

    base = multiply(base, base);
    power >>= 1;
  }

  return result[0][1];
};

/**
 * Solution 6
 *
 * Binet's Formula (Closed Form)
 *
 * Complexities:
 *   - Time Complexity: O(1)
 *   - Space Complexity: O(1)
 */
var solution6 = function (n) {
  const sqrt5 = Math.sqrt(5);
  const phi = (1 + sqrt5) / 2;
  return Math.round(phi ** n / sqrt5);
};
