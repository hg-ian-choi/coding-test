#include <algorithm> // std::max
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

class DiameterOfBinaryTree {
public:
    /**
     * Single-pass DFS (Height + Diameter)
     *
     * Complexities:
     *   n - the number of nodes in the tree
     *   h - the height of the tree
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(h)
     */
    int getMaxDiameter(int& max_diameter, TreeNode* node) {
        if (node == nullptr) {
            return 0;
        }

        int left_diameter = getMaxDiameter(max_diameter, node->left);
        int right_diameter = getMaxDiameter(max_diameter, node->right);

        if (left_diameter + right_diameter > max_diameter) {
            max_diameter = left_diameter + right_diameter;
        }

        return max(left_diameter, right_diameter) + 1;
    }

    int diameterOfBinaryTree(TreeNode* root) {
        int max_diameter = 0;

        getMaxDiameter(max_diameter, root);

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
    int height(TreeNode* node) {
        if (!node) {
            return 0;
        }

        return 1 + max(height(node->left), height(node->right));
    }

    int solution1(TreeNode* root) {
        if (!root) {
            return 0;
        }

        return max({height(root->left) + height(root->right),
                    solution1(root->left),
                    solution1(root->right)});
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
    int height(TreeNode* node, int& best) {
        if (!node) {
            return 0;
        }

        int left = height(node->left, best);
        int right = height(node->right, best);

        best = max(best, left + right);

        return 1 + max(left, right);
    }

    int diameterOfBinaryTree(TreeNode* root) {
        int best = 0;

        height(root, best);

        return best;
    }
};
