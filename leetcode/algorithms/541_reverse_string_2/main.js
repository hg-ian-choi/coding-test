/**
 * Chunking + Built-in Reverse
 *
 * Complexities:
 *   n - The Size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} s
 * @param {number} k
 * @return {string}
 */
var reverseStr = function (s, k) {
  const sArray = s.split("");
  if (sArray.length < k) {
    return sArray.reverse().join("");
  }

  let result = "";

  for (let i = 0; i < s.length; i += 2 * k) {
    const stringK = sArray
      .slice(i, i + k)
      .reverse()
      .join("");
    const left = sArray.slice(i + k, i + 2 * k).join("");
    result += stringK + left;
  }

  return result;
};


// Solution
/**
 * Solution 1
 *
 * Two Pointers (Fixed-Step Iteration)
 *
 * Complexities:
 *   n - The Size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} s
 * @param {number} k
 * @return {string}
 */
var solution1 = function (s, k) {
  const arr = s.split("");

  for (let start = 0; start < arr.length; start += 2 * k) {
    let left = start;
    let right = Math.min(start + k, arr.length) - 1;

    while (left < right) {
      const temp = arr[left];
      arr[left] = arr[right];
      arr[right] = temp;
      left++;
      right--;
    }
  }

  return arr.join("");
};

/**
 * Solution 2
 *
 * Chunking + Built-in Reverse
 *
 * Complexities:
 *   n - The Size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {string} s
 * @param {number} k
 * @return {string}
 */
var solution2 = function (s, k) {
  const parts = [];

  for (let i = 0; i < s.length; i += 2 * k) {
    parts.push(s.slice(i, i + k).split("").reverse().join(""));
    parts.push(s.slice(i + k, i + 2 * k));
  }

  return parts.join("");
};
