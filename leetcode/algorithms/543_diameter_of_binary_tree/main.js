function TreeNode(val, left, right) {
  this.val = val === undefined ? 0 : val;
  this.left = left === undefined ? null : left;
  this.right = right === undefined ? null : right;
}

/**
 * Bottom-up DFS (Post-order Traversal)
 *
 * Complexities:
 *   n - the number of nodes in the tree
 *   h - the height of the tree
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(h)
 */
/**
 * @param {TreeNode} root
 * @return {number}
 */
var diameterOfBinaryTree = function (root) {
  let maxDiameter = 0;

  /**
   * @param {TreeNode} node
   * @returns {number}
   */
  function getMaxDiameter(node) {
    if (node === null) {
      return 0;
    }

    const leftDiameter = getMaxDiameter(node.left);
    const rightDiameter = getMaxDiameter(node.right);

    if (leftDiameter + rightDiameter > maxDiameter) {
      maxDiameter = leftDiameter + rightDiameter;
    }

    return Math.max(leftDiameter, rightDiameter) + 1;
  }

  getMaxDiameter(root);

  return maxDiameter;
};


// Solution
/**
 * Solution 1
 *
 * Top-down Recursion (Brute Force)
 *
 * Complexities:
 *   n - the number of nodes in the tree
 *   h - the height of the tree
 *   - Time Complexity: O(n * h)
 *   - Space Complexity: O(h)
 */
/**
 * @param {TreeNode} root
 * @return {number}
 */
var solution1 = function (root) {
  /**
   * @param {TreeNode} node 
   * @returns {number}
   */
  const height = (node) => node ? 1 + Math.max(height(node.left), height(node.right)) : 0;

  if (!root) {
    return 0;
  }

  return Math.max(
    height(root.left) + height(root.right),
    solution1(root.left),
    solution1(root.right),
  );
};

/**
 * Solution 2
 *
 * Bottom-up DFS (Post-order Traversal)
 *
 * Complexities:
 *   n - the number of nodes in the tree
 *   h - the height of the tree
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(h)
 */
/**
 * @param {TreeNode} root
 * @return {number}
 */
var solution2 = function (root) {
  let diameter = 0;

  /**
   * @param {TreeNode} node 
   * @returns {number}
   */
  const height = (node) => {
    if (!node) {
      return 0;
    }

    const left = height(node.left);
    const right = height(node.right);

    diameter = Math.max(diameter, left + right);

    return 1 + Math.max(left, right);
  };

  height(root);

  return diameter;
};
