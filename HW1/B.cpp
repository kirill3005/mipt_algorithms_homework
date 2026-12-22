#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

constexpr long int cSym = 6;

int main() {
  int n;
  std::cin >> n;
  std::vector<long double> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }
  std::vector<long double> prefix_mul(n + 1);
  prefix_mul[0] = 1;
  for (int i = 0; i < n; ++i) {
    prefix_mul[i + 1] = prefix_mul[i] + std::log(a[i]);
  }
  int q;
  std::cin >> q;
  int l;
  int r;
  // std::cout << a[1] << std::endl;

  std::vector<long double> answers(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> l >> r;
    answers[i] = std::exp((prefix_mul[r + 1] - prefix_mul[l]) / (r - l + 1));
  }
  for (int i = 0; i < q; ++i) {
    std::cout << std::fixed << std::setprecision(cSym) << answers[i] << '\n';
  }
  // std::cout << prefix_mul[0] << std::endl;
}