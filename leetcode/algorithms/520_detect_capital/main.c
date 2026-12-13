#include <ctype.h>   // isupper
#include <stdbool.h> // bool

/**
 * Adjacent Case Consistency Check
 * 
 * Complexities:
 *   n - The Length of `word`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
bool detectCapitalUse(char* word) {
    for (int i = 1; i < word[i] != '\0'; i++) {
        if (i > 1) {
            if (word[i] > 'Z' && word[i - 1] < 'a') {
                return false;
            } else if (word[i] < 'a' && word[i - 1] > 'Z') {
                return false;
            }
        } else {
            if (word[i - 1] > 'Z' && word[i] < 'a') {
                return false;
            }
        }
    }
    return true;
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
bool solution1(char* word) {
    int upper = 0, n = 0;

    for (; word[n]; n++) {
        if (isupper((unsigned char)word[n])) {
            upper++;
        }
    }

    return upper == 0 || upper == n || (upper == 1 && isupper((unsigned char)word[0]));
}

/**
 * Solution 2
 * 
 * Case Consistency from Second Letter
 * 
 * Complexities:
 *   n - The Length of `word`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
bool solution2(char* word) {
    if (word[1] == '\0') {
        return true;
    }

    bool secondUpper = isupper((unsigned char)word[1]);

    if (!isupper((unsigned char)word[0]) && secondUpper) {
        return false;
    }

    for (int i = 2; word[i]; i++) {
        if ((bool)isupper((unsigned char)word[i]) != secondUpper) {
            return false;
        }
    }

    return true;
}
