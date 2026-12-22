#include <iostream>
#include <vector>

std::vector<std::pair<int, int>> MergeSort(std::vector<std::pair<int, int>> a) {
  int n = a.size();
  if (n == 1) {
    return a;
  }
  if (n == 2) {
    std::vector<std::pair<int, int>> b(2);
    if (a[0].first > a[1].first) {
      b[0] = a[1];
      b[1] = a[0];
      return b;
    }
    return a;
  }
  int n2 = n / 2;
  std::vector<std::pair<int, int>> b(n2);
  for (int i = 0; i < n2; ++i) {
    b[i] = a[i];
  }
  b = MergeSort(b);
  std::vector<std::pair<int, int>> c(n - n2);
  for (int i = n2; i < n; ++i) {
    c[i - n2] = a[i];
  }
  c = MergeSort(c);

  std::vector<std::pair<int, int>> new_a(n);
  int i = 0;
  int j = 0;
  while (i < n2 && j < n - n2) {
    if (b[i].first <= c[j].first) {
      new_a[i + j] = b[i];
      ++i;
    } else {
      new_a[i + j] = c[j];
      ++j;
    }
  }

  while (i < n2) {
    new_a[i + j] = b[i];
    ++i;
  }

  while (j < n - n2) {
    new_a[i + j] = c[j];
    ++j;
  }
  return new_a;
}

int main() {
  int n;
  std::cin >> n;
  std::vector<std::pair<int, int>> lr(n);

  for (int i = 0; i < n; ++i) {
    std::cin >> lr[i].first >> lr[i].second;
  }
  lr = MergeSort(lr);

  std::vector<std::pair<int, int>> answers;
  int l = lr[0].first;
  int r = lr[0].second;

  for (int i = 1; i < n; ++i) {
    if (lr[i].first > r) {
      std::pair<int, int> cur;
      cur.first = l;
      cur.second = r;
      l = lr[i].first;
      r = lr[i].second;
      answers.push_back(cur);
    } else {
      if (r < lr[i].second) {
        r = lr[i].second;
      }
    }
  }
  std::pair<int, int> cur;
  cur.first = l;
  cur.second = r;
  answers.push_back(cur);
  std::cout << (int)answers.size() << '\n';
  for (int i = 0; i < (int)answers.size(); ++i) {
    std::cout << answers[i].first << ' ' << answers[i].second << '\n';
  }
}