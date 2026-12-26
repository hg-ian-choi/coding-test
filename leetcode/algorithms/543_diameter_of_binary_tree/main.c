#include <stddef.h> // NULL

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

/**
 * Single-pass DFS (Height + Diameter)
 * 
 * Complexities:
 *   n - the number of nodes in the tree
 *   h - the height of the tree
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(h)
 */
#define MAX(a, b) (a > b ? a : b)

int maxDiameter(int* max_diameter, struct TreeNode* node) {
    if (!node) {
        return 0;
    }

    int left_diameter = maxDiameter(max_diameter, node->left);
    int right_diameter = maxDiameter(max_diameter, node->right);

    if (left_diameter + right_diameter > *max_diameter) {
        *max_diameter = left_diameter + right_diameter;
    }

    return MAX(left_diameter, right_diameter) + 1;
}

int diameterOfBinaryTree(struct TreeNode* root) {
    int max_diameter = 0;

    maxDiameter(&max_diameter, root);

    return max_diameter;
}


// Solution
/**
 * Solution 1
 * 
 * Height per Node (Brute Force)
 *
 * Complexities:
 *   n - the number of nodes in the tree
 *   h - the height of the tree
 *   - Time Complexity: O(n²)
 *   - Space Complexity: O(h)
 */
static int height(struct TreeNode* node) {
    if (node == NULL) {
        return 0;
    }

    int l = height(node->left), r = height(node->right);

    return 1 + (l > r ? l : r);
}

int solution1(struct TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    int through = height(root->left) + height(root->right);
    int left = solution1(root->left);
    int right = solution1(root->right);

    int best = through;
    if (left > best) {
        best = left;
    }
    if (right > best) {
        best = right;
    }

    return best;
}

/**
 * Solution 2
 * 
 * Single-pass DFS (Height + Diameter)
 *
 * Complexities:
 *   n - the number of nodes in the tree
 *   h - the height of the tree
 *   - Time Complexity: O(n)
 *   - Space Complexity: O(h)
 */
static int depth(struct TreeNode* node, int* best) {
    if (node == NULL) {
        return 0;
    }

    int l = depth(node->left, best);
    int r = depth(node->right, best);

    if (l + r > *best) {
        *best = l + r;
    }

    return 1 + (l > r ? l : r);
}

int solution2(struct TreeNode* root) {
    int best = 0;

    depth(root, &best);

    return best;
}
