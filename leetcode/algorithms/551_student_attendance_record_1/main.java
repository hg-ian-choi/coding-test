class StudentAttendanceRecordI {
  /**
   * Character Counting + Fixed-Size Window
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  public boolean checkRecord(String s) {
    if (s.length() - s.replaceAll("A", "").length() > 1) {
      return false;
    }

    for (int i = 0; i < s.length(); i++) {
      if (i > 1 &&
          s.charAt(i) == 'L' &&
          s.charAt(i - 1) == 'L' &&
          s.charAt(i - 2) == 'L') {
        return false;
      }
    }

    return true;
  }


  // Solution
  /**
   * Solution 1
   * 
   * Single Pass (Running Counter)
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(1)
   */
  public boolean solution1(String s) {
    int absent = 0, late = 0;

    for (int i = 0; i < s.length(); i++) {
      char c = s.charAt(i);

      if (c == 'L') {
        if (++late == 3) {
          return false;
        }
      } else {
        late = 0;

        if (c == 'A' && ++absent == 2) {
          return false;
        }
      }
    }

    return true;
  }

  /**
   * Solution 2
   * 
   * Built-in String Search
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(1)
   */
  public boolean solution2(String s) {
    return s.indexOf('A') == s.lastIndexOf('A') && !s.contains("LLL");
  }
}
