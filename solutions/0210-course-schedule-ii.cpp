// 210. Course Schedule II
// https://leetcode.com/problems/course-schedule-ii/

#include <queue>
#include <vector>

#include "leetcode.hpp"

bool is_valid_order(int num_courses,
                    const std::vector<std::vector<int>>& prerequisites,
                    const std::vector<int>& order);

class Solution {
 public:
  std::vector<int> findOrder(
      int numCourses, const std::vector<std::vector<int>>& prerequisites) {
    std::vector<int> in_degree(numCourses);
    std::vector<std::vector<int>> adj(numCourses);
    for (const auto& e : prerequisites) {
      const int course = e[0];
      const int prereq = e[1];

      ++in_degree[course];
      adj[prereq].push_back(course);
    }

    std::queue<int> zero_degree;
    for (int v = 0; v < numCourses; ++v) {
      if (in_degree[v] == 0) zero_degree.push(v);
    }

    std::vector<int> order;
    order.reserve(numCourses);
    while (!zero_degree.empty()) {
      const int v = zero_degree.front();
      zero_degree.pop();
      order.push_back(v);

      for (int n : adj[v]) {
        if (--in_degree[n] == 0) zero_degree.push(n);
      }
    }

    if (std::ssize(order) != numCourses) return {};
    return order;
  }
};

int main() {
  Solution s;

  auto check = [&s](int num_courses,
                    const std::vector<std::vector<int>>& prerequisites) {
    return is_valid_order(num_courses, prerequisites,
                          s.findOrder(num_courses, prerequisites));
  };

  test(check(1, {}), true);
  test(check(2, {{1, 0}}), true);
  test(check(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}), true);
  test(s.findOrder(3, {{0, 1}, {1, 2}, {2, 1}}), {});
}

bool is_valid_order(int num_courses,
                    const std::vector<std::vector<int>>& prerequisites,
                    const std::vector<int>& order) {
  if (std::ssize(order) != num_courses) return false;

  std::vector<int> position(num_courses, -1);
  for (int i = 0; i < num_courses; ++i) {
    if (order[i] < 0 || order[i] >= num_courses) return false;
    if (position[i] != -1) return false;
    position[order[i]] = i;
  }

  for (const auto& e : prerequisites) {
    if (position[e[0]] < position[e[1]]) return false;
  }

  return true;
}
