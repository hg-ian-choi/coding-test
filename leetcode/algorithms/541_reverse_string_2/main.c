#include <stdlib.h> // malloc
#include <string.h> // strlen

/**
 * Block-wise Reverse with Two Pointers
 *
 * Complexities:
 *   n - The Size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
void swap(char* s, int l, int r) {
    while (l < r) {
        char temp = s[l];
        s[l++] = s[r];
        s[r--] = temp;
    }
}

char* reverseStr(char* s, int k) {
    int n = strlen(s);
    int i = 0;

    while (i < n) {
        int j = i + k - 1 < n - 1 ? i + k - 1 : n - 1;
        swap(s, i, j);
        i += 2 * k;
    }

    return s;
}


// Solution
/**
 * Solution 1
 * 
 * Block-wise Reverse with Two Pointers
 *
 * Complexities:
 *   n - The Size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
char* solution1(char* s, int k) {
    int n = (int)strlen(s);

    for (int i = 0; i < n; i += 2 * k) {
        int l = i;
        int r = (i + k < n ? i + k : n) - 1;

        while (l < r) {
            char t = s[l];
            s[l++] = s[r];
            s[r--] = t;
        }
    }

    return s;
}

/**
 * Solution 2
 * 
 * Index Mapping into New Buffer
 *
 * Complexities:
 *   n - The Size of `s`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
char* solution2(char* s, int k) {
    int n = (int)strlen(s);
    char* res = malloc(n + 1);

    for (int j = 0; j < n; j++) {
        int start = j / (2 * k) * (2 * k);
        int end   = start + k < n ? start + k : n;

        res[j] = (j < end) ? s[start + end - 1 - j] : s[j];
    }

    res[n] = '\0';
    return res;
}
