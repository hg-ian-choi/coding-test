#include <algorithm> // std::all_of, std::count_if
#include <cctype>    // std::isupper
#include <cstddef>   // std::ptrdiff_t
#include <string>    // std::string
using namespace std;

class DetectCapital {
public:
    /**
     * Adjacent Case Consistency Check
     *
     * Complexities:
     *   n - The Length of `word`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    bool detectCapitalUse(string word) {
        for (int i = 1; i < word.size(); i++) {
            if (i > 1) {
                if (word[i] > 'Z' && word[i - 1] < 'a') {
                    return false;
                } else if (word[i] < 'a' && word[i - 1] > 'Z') {
                    return false;
                }
            } else {
                if (word[i - 1] > 'Z' && word[i] < 'a') {
                    return false;
                }
            }
        }
        return true;
    }


    // Solution
    /**
     * Solution 1
     *
     * Uppercase Counting
     *
     * Complexities:
     *   n - The Length of `word`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    static bool isUpper1(char c) {
        return isupper(static_cast<unsigned char>(c));
    }

    bool solution1(const string& word) {
        auto upper = count_if(word.begin(), word.end(), isUpper1);
        auto n = static_cast<ptrdiff_t>(word.size());

        return upper == 0 || upper == n || (upper == 1 && isUpper1(word[0]));
    }

    /**
     * Solution 2
     *
     * Case Consistency from Second Letter
     *
     * Complexities:
     *   n - The Length of `word`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    static bool isUpper2(char c) {
        return isupper(static_cast<unsigned char>(c));
    }

    bool solution2(const string& word) {
        if (word.size() == 1) {
            return true;
        }

        bool second = isUpper2(word[1]);
        if (!isUpper2(word[0]) && second) {
            return false;
        }

        return all_of(word.begin() + 1, word.end(), [second](char c) { return isUpper2(c) == second; });
    }
};
