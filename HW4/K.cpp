
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

void Update(std::vector<std::vector<long long>>& tree,
            const std::vector<std::vector<int>>& ys, int x, int y,
            long long old_weight, long long new_weight) {
  bool same_sign = (old_weight < 0) == (new_weight < 0);

  for (int i = x; i < static_cast<int>(tree.size()); i = i | (i + 1)) {
    int j = static_cast<int>(
        std::lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin());

    for (; j < static_cast<int>(tree[i].size()); j = j | (j + 1)) {
      if (same_sign) {
        tree[i][j] += new_weight - old_weight;
      } else {
        tree[i][j] -= old_weight;
        tree[i][j] += new_weight;
      }
    }
  }
}

long long GetSum(const std::vector<std::vector<long long>>& tree,
                 const std::vector<std::vector<int>>& ys, int x, int y) {
  long long sum = 0;

  for (int i = x; i >= 0; i = (i & (i + 1)) - 1) {
    int j = static_cast<int>(
        std::upper_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin() - 1);

    for (; j >= 0; j = (j & (j + 1)) - 1) {
      sum += tree[i][j];
    }
  }

  return sum;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;

  std::vector<std::pair<int, int>> a(n);
  std::vector<long long> w(n);
  std::vector<int> coords(n);

  for (int i = 0; i < n; ++i) {
    std::cin >> a[i].first >> a[i].second >> w[i];
    coords[i] = a[i].first;
  }

  std::sort(coords.begin(), coords.end());
  coords.erase(std::unique(coords.begin(), coords.end()), coords.end());

  int m = static_cast<int>(coords.size());
  std::vector<std::vector<int>> ys(m);

  for (int i = 0; i < n; ++i) {
    int x = static_cast<int>(
        std::lower_bound(coords.begin(), coords.end(), a[i].first) -
        coords.begin());

    a[i].first = x;

    for (int j = x; j < m; j = j | (j + 1)) {
      ys[j].push_back(a[i].second);
    }
  }

  std::vector<std::vector<long long>> tree(m);

  for (int i = 0; i < m; ++i) {
    std::sort(ys[i].begin(), ys[i].end());
    ys[i].erase(std::unique(ys[i].begin(), ys[i].end()), ys[i].end());
    tree[i].resize(ys[i].size(), 0);
  }

  for (int i = 0; i < n; ++i) {
    Update(tree, ys, a[i].first, a[i].second, 0, w[i]);
  }

  int q;
  std::cin >> q;

  for (int i = 0; i < q; ++i) {
    std::string command;
    std::cin >> command;

    if (command == "get") {
      int x;
      int y;
      std::cin >> x >> y;

      int ind = static_cast<int>(
          std::upper_bound(coords.begin(), coords.end(), x) - coords.begin() -
          1);

      std::cout << GetSum(tree, ys, ind, y) << '\n';
    } else {
      int ind;
      long long new_w;
      std::cin >> ind >> new_w;
      --ind;

      Update(tree, ys, a[ind].first, a[ind].second, w[ind], new_w);
      w[ind] = new_w;
    }
  }

  return 0;
}
