// 207. Course Schedule
// https://leetcode.com/problems/course-schedule/

#include <queue>
#include <vector>

#include "leetcode.hpp"

class Solution {
 public:
  bool canFinish(int numCourses,
                 const std::vector<std::vector<int>>& prerequisites) {
    std::vector<std::vector<int>> adj(numCourses);
    std::vector<int> in_degree(numCourses);
    for (const auto& e : prerequisites) {
      const int course = e[0];
      const int prereq = e[1];

      adj[prereq].push_back(course);  // prereq -> course
      ++in_degree[course];
    }

    std::queue<int> zero_degree;
    for (int v = 0; v < numCourses; ++v) {
      if (in_degree[v] == 0) zero_degree.push(v);
    }

    int done = 0;
    while (!zero_degree.empty()) {
      const int v = zero_degree.front();
      zero_degree.pop();
      ++done;

      for (int n : adj[v]) {
        if (--in_degree[n] == 0) zero_degree.push(n);
      }
    }

    return done == numCourses;
  }
};

int main() {
  Solution s;
  test(s.canFinish(1, {}), true);
  test(s.canFinish(2, {{1, 0}, {0, 1}}), false);
  test(s.canFinish(3, {{0, 1}}), true);
  test(s.canFinish(3, {{0, 1}, {0, 2}, {1, 2}}), true);
  test(s.canFinish(3, {{0, 1}, {1, 2}, {2, 1}}), false);
}
