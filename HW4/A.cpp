
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

std::pair<int, int> GetMin(
    const std::vector<std::vector<std::pair<int, int>>>& st,
    const std::vector<int>& logs, int l, int r) {
  int k = logs[r - l + 1];

  std::pair<int, int> x = st[k][l];
  std::pair<int, int> y = st[k][r - (1 << k) + 1];

  return std::min(x, y);
}

int main() {
  int n;
  int q;
  std::cin >> n >> q;

  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  std::vector<int> logs(n + 1);
  for (int i = 2; i <= n; ++i) {
    logs[i] = logs[i / 2] + 1;
  }

  std::vector<std::vector<std::pair<int, int>>> st(
      logs[n] + 1, std::vector<std::pair<int, int>>(n));

  for (int i = 0; i < n; ++i) {
    st[0][i] = {a[i], i};
  }

  for (int k = 1; k <= logs[n]; ++k) {
    for (int i = 0; i + (1 << k) <= n; ++i) {
      st[k][i] = std::min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
    }
  }

  for (int i = 0; i < q; ++i) {
    int l;
    int r;
    std::cin >> l >> r;
    --l;
    --r;

    int min_ind = GetMin(st, logs, l, r).second;

    int sec_stat = std::numeric_limits<int>::max();

    if (l < min_ind) {
      sec_stat = std::min(sec_stat, GetMin(st, logs, l, min_ind - 1).first);
    }

    if (min_ind < r) {
      sec_stat = std::min(sec_stat, GetMin(st, logs, min_ind + 1, r).first);
    }

    std::cout << sec_stat << '\n';
  }

  return 0;
}
