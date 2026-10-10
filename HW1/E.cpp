#include <cmath>
#include <iostream>
#include <vector>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n;
  int q;
  std::cin >> n;
  std::vector<int> a(n);
  std::vector<int> b(n);
  for (int i = 0; i < n; i++) {
    std::cin >> a[i];
  }
  for (int i = 0; i < n; i++) {
    std::cin >> b[i];
  }
  std::cin >> q;
  int l;
  int r;
  int m;
  int x;
  for (int i = 0; i < q; i++) {
    std::cin >> x;
    l = 0;
    r = n - 1;
    while (l < r) {
      m = (l + r) / 2;

      if (a[m] + x < b[m]) {
        l = m + 1;
      } else {
        r = m;
      }
    }
    if (l > 0 && std::max(a[l - 1] + x, b[l - 1]) < std::max(a[l] + x, b[l])) {
      l = l - 1;
    }

    std::cout << l + 1 << '\n';
  }
}