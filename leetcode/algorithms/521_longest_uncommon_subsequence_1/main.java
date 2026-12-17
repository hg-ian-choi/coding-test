class LongestUncommonSubsequenceI {
    /**
     * Case Analysis (Brainteaser)
     *
     * Complexities:
     *   n - The Length of `a`
     *   m - The Length of `b`
     *   - Time Complexity: O(max(n, m))
     *   - Space Complexity: O(1)
     */
    public int findLUSlength(String a, String b) {
        return a.equals(b) ? -1 : Math.max(a.length(), b.length());
    }


    // Solution
    /**
     * Case Analysis (Brainteaser)
     *
     * Complexities:
     *   n - The Length of `a`
     *   m - The Length of `b`
     *   - Time Complexity: O(max(n, m))
     *   - Space Complexity: O(1)
     */
    public int solution(String a, String b) {
        if (a.equals(b)) {
            return -1;
        }

        return Math.max(a.length(), b.length());
    }
}
