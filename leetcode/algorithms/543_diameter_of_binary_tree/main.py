from typing import Optional


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class DiameterOfBinaryTree:
    """
    # Post-order DFS
    #
    # Complexities:
    #   n - the number of nodes in the tree
    #   h - the height of the tree
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(h)
    """
    max_diameter: int = 0

    def getMaxDiameter(self, node: TreeNode) -> int:
        if node == None:
            return 0

        left_diameter: int = self.getMaxDiameter(node=node.left)
        right_diameter: int = self.getMaxDiameter(node=node.right)

        if left_diameter + right_diameter > self.max_diameter:
            self.max_diameter = left_diameter + right_diameter

        return max(left_diameter, right_diameter) + 1

    def diameterOfBinaryTree(self, root: Optional[TreeNode]) -> int:
        self.getMaxDiameter(root)
        return self.max_diameter


    # Solution
    """
    # Solution 1
    #
    # Top-Down Recursion
    #
    # Complexities:
    #   n - the number of nodes in the tree
    #   h - the height of the tree
    #   - Time Complexity: O(n * h)
    #   - Space Complexity: O(h)
    """
    def solution1(self, root: Optional[TreeNode]) -> int:
        def height(node):
            if not node:
                return 0

            return 1 + max(height(node.left), height(node.right))

        if not root:
            return 0

        return max(
            height(root.left) + height(root.right),
            self.solution1(root.left),
            self.solution1(root.right),
        )

    """
    # Solution 2
    #
    # Post-order DFS
    #
    # Complexities:
    #   n - the number of nodes in the tree
    #   h - the height of the tree
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(h)
    """
    def solution2(self, root: Optional[TreeNode]) -> int:
        best = 0

        def height(node) -> int:
            nonlocal best

            if not node:
                return 0

            left = height(node.left)
            right = height(node.right)
            best = max(best, left + right)

            return 1 + max(left, right)

        height(root)

        return best

    """
    # Solution 3
    #
    # Iterative Post-order DFS
    #
    # Complexities:
    #   n - the number of nodes in the tree
    #   h - the height of the tree
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def solution3(self, root: Optional[TreeNode]) -> int:
        order, stack = [], [root]

        while stack:
            node = stack.pop()
            order.append(node)

            if node.left:
                stack.append(node.left)

            if node.right:
                stack.append(node.right)

        height = {None: 0}
        best = 0

        for node in reversed(order):
            left, right = height[node.left], height[node.right]
            best = max(best, left + right)
            height[node] = 1 + max(left, right)

        return best
