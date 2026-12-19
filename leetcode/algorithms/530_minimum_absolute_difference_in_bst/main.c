#include <limits.h> // INT_MAX
#include <stdlib.h> // free, malloc, qsort

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/**
 * In-order Traversal + Previous Value (Upper-bound Sentinel)
 *
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   h - The Recursion Stack O(logⁿ) / O(n)
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(h)
 */
int getMin(struct TreeNode* node, int* min, int* val) {
    if (node) {
        getMin(node->left, min, val);

        int diff = abs(node->val - *val);
        if (diff < *min) {
            *min = diff;
        }
        *val = node->val;

        getMin(node->right, min, val);
    }

    return *min;
}

int getMinimumDifference(struct TreeNode* root) {
    int min = 100000;
    int val = 100000;
    return getMin(root, &min, &val);
}

// Solution
/**
 * Solution 1
 * 
 * Collect Values + Sort
 * 
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   - Time Complexity: O(n * logⁿ)
 *   - Space Complexity: O(n)
 */
static void collect(struct TreeNode* node, int* vals, int* n) {
    if (node == NULL) {
        return;
    }

    vals[(*n)++] = node->val;
    collect(node->left, vals, n);
    collect(node->right, vals, n);
}

static int cmp(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int solution1(struct TreeNode* root) {
    int* vals = malloc(10000 * sizeof(int));
    int n = 0;
    collect(root, vals, &n);
    qsort(vals, n, sizeof(int), cmp);

    int best = INT_MAX;
    for (int i = 1; i < n; i++) {
        if (vals[i] - vals[i - 1] < best) {
            best = vals[i] - vals[i - 1];
        }
    }

    free(vals);
    return best;
}

/**
 * Solution 2
 * 
 * In-order Traversal + Previous Value
 * 
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   h - The Recursion Stack O(logⁿ) / O(n)
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(h)
 */
typedef struct {
    int prev;
    int best;
} State;

static void inorder(struct TreeNode* node, State* s) {
    if (node == NULL) {
        return;
    }

    inorder(node->left, s);

    if (s->prev != -1 && node->val - s->prev < s->best) {
        s->best = node->val - s->prev;
    }
    s->prev = node->val;

    inorder(node->right, s);
}

int solution2(struct TreeNode* root) {
    State s = { .prev = -1, .best = INT_MAX };
    inorder(root, &s);
    return s.best;
}

/**
 * Solution 3
 * 
 * Morris In-order Traversal + Previous Value
 * 
 * Complexities:
 *   n - The Number of Nodes in `node`
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(1)
 */
int solution3(struct TreeNode* root) {
    int prev = -1, best = INT_MAX;
    struct TreeNode* cur = root;

    while (cur != NULL) {
        if (cur->left == NULL) {
            if (prev != -1 && cur->val - prev < best) {
                best = cur->val - prev;
            }
            prev = cur->val;
            cur = cur->right;
            continue;
        }

        struct TreeNode* pre = cur->left;
        while (pre->right != NULL && pre->right != cur) {
            pre = pre->right;
        }

        if (pre->right == NULL) {
            pre->right = cur;
            cur = cur->left;
        } else {
            pre->right = NULL;
            if (prev != -1 && cur->val - prev < best) {
                best = cur->val - prev;
            }
            prev = cur->val;
            cur = cur->right;
        }
    }

    return best;
}
