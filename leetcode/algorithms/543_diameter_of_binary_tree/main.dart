import 'dart:math' as math;

class TreeNode {
  int val;
  TreeNode? left;
  TreeNode? right;
  TreeNode([this.val = 0, this.left, this.right]);
}

class DiameterOfBinaryTree {
  /**
   * Post-order DFS (Height + Global Maximum)
   *
   * Complexities:
   *   n - the number of nodes in the tree
   *   h - the height of the tree
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(h)
   */
  int diameterOfBinaryTree(TreeNode? root) {
    int maxDiameter = 0;

    int getMaxDiameter(TreeNode? node) {
      if (node == null) {
        return 0;
      }

      final int leftDiameter = getMaxDiameter(node.left);
      final int rightDiameter = getMaxDiameter(node.right);

      if (leftDiameter + rightDiameter > maxDiameter) {
        maxDiameter = leftDiameter + rightDiameter;
      }

      return math.max(leftDiameter, rightDiameter) + 1;
    }

    getMaxDiameter(root);

    return maxDiameter;
  }


  // Solution
  /**
   * Solution 1
   * 
   * Post-order DFS (Height + Global Maximum)
   *
   * Complexities:
   *   n - the number of nodes in the tree
   *   h - the height of the tree
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(h)
   */
  int solution1(TreeNode? root) {
    int best = 0;

    int height(TreeNode? node) {
      if (node == null) {
        return 0;
      }

      final int l = height(node.left);
      final int r = height(node.right);

      best = math.max(best, l + r);

      return math.max(l, r) + 1;
    }

    height(root);

    return best;
  }

  /**
   * Solution 2
   * 
   * Post-order DFS (Returning a Record)
   *
   * Complexities:
   *   n - the number of nodes in the tree
   *   h - the height of the tree
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(h)
   */
  int solution2(TreeNode? root) => _dfs(root).$2;

  (int, int) _dfs(TreeNode? node) {
    if (node == null) {
      return (0, 0);
    }

    final (lh, ld) = _dfs(node.left);
    final (rh, rd) = _dfs(node.right);

    return (math.max(lh, rh) + 1, math.max(lh + rh, math.max(ld, rd)));
  }

  /**
   * Solution 3
   * 
   * Top-Down Recursion (Repeated Height)
   *
   * Complexities:
   *   n - the number of nodes in the tree
   *   h - the height of the tree
   *   - Time Complexity: O(n * h)
   *   - Space Complexity: O(h)
   */
  int solution3(TreeNode? root) {
    if (root == null) {
      return 0;
    }

    final through = _height(root.left) + _height(root.right);

    return math.max(
      through,
      math.max(solution3(root.left), solution3(root.right)),
    );
  }

  int _height(TreeNode? node) =>
      node == null ? 0 : math.max(_height(node.left), _height(node.right)) + 1;
}
