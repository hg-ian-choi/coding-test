#include <algorithm> // std::find
#include <array>     // std::array
using namespace std;

class PerfectNumber {
public:
    /**
     * Brute Force Divisor Sum
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    bool checkPerfectNumber(int num) {
        int sum = 0;
        for (int i = 1; i < num / 2; i++) {
            if (!(num % i)) {
                sum += i;
            }
        }
        return sum * 2 == num;
    }


    // Solution
    /**
     * Solution 1
     * 
     * Brute Force Divisor Sum
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    bool solution1(int num) {
        int sum = 0;

        for (int i = 1; i <= num / 2; ++i) {
            if (num % i == 0) {
                sum += i;
            }
        }

        return sum == num;
    }

    /**
     * Solution 2
     * 
     * Divisor Pairs up to √num
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(√n)
     *   - Space Complexity: O(1)
     */
    bool solution2(int num) {
        if (num == 1) {
            return false;
        }

        int sum = 1;
        for (int i = 2; i * i <= num; ++i) {
            if (num % i != 0) {
                continue;
            }

            sum += i;
            if (i != num / i) {
                sum += num / i;
            }

            if (sum > num) {
                return false;
            }
        }

        return sum == num;
    }

    /**
     * Solution 3
     * 
     * Euclid–Euler Theorem (Lookup)
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    bool solution3(int num) {
        static constexpr array<int, 5> PERFECT = {6, 28, 496, 8128, 33550336};
        return find(PERFECT.begin(), PERFECT.end(), num) != PERFECT.end();
    }
};
