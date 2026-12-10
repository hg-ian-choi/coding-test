from functools import cache
import math


class FibonacciNumber:
    """
    # Naive Recursion
    #
    # Complexities:
    #   n - `n`
    #   - Time Complexity: O(φⁿ) ≈ O(1.618ⁿ)
    #   - Space Complexity: O(n)
    """
    def fib(self, n: int) -> int:
        if n == 0:
            return 0
        elif n == 1:
            return 1
        else:
            return self.fib(n - 1) + self.fib(n - 2)


    # Solution
    """
    # Solution 1
    #
    # Naive Recursion
    #
    # Complexities:
    #   n - `n`
    #   - Time Complexity: O(φⁿ) ≈ O(1.618ⁿ)
    #   - Space Complexity: O(n)
    """
    def solution1(self, n: int) -> int:
        if n < 2:
            return n

        return self.solution1(n - 1) + self.solution1(n - 2)

    """
    # Solution 2
    #
    # Memoization (Top-Down DP)
    #
    # Complexities:
    #   n - `n`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def solution2(self, n: int) -> int:
        @cache
        def f(k: int) -> int:
            if k < 2:
                return k
            return f(k - 1) + f(k - 2)

        return f(n)

    """
    # Solution 3
    #
    # Memoization (Top-Down DP)
    #
    # Complexities:
    #   n - `n`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def solution3(self, n: int) -> int:
        memo = {0: 0, 1: 1}

        def f(k: int) -> int:
            if k not in memo:
                memo[k] = f(k - 1) + f(k - 2)
            return memo[k]

        return f(n)

    """
    # Solution 4
    #
    # Tabulation (Bottom-Up DP)
    #
    # Complexities:
    #   n - `n`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(n)
    """
    def solution4(self, n: int) -> int:
        if n < 2:
            return n

        dp = [0] * (n + 1)
        dp[1] = 1
        for i in range(2, n + 1):
            dp[i] = dp[i - 1] + dp[i - 2]

        return dp[n]

    """
    # Solution 5
    #
    # Space-Optimized DP
    #
    # Complexities:
    #   n - `n`
    #   - Time Complexity: O(n)
    #   - Space Complexity: O(1)
    """
    def solution5(self, n: int) -> int:
        a, b = 0, 1

        for _ in range(n):
            a, b = b, a + b

        return a

    """
    # Solution 6
    #
    # Matrix Exponentiation
    #
    # Complexities:
    #   n - `n`
    #   - Time Complexity: O(logⁿ)
    #   - Space Complexity: O(1)
    """
    def solution6(self, n: int) -> int:
        def mul(A, B):
            return [
                [A[0][0] * B[0][0] + A[0][1] * B[1][0], A[0][0] * B[0][1] + A[0][1] * B[1][1]],
                [A[1][0] * B[0][0] + A[1][1] * B[1][0], A[1][0] * B[0][1] + A[1][1] * B[1][1]],
            ]

        result = [[1, 0], [0, 1]]
        base = [[1, 1], [1, 0]]
        while n:
            if n & 1:
                result = mul(result, base)
            base = mul(base, base)
            n >>= 1

        return result[0][1]

    """
    # Solution 7
    #
    # Binet's Formula
    #
    # Complexities:
    #   - Time Complexity: O(1)
    #   - Space Complexity: O(1)
    """
    def solution7(self, n: int) -> int:
        phi = (1 + math.sqrt(5)) / 2
        return round(phi ** n / math.sqrt(5))
