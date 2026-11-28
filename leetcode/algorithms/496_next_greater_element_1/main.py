from typing import List


class NextGreaterElementI:
    """
    # Brute Force with Found Flag
    #
    # Complexities:
    #   n - The Size of `nums1`
    #   m - The Size of `nums2`
    #   - Time Complexity: O(n * m)
    #   - Space Complexity: O(1)
    """
    def nextGreaterElement(self, nums1: List[int], nums2: List[int]) -> List[int]:
        result = []

        for i in range(len(nums1)):
            index = nums2.index(nums1[i])
            if index >= 0:
                greaters = list(filter(lambda x: x > nums1[i], nums2[index::]))
                if len(greaters) > 0:
                    result.append(greaters[0])
                else:
                    result.append(-1)
            else:
                result.append(-1)

        return result


    # Solution
    """
    # Solution 1
    #
    # Brute Force
    #
    # Complexities:
    #   n - The Size of `nums1`
    #   m - The Size of `nums2`
    #   - Time Complexity: O(n * m)
    #   - Space Complexity: O(1)
    """
    def solution1(self, nums1: List[int], nums2: List[int]) -> List[int]:
        result = []

        for x in nums1:
            j = nums2.index(x)
            nxt = -1

            for y in nums2[j + 1:]:
                if y > x:
                    nxt = y
                    break
            result.append(nxt)

        return result

    """
    # Solution 2
    #
    # Monotonic Stack (Forward Traversal)
    #
    # Complexities:
    #   n - The Size of `nums1`
    #   m - The Size of `nums2`
    #   - Time Complexity: O(n + m)
    #   - Space Complexity: O(m)
    """
    def solution2(self, nums1: List[int], nums2: List[int]) -> List[int]:
        next_greater = {}
        stack = []

        for x in nums2:
            while stack and stack[-1] < x:
                next_greater[stack.pop()] = x
            stack.append(x)

        return [next_greater.get(x, -1) for x in nums1]

    """
    # Solution 3
    #
    # Monotonic Stack (Reverse Traversal)
    #
    # Complexities:
    #   n - The Size of `nums1`
    #   m - The Size of `nums2`
    #   - Time Complexity: O(n + m)
    #   - Space Complexity: O(m)
    """
    def solution3(self, nums1: List[int], nums2: List[int]) -> List[int]:
        next_greater = {}
        stack = []

        for x in reversed(nums2):
            while stack and stack[-1] <= x:
                stack.pop()
            next_greater[x] = stack[-1] if stack else -1
            stack.append(x)

        return [next_greater[x] for x in nums1]
