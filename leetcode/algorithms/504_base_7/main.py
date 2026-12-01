class Base7:
    """
    # Iterative Digit Extraction
    #
    # Complexities:
    #   n - |`num`|
    #   - Time Complexity: O(log₇ⁿ)
    #   - Space Complexity: O(log₇ⁿ)
    """
    def convertToBase7(self, num: int) -> str:
        if num == 0:
            return "0"

        numString = ""
        ifNegative = False

        if num < 0:
            num *= -1
            ifNegative = True

        while num > 0:
            num, remainder = divmod(num, 7)
            numString = str(remainder) + numString

        if ifNegative:
            numString = "-" + numString

        return numString


    # Solution
    """
    # Solution 1
    #
    # Repeated Division
    #
    # Complexities:
    #   n - |`num`|
    #   - Time Complexity: O(log₇ⁿ)
    #   - Space Complexity: O(log₇ⁿ)
    """
    def solution1(self, num: int) -> str:
        if num == 0:
            return "0"

        sign = "-" if num < 0 else ""
        n = abs(num)
        digits = []

        while n:
            n, r = divmod(n, 7)
            digits.append(str(r))

        return sign + "".join(reversed(digits))

    """
    # Solution 2
    #
    # Recursion
    #
    # Complexities:
    #   n - |`num`|
    #   - Time Complexity: O(log₇ⁿ)
    #   - Space Complexity: O(log₇ⁿ)
    """
    def solution2(self, num: int) -> str:
        def convert(n: int) -> str:
            if n < 7:
                return str(n)

            return convert(n // 7) + str(n % 7)

        return "-" + convert(-num) if num < 0 else convert(num)

    """
    # Solution 3
    #
    # Place Value Accumulation
    #
    # Complexities:
    #   n - |`num`|
    #   - Time Complexity: O(log₇ⁿ)
    #   - Space Complexity: O(1)
    """
    def solution3(self, num: int) -> str:
        n = abs(num)
        result = 0
        place = 1

        while n:
            result += (n % 7) * place
            place *= 10
            n //= 7

        return ("-" if num < 0 else "") + str(result)
