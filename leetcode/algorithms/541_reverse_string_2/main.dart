import 'dart:math' as math;

class ReverseStringII {
  /**
   * Two Pointers with 2k Stride
   *
   * Complexities:
   *   n - The Size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  void _swap(List<String> sArray, int l, int r) {
    while (l < r) {
      String temp = sArray[l];
      sArray[l++] = sArray[r];
      sArray[r--] = temp;
    }
  }

  String reverseStr(String s, int k) {
    int n = s.length;
    int i = 0;
    List<String> sArray = s.split("");

    while (i < n) {
      int j = i + k - 1 < n - 1 ? i + k - 1 : n - 1;
      _swap(sArray, i, j);
      i += 2 * k;
    }

    return sArray.join();
  }


  // Solution
  /**
   * Solution 1
   * 
   * Two Pointers with 2k Stride
   *
   * Complexities:
   *   n - The Size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  String solution1(String s, int k) {
    final c = List<int>.of(s.codeUnits);

    for (var start = 0; start < c.length; start += 2 * k) {
      var l = start;
      var r = math.min(start + k, c.length) - 1;

      while (l < r) {
        final tmp = c[l];
        c[l] = c[r];
        c[r] = tmp;
        l++;
        r--;
      }
    }

    return String.fromCharCodes(c);
  }

  /**
   * Solution 2
   * 
   * Chunk-by-Chunk String Building
   *
   * Complexities:
   *   n - The Size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  String solution2(String s, int k) {
    final n = s.length;
    final sb = StringBuffer();

    for (var i = 0; i < n; i += 2 * k) {
      final mid = math.min(i + k, n);
      final end = math.min(i + 2 * k, n);
      sb.write(s.substring(i, mid).split('').reversed.join());
      sb.write(s.substring(mid, end));
    }

    return sb.toString();
  }

  /**
   * Solution 3
   * 
   * Direct Index Mapping
   *
   * Complexities:
   *   n - The Size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  String solution3(String s, int k) {
    final src = s.codeUnits;
    final n = src.length;
    final out = List<int>.filled(n, 0);

    for (var i = 0; i < n; i++) {
      final b = i ~/ (2 * k) * (2 * k);

      if (i < b + k) {
        final e = math.min(b + k, n) - 1;
        out[i] = src[b + e - i];
      } else {
        out[i] = src[i];
      }
    }

    return String.fromCharCodes(out);
  }
}
