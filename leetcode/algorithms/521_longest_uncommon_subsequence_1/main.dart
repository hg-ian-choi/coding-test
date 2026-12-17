import 'dart:math' as math;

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
  int findLUSlength(String a, String b) {
    if (a == b) {
      return -1;
    }

    return math.max(a.length, b.length);
  }


  // Solution
  /**
   * Solution 1
   * 
   * Case Analysis (Brainteaser)
   *
   * Complexities:
   *   n - The Length of `a`
   *   m - The Length of `b`
   *   - Time Complexity: O(n + m)
   *   - Space Complexity: O(1)
   */
  int solution1(String a, String b) {
    var best = -1;

    if (!_isSubsequence(a, b) && a.length > best) {
      best = a.length;
    }

    if (!_isSubsequence(b, a) && b.length > best) {
      best = b.length;
    }

    return best;
  }

  bool _isSubsequence(String s, String t) {
    var i = 0;

    for (var j = 0; j < t.length && i < s.length; j++) {
      if (s.codeUnitAt(i) == t.codeUnitAt(j)) {
        i++;
      }
    }

    return i == s.length;
  }

  /**
   * Solution 2
   * 
   * Case Analysis (Brainteaser)
   *
   * Complexities:
   *   n - The Length of `a`
   *   m - The Length of `b`
   *   - Time Complexity: O(max(n, m))
   *   - Space Complexity: O(1)
   */
  int solution2(String a, String b) =>
      a == b ? -1 : math.max(a.length, b.length);
}
