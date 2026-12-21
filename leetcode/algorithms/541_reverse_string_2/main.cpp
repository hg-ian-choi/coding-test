#include <algorithm> // std::min, std::reverse
#include <string>    // std::string
#include <utility>   // std::swap
using namespace std;

class ReverseStringII {
public:
    /**
     * Block-wise Reverse with Two Pointers
     *
     * Complexities:
     *   n - The Size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    void _swap(string &s, int l, int r) {
        while (l < r) {
            char temp = s[l];
            s[l++] = s[r];
            s[r--] = temp;
        }
    }

    string reverseStr(string s, int k) {
        int n = s.size();
        int i = 0;

        while (i < n) {
            int j = i + k - 1 < n - 1 ? i + k - 1 : n - 1;
            _swap(s, i, j);
            i += 2 * k;
        }

        return s;
    }


    // Solution
    /**
     * Solution 1
     * 
     * Block-wise Reverse with std::reverse
     *
     * Complexities:
     *   n - The Size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    string solution1(string s, int k) {
        int n = static_cast<int>(s.size());

        for (int i = 0; i < n; i += 2 * k) {
            int end = min(i + k, n);
            reverse(s.begin() + i, s.begin() + end);
        }

        return s;
    }

    /**
     * Solution 2
     * 
     * Block-wise Reverse with Two Pointers
     *
     * Complexities:
     *   n - The Size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    string solution2(string s, int k) {
        int n = static_cast<int>(s.size());

        for (int i = 0; i < n; i += 2 * k) {
            int l = i, r = min(i + k, n) - 1;
            while (l < r) {
                swap(s[l++], s[r--]);
            }
        }

        return s;
    }
};
