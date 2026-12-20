
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>

void Update(std::vector<int>& tree, int i, int x) {
  while (i < static_cast<int>(tree.size())) {
    tree[i] += x;
    i = i | (i + 1);
  }
}

int GetSum(const std::vector<int>& tree, int i) {
  int sum = 0;
  while (i >= 0) {
    sum += tree[i];
    i = (i & (i + 1)) - 1;
  }
  return sum;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;

  std::vector<int> pos(n + 1);
  for (int i = 0; i < n; ++i) {
    int x;
    std::cin >> x;
    pos[x] = i;
  }

  std::vector<std::pair<int, int>> events;
  std::vector<int> left(q);
  std::vector<int> right(q);

  for (int i = 0; i < q; ++i) {
    int x;
    int y;
    std::cin >> left[i] >> right[i] >> x >> y;
    --left[i];
    --right[i];

    events.push_back({x > 1 ? x - 1 : 0, -(i + 1)});
    events.push_back({y, i + 1});
  }

  std::sort(events.begin(), events.end());

  std::vector<int> tree(n, 0);
  std::vector<int> ans(q, 0);

  int cur = 0;
  for (const auto& event : events) {
    int value = std::min(event.first, n);
    int id = event.second;

    while (cur < value) {
      ++cur;
      Update(tree, pos[cur], 1);
    }

    int ind = std::abs(id) - 1;
    int sum = GetSum(tree, right[ind]) - GetSum(tree, left[ind] - 1);

    if (id > 0) {
      ans[ind] += sum;
    } else {
      ans[ind] -= sum;
    }
  }

  for (int i = 0; i < q; ++i) {
    std::cout << ans[i] << '\n';
  }

  return 0;
}
