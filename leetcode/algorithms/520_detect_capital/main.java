class DetectCapital {
    /**
     * Adjacent Case Consistency Check
     *
     * Complexities:
     *   n - The Length of `word`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    public boolean detectCapitalUse(String word) {
        return word.equals(word.toUpperCase())
                || word.equals(word.toLowerCase())
                || word.equals(word.substring(0, 1).toUpperCase() + word.substring(1).toLowerCase());
    }


    // Solution
    /**
     * Solution 1
     *
     * Uppercase Counting
     *
     * Complexities:
     *   n - The Length of `word`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    public boolean solution1(String word) {
        int capitals = 0;

        for (int i = 0; i < word.length(); i++) {
            if (Character.isUpperCase(word.charAt(i))) {
                capitals++;
            }
        }

        return capitals == 0
                || capitals == word.length()
                || (capitals == 1 && Character.isUpperCase(word.charAt(0)));
    }

    /**
     * Solution 2
     *
     * Prefix-Based Validation (First Two Characters)
     *
     * Complexities:
     *   n - The Length of `word`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    public boolean solution2(String word) {
        int n = word.length();
        if (n == 1) {
            return true;
        }

        boolean restUpper = Character.isUpperCase(word.charAt(0)) && Character.isUpperCase(word.charAt(1));

        for (int i = 1; i < n; i++) {
            if (Character.isUpperCase(word.charAt(i)) != restUpper) {
                return false;
            }
        }

        return true;
    }

    /**
     * Solution 3
     *
     * Built-in String Comparison
     *
     * Complexities:
     *   n - The Length of `word`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(n)
     */
    public boolean solution3(String word) {
        return word.equals(word.toUpperCase())
                || word.equals(word.toLowerCase())
                || (Character.isUpperCase(word.charAt(0)) && word.substring(1).equals(word.substring(1).toLowerCase()));
    }

    /**
     * Solution 4
     *
     * Regex
     *
     * Complexities:
     *   n - The Length of `word`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    public boolean solution4(String word) {
        return word.matches("[A-Z]+|[a-z]+|[A-Z][a-z]+");
    }
}
