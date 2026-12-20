#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

struct Tr {
  std::vector<int> cnt;
  std::vector<long long> len;
  std::vector<int> coords;

  void Recalc(int v, int tl, int tr) {
    if (cnt[v] > 0) {
      len[v] = static_cast<long long>(coords[tr]) - coords[tl];
    } else if (tr - tl == 1) {
      len[v] = 0;
    } else {
      len[v] = len[v * 2] + len[(v * 2) + 1];
    }
  }

  void Update(int v, int tl, int tr, int l, int r, int x) {
    if (l >= tr || r <= tl) {
      return;
    }

    if (l <= tl && tr <= r) {
      cnt[v] += x;
    } else {
      int tm = (tl + tr) / 2;
      Update(v * 2, tl, tm, l, r, x);
      Update((v * 2) + 1, tm, tr, l, r, x);
    }

    Recalc(v, tl, tr);
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;

  std::vector<std::vector<int>> events;
  std::vector<int> coords;

  for (int i = 0; i < n; ++i) {
    int x1;
    int y1;
    int x2;
    int y2;
    std::cin >> x1 >> y1 >> x2 >> y2;

    if (x1 == x2 || y1 == y2) {
      continue;
    }

    if (x2 < x1) {
      std::swap(x1, x2);
    }
    if (y2 < y1) {
      std::swap(y1, y2);
    }

    events.push_back({x1, y1, y2, 1});
    events.push_back({x2, y1, y2, -1});

    coords.push_back(y1);
    coords.push_back(y2);
  }

  if (events.empty()) {
    std::cout << 0 << '\n';
    return 0;
  }

  std::sort(events.begin(), events.end());
  std::sort(coords.begin(), coords.end());
  coords.erase(std::unique(coords.begin(), coords.end()), coords.end());

  int m = static_cast<int>(coords.size()) - 1;

  Tr tree;
  tree.coords = coords;
  tree.cnt.resize(4 * m, 0);
  tree.len.resize(4 * m, 0);

  long long ans = 0;
  int prev = events[0][0];

  for (const auto& event : events) {
    int x = event[0];

    ans += (static_cast<long long>(x) - prev) * tree.len[1];

    int l = static_cast<int>(
        std::lower_bound(coords.begin(), coords.end(), event[1]) -
        coords.begin());

    int r = static_cast<int>(
        std::lower_bound(coords.begin(), coords.end(), event[2]) -
        coords.begin());

    tree.Update(1, 0, m, l, r, event[3]);

    prev = x;
  }

  std::cout << ans << '\n';

  return 0;
}
