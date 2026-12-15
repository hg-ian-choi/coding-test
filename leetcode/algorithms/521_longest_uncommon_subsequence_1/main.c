#include <stdbool.h> // bool
#include <string.h>  // memcmp, strlen

/**
 * Observation: Equal or Longer (Manual Comparison)
 * 
 * Complexities:
 *   n - The Length of `a`
 *   m - The Length of `b`
 *   - Time Complexity: O(n + m)
 *   - Space Complexity: O(n)
 */
int findLUSlength(char* a, char* b) {
    int aLength = strlen(a);
    int bLength = strlen(b);

    if (aLength == bLength) {
        for (int i = 0; i < aLength; i++) {
            if (a[i] != b[i]) {
                break;
            }
            if (i == aLength - 1) {
                return -1;
            }
        }
    }

    return aLength > bLength ? aLength : bLength;
}


// Solution
/**
 * Solution 1
 * 
 * Brute Force Subsequence Enumeration
 * 
 * Complexities:
 *   n - The Length of `a`
 *   m - The Length of `b`
 *   - Time Complexity: O(2ⁿ * (n + m))
 *   - Space Complexity: O(n)
 */
 static bool isSubsequence(const char* s, const char* t) {   // 392번
    int i = 0;

    for (int j = 0; t[j]; j++) {
        if (s[i] == t[j]) {
            i++;
        }
    }

    return s[i] == '\0';
}

static int bestUncommon(const char* src, const char* other) {
    int n = (int)strlen(src), best = -1;
    char buf[101];

    for (long long mask = 1; mask < (1LL << n); mask++) {
        int len = 0;

        for (int i = 0; i < n; i++) {
            if (mask & (1LL << i)) {
                buf[len++] = src[i];
            }
        }

        buf[len] = '\0';

        if (len > best && !isSubsequence(buf, other)) {
            best = len;
        }
    }

    return best;
}

int solution1(char* a, char* b) {
    int x = bestUncommon(a, b), y = bestUncommon(b, a);
    return x > y ? x : y;
}

/**
 * Solution 2
 * 
 * Observation: Equal or Longer
 * 
 * Complexities:
 *   n - The Length of `a`
 *   m - The Length of `b`
 *   - Time Complexity: O(n + m)
 *   - Space Complexity: O(1)
 */
int solution2(char* a, char* b) {
    if (strcmp(a, b) == 0) {
        return -1;
    }

    int la = (int)strlen(a), lb = (int)strlen(b);
    return la > lb ? la : lb;
}
