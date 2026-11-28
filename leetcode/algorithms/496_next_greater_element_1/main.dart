class NextGreaterElementI {
  /**
   * Brute Force with Found Flag
   *
   * Complexities:
   *   n - The Size of `nums1`
   *   m - The Size of `nums2`
   *   - Time Complexity: O(n * m)
   *   - Space Complexity: O(1)
   */
  List<int> nextGreaterElement(List<int> nums1, List<int> nums2) {
    final List<int> result = List<int>.filled(nums1.length, -1);
    final List<int> numsBool = List<int>.filled(nums1.length, 0);

    for (int i = 0; i < nums1.length; i++) {
      for (int j = 0; j < nums2.length; j++) {
        if (numsBool[i] == 1 && nums2[j] > nums1[i]) {
          result[i] = nums2[j];
          numsBool[i] = 0;
        } else if (nums1[i] == nums2[j]) {
          numsBool[i] = 1;
        }
      }
    }

    return result;
  }


  // Solution
  /**
   * Solution 1
   * 
   * Brute Force
   *
   * Complexities:
   *   n - The Size of `nums1`
   *   m - The Size of `nums2`
   *   - Time Complexity: O(n * m)
   *   - Space Complexity: O(1)
   */
  List<int> solution1(List<int> nums1, List<int> nums2) {
    final res = <int>[];

    for (final x in nums1) {
      var found = false;
      var answer = -1;

      for (final y in nums2) {
        if (y == x) {
          found = true;
        } else if (found && y > x) {
          answer = y;
          break;
        }
      }

      res.add(answer);
    }

    return res;
  }

  /**
   * Solution 2
   * 
   * Index Map + Linear Scan
   *
   * Complexities:
   *   n - The Size of `nums1`
   *   m - The Size of `nums2`
   *   - Time Complexity: O(n * m)
   *   - Space Complexity: O(1)
   */
  List<int> solution2(List<int> nums1, List<int> nums2) {
    final indexOf = <int, int>{
      for (var i = 0; i < nums2.length; i++) nums2[i]: i,
    };

    return [
      for (final x in nums1)
        () {
          for (var j = indexOf[x]! + 1; j < nums2.length; j++) {
            if (nums2[j] > x) return nums2[j];
          }
          return -1;
        }(),
    ];
  }

  /**
   * Solution 3
   * 
   * Monotonic Stack + Hash Map
   *
   * Complexities:
   *   n - The Size of `nums1`
   *   m - The Size of `nums2`
   *   - Time Complexity: O(n + m)
   *   - Space Complexity: O(m)
   */
  List<int> solution3(List<int> nums1, List<int> nums2) {
    final next = <int, int>{};
    final stack = <int>[];

    for (final x in nums2) {
      while (stack.isNotEmpty && stack.last < x) {
        next[stack.removeLast()] = x;
      }
      stack.add(x);
    }

    return [for (final x in nums1) next[x] ?? -1];
  }
}
