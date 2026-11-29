#include <stdbool.h> // bool
#include <stdio.h>   // snprintf
#include <stdlib.h>  // malloc

/**
 * Repeated Division + Backward Fill into Fixed Buffer
 *
 * Complexities:
 *   n - `num`
 *   - Time Complexity: O(log₇|n|)
 *   - Space Complexity: O(1)
 */
char* convertToBase7(int num) {
    if (!num) {
        return "0";
    }

    char* result = (char*)malloc(sizeof(char) * 11);
    int negative = 0;
    result[10] = '\0';
    int count = 0;

    if (num < 0) {
        negative = 1;
        num *= -1;
    }

    while (num > 0) {
        result[10 - (++count)] = num % 7 + '0';
        num /= 7;
    }

    if (negative) {
        result[10 - (++count)] = '-';
    }

    return &result[10 - count];
}


// Solution
/**
 * Solution 1
 *
 * Repeated Division + Reverse
 *
 * Complexities:
 *   n - `num`
 *   - Time Complexity: O(log₇|n|)
 *   - Space Complexity: O(1)
 */
char* solution1(int num) {
    char* res = malloc(12);

    if (num == 0) {
        res[0] = '0';
        res[1] = '\0';
        return res;
    }

    bool neg = num < 0;
    int n = neg ? -num : num;
    int len = 0;

    while (n > 0) {
        res[len++] = (char)('0' + n % 7);
        n /= 7;
    }

    if (neg) {
        res[len++] = '-';
    }

    res[len] = '\0';

    for (int l = 0, r = len - 1; l < r; l++, r--) {
        char t = res[l];
        res[l] = res[r];
        res[r] = t;
    }

    return res;
}

/**
 * Solution 2
 *
 * Digit Count + Backward Fill
 *
 * Complexities:
 *   n - `num`
 *   - Time Complexity: O(log₇|n|)
 *   - Space Complexity: O(1)
 */
char* solution2(int num) {
    if (num == 0) {
        char* res = malloc(2);
        res[0] = '0';
        res[1] = '\0';
        return res;
    }

    bool neg = num < 0;
    int n = neg ? -num : num;

    int len = neg ? 1 : 0;

    for (int t = n; t > 0; t /= 7) {
        len++;
    }

    char* res = malloc(len + 1);
    res[len] = '\0';

    for (int i = len - 1; n > 0; i--) {
        res[i] = (char)('0' + n % 7);
        n /= 7;
    }

    if (neg) {
        res[0] = '-';
    }

    return res;
}

/**
 * Solution 3
 *
 * Base-7 Digits as Decimal Number + `snprintf`
 *
 * Complexities:
 *   n - `num`
 *   - Time Complexity: O(log₇|n|)
 *   - Space Complexity: O(1)
 */
char* solution3(int num) {
    int value = 0, place = 1;

    while (num != 0) {
        value += (num % 7) * place;
        num /= 7;
        place *= 10;
    }

    char* res = malloc(12);
    snprintf(res, 12, "%d", value);

    return res;
}
