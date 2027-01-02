/**
 * Split + Built-in Reverse
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} s
 * @return {string}
 */
var reverseWords = function (s) {
  const sArray = s.split(" ");

  for (let i = 0; i < sArray.length; i++) {
    sArray[i] = sArray[i].split("").reverse().join("");
  }

  return sArray.join(" ");
};


// Solution
/**
 * Solution 1
 *
 * Split + Built-in Reverse
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} s
 * @return {string}
 */
var solution1 = function (s) {
  return s
    .split(" ")
    .map((word) => word.split("").reverse().join(""))
    .join(" ");
};

/**
 * Solution 2
 *
 * Two Pointers (In-place Word Reversal)
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} s
 * @return {string}
 */
var solution2 = function (s) {
  const arr = s.split("");
  let start = 0;

  for (let i = 0; i <= arr.length; i++) {
    if (i < arr.length && arr[i] !== " ") {
      continue;
    }

    let left = start;
    let right = i - 1;

    while (left < right) {
      const temp = arr[left];
      arr[left] = arr[right];
      arr[right] = temp;
      left++;
      right--;
    }

    start = i + 1;
  }

  return arr.join("");
};
