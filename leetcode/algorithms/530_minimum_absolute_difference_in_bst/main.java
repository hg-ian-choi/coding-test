
import java.util.ArrayDeque;
import java.util.Deque;

class MinimumAbsoluteDifferenceInBST {
    public class TreeNode {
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
     * In-order Traversal (Previous Value Tracking)
     * 
     * Complexities:
     *   n - The Number of Nodes in `node`
     *   h - The Recursion Stack O(logⁿ) / O(n)
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(h)
     */
    int min = Double.valueOf(Math.pow(10, 5)).intValue();
    int prevValue = -1;

    public int getMinimumDifference(TreeNode root) {
        if (root == null) {
            return min;
        }

        getMinimumDifference(root.left);

        if (prevValue >= 0) {
            min = Math.min(min, Math.abs(prevValue - root.val));
        }
        prevValue = root.val;

        getMinimumDifference(root.right);

        return min;
    }


    // Solution
    /**
     * Solution 1
     *
     * In-order Traversal (Previous Node Tracking)
     * 
     * Complexities:
     *   n - The Number of Nodes in `node`
     *   h - The Recursion Stack O(logⁿ) / O(n)
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(h)
     */
    private Integer prev1 = null;
    private int min1 = Integer.MAX_VALUE;

    public int solution1(TreeNode root) {
        inorder(root);
        return min;
    }

    private void inorder(TreeNode node) {
        if (node == null) {
            return;
        }

        inorder(node.left);

        if (prev1 != null) {
            min1 = Math.min(min1, node.val - prev1);
        }
        prev1 = node.val;

        inorder(node.right);
    }

    /**
     * Solution 2
     *
     * Iterative In-order Traversal (Explicit Stack)
     * 
     * Complexities:
     *   n - The Number of Nodes in `node`
     *   h - The Recursion Stack O(logⁿ) / O(n)
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(h)
     */
    public int solution2(TreeNode root) {
        Deque<TreeNode> stack = new ArrayDeque<>();
        TreeNode cur2 = root;
        Integer prev2 = null;
        int min2 = Integer.MAX_VALUE;

        while (cur2 != null || !stack.isEmpty()) {
            while (cur2 != null) {
                stack.push(cur2);
                cur2 = cur2.left;
            }
            cur2 = stack.pop();

            if (prev2 != null) {
                min2 = Math.min(min2, cur2.val - prev2);
            }
            prev2 = cur2.val;

            cur2 = cur2.right;
        }

        return min2;
    }

    /**
     * Solution 3
     *
     * Morris Traversal
     * 
     * Complexities:
     *   n - The Number of Nodes in `node`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    public int solution3(TreeNode root) {
        int min3 = Integer.MAX_VALUE;
        Integer prev3 = null;
        TreeNode cur3 = root;

        while (cur3 != null) {
            if (cur3.left == null) {
                if (prev3 != null) {
                    min3 = Math.min(min3, cur3.val - prev3);
                }
                prev3 = cur3.val;
                cur3 = cur3.right;
            } else {
                TreeNode pred = cur3.left;
                while (pred.right != null && pred.right != cur3) {
                    pred = pred.right;
                }

                if (pred.right == null) {
                    pred.right = cur3;
                    cur3 = cur3.left;
                } else {
                    pred.right = null;
                    if (prev3 != null) {
                        min3 = Math.min(min3, cur3.val - prev3);
                    }
                    prev3 = cur3.val;
                    cur3 = cur3.right;
                }
            }
        }

        return min3;
    }
}
