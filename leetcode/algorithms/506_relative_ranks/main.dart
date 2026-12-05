class RelativeRanks {
  /**
   * Sorting + Linear Search
   *
   * Complexities:
   *   n - The Size of `score`
   *   - Time Complexity: O(n²)
   *   - Space Complexity: O(n)
   */
  List<String> findRelativeRanks(List<int> score) {
    List<String> result = List<String>.filled(score.length, "");

    List<int> sortedScore = List<int>.from(score);
    sortedScore.sort((int p, int n) => n - p);

    for (int i = 0; i < score.length; i++) {
      if (score[i] == sortedScore.first) {
        result[i] = "Gold Medal";
      } else if (score[i] == sortedScore[1]) {
        result[i] = "Silver Medal";
      } else if (score[i] == sortedScore[2]) {
        result[i] = "Bronze Medal";
      } else {
        result[i] = "${sortedScore.indexOf(score[i]) + 1}";
      }
    }

    return result;
  }


  // Solution
  String _label(int rank) => switch (rank) {
    0 => 'Gold Medal',
    1 => 'Silver Medal',
    2 => 'Bronze Medal',
    _ => '${rank + 1}',
  };

  /**
   * Solution 1
   *
   * Index Sorting
   *
   * Complexities:
   *   n - The Size of `score`
   *   - Time Complexity: O(n * logⁿ)
   *   - Space Complexity: O(n)
   */
  List<String> solution1(List<int> score) {
    final n = score.length;
    final order = List<int>.generate(n, (i) => i)
      ..sort((a, b) => score[b].compareTo(score[a]));

    final res = List<String>.filled(n, '');
    for (var rank = 0; rank < n; rank++) {
      res[order[rank]] = _label(rank);
    }

    return res;
  }

  /**
   * Solution 2
   *
   * Sorting + Hash Map
   *
   * Complexities:
   *   n - The Size of `score`
   *   - Time Complexity: O(n * logⁿ)
   *   - Space Complexity: O(n)
   */
  List<String> solution2(List<int> score) {
    final sorted = List<int>.of(score)..sort((a, b) => b.compareTo(a));

    final rankOf = <int, int>{
      for (var i = 0; i < sorted.length; i++) sorted[i]: i,
    };

    return [for (final s in score) _label(rankOf[s]!)];
  }

  /**
   * Solution 3
   *
   * Bucket Indexing
   *
   * Complexities:
   *   n - The Size of `score`
   *   m - The highest score
   *   - Time Complexity: O(n + m)
   *   - Space Complexity: O(m)
   */
  List<String> solution3(List<int> score) {
    var maxScore = 0;
    for (final s in score) {
      if (s > maxScore) {
        maxScore = s;
      }
    }

    final owner = List<int>.filled(maxScore + 1, -1);
    for (var i = 0; i < score.length; i++) {
      owner[score[i]] = i;
    }

    final res = List<String>.filled(score.length, '');
    var rank = 0;
    for (var v = maxScore; v >= 0; v--) {
      final i = owner[v];
      if (i != -1) {
        res[i] = _label(rank++);
      }
    }

    return res;
  }
}
