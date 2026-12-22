#include <cstdint>
#include <iostream>
#include <vector>

constexpr int cByte = 256;
constexpr int cEight = 8;
int GetByte(uint64_t num, int byte) {
  return (num >> (cEight * byte)) & (cByte - 1);
}

std::vector<uint64_t> Lsd(std::vector<uint64_t>& a, int byte) {
  int n = a.size();
  std::vector<uint64_t> new_a(n);

  std::vector<uint64_t> sums(cByte);

  for (int i = 0; i < n; ++i) {
    ++sums[GetByte(a[i], byte)];
  }
  for (int i = 1; i < cByte; ++i) {
    sums[i] = sums[i] + sums[i - 1];
  }
  for (int i = n - 1; i >= 0; --i) {
    new_a[sums[GetByte(a[i], byte)] - 1] = a[i];
    --sums[GetByte(a[i], byte)];
  }
  return new_a;
}

int main() {
  int n;
  std::cin >> n;
  std::vector<uint64_t> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }
  for (int byte = 0; byte < cEight; ++byte) {
    a = Lsd(a, byte);
  }
  for (int i = 0; i < n; ++i) {
    std::cout << a[i] << ' ';
  }
}