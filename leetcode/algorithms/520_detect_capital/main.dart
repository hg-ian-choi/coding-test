class DetectCapital {
  /**
   * Regular Expression
   *
   * Complexities:
   *   n - The Length of `word`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(1)
   */
  bool detectCapitalUse(String word) {
    return RegExp(r"^([A-Z]+$|[a-z]+$|[A-Z][a-z]*$)").hasMatch(word);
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
  bool solution1(String word) {
    final codes = word.codeUnits;
    var upper = 0;

    for (final c in codes) {
      if (c <= 90) {
        upper++;
      }
    }

    return upper == 0 ||
        upper == codes.length ||
        (upper == 1 && codes[0] <= 90);
  }

  /**
   * Solution 2
   * 
   * Second Letter Rule
   *
   * Complexities:
   *   n - The Length of `word`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(1)
   */
  bool solution2(String word) {
    final c = word.codeUnits;
    if (c.length < 2) {
      return true;
    }

    bool isUpper(int x) => x <= 90;
    final secondUpper = isUpper(c[1]);

    if (secondUpper && !isUpper(c[0])) {
      return false;
    }

    for (var i = 2; i < c.length; i++) {
      if (isUpper(c[i]) != secondUpper) {
        return false;
      }
    }

    return true;
  }

  /**
   * Solution 3
   * 
   * Case Conversion Comparison
   *
   * Complexities:
   *   n - The Length of `word`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  bool solution3(String word) {
    if (word == word.toUpperCase()) {
      return true;
    }

    final rest = word.substring(1);
    return rest == rest.toLowerCase();
  }

  /**
   * Solution 4
   * 
   * Regular Expression
   *
   * Complexities:
   *   n - The Length of `word`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(1)
   */
  static final _valid = RegExp(r'^(?:[A-Z]+|[A-Z]?[a-z]+)$');

  bool solution4(String word) => _valid.hasMatch(word);
}
