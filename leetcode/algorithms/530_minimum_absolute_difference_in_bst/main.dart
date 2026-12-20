class TreeNode {
  int val;
  TreeNode? left;
  TreeNode? right;
  TreeNode([this.val = 0, this.left, this.right]);
}

class MinimumAbsoluteDifferenceInBST {
  /**
   * In-order Traversal + Adjacent Difference
   * 
   * Complexities:
   *   n - The Number of Nodes in `node`
   *   h - The Recursion Stack O(logⁿ)~O(n)
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(h)
   */
  int min = 100000;
  int val = 100000;

  int getMinimumDifference(TreeNode? root) {
    if (root != null) {
      getMinimumDifference(root.left);

      int diff = (root.val - val).abs();
      if (diff < min) {
        min = diff;
      }

      val = root.val;

      getMinimumDifference(root.right);
    }

    return min;
  }


  // Solution
  /**
   * Solution 1
   * 
   * In-order Traversal + Adjacent Difference
   * 
   * Complexities:
   *   n - The Number of Nodes in `node`
   *   h - The Recursion Stack O(logⁿ)~O(n)
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(h)
   */
  int solution1(TreeNode? root) {
    int? prev;
    var best = 1 << 62;

    void inorder(TreeNode? node) {
      if (node == null) {
        return;
      }

      inorder(node.left);

      final p = prev;
      if (p != null && node.val - p < best) {
        best = node.val - p;
      }

      prev = node.val;
      inorder(node.right);
    }

    inorder(root);

    return best;
  }

  /**
   * Solution 2
   * 
   * Iterative In-order Traversal (Stack)
   * 
   * Complexities:
   *   n - The Number of Nodes in `node`
   *   h - The Recursion Stack O(logⁿ)~O(n)
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(h)
   */
  int solution2(TreeNode? root) {
    final stack = <TreeNode>[];
    var cur = root;
    int? prev;
    var best = 1 << 62;

    while (cur != null || stack.isNotEmpty) {
      while (cur != null) {
        stack.add(cur);
        cur = cur.left;
      }

      final node = stack.removeLast();
      if (prev != null && node.val - prev < best) {
        best = node.val - prev;
      }

      prev = node.val;
      cur = node.right;
    }

    return best;
  }

  /**
   * Solution 3
   * 
   * Collect + Sort
   * 
   * Complexities:
   *   n - The Number of Nodes in `node`
   *   - Time Complexity: O(n * logⁿ)
   *   - Space Complexity: O(n)
   */
  int solution3(TreeNode? root) {
    final values = <int>[];

    void collect(TreeNode? node) {
      if (node == null) {
        return;
      }

      values.add(node.val);
      collect(node.left);
      collect(node.right);
    }

    collect(root);
    values.sort();

    var best = 1 << 62;
    for (var i = 1; i < values.length; i++) {
      final d = values[i] - values[i - 1];
      if (d < best) {
        best = d;
      }
    }

    return best;
  }
}
