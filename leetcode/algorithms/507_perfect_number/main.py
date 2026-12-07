import math


class PerfectNumber:
    """
    # Brute Force (Linear Divisor Scan)
    #
    # Complexities:
    #   n - `num`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(1)
    """
    def checkPerfectNumber(self, num: int) -> bool:
        if num == 1:
            return False

        sum = 0
        for i in range(1, math.floor(num**0.5) + 1):
            if num % i == 0:
                sum += i + num / i

        return sum == num * 2


    # Solution
    """
    # Solution 1
    #
    # Divisor Enumeration
    #
    # Complexities:
    #   n - `num`
    #   - Time Complexity: O(√n)
    #   - Space Complexity: O(1)
    """
    def solution1(self, num: int) -> bool:
        if num <= 1:
            return False

        total = 1

        for i in range(2, math.isqrt(num) + 1):
            if num % i == 0:
                total += i

                pair = num // i
                if pair != i:
                    total += pair

        return total == num

    """
    # Solution 2
    #
    # Euclid–Euler Theorem
    #
    # Complexities:
    #   n - `num`
    #   - Time Complexity: O(1)
    #   - Space Complexity: O(1)
    """
    PERFECT = {(1 << (p - 1)) * ((1 << p) - 1) for p in (2, 3, 5, 7, 13)}

    def solution2(self, num: int) -> bool:
        #return num in {6, 28, 496, 8128, 33550336}
        return num in self.PERFECT
