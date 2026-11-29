#include <algorithm> // std::reverse
#include <charconv>  // std::to_chars (C++17)
#include <string>    // std::string
using namespace std;

class Base7 {
public:
    /**
     * Repeated Division + Backward Fill into Fixed Buffer
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(log₇|n|)
     *   - Space Complexity: O(1)
     */
    string convertToBase7(int num) {
        if (!num) {
            return "0";
        }

        int negative = 0;

        if (num < 0) {
            negative = 1;
            num *= -1;
        }

        string result = "";

        while (num > 0) {
            result = to_string(num % 7) + result;
            num /= 7;
        }

        return negative ? "-" + result : result;
    }


    // Solution
    /**
     * Solution 1
     *
     * Repeated Division + Reverse
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(log₇|n|)
     *   - Space Complexity: O(1)
     */
    string solution1(int num) {
        if (num == 0) {
            return "0";
        }

        bool neg = num < 0;
        int n = neg ? -num : num;

        string res;

        while (n > 0) {
            res.push_back(static_cast<char>('0' + n % 7));
            n /= 7;
        }

        if (neg) {
            res.push_back('-');
        }

        reverse(res.begin(), res.end());

        return res;
    }

    /**
     * Solution 2
     *
     * Recursion
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(log₇|n|)
     *   - Space Complexity: O(log₇|n|)
     */
    string solution2(int num) {
        if (num < 0) {
            return "-" + solution2(-num);
        }

        if (num < 7) {
            return string(1, static_cast<char>('0' + num));
        }

        return solution2(num / 7) + static_cast<char>('0' + num % 7);
    }

    /**
     * Solution 3
     *
     * Base-7 Digits as Decimal Number
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(log₇|n|)
     *   - Space Complexity: O(1)
     */
    string solution3(int num) {
        int value = 0, place = 1;

        while (num != 0) {
            value += (num % 7) * place;
            num /= 7;
            place *= 10;
        }

        return std::to_string(value);
    }

    /**
     * Solution 4
     *
     * std::to_chars
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(log₇|n|)
     *   - Space Complexity: O(1)
     */
    string solution4(int num) {
        char buf[16];
        auto [ptr, ec] = to_chars(buf, buf + sizeof(buf), num, 7);
        return string(buf, ptr);
    }
};
