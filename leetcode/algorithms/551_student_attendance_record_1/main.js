/**
 * Filter Counting + Fixed-Size Sliding Window
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} s
 * @return {boolean}
 */
var checkRecord = function (s) {
  if (s.split("").filter((v) => v === "A").length > 1) {
    return false;
  }

  for (let i = 0; i < s.length; i++) {
    if (i > 1 && s[i] === "L" && s[i - 1] === "L" && s[i - 2] === "L") {
      return false;
    }
  }

  return true;
};


// Solution
/**
 * Solution 1
 *
 * Single Pass Counting
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {string} s
 * @return {boolean}
 */
var solution1 = function (s) {
  let absent = 0;
  let late = 0;

  for (const c of s) {
    if (c === "L") {
      late++;

      if (late === 3) {
        return false;
      }
    } else {
      late = 0;

      if (c === "A") {
        absent++;

        if (absent === 2) {
          return false;
        }
      }
    }
  }

  return true;
};

/**
 * Solution 2
 *
 * Built-in String Search
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {string} s
 * @return {boolean}
 */
var solution2 = function (s) {
  return s.indexOf("A") === s.lastIndexOf("A") && !s.includes("LLL");
};

/**
 * Solution 3
 *
 * Regular Expression
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {string} s
 * @return {boolean}
 */
var solution3 = function (s) {
  return !/A.*A|LLL/.test(s);
};
