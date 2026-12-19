#include <algorithm> // std::min, std::sort
#include <climits>   // INT_MAX
#include <optional>  // std::optional
#include <stack>     // std::stack
#include <stddef.h>  // std::size_t
#include <vector>    // std::vector
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

class MinimumAbsoluteDifferenceInBST {
public:
    /**
     * In-order Traversal + Previous Value (Upper-bound Sentinel)
     *
     * Complexities:
     *   n - The Number of Nodes in `node`
     *   h - The Recursion Stack O(logⁿ) / O(n)
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(h)
     */
    int getMinimumDifference(TreeNode* root) {
        int min = 100000;
        int val = 100000;
        return getMin(root, min, val);
    }

    int getMin(TreeNode* node, int& min, int& val) {
        if (node) {
            getMin(node->left, min, val);

            int diff = abs(node->val - val);
            if (diff < min) {
                min = diff;
            }
            val = node->val;

            getMin(node->right, min, val);
        }

        return min;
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
    void collect(TreeNode* node, vector<int>& vals) {
        if (!node) {
            return;
        }

        vals.push_back(node->val);
        collect(node->left, vals);
        collect(node->right, vals);
    }

    int getMinimumDifference(TreeNode* root) {
        vector<int> vals;
        collect(root, vals);
        sort(vals.begin(), vals.end());

        int best = INT_MAX;
        for (size_t i = 1; i < vals.size(); ++i) {
            best = min(best, vals[i] - vals[i - 1]);
        }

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
    void inorder(TreeNode* node, optional<int>& prev, int& best) {
        if (!node) {
            return;
        }

        inorder(node->left, prev, best);
        if (prev) {
            best = min(best, node->val - *prev);
        }
        prev = node->val;
        inorder(node->right, prev, best);
    }

    int solution2(TreeNode* root) {
        optional<int> prev;
        int best = INT_MAX;
        inorder(root, prev, best);
        return best;
    }

    /**
     * Solution 3
     *
     * Iterative In-order Traversal with Stack
     *
     * Complexities:
     *   n - The Number of Nodes in `node`
     *   h - The Recursion Stack O(logⁿ) / O(n)
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(h)
     */
    int solution3(TreeNode* root) {
        stack<TreeNode*> st;
        optional<int> prev;
        int best = INT_MAX;
        TreeNode* cur = root;

        while (cur || !st.empty()) {
            while (cur) {
                st.push(cur);
                cur = cur->left;
            }
            cur = st.top();
            st.pop();

            if (prev) {
                best = min(best, cur->val - *prev);
            }
            prev = cur->val;

            cur = cur->right;
        }

        return best;
    }

    /**
     * Solution 4
     *
     * Morris In-order Traversal + Previous Value
     *
     * Complexities:
     *   n - The Number of Nodes in `node`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    int solution4(TreeNode* root) {
        optional<int> prev;
        int best = INT_MAX;

        auto visit = [&](int v) {
            if (prev) {
                best = min(best, v - *prev);
            }
            prev = v;
        };

        TreeNode* cur = root;
        while (cur) {
            if (!cur->left) {
                visit(cur->val);
                cur = cur->right;
                continue;
            }

            TreeNode* pre = cur->left;
            while (pre->right && pre->right != cur) {
                pre = pre->right;
            }

            if (!pre->right) {
                pre->right = cur;
                cur = cur->left;
            } else {
                pre->right = nullptr;
                visit(cur->val);
                cur = cur->right;
            }
        }

        return best;
    }
};
