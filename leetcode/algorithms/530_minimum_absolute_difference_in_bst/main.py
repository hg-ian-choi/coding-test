from typing import Optional


class MinimumAbsoluteDifferenceInBST:
    class TreeNode:
        def __init__(self, val=0, left=None, right=None):
            self.val = val
            self.left = left
            self.right = right

    """
    # In-order Traversal to Array
    # 
    # Complexities:
    #   n - The Number of Nodes in `node`
    #   h - The Recursion Stack O(logⁿ)~O(n)
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(h)
    """
    def getMinimumDifference(self, root: Optional[TreeNode]) -> int:
        array = []
        min = 10**5

        def bstToArray(node):
            if node != None:
                bstToArray(node.left)
                array.append(node.val)
                bstToArray(node.right)

        bstToArray(root)

        for i in range(1, len(array)):
            diff = abs(array[i - 1] - array[i])

            if diff < min:
                min = diff

        return min


    # Solution
    """
    # Solution 1
    #
    # Sorting
    #
    # Complexities:
    #   n - The Number of Nodes in `node`
    #   - Time Complexity: O(n * logⁿ)
    #   - Space Complexity: O(n)
    """
    def solution1(self, root: Optional[TreeNode]) -> int:
        values = []
        stack = [root]

        while stack:
            node = stack.pop()
            values.append(node.val)

            if node.left:
                stack.append(node.left)
            if node.right:
                stack.append(node.right)

        values.sort()

        return min(b - a for a, b in zip(values, values[1:]))

    """
    # Solution 2
    #
    # In-order Traversal
    #
    # Complexities:
    #   n - The Number of Nodes in `node`
    #   h - The Recursion Stack O(logⁿ)~O(n)
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(h)
    """
    def solution2(self, root: Optional[TreeNode]) -> int:
        prev = float('-inf')
        best = float('inf')

        stack, node = [], root
        while stack or node:
            while node:
                stack.append(node)
                node = node.left
            node = stack.pop()

            best = min(best, node.val - prev)
            prev = node.val

            node = node.right

        return best

    """
    # Solution 3
    #
    # Morris Traversal
    #
    # Complexities:
    #   n - The Number of Nodes in `node`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(1)
    """
    def solution3(self, root: Optional[TreeNode]) -> int:
        prev = float('-inf')
        best = float('inf')

        cur = root
        while cur:
            if not cur.left:
                best = min(best, cur.val - prev)
                prev = cur.val
                cur = cur.right
            else:
                pred = cur.left
                while pred.right and pred.right is not cur:
                    pred = pred.right

                if not pred.right:
                    pred.right = cur
                    cur = cur.left
                else:
                    pred.right = None
                    best = min(best, cur.val - prev)
                    prev = cur.val
                    cur = cur.right

        return best
