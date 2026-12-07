class PerfectNumber {
  /**
   * Brute Force Divisor Scan
   *
   * Complexities:
   *   n - `num`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(1)
   */
  bool checkPerfectNumber(int num) {
    int sum = 0;

    for (int i = 1; i < num / 2; i++) {
      if (num % i == 0) {
        sum += i;
      }
    }

    return sum * 2 == num;
  }


  // Solution
  /**
   * Solution 1
   * 
   * Brute Force Divisor Scan
   *
   * Complexities:
   *   n - `num`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(1)
   */
  bool solution1(int num) {
    if (num <= 1) {
      return false;
    }

    var sum = 0;

    for (var i = 1; i <= num ~/ 2; i++) {
      if (num % i == 0) {
        sum += i;
      }
    }

    return sum == num;
  }

  /**
   * Solution 2
   * 
   * Divisor Pairing up to Square Root
   *
   * Complexities:
   *   n - `num`
   *   - Time Complexity: O(√n)
   *   - Space Complexity: O(1)
   */
  bool solution2(int num) {
    if (num <= 1) {
      return false;
    }

    var sum = 1;
    for (var i = 2; i * i <= num; i++) {
      if (num % i == 0) {
        sum += i;

        final pair = num ~/ i;
        if (pair != i) {
          sum += pair;
        }
      }
    }

    return sum == num;
  }

  /**
   * Solution 3
   * 
   * Euclid–Euler Theorem
   *
   * Complexities:
   *   n - `num`
   *   - Time Complexity: O(1)
   *   - Space Complexity: O(1)
   */
  bool solution3(int num) {
    for (final p in const [2, 3, 5, 7, 13, 17, 19, 31]) {
      final perfect = (1 << (p - 1)) * ((1 << p) - 1);

      if (perfect == num) {
        return true;
      }

      if (perfect > num) {
        return false;
      }
    }

    return false;
  }

  /**
   * Solution 4
   * 
   * Euclid–Euler Theorem
   *
   * Complexities:
   *   n - `num`
   *   - Time Complexity: O(1)
   *   - Space Complexity: O(1)
   */
  bool solution4(int num) => const {6, 28, 496, 8128, 33550336}.contains(num);
}
