import re


class DetectCapital:
    """
    # Adjacent Case Consistency Check
    #
    # Complexities:
    #   n - The Length of `word`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(1)
    """
    def detectCapitalUse(self, word: str) -> bool:
        return (
            word == word.lower()
            or word == word.upper()
            or word == word[0].upper() + word[1:].lower()
        )


    # Solution
    """
    # Solution 1
    #
    # Built-in Case Checks
    #
    # Complexities:
    #   n - The Length of `word`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(1)
    """
    def solution1(self, word: str) -> bool:
        return word.isupper() or word.islower() or word.istitle()

    """
    # Solution 2
    #
    # Uppercase Counting
    #
    # Complexities:
    #   n - The Length of `word`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(1)
    """
    def solution2(self, word: str) -> bool:
        upper = sum(c.isupper() for c in word)
        return (
            upper == 0
            or upper == len(word)
            or (upper == 1 and word[0].isupper())
        )

    """
    # Solution 3
    #
    # Case Conversion Comparison
    #
    # Complexities:
    #   n - The Length of `word`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def solution3(self, word: str) -> bool:
        return word in (word.upper(), word.lower(), word.capitalize())

    """
    # Solution 4
    #
    # Regular Expression Matching
    #
    # Complexities:
    #   n - The Length of `word`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(1)
    """
    def solution4(self, word: str) -> bool:
        return re.fullmatch(r"[A-Z]+|[a-z]+|[A-Z][a-z]*", word) is not None
