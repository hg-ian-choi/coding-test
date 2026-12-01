class Base7 {
  /**
   * Iterative Digit Extraction
   *
   * Complexities:
   *   n - |`num`|
   *   - Time Complexity: O(log₇ⁿ)
   *   - Space Complexity: O(log₇ⁿ)
   */
  String convertToBase7(int num) {
    if (num == 0) {
      return "0";
    }

    int n = num < 0 ? num * -1 : num;

    String result = "";

    while (n > 0) {
      result = "${n % 7}$result";
      n ~/= 7;
    }

    return num < 0 ? "-$result" : result;
  }


  // Solution
  /**
   * Solution 1
   * 
   * Repeated Division
   * 
   * Complexities:
   *   n - |`num`|
   *   - Time Complexity: O(log₇ⁿ)
   *   - Space Complexity: O(log₇ⁿ)
   */
  String solution1(int num) {
    if (num == 0) {
      return '0';
    }

    var n = num.abs();
    final buf = List<int>.filled(10, 0);
    var i = buf.length;

    while (n > 0) {
      buf[--i] = 48 + n % 7;
      n ~/= 7;
    }

    if (num < 0) {
      buf[--i] = 45;
    }

    return String.fromCharCodes(buf, i);
  }

  /**
   * Solution 2
   * 
   * Recursion
   * 
   * Complexities:
   *   n - |`num`|
   *   - Time Complexity: O(log₇ⁿ)
   *   - Space Complexity: O(log₇ⁿ)
   */
  String solution2(int num) {
    if (num < 0) {
      return '-${convertToBase7(-num)}';
    }

    if (num < 7) {
      return '$num';
    }

    return '${convertToBase7(num ~/ 7)}${num % 7}';
  }

  /**
   * Solution 3
   * 
   * Built-in Radix Conversion
   * 
   * Complexities:
   *   n - |`num`|
   *   - Time Complexity: O(log₇ⁿ)
   *   - Space Complexity: O(log₇ⁿ)
   */
  String solution3(int num) => num.toRadixString(7);
}
