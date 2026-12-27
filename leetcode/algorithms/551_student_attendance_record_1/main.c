#include <stdbool.h> // bool
#include <stddef.h>  // NULL
#include <string.h>  // strchr, strrchr, strstr

/**
 * Single Pass + Fixed Window Check
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
bool checkRecord(char* s) {
    int absent = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == 'A') {
            absent++;
            if (absent > 1) {
                return false;
            }
        } else if (i > 1 && s[i - 2] == 'L' && s[i - 1] == 'L' && s[i] == 'L') {
            return false;
        }
    }

    return true;
}


// Solution
/**
 * Solution 1
 * 
 * Single Pass + Running Count
 * 
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
bool solution1(char* s) {
    int absent = 0, late = 0;

    for (int i = 0; s[i]; i++) {
        if (s[i] == 'L') {
            if (++late == 3) {
                return false;
            }
        } else {
            late = 0;
            if (s[i] == 'A' && ++absent == 2) {
                return false;
            }
        }
    }

    return true;
}

/**
 * Solution 2
 * 
 * Standard Library String Search
 * 
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
bool solution2(char* s) {
    return strchr(s, 'A') == strrchr(s, 'A') && strstr(s, "LLL") == NULL;
}
