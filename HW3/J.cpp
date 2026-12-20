#include <iostream>
#include <string>
#include <vector>

std::vector<long long> heap;
std::vector<int> ids;
std::vector<int> pos;

void Swap(int i, int j) {
  long long temp = heap[i];
  heap[i] = heap[j];
  heap[j] = temp;

  int temp_id = ids[i];
  ids[i] = ids[j];
  ids[j] = temp_id;

  pos[ids[i]] = i;
  pos[ids[j]] = j;
}

void SiftUp(int i) {
  while (i > 0) {
    int p = ((i - 1) / 2);

    if (heap[p] <= heap[i]) {
      break;
    }

    Swap(i, p);
    i = p;
  }
}

void SiftDown(int i) {
  int n = static_cast<int>(heap.size());

  while (true) {
    int l = ((2 * i) + 1);
    int r = ((2 * i) + 2);
    int mn = i;

    if ((l < n) && (heap[l] < heap[mn])) {
      mn = l;
    }
    if ((r < n) && (heap[r] < heap[mn])) {
      mn = r;
    }

    if (mn == i) {
      break;
    }

    Swap(i, mn);
    i = mn;
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;

  pos.resize((q + 1));

  for (int i = 1; i <= q; ++i) {
    std::string s;
    std::cin >> s;

    if (s == "insert") {
      long long x;
      std::cin >> x;

      int j = static_cast<int>(heap.size());
      heap.push_back(x);
      ids.push_back(i);
      pos[i] = j;

      SiftUp(j);
    } else if (s == "getMin") {
      std::cout << heap[0] << '\n';
    } else if (s == "extractMin") {
      int j = (static_cast<int>(heap.size()) - 1);
      Swap(0, j);

      heap.pop_back();
      ids.pop_back();

      if (!heap.empty()) {
        SiftDown(0);
      }
    } else if (s == "decreaseKey") {
      int j;
      long long delta;
      std::cin >> j >> delta;

      int k = pos[j];
      heap[k] = (heap[k] - delta);
      SiftUp(k);
    }
  }

  return 0;
}
