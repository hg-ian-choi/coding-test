/**
 * Brute Force (Linear Divisor Scan)
 *
 * Complexities:
 *   n - `num`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {number} num
 * @return {boolean}
 */
var checkPerfectNumber = function (num) {
  if (num <= 1) {
    return false;
  }

  let sum = 0;
  for (let i = 1; i < Math.floor(num / 2); i++) {
    if (num % i === 0) {
      sum += i;
    }
  }

  return sum * 2 === num;
};


// Solution
/**
 * Solution 1
 *
 * Brute Force (Linear Divisor Scan)
 *
 * Complexities:
 *   n - `num`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {number} num
 * @return {boolean}
 */
var solution1 = function (num) {
  let sum = 0;

  for (let i = 1; i <= num / 2; i++) {
    if (num % i === 0) {
      sum += i;
    }
  }

  return sum === num;
};

/**
 * Solution 2
 *
 * Divisor Pairs up to √num
 *
 * Complexities:
 *   n - `num`
 *   - Time Complexity: O(√n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {number} num
 * @return {boolean}
 */
var solution2 = function (num) {
  if (num === 1) {
    return false;
  }

  let sum = 1;
  for (let i = 2; i * i <= num; i++) {
    if (num % i === 0) {
      sum += i;

      const pair = num / i;
      if (pair !== i) {
        sum += pair;
      }
    }
  }

  return sum === num;
};

/**
 * Solution 3
 *
 * Precomputed Perfect Numbers (Euclid–Euler Theorem)
 *
 * Complexities:
 *   - Time Complexity: O(1)
 *   - Space Complexity: O(1)
 */
/**
 * @param {number} num
 * @return {boolean}
 */
var solution3 = function (num) {
  const mersennePrimeExponents = [2, 3, 5, 7, 13];
  return mersennePrimeExponents.some((p) => 2 ** (p - 1) * (2 ** p - 1) === num);

  // return [6, 28, 496, 8128, 33550336].includes(num);
};
