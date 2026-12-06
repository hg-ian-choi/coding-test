class PerfectNumber {
    /**
     * Brute Force (Linear Divisor Scan)
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    public boolean checkPerfectNumber(int num) {
        if (num == 1) {
            return false;
        }

        int sum = 0;
        for (int i = 1; i < num / 2; i++) {
            if (num % i == 0) {
                sum += i;
            }
        }

        return sum * 2 == num;
    }


    // Solution
    /**
     * Solution 1
     * 
     * Brute Force (Linear Divisor Scan)
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    public boolean solution1(int num) {
        if (num <= 1) {
            return false;
        }

        int sum = 0;
        for (int i = 1; i <= num / 2; i++) {
            if (num % i == 0) {
                sum += i;
            }
        }

        return sum == num;
    }

    /**
     * Solution 2
     * 
     * Divisor Enumeration (Square Root Bound)
     *
     * Complexities:
     *   n - `num`
     *   - Time Complexity: O(√n)
     *   - Space Complexity: O(1)
     */
    public boolean solution2(int num) {
        if (num <= 1) {
            return false;
        }

        int sum = 1;
        for (int i = 2; (long) i * i <= num; i++) {
            if (num % i == 0) {
                sum += i;

                int pair = num / i;
                if (pair != i) {
                    sum += pair;
                }
            }
        }

        return sum == num;
    }

    /**
     * Solution 3
     * 
     * Euclid–Euler Theorem (Mersenne Form)
     *
     * Complexities:
     *   - Time Complexity: O(1)
     *   - Space Complexity: O(1)
     */
    public boolean solution3(int num) {
        return num == 6 || num == 28 || num == 496 || num == 8128 || num == 33550336;
    }
}
