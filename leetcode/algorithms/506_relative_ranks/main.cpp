#include <algorithm> // std::sort
#include <numeric>   // std::iota
#include <queue>     // std::priority_queue
#include <string>    // std::string
#include <utility>   // std::pair
#include <vector>    // std::vector
using namespace std;

class RelativeRanks {
public:
    /**
     * Exchange Sort + Linear Rank Search
     *
     * Complexities:
     *   n - The Size of `score`
     *   - Time Complexity: O(n²)
     *   - Space Complexity: O(n)
     */
    vector<string> findRelativeRanks(vector<int>& score) {
        vector<string> result(score.size());
        vector<int> sortedScore = score;

        for (int i = 0; i < sortedScore.size() - 1; i++) {
            for (int j = i + 1; j < sortedScore.size(); j++) {
                if (sortedScore[j] > sortedScore[i]) {
                    int temp = sortedScore[i];
                    sortedScore[i] = sortedScore[j];
                    sortedScore[j] = temp;
                }
            }
        }

        for (int i = 0; i < score.size(); i++) {
            if (score[i] == sortedScore[0]) {
                result[i] = "Gold Medal";
            } else if (score[i] == sortedScore[1]) {
                result[i] = "Silver Medal";
            } else if (score[i] == sortedScore[2]) {
                result[i] = "Bronze Medal";
            } else {
                for (int j = 3; j < score.size(); j++) {
                    if (score[i] == sortedScore[j]) {
                        result[i] = to_string(j + 1);
                    }
                }
            }
        }

        return result;
    }


    // Solution
    /**
     * Solution 1
     *
     * Sorting Indices
     *
     * Complexities:
     *   n - The Size of `score`
     *   - Time Complexity: O(n * logⁿ)
     *   - Space Complexity: O(n)
     */
    static string rankToString(int rank) {
        static const char* MEDAL[3] = {"Gold Medal", "Silver Medal", "Bronze Medal"};

        if (rank <= 3) {
            return MEDAL[rank - 1];
        }

        return to_string(rank);
    }

    vector<string> solution1(vector<int>& score) {
        int n = static_cast<int>(score.size());

        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);

        sort(idx.begin(), idx.end(), [&score](int a, int b) { return score[a] > score[b]; });

        vector<string> res(n);
        for (int r = 0; r < n; ++r) {
            res[idx[r]] = rankToString(r + 1);
        }

        return res;
    }

    /**
     * Solution 2
     *
     * Max Heap
     *
     * Complexities:
     *   n - The Size of `score`
     *   - Time Complexity: O(n * logⁿ)
     *   - Space Complexity: O(n)
     */
    vector<string> solution2(vector<int>& score) {
        static const char* MEDAL[3] = {"Gold Medal", "Silver Medal", "Bronze Medal"};
        int n = static_cast<int>(score.size());

        priority_queue<pair<int, int>> pq;
        for (int i = 0; i < n; ++i) {
            pq.emplace(score[i], i);
        }

        vector<string> res(n);
        for (int rank = 1; !pq.empty(); ++rank) {
            int i = pq.top().second;
            pq.pop();
            res[i] = rank <= 3 ? string(MEDAL[rank - 1]) : to_string(rank);
        }

        return res;
    }

    /**
     * Solution 3
     *
     * Counting by Score Value
     *
     * Complexities:
     *   n - The Size of `score`
     *   m - The highest score
     *   - Time Complexity: O(n + m)
     *   - Space Complexity: O(m)
     */
    vector<string> solution3(vector<int>& score) {
        static const char* MEDAL[3] = {"Gold Medal", "Silver Medal", "Bronze Medal"};

        int maxScore = *max_element(score.begin(), score.end());
        vector<int> pos(maxScore + 1, -1);
        for (int i = 0; i < static_cast<int>(score.size()); ++i) {
            pos[score[i]] = i;
        }

        vector<string> res(score.size());
        int rank = 1;
        for (int v = maxScore; v >= 0; --v) {
            if (pos[v] == -1) {
                continue;
            }
            res[pos[v]] = rank <= 3 ? string(MEDAL[rank - 1]) : to_string(rank);
            ++rank;
        }

        return res;
    }
};
