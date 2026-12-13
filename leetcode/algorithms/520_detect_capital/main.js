/**
 * Adjacent Case Consistency Check
 *
 * Complexities:
 *   n - The Length of `word`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {string} word
 * @return {boolean}
 */
var detectCapitalUse = function (word) {
  return (
    word === word.toUpperCase() ||
    word === word.toLowerCase() ||
    word === word.substring(0, 1).toUpperCase() + word.substring(1).toLowerCase()
  );
};


// Solution
/**
 * Solution 1
 *
 * Uppercase Counting
 *
 * Complexities:
 *   n - The Length of `word`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {string} word
 * @return {boolean}
 */
var solution1 = function (word) {
  let upper = 0;

  for (const c of word) {
    if (c <= "Z") {
      upper++;
    }
  }

  return upper === word.length || upper === 0 || (upper === 1 && word[0] <= "Z");
};

/**
 * Solution 2
 *
 * First-Two-Characters Rule
 *
 * Complexities:
 *   n - The Length of `word`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {string} word
 * @return {boolean}
 */
var solution2 = function (word) {
  if (word.length === 1) {
    return true;
  }

  const isUpper = (c) => c <= "Z";
  const expectUpper = isUpper(word[0]) && isUpper(word[1]);

  for (let i = 1; i < word.length; i++) {
    if (isUpper(word[i]) !== expectUpper) {
      return false;
    }
  }

  return true;
};

/**
 * Solution 3
 *
 * Case Conversion Comparison
 *
 * Complexities:
 *   n - The Length of `word`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} word
 * @return {boolean}
 */
var solution3 = function (word) {
  return (
    word === word.toUpperCase() ||
    word === word.toLowerCase() ||
    word.slice(1) === word.slice(1).toLowerCase()
  );
};

/**
 * Solution 4
 *
 * Regular Expression
 *
 * Complexities:
 *   n - The Length of `word`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {string} word
 * @return {boolean}
 */
var solution4 = function (word) {
  return /^(?:[A-Z]+|[a-z]+|[A-Z][a-z]+)$/.test(word);
};
