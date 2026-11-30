class Base7 {
    /**
     * Iterative Digit Extraction
     *
     * Complexities:
     *   n - |`num`|
     *   - Time Complexity: O(log₇ⁿ)
     *   - Space Complexity: O(log₇ⁿ)
     */
    public String convertToBase7(int num) {
        if (num == 0) {
            return "0";
        }

        String result = "";
        boolean ifNegative = num < 0;
        if (ifNegative) {
            num *= -1;
        }

        while (num > 0) {
            int remainder = num % 7;
            num /= 7;
            result = String.valueOf(remainder) + result;
        }

        if (ifNegative) {
            result = "-" + result;
        }

        return result;
    }


    // Solution
    /**
     * Solution 1
     * 
     * Iterative Digit Extraction
     *
     * Complexities:
     *   n - |`num`|
     *   - Time Complexity: O(log₇ⁿ)
     *   - Space Complexity: O(log₇ⁿ)
     */
    public String solution1(int num) {
        if (num == 0) {
            return "0";
        }

        boolean negative = num < 0;
        long n = Math.abs((long) num);
        StringBuilder sb = new StringBuilder();

        while (n > 0) {
            sb.append(n % 7);
            n /= 7;
        }

        if (negative) {
            sb.append('-');
        }

        return sb.reverse().toString();
    }

    /**
     * Solution 2  
     * 
     * Recursive Digit Extraction
     *
     * Complexities:
     *   n - |`num`|
     *   - Time Complexity: O(log₇ⁿ)
     *   - Space Complexity: O(log₇ⁿ)
     */
    public String solution2(int num) {
        if (num < 0) {
            return "-" + convertToBase7(-num);
        }

        if (num < 7) {
            return String.valueOf(num);
        }

        return convertToBase7(num / 7) + num % 7;
    }

    /**
     * Solution 3
     * 
     * Built-in Conversion
     *
     * Complexities:
     *   n - |`num`|
     *   - Time Complexity: O(log₇ⁿ)
     *   - Space Complexity: O(1)
     */
    public String solution3(int num) {
        return Integer.toString(num, 7);
    }
}
