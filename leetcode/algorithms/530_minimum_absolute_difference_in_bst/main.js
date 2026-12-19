function TreeNode(val, left, right) {
  this.val = val === undefined ? 0 : val;
  this.left = left === undefined ? null : left;
  this.right = right === undefined ? null : right;
}

/**
 * In-order Traversal to Array
 *
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {TreeNode} root
 * @return {number}
 */
var getMinimumDifference = function (root) {
  const array = [];
  let result = 10 ** 5 + 1;

  const bstToArray = (node) => {
    if (node) {
      bstToArray(node.left);
      array.push(node.val);
      bstToArray(node.right);
    }
  };

  bstToArray(root);

  for (let i = 1; i < array.length; i++) {
    const diff = Math.abs(array[i - 1] - array[i]);
    if (diff < result) {
      result = diff;
    }
  }

  return result;
};


// Solution
/**
 * Solution 1
 *
 * Collect + Sort (Ignoring BST Property)
 *
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   - Time Complexity: O(n * logⁿ)
 *   - Space Complexity: O(n)
 */
/**
 * @param {TreeNode} root
 * @return {number}
 */
var solution1 = function (root) {
  const values = [];

  const dfs = (node) => {
    if (!node) {
      return;
    }

    values.push(node.val);
    dfs(node.left);
    dfs(node.right);
  };

  dfs(root);

  values.sort((a, b) => a - b);

  let min = Infinity;
  for (let i = 1; i < values.length; i++) {
    min = Math.min(min, values[i] - values[i - 1]);
  }

  return min;
};

/**
 * Solution 2
 *
 * In-order Traversal to Array
 *
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
/**
 * @param {TreeNode} root
 * @return {number}
 */
var solution2 = function (root) {
  const sorted = [];

  const inorder = (node) => {
    if (!node) {
      return;
    }
    inorder(node.left);
    sorted.push(node.val);
    inorder(node.right);
  };

  inorder(root);

  let min = Infinity;
  for (let i = 1; i < sorted.length; i++) {
    min = Math.min(min, sorted[i] - sorted[i - 1]);
  }

  return min;
};

/**
 * Solution 3
 *
 * In-order Traversal with Previous Value
 *
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   h - The Recursion Stack O(logⁿ) / O(n)
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(h)
 */
/**
 * @param {TreeNode} root
 * @return {number}
 */
var solution3 = function (root) {
  let prev = null;
  let min = Infinity;

  const inorder = (node) => {
    if (!node) return;

    inorder(node.left);

    if (prev !== null) {
      min = Math.min(min, node.val - prev);
    }
    prev = node.val;

    inorder(node.right);
  };

  inorder(root);
  return min;
};

/**
 * Solution 4
 *
 * Iterative In-order Traversal (Stack)
 *
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   h - The Recursion Stack O(logⁿ) / O(n)
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(h)
 */
/**
 * @param {TreeNode} root
 * @return {number}
 */
var solution4 = function (root) {
  const stack = [];
  let cur = root;
  let prev = null;
  let min = Infinity;

  while (cur || stack.length > 0) {
    while (cur) {
      stack.push(cur);
      cur = cur.left;
    }

    cur = stack.pop();
    if (prev !== null) {
      min = Math.min(min, cur.val - prev);
    }
    prev = cur.val;

    cur = cur.right;
  }

  return min;
};

/**
 * Solution 5
 *
 * Morris In-order Traversal
 *
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
/**
 * @param {TreeNode} root
 * @return {number}
 */
var solution5 = function (root) {
  let prev = null;
  let min = Infinity;
  let cur = root;

  const visit = (val) => {
    if (prev !== null) {
      min = Math.min(min, val - prev);
    }
    prev = val;
  };

  while (cur) {
    if (!cur.left) {
      visit(cur.val);
      cur = cur.right;
    } else {
      let pred = cur.left;
      while (pred.right && pred.right !== cur) {
        pred = pred.right;
      }

      if (!pred.right) {
        pred.right = cur;
        cur = cur.left;
      } else {
        pred.right = null;
        visit(cur.val);
        cur = cur.right;
      }
    }
  }

  return min;
};
