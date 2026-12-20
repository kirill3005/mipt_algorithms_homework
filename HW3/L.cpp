#include <iostream>
#include <vector>

constexpr int kClearCommand = 6;
constexpr int kLastGrandchildOffset = 6;

std::vector<long long> heap;

void Swap(int a, int b) {
  long long temp = heap[a];
  heap[a] = heap[b];
  heap[b] = temp;
}

bool IsMinLevel(int index) {
  int depth = 0;

  while (index > 0) {
    index = ((index - 1) / 2);
    ++depth;
  }

  return ((depth % 2) == 0);
}

bool Better(bool is_min, long long a, long long b) {
  if (is_min) {
    return (a < b);
  }
  return (a > b);
}

void SiftUpLevel(int i, bool is_min) {
  while (i >= 3) {
    int p = ((i - 1) / 2);
    int grandparent = ((p - 1) / 2);

    if (!Better(is_min, heap[i], heap[grandparent])) {
      break;
    }

    Swap(i, grandparent);
    i = grandparent;
  }
}

void SiftUp(int index) {
  if (index == 0) {
    return;
  }

  int parent = ((index - 1) / 2);
  bool is_min = IsMinLevel(index);

  if (Better(!is_min, heap[index], heap[parent])) {
    Swap(index, parent);
    SiftUpLevel(parent, !is_min);
  } else {
    SiftUpLevel(index, is_min);
  }
}

void SiftDown(int i, bool is_min) {
  int n = static_cast<int>(heap.size());

  while (true) {
    int best = i;

    for (int k = 1; k <= 2; ++k) {
      int child = ((2 * i) + k);

      if ((child < n) && Better(is_min, heap[child], heap[best])) {
        best = child;
      }
    }

    for (int k = 3; k <= kLastGrandchildOffset; ++k) {
      int j = ((4 * i) + k);

      if ((j < n) && Better(is_min, heap[j], heap[best])) {
        best = j;
      }
    }

    if (best == i) {
      break;
    }

    if (best >= ((4 * i) + 3)) {
      Swap(i, best);

      int parent = ((best - 1) / 2);

      if (Better(!is_min, heap[best], heap[parent])) {
        Swap(best, parent);
      }

      i = best;
    } else {
      Swap(i, best);
      break;
    }
  }
}

int MaxIndex() {
  int n = static_cast<int>(heap.size());

  if (n == 1) {
    return 0;
  }
  if ((n == 2) || (heap[1] >= heap[2])) {
    return 1;
  }
  return 2;
}

void Erase(int index) {
  heap[index] = heap.back();
  heap.pop_back();

  if (index < static_cast<int>(heap.size())) {
    SiftDown(index, IsMinLevel(index));
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;

  for (int i = 0; i < q; ++i) {
    int type;
    std::cin >> type;

    if (type == 0) {
      long long value;
      std::cin >> value;

      heap.push_back(value);
      SiftUp((static_cast<int>(heap.size()) - 1));

      std::cout << "ok\n";
    } else if ((type == 1) || (type == 3)) {
      if (heap.empty()) {
        std::cout << "error\n";
      } else {
        int index = (type == 1 ? 0 : MaxIndex());

        std::cout << heap[index] << '\n';
        Erase(index);
      }
    } else if ((type == 2) || (type == 4)) {
      if (heap.empty()) {
        std::cout << "error\n";
      } else {
        int j = (type == 2 ? 0 : MaxIndex());
        std::cout << heap[j] << '\n';
      }
    } else if (type == 5) {
      std::cout << heap.size() << '\n';
    } else if (type == kClearCommand) {
      heap.clear();
      std::cout << "ok\n";
    }
  }

  return 0;
}
