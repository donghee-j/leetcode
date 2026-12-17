// 127. Word Ladder
// https://leetcode.com/problems/word-ladder/

#include <queue>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "leetcode.hpp"

class Solution {
 public:
  int ladderLength(const std::string& beginWord, const std::string& endWord,
                   const std::vector<std::string>& wordList) {
    std::unordered_set<std::string> words(wordList.begin(), wordList.end());
    if (!words.contains(endWord)) return 0;
    words.erase(beginWord);

    int length = 0;
    std::queue<std::string> q, next_q;
    next_q.push(beginWord);

    while (!next_q.empty()) {
      ++length;
      std::swap(q, next_q);

      while (!q.empty()) {
        const std::string v = std::move(q.front());
        q.pop();

        if (v == endWord) return length;

        std::string adj = v;
        for (int i = 0; i < std::ssize(adj); ++i) {
          const char original = adj[i];

          for (char c = 'a'; c <= 'z'; ++c) {
            if (c == original) continue;

            adj[i] = c;
            if (words.erase(adj) > 0) next_q.push(adj);
          }

          adj[i] = original;
        }
      }
    }

    return 0;
  }
};

int main() {
  Solution s;
  test(s.ladderLength("hit", "cog", {"hot", "dot", "dog", "lot", "log", "cog"}),
       5);
  test(s.ladderLength("hit", "cog", {"hot", "dot", "lot", "cog"}), 0);
  test(s.ladderLength("hit", "cog",
                      {
                          "hot",
                          "dot",
                          "dog",
                          "lot",
                          "log",
                      }),
       0);
}
