class ReverseStringII:
    """
    # Slice Reversal
    #
    # Complexities:
    #   n - The Size of `s`
    #   k - `k`
    #   - Time Complexity: O(n² / k)
    #   - Space Complexity: O(n)
    """
    def reverseStr(self, s: str, k: int) -> str:
        if len(s) < k:
            return s[::-1]

        result = ""
        for i in range(0, len(s), 2 * k):
            stringK = s[i: i + k]
            string2K = s[i + k: i + 2 * k]
            result += stringK[::-1] + string2K

        return result


    # Solution
    """
    # Solution 1
    #
    # Slice Reversal
    #
    # Complexities:
    #   n - The Size of `s`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def solution1(self, s: str, k: int) -> str:
        chars = list(s)

        for i in range(0, len(chars), 2 * k):
            chars[i:i + k] = chars[i:i + k][::-1]

        return "".join(chars)

    """
    # Solution 2
    #
    # Two Pointers
    #
    # Complexities:
    #   n - The Size of `s`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def solution2(self, s: str, k: int) -> str:
        chars = list(s)
        n = len(chars)

        for i in range(0, n, 2 * k):
            left, right = i, min(i + k, n) - 1

            while left < right:
                chars[left], chars[right] = chars[right], chars[left]
                left += 1
                right -= 1

        return "".join(chars)
