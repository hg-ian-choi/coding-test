class ReverseStringII {
    /**
     * String Builder (Chunk Reversal)
     *
     * Complexities:
     *   n - The Size of `s`
     *   m - `k`
     *   - Time Complexity: O(n + n² / m)
     *   - Space Complexity: O(n)
     */
    public String reverseStr(String s, int k) {
        if (s.length() < k) {
            return new StringBuffer(s).reverse().toString();
        }

        String result = "";
        for (int i = 0; i < s.length(); i += 2 * k) {
            String stringK = "";
            String string2K = "";
            if (i + k <= s.length()) {
                stringK = s.substring(i, i + k);
                if (i + 2 * k <= s.length()) {
                    string2K = s.substring(i + k, i + 2 * k);
                } else {
                    string2K = s.substring(i + k);
                }
            } else {
                stringK = s.substring(i);
            }
            result += new StringBuffer(stringK).reverse().toString() + string2K;
        }

        return result;
    }


    // Solution
    /**
     * Solution 1
     * 
     * Two Pointers (Fixed-Size Block Reversal)
     *
     * Complexities:
     *   n - The Size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(n)
     */
    public String solution1(String s, int k) {
        char[] arr = s.toCharArray();

        for (int i = 0; i < arr.length; i += 2 * k) {
            int left = i;
            int right = Math.min(i + k - 1, arr.length - 1);

            while (left < right) {
                char tmp = arr[left];
                arr[left++] = arr[right];
                arr[right--] = tmp;
            }
        }

        return new String(arr);
    }

    /**
     * Solution 2
     * 
     * String Builder (Chunk Reversal)
     *
     * Complexities:
     *   n - The Size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(n)
     */
    public String solution2(String s, int k) {
        int n = s.length();
        StringBuilder result = new StringBuilder(n);

        for (int i = 0; i < n; i += 2 * k) {
            int mid = Math.min(i + k, n);
            int end = Math.min(i + 2 * k, n);

            result.append(new StringBuilder(s.substring(i, mid)).reverse());
            result.append(s, mid, end);
        }

        return result.toString();
    }
}
