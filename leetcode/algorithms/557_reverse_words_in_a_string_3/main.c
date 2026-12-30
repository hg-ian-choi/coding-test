#include <stdlib.h> // malloc
#include <string.h> // strlen

/**
 * Word-by-word Reverse with Two Pointers
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
void swap(char* left, char* right) {
    char temp;
    while (left < right) {
        temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }
}

char* reverseWords(char* s) {
    int length = strlen(s);
    char* start = s;

    for (int i = 0; i <= length; i++) {
        if (s[i] == ' ' || s[i] == '\0') {
            swap(start, &s[i - 1]);
            start = &s[i + 1];
        }
    }

    return s;
}


// Solution
/**
 * Solution 1
 * 
 * Word-by-word Reverse with Two Pointers
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
static void reverseRange(char* s, int l, int r) {
    while (l < r) {
        char t = s[l];
        s[l++] = s[r];
        s[r--] = t;
    }
}

char* solution1(char* s) {
    int start = 0;

    for (int i = 0; ; i++) {
        if (s[i] == ' ' || s[i] == '\0') {
            reverseRange(s, start, i - 1);
            
            if (s[i] == '\0') {
                break;
            }

            start = i + 1;
        }
    }

    return s;
}

/**
 * Solution 2
 * 
 * Backward Copy into New Buffer
 *
 * Complexities:
 *   n - the size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(n)
 */
char* solution2(char* s) {
    int n = (int)strlen(s);
    char* res = malloc(n + 1);
    int pos = 0, start = 0;

    for (int i = 0; i <= n; i++) {
        if (i < n && s[i] != ' ') {
            continue;
        }

        for (int j = i - 1; j >= start; j--) {
            res[pos++] = s[j];
        }

        res[pos++] = s[i];
        start = i + 1;
    }

    return res;
}
