class DiameterOfBinaryTree {
    class TreeNode {
        int val;
        TreeNode left;
        TreeNode right;

        TreeNode() {
        }

        TreeNode(int val) {
            this.val = val;
        }

        TreeNode(int val, TreeNode left, TreeNode right) {
            this.val = val;
            this.left = left;
            this.right = right;
        }
    }

    /**
     * Post-order DFS (Height Calculation)
     *
     * Complexities:
     *   n - the number of nodes in the tree
     *   h - the height of the tree
     *   - Time Complexity: O(n * h)
     *   - Space Complexity: O(h)
     */
    private int diameter = 0;

    private int getMaxDiameter(TreeNode node) {
        if (node == null) {
            return 0;
        }

        int leftDiameter = getMaxDiameter(node.left);
        int rightDiameter = getMaxDiameter(node.right);

        if (leftDiameter + rightDiameter > diameter) {
            diameter = leftDiameter + rightDiameter;
        }

        return Math.max(leftDiameter, rightDiameter) + 1;
    }

    public int diameterOfBinaryTree(TreeNode root) {
        getMaxDiameter(root);

        return diameter;
    }


    // Solution
    /**
     * Solution 1
     *
     * Post-order DFS (Height Calculation)
     *
     * Complexities:
     *   n - the number of nodes in the tree
     *   h - the height of the tree
     *   - Time Complexity: O(n * h)
     *   - Space Complexity: O(h)
     */
    private int diameter1;

    public int solution1(TreeNode root) {
        diameter1 = 0;

        height1(root);

        return diameter1;
    }

    private int height1(TreeNode node) {
        if (node == null) {
            return 0;
        }

        int left = height1(node.left);
        int right = height1(node.right);

        diameter1 = Math.max(diameter1, left + right);

        return Math.max(left, right) + 1;
    }

    /**
     * Solution 2
     *
     * Brute Force (Repeated Height Calculation)
     *
     * Complexities:
     *   n - the number of nodes in the tree
     *   h - the height of the tree
     *   - Time Complexity: O(n * h)
     *   - Space Complexity: O(h)
     */
    public int solution2(TreeNode root) {
        if (root == null) {
            return 0;
        }

        int through = height2(root.left) + height2(root.right);
        int left = solution2(root.left);
        int right = solution2(root.right);

        return Math.max(through, Math.max(left, right));
    }

    private int height2(TreeNode node) {
        if (node == null) {
            return 0;
        }

        return Math.max(height2(node.left), height2(node.right)) + 1;
    }
}
