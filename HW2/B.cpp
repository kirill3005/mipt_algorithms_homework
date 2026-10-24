#include <iostream>
#include <random>
#include <vector>

constexpr int cMul1 = 123;
constexpr int cMul2 = 45;
constexpr int cDel = 1e7 + 4321;

int QuickSelect(std::vector<int>& a, int k) {
  int n = a.size();

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(0, n - 1);

  int x = a[dist(gen)];
  int b;
  int c;
  std::vector<int> a1;
  std::vector<int> a2;
  std::vector<int> a3;
  b = 0;
  c = 0;
  for (int i = 0; i < n; i++) {
    if (a[i] < x) {
      b++;
      a1.push_back(a[i]);
    }
    if (a[i] == x) {
      c++;
      a2.push_back(a[i]);
    }
    if (a[i] > x) {
      a3.push_back(a[i]);
    }
  }
  if (k <= b) {
    return QuickSelect(a1, k);
  }
  if ((b < k) && (k <= b + c)) {
    return x;
  }

  return QuickSelect(a3, k - b - c);
}

int main() {
  int n;
  int k;
  int a0;
  int a1;
  std::cin >> n >> k >> a0 >> a1;
  std::vector<int> a(n);
  a[0] = a0;
  a[1] = a1;
  for (int i = 2; i < n; i++) {
    a[i] = ((a[i - 1] * cMul1) + (a[i - 2] * cMul2)) % cDel;
  }
  int ans = QuickSelect(a, k);
  std::cout << ans;
}