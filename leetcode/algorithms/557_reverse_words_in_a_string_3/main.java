import java.util.Arrays;
import java.util.Collections;

class ReverseWordsInAStringIII {
  /**
   * Split + Word Reversal
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  public String reverseWords(String s) {
    String[] sArray = s.split(" ");

    for (int i = 0; i < sArray.length; i++) {
      sArray[i] = new StringBuffer(sArray[i]).reverse().toString();
    }

    return String.join(" ", sArray);
  }


  // Solution
  /**
   * Solution 1
   * 
   * Two Pointers (Word-by-Word Reversal)
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  public String solution1(String s) {
    char[] arr = s.toCharArray();
    int start = 0;

    for (int end = 0; end <= arr.length; end++) {
      if (end == arr.length || arr[end] == ' ') {
        reverse(arr, start, end - 1);
        start = end + 1;
      }
    }

    return new String(arr);
  }

  private void reverse(char[] arr, int left, int right) {
    while (left < right) {
      char tmp = arr[left];
      arr[left++] = arr[right];
      arr[right--] = tmp;
    }
  }

  /**
   * Solution 2
   * 
   * Split + String Builder
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  public String solution2(String s) {
    StringBuilder result = new StringBuilder(s.length());

    for (String word : s.split(" ")) {
      if (result.length() > 0) {
        result.append(' ');
      }
      result.append(new StringBuilder(word).reverse());
    }

    return result.toString();
  }

  /**
   * Solution 3
   * 
   * Split + String Builder
   *
   * Complexities:
   *   n - the size of `s`
   *   - Time Complexity: O(n)
   *   - Space Complexity: O(n)
   */
  public String solution3(String s) {
    String[] words = new StringBuilder(s).reverse().toString().split(" ");

    Collections.reverse(Arrays.asList(words));

    return String.join(" ", words);
  }
}
