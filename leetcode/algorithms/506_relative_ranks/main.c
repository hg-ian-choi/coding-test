#include <stdio.h>  // snprintf
#include <stdlib.h> // free, malloc, qsort
#include <string.h> // memset, strcpy

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

/**
 * Exchange Sort + Linear Rank Search
 * 
 * Complexities:
 *   n - `scoreSize`
 *   - Time Complexity: O(n²)
 *   - Space Complexity: O(n)
 */
char** findRelativeRanks(int* score, int scoreSize, int* returnSize) {
    char** result = (char**)malloc(sizeof(char*) * scoreSize);
    int* sortedScore = (int*)malloc(sizeof(int) * scoreSize);
    memcpy(sortedScore, score, sizeof(int) * scoreSize);

    for (int i = 0; i < scoreSize - 1; i++) {
        for (int j = i + 1; j < scoreSize; j++) {
            if (sortedScore[i] < sortedScore[j]) {
                int temp = sortedScore[i];
                sortedScore[i] = sortedScore[j];
                sortedScore[j] = temp;
            }
        }
    }

    for (int i = 0; i < scoreSize; i++) {
        if (score[i] == sortedScore[0]) {
            result[i] = "Gold Medal";
        } else if (score[i] == sortedScore[1]) {
            result[i] = "Silver Medal";
        } else if (score[i] == sortedScore[2]) {
            result[i] = "Bronze Medal";
        } else {
            for (int j = 3; j < scoreSize; j++) {
                if (score[i] == sortedScore[j]) {
                    result[i] = (char*)malloc(sizeof(char) * 6);
                    sprintf(result[i], "%d", j + 1);
                }
            }
        }
    }

    *returnSize = scoreSize;
    return result;
}


// Solution
/**
 * Solution 1
 *
 * Sorting (Score, Index) Pairs
 * 
 * Complexities:
 *   n - `scoreSize`
 *   - Time Complexity: O(n * logⁿ)
 *   - Space Complexity: O(n)
 */
typedef struct {
    int score;
    int idx;
} Pair;

static int cmpDesc(const void* a, const void* b) {
    int x = ((const Pair*)a)->score;
    int y = ((const Pair*)b)->score;
    return (x < y) - (x > y);
}

static char* rankToString(int rank) {
    static const char *MEDAL[3] = {"Gold Medal", "Silver Medal", "Bronze Medal"};
    char* s = malloc(13);

    if (rank <= 3) {
        strcpy(s, MEDAL[rank - 1]);
    } else {
        snprintf(s, 13, "%d", rank);
    }

    return s;
}

char** solution1(int* score, int scoreSize, int* returnSize) {
    Pair* p = malloc(scoreSize * sizeof(Pair));

    for (int i = 0; i < scoreSize; i++) {
        p[i] = (Pair){score[i], i};
    }

    qsort(p, scoreSize, sizeof(Pair), cmpDesc);

    char** res = malloc(scoreSize * sizeof(char*));
    for (int r = 0; r < scoreSize; r++) {
        res[p[r].idx] = rankToString(r + 1);
    }

    free(p);
    *returnSize = scoreSize;
    return res;
}

/**
 * Solution 2
 *
 * Counting by Score Value
 * 
 * Complexities:
 *   n - `scoreSize`
 *   m - The highest score
 *   - Time Complexity: O(n + m)
 *   - Space Complexity: O(m)
 */
static char* rankToString(int rank) {
    static const char* MEDAL[3] = {"Gold Medal", "Silver Medal", "Bronze Medal"};
    char* s = malloc(13);

    if (rank <= 3) {
        strcpy(s, MEDAL[rank - 1]);
    } else {
        snprintf(s, 13, "%d", rank);
    }

    return s;
}

char** solution2(int* score, int scoreSize, int* returnSize) {
    int maxScore = 0;

    for (int i = 0; i < scoreSize; i++) {
        if (score[i] > maxScore) {
            maxScore = score[i];
        }
    }

    int* pos = malloc((maxScore + 1) * sizeof(int));
    memset(pos, -1, (maxScore + 1) * sizeof(int));

    for (int i = 0; i < scoreSize; i++) {
        pos[score[i]] = i;
    }

    char** res = malloc(scoreSize * sizeof(char*));
    int rank = 1;

    for (int v = maxScore; v >= 0; v--) {
        if (pos[v] != -1) {
            res[pos[v]] = rankToString(rank++);
        }
    }

    free(pos);
    *returnSize = scoreSize;
    return res;
}
