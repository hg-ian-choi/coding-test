class StudentAttendanceRecordI {
  /**
   * Single Pass + Fixed-Size Window
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  bool checkRecord(String s) {
    final List<String> sArray = s.split("");
    int absent = 0;

    for (int i = 0; i < sArray.length; i++) {
      if (sArray[i] == "A") {
        if (++absent > 1) {
          return false;
        }
      } else if (i > 1 &&
          sArray[i - 2] == 'L' &&
          sArray[i - 1] == 'L' &&
          sArray[i] == 'L') {
        return false;
      }
    }

    return true;
  }


  // Solution
  /**
   * Solution 1
   * 
   * Single Pass Counting
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(1)
   */
  bool solution1(String s) {
    int absent = 0;
    int late = 0;

    for (final c in s.codeUnits) {
      if (c == 76) {
        if (++late == 3) {
          return false;
        }
      } else {
        late = 0;

        if (c == 65 && ++absent == 2) {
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
  bool solution2(String s) =>
      s.indexOf('A') == s.lastIndexOf('A') && !s.contains('LLL');

  /**
   * Solution 3
   * 
   * Regular Expression
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  static final _invalid = RegExp(r'A.*A|LLL');

  bool solution3(String s) => !_invalid.hasMatch(s);
}
