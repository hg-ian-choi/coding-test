/**
 * Case Analysis (Brainteaser)
 *
 * Complexities:
 *   n - The Length of `a`
 *   m - The Length of `b`
 *   - Time Complexity: O(max(n, m))
 *   - Space Complexity: O(1)
 */
/**
 * @param {string} a
 * @param {string} b
 * @return {number}
 */
var findLUSlength = function (a, b) {
  if (a === b) {
    return -1;
  } else {
    return Math.max(a.length, b.length);
  }
};


// Solution
/**
 * Solution 1
 *
 * Brute Force (Subsequence Enumeration)
 *
 * Complexities:
 *   n - The Length of `a`
 *   m - The Length of `b`
 *   - Time Complexity: O(2ⁿ * (n + m))
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} a
 * @param {string} b
 * @return {number}
 */
var solution1 = function (a, b) {
  const isSubsequence = (s, t) => {
    let i = 0;
    for (let j = 0; j < t.length && i < s.length; j++) {
      if (s[i] === t[j]) {
        i++;
      }
    }

    return i === s.length;
  };

  const longestUncommon = (source, other) => {
    let best = -1;
    const n = source.length;

    for (let mask = 1; mask < 1 << n; mask++) {
      let sub = "";
      for (let i = 0; i < n; i++) {
        if (mask & (1 << i)) {
          sub += source[i];
        }
      }

      if (sub.length > best && !isSubsequence(sub, other)) {
        best = sub.length;
      }
    }

    return best;
  };

  return Math.max(longestUncommon(a, b), longestUncommon(b, a));
};

/**
 * Solution 2
 *
 * Case Analysis (Brainteaser)
 *
 * Complexities:
 *   n - The Length of `a`
 *   m - The Length of `b`
 *   - Time Complexity: O(min(n, m))
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} a
 * @param {string} b
 * @return {number}
 */
var solution2 = function (a, b) {
  return a === b ? -1 : Math.max(a.length, b.length);
};
