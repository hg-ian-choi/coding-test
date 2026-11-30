/**
 * Built-in Method
 *
 * Complexities:
 *   n - |`num`|
 *   - Time Complexity: O(log₇ⁿ)
 *   - Space Complexity: O(log₇ⁿ)
 */
/**
 * @param {number} num
 * @return {string}
 */
var convertToBase7 = function (num) {
  return num.toString(7);
};

// Solution
/**
 * Solution 1
 *
 * Repeated Division
 *
 * Complexities:
 *   n - |`num`|
 *   - Time Complexity: O(log₇ⁿ)
 *   - Space Complexity: O(log₇ⁿ)
 */
var solution1 = function (num) {
  if (num === 0) {
    return "0";
  }

  const negative = num < 0;
  let n = Math.abs(num);
  const digits = [];

  while (n > 0) {
    digits.push(n % 7);
    n = Math.floor(n / 7);
  }

  return (negative ? "-" : "") + digits.reverse().join("");
};

/**
 * Solution 2
 *
 * Recursion
 *
 * Complexities:
 *   n - |`num`|
 *   - Time Complexity: O(log₇ⁿ)
 *   - Space Complexity: O(log₇ⁿ)
 */
var solution2 = function (num) {
  if (num < 0) {
    return "-" + convertToBase7(-num);
  }

  if (num < 7) {
    return String(num);
  }

  return convertToBase7(Math.floor(num / 7)) + (num % 7);
};

/**
 * Solution 3
 *
 * Decimal Positional Encoding
 *
 * Complexities:
 *   n - |`num`|
 *   - Time Complexity: O(log₇ⁿ)
 *   - Space Complexity: O(1)
 */
var solution3 = function (num) {
  let n = Math.abs(num);
  let result = 0;
  let place = 1;

  while (n > 0) {
    result += (n % 7) * place;
    place *= 10;
    n = Math.floor(n / 7);
  }

  return String(num < 0 ? -result : result);
};

/**
 * Solution 4
 *
 * Built-in Method
 *
 * Complexities:
 *   n - |`num`|
 *   - Time Complexity: O(log₇ⁿ)
 *   - Space Complexity: O(log₇ⁿ)
 */
var solution3 = function (num) {
  return num.toString(7);
};
