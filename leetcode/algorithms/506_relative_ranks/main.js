/**
 * Sort Copy + Linear Search (indexOf)
 *
 * Complexities:
 *   n - The Size of `score`
 *   - Time Complexity: O(n²)
 *   - Space Complexity: O(n)
 */
/**
 * @param {number[]} score
 * @return {string[]}
 */
var findRelativeRanks = function (score) {
  const sortedScore = score.slice().sort((p, n) => n - p);
  const result = [];

  for (const v of score) {
    if (sortedScore.indexOf(v) === 0) {
      result.push("Gold Medal");
    } else if (sortedScore.indexOf(v) === 1) {
      result.push("Silver Medal");
    } else if (sortedScore.indexOf(v) === 2) {
      result.push("Bronze Medal");
    } else {
      result.push((sortedScore.indexOf(v) + 1).toString());
    }
  }

  return result;
};


// Solution
/**
 * Solution 1
 *
 * Index Sorting
 *
 * Complexities:
 *   n - The Size of `score`
 *   - Time Complexity: O(n * logⁿ)
 *   - Space Complexity: O(n)
 */
/**
 * @param {number[]} score
 * @return {string[]}
 */
var solution1 = function (score) {
  const n = score.length;
  const medals = ["Gold Medal", "Silver Medal", "Bronze Medal"];

  const order = Array.from({ length: n }, (_, i) => i).sort(
    (a, b) => score[b] - score[a],
  );

  const result = new Array(n);
  order.forEach((idx, rank) => {
    result[idx] = rank < 3 ? medals[rank] : String(rank + 1);
  });

  return result;
};

/**
 * Solution 2
 *
 * Sort Copy + Hash Map
 *
 * Complexities:
 *   n - The Size of `score`
 *   - Time Complexity: O(n * logⁿ)
 *   - Space Complexity: O(n)
 */
/**
 * @param {number[]} score
 * @return {string[]}
 */
var solution2 = function (score) {
  const medals = ["Gold Medal", "Silver Medal", "Bronze Medal"];
  const sorted = [...score].sort((a, b) => b - a);

  const rankOf = new Map();
  sorted.forEach((s, rank) => rankOf.set(s, rank));

  return score.map((s) => {
    const rank = rankOf.get(s);
    return rank < 3 ? medals[rank] : String(rank + 1);
  });
};

/**
 * Solution 3
 *
 * Counting Sort (Score as Index)
 *
 * Complexities:
 *   n - The Size of `score`
 *   m - The highest score
 *   - Time Complexity: O(n + m)
 *   - Space Complexity: O(m)
 */
/**
 * @param {number[]} score
 * @return {string[]}
 */
var solution3 = function (score) {
  const medals = ["Gold Medal", "Silver Medal", "Bronze Medal"];

  let max = 0;
  for (const s of score) {
    if (s > max) {
      max = s;
    }
  }

  const pos = new Int32Array(max + 1).fill(-1);
  score.forEach((s, i) => {
    pos[s] = i;
  });

  const result = new Array(score.length);
  let rank = 0;

  for (let s = max; s >= 0; s--) {
    if (pos[s] === -1) {
      continue;
    }

    result[pos[s]] = rank < 3 ? medals[rank] : String(rank + 1);
    rank++;
  }

  return result;
};
