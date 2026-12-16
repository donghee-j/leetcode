// 684. Redundant Connection
// https://leetcode.com/problems/redundant-connection/

#include <queue>
#include <vector>

#include "leetcode.hpp"

class Solution {
 public:
  std::vector<int> findRedundantConnection(
      const std::vector<std::vector<int>>& edges) {
    const int n = std::ssize(edges);
    std::vector<std::vector<int>> adj(n + 1);  // v in [1,n]
    for (const auto& e : edges) {
      const int u = e[0];
      const int v = e[1];

      if (connected(adj, n, u, v)) return e;

      adj[u].push_back(v);
      adj[v].push_back(u);
    }

    return {};
  }

 private:
  static bool connected(const std::vector<std::vector<int>>& adj, int n, int u,
                        int v) {
    std::vector<char> visited(n + 1, 0);
    std::queue<int> q;

    visited[u] = 1;
    q.push(u);

    while (!q.empty()) {
      const int w = q.front();
      q.pop();

      if (w == v) return true;

      for (int x : adj[w]) {
        if (visited[x] == 0) {
          visited[x] = 1;
          q.push(x);
        }
      }
    }

    return false;
  }
};

int main() {
  Solution s;
  test(s.findRedundantConnection({{1, 2}, {1, 3}, {2, 3}}), {2, 3});
  test(s.findRedundantConnection({{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}}),
       {1, 4});
}
