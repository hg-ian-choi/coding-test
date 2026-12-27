#include <algorithm> // std::count
#include <string>    // std::string
using namespace std;

class StudentAttendanceRecordI {
public:
    /**
     * Single Pass + Fixed Window Check
     *
     * Complexities:
     *   n - the size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    bool checkRecord(string s) {
        int absent = 0;

        for (int i = 0; i < s.size(); i++) {
            if (s[i] == 'A') {
                if (++absent > 1) {
                    return false;
                }
            } else if (i > 1 && s[i - 2] == 'L' && s[i - 1] == 'L' && s[i] == 'L') {
                return false;
            }
        }

        return true;
    }


    // Solution
    /**
     * Solution 1
     *
     * Single Pass + Running Count
     *
     * Complexities:
     *   n - the size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    bool solution1(string s) {
        int absent = 0, late = 0;

        for (char c : s) {
            late = (c == 'L') ? late + 1 : 0;

            if (c == 'A') {
                ++absent;
            }

            if (absent >= 2 || late >= 3) {
                return false;
            }
        }

        return true;
    }

    /**
     * Solution 2
     *
     * Standard Library Count + Substring Search
     *
     * Complexities:
     *   n - the size of `s`
     *   - Time Complexity: O(n)
     *   - Space Complexity: O(1)
     */
    bool solution2(string s) {
        return count(s.begin(), s.end(), 'A') < 2 && s.find("LLL") == string::npos;
    }
};
