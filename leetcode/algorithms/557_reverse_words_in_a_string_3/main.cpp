#include <algorithm> // std::find, std::reverse
#include <sstream>   // std::stringstream
#include <string>    // std::string
#include <utility>   // std::swap
using namespace std;

class ReverseWordsInAStringIII {
public:
    /**
     * Stream Tokenization + Word Reverse
     *
     * Complexities:
     *   n - the size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(n)
     */
    string reverseWords(string s) {
        stringstream ss(s);
        string temp, ans;

        while (ss >> temp) {
            reverse(temp.begin(), temp.end());
            ans += (temp + " ");
        }

        return ans.substr(0, ans.size() - 1);        
    }


    // Solution
    /**
     * Solution 1
     * 
     * Word-by-word Reverse with std::find
     *
     * Complexities:
     *   n - the size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    string solution1(string s) {
        auto start = s.begin();

        while (true) {
            auto stop = find(start, s.end(), ' ');
            reverse(start, stop);
            if (stop == s.end()) {
                break;
            }
            start = stop + 1;
        }

        return s;
    }

    /**
     * Solution 2
     * 
     * Word-by-word Reverse with Two Pointers
     *
     * Complexities:
     *   n - the size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    string solution2(string s) {
        int n = static_cast<int>(s.size());
        int start = 0;

        for (int i = 0; i <= n; ++i) {
            if (i < n && s[i] != ' ') {
                continue;
            }

            for (int l = start, r = i - 1; l < r; ++l, --r) {
                swap(s[l], s[r]);
            }

            start = i + 1;
        }

        return s;
    }
};
