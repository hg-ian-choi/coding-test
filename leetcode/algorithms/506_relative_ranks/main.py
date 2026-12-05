from typing import List
import heapq


class RelativeRanks:
    """
    # Sorting + Linear Search
    #
    # Complexities:
    #   n - The Size of `score`
    #   - Time Complexity: O(n²)
    #   - Space Complexity: O(n)
    """
    def findRelativeRanks(self, score: List[int]) -> List[str]:
        result = []
        sortedScore = sorted(score, reverse=True)

        for v in score:
            if sortedScore.index(v) == 0:
                result.append("Gold Medal")
            elif sortedScore.index(v) == 1:
                result.append("Silver Medal")
            elif sortedScore.index(v) == 2:
                result.append("Bronze Medal")
            else:
                result.append(f"{sortedScore.index(v) + 1}")

        return result


    # Solution
    """
    # Solution 1
    #
    # Index Sorting
    #
    # Complexities:
    #   n - The Size of `score`
    #   - Time Complexity: O(n * logⁿ)
    #   - Space Complexity: O(n)
    """
    def solution1(self, score: List[int]) -> List[str]:
        medals = ["Gold Medal", "Silver Medal", "Bronze Medal"]
        n = len(score)
        result = [""] * n

        order = sorted(range(n), key=lambda i: score[i], reverse=True)
        for rank, i in enumerate(order):
            result[i] = medals[rank] if rank < 3 else str(rank + 1)

        return result

    """
    # Solution 2
    #
    # Score-to-Rank Mapping
    #
    # Complexities:
    #   n - The Size of `score`
    #   - Time Complexity: O(n * logⁿ)
    #   - Space Complexity: O(n)
    """
    def solution2(self, score: List[int]) -> List[str]:
        medals = ["Gold Medal", "Silver Medal", "Bronze Medal"]
        ranked = sorted(score, reverse=True)

        rank_of = {
            s: medals[r] if r < 3 else str(r + 1)
            for r, s in enumerate(ranked)
        }

        return [rank_of[s] for s in score]

    """
    # Solution 3
    #
    # Max-Heap
    #
    # Complexities:
    #   n - The Size of `score`
    #   - Time Complexity: O(n * logⁿ)
    #   - Space Complexity: O(n)
    """
    def solution3(self, score: List[int]) -> List[str]:
        medals = ["Gold Medal", "Silver Medal", "Bronze Medal"]
        heap = [(-s, i) for i, s in enumerate(score)]
        heapq.heapify(heap)

        result = [""] * len(score)
        rank = 0
        while heap:
            _, i = heapq.heappop(heap)
            result[i] = medals[rank] if rank < 3 else str(rank + 1)
            rank += 1

        return result

    """
    # Solution 4
    #
    # Counting Sort
    #
    # Complexities:
    #   n - The Size of `score`
    #   m - The highest score
    #   - Time Complexity: O(n + m)
    #   - Space Complexity: O(m)
    """
    def solution4(self, score: List[int]) -> List[str]:
        medals = ["Gold Medal", "Silver Medal", "Bronze Medal"]
        max_score = max(score)
        owner = [-1] * (max_score + 1)
        for i, s in enumerate(score):
            owner[s] = i

        result = [""] * len(score)
        rank = 0
        for s in range(max_score, -1, -1):
            i = owner[s]
            if i != -1:
                result[i] = medals[rank] if rank < 3 else str(rank + 1)
                rank += 1

        return result
