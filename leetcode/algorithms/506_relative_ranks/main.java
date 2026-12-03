import java.util.Arrays;
import java.util.Collections;
import java.util.PriorityQueue;

class RelativeRanks {
    /**
     * Sorting + Linear Search
     *
     * Complexities:
     *   n - The Size of `score`
     *   - Time Complexity: O(n²)
     *   - Space Complexity: O(n)
     */
    public String[] findRelativeRanks(int[] score) {
        String[] result = new String[score.length];

        Integer[] sortedScore = Arrays.stream(score).boxed().toArray(Integer[]::new).clone();
        Arrays.sort(sortedScore, Collections.reverseOrder());

        for (int i = 0; i < score.length; i++) {
            switch (Arrays.asList(sortedScore).indexOf(score[i])) {
                case 0:
                    result[i] = "Gold Medal";
                    break;
                case 1:
                    result[i] = "Silver Medal";
                    break;
                case 2:
                    result[i] = "Bronze Medal";
                    break;
                default:
                    result[i] = String.valueOf(Arrays.asList(sortedScore).indexOf(score[i]) + 1);
                    break;
            }
        }

        return result;
    }


    // Solution
    /**
     * Solution 1
     *
     * Sorting (Index Array)
     *
     * Complexities:
     *   n - The Size of `score`
     *   - Time Complexity: O(n * logⁿ)
     *   - Space Complexity: O(n)
     */
    public String[] solution1(int[] score) {
        int n = score.length;

        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) {
            idx[i] = i;
        }

        Arrays.sort(idx, (a, b) -> score[b] - score[a]);

        String[] result = new String[n];
        for (int rank = 0; rank < n; rank++) {
            result[idx[rank]] = medal(rank);
        }

        return result;
    }

    private String medal(int rank) {
        return switch (rank) {
            case 0 -> "Gold Medal";
            case 1 -> "Silver Medal";
            case 2 -> "Bronze Medal";
            default -> String.valueOf(rank + 1);
        };
    }

    /**
     * Solution 2
     *
     * Max Heap (Priority Queue)
     *
     * Complexities:
     *   n - The Size of `score`
     *   - Time Complexity: O(n * logⁿ)
     *   - Space Complexity: O(n)
     */
    public String[] solution2(int[] score) {
        int n = score.length;

        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> b[0] - a[0]);
        for (int i = 0; i < n; i++) {
            pq.offer(new int[] { score[i], i });
        }

        String[] result = new String[n];
        for (int rank = 0; rank < n; rank++) {
            result[pq.poll()[1]] = medal(rank);
        }

        return result;
    }

    /**
     * Solution 3
     *
     * Counting Sort (Bucket by Score)
     *
     * Complexities:
     *   n - The Size of `score`
     *   m - The highest score
     *   - Time Complexity: O(n + m)
     *   - Space Complexity: O(m)
     */
    public String[] solution3(int[] score) {
        int n = score.length, max = 0;
        for (int s : score) {
            max = Math.max(max, s);
        }

        int[] bucket = new int[max + 1];
        Arrays.fill(bucket, -1);
        for (int i = 0; i < n; i++) {
            bucket[score[i]] = i;
        }

        String[] result = new String[n];

        int rank = 0;
        for (int s = max; s >= 0; s--) {
            if (bucket[s] != -1) {
                result[bucket[s]] = medal(rank++);
            }
        }

        return result;
    }
}
