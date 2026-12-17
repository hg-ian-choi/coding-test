from itertools import combinations


class LongestUncommonSubsequenceI:
    """
    # Case Analysis (Brainteaser)
    #
    # Complexities:
    #   n - The Length of `a`
    #   m - The Length of `b`
    #   - Time Complexity: O(max(n, m))
    #   - Space Complexity: O(1)
    """
    def findLUSlength(self, a: str, b: str) -> int:
        return -1 if a == b else max(len(a), len(b))


    # Solution
    """
    # Solution 1
    #
    # Subsequence Enumeration
    #
    # Complexities:
    #   n - The Length of `a`
    #   m - The Length of `b`
    #   - Time Complexity: O(2ⁿ * (n + m))
    #   - Space Complexity: O(1)
    """
    def solution1(self, a: str, b: str) -> int:
        def is_subseq(s: str, t: str) -> bool:
            it = iter(t)
            return all(c in it for c in s)

        best = -1
        for s, t in ((a, b), (b, a)):
            for k in range(len(s), 0, -1):
                for idx in combinations(range(len(s)), k):
                    sub = "".join(s[i] for i in idx)

                    if not is_subseq(sub, t):
                        best = max(best, k)
                        break

                else:
                    continue

                break

        return best

    """
    # Solution 2
    #
    # Two Pointers Subsequence Check
    #
    # Complexities:
    #   n - The Length of `a`
    #   m - The Length of `b`
    #   - Time Complexity: O(n + m)
    #   - Space Complexity: O(1)
    """
    def solution2(self, a: str, b: str) -> int:
        def is_subseq(s: str, t: str) -> bool:
            i = 0

            for c in t:
                if i < len(s) and s[i] == c:
                    i += 1

            return i == len(s)

        best = -1

        if not is_subseq(a, b):
            best = max(best, len(a))

        if not is_subseq(b, a):
            best = max(best, len(b))

        return best

    """
    # Solution 3
    #
    # Case Analysis
    #
    # Complexities:
    #   n - The Length of `a`
    #   m - The Length of `b`
    #   - Time Complexity: O(max(n, m))
    #   - Space Complexity: O(1)
    """
    def solution3(self, a: str, b: str) -> int:
        return -1 if a == b else max(len(a), len(b))
