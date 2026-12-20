#include <iostream>
#include <vector>

void Balance(std::vector<int>& left_front, std::vector<int>& left_back,
             std::vector<int>& right_front, std::vector<int>& right_back) {
  if (right_front.empty()) {
    while (!right_back.empty()) {
      int value = right_back.back();
      right_back.pop_back();
      right_front.push_back(value);
    }
  }

  if (left_front.size() + left_back.size() <
      right_front.size() + right_back.size()) {
    int value = right_front.back();
    right_front.pop_back();
    left_back.push_back(value);
  }
  if (left_front.empty()) {
    while (!left_back.empty()) {
      int value = left_back.back();
      left_back.pop_back();
      left_front.push_back(value);
    }
  }
}

int main() {
  int n;
  std::cin >> n;
  std::vector<int> left_front;
  std::vector<int> left_back;
  std::vector<int> right_front;
  std::vector<int> right_back;

  char type;
  int q;
  for (int i = 0; i < n; ++i) {
    std::cin >> type;
    if (type == '*') {
      std::cin >> q;
      if (left_front.size() + left_back.size() >
          right_front.size() + right_back.size()) {
        right_front.push_back(q);
      } else {
        left_back.push_back(q);
      }
      Balance(left_front, left_back, right_front, right_back);
    } else if (type == '+') {
      std::cin >> q;
      right_back.push_back(q);

      Balance(left_front, left_back, right_front, right_back);
    } else {
      q = left_front.back();
      std::cout << q << '\n';
      left_front.pop_back();

      Balance(left_front, left_back, right_front, right_back);
    }
  }
}
