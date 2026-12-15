#include <algorithm> // std::find, std::max
#include <string>    // std::string
using namespace std;

class LongestUncommonSubsequenceI {
public:
    /**
     * Observation: Equal or Longer
     *
     * Complexities:
     *   n - The Length of `a`
     *   m - The Length of `b`
     *   - Time Complexity: O(n + m)
     *   - Space Complexity: O(1)
     */
    int findLUSlength(string a, string b) {
        if (a != b) {
            return max(a.size(), b.size());
        }

        return -1;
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
    static bool isSubsequence(const string& s, const string& t) {
        auto it = t.begin();

        for (char c : s) {
            it = find(it, t.end(), c);

            if (it == t.end()) {
                return false;
            }

            ++it;
        }

        return true;
    }

    static int bestUncommon(const string& src, const string& other) {
        int n = static_cast<int>(src.size()), best = -1;
        for (long long mask = 1; mask < (1LL << n); ++mask) {
            string sub;

            for (int i = 0; i < n; ++i) {
                if (mask & (1LL << i)) {
                    sub.push_back(src[i]);
                }
            }

            if (static_cast<int>(sub.size()) > best && !isSubsequence(sub, other)) {
                best = static_cast<int>(sub.size());
            }
        }

        return best;
    }

    int solution1(const string& a, const string& b) {
        return max(bestUncommon(a, b), bestUncommon(b, a));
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
    int solution2(const string& a, const string& b) {
        if (a == b) {
            return -1;
        }

        return static_cast<int>(max(a.size(), b.size()));
    }

};
