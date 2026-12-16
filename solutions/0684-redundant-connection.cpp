// 684. Redundant Connection
// https://leetcode.com/problems/redundant-connection/

#include <numeric>
#include <vector>

#include "leetcode.hpp"

class UnionFind {
 public:
  explicit UnionFind(int n) : parent_(n), rank_(n, 0) {
    std::iota(parent_.begin(), parent_.end(), 0);
  }

  int find(int x) {
    if (parent_[x] != x) parent_[x] = find(parent_[x]);
    return parent_[x];
  }

  bool unite(int x, int y) {
    const int rx = find(x);
    const int ry = find(y);
    if (rx == ry) return false;

    if (rank_[rx] < rank_[ry])
      parent_[rx] = ry;
    else if (rank_[rx] > rank_[ry])
      parent_[ry] = rx;
    else {
      parent_[ry] = rx;
      ++rank_[rx];
    }

    return true;
  }

 private:
  std::vector<int> parent_;
  std::vector<int> rank_;
};

class Solution {
 public:
  std::vector<int> findRedundantConnection(
      const std::vector<std::vector<int>>& edges) {
    UnionFind uf(static_cast<int>(std::ssize(edges)) + 1);
    for (const auto& e : edges) {
      if (!uf.unite(e[0], e[1])) return e;
    }

    return {};
  }
};

int main() {
  Solution s;
  test(s.findRedundantConnection({{1, 2}, {1, 3}, {2, 3}}), {2, 3});
  test(s.findRedundantConnection({{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}}),
       {1, 4});
}
