class StudentAttendanceRecordI:
    """
    # Fixed-Size Sliding Window
    #
    # Complexities:
    #   n - the size of `s`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def checkRecord(self, s: str) -> bool:
        if s.count("A") > 1:
            return False

        for i in range(len(s)):
            if i > 1 and s[i] == "L" and s[i - 1] == "L" and s[i - 2] == "L":
                return False

        return True


    # Solution
    """
    # Solution 1
    #
    # String Search
    #
    # Complexities:
    #   n - the size of `s`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def solution1(self, s: str) -> bool:
        return s.count('A') < 2 and 'LLL' not in s

    """
    # Solution 2
    #
    # Running Counter
    #
    # Complexities:
    #   n - the size of `s`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def solution2(self, s: str) -> bool:
        absent = late = 0

        for c in s:
            if c == 'L':
                late += 1

                if late == 3:
                    return False
            else:
                late = 0

                if c == 'A':
                    absent += 1

                    if absent == 2:
                        return False

        return True
