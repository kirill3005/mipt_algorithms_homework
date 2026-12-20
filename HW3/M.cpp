#include <iostream>
#include <vector>

std::vector<long long> value;
std::vector<int> parent;
std::vector<int> child;
std::vector<int> sibling;
std::vector<int> degree;
std::vector<int> ids;
std::vector<int> pos;
std::vector<int> owner;

std::vector<std::vector<int>> roots;
std::vector<int> minimum;

bool Better(int a, int b) {
  if (value[a] != value[b]) {
    return (value[a] < value[b]);
  }
  return (ids[a] < ids[b]);
}

void Swap(int a, int b) {
  long long x = value[a];
  value[a] = value[b];
  value[b] = x;

  int j = ids[a];
  ids[a] = ids[b];
  ids[b] = j;

  pos[ids[a]] = a;
  pos[ids[b]] = b;
}

int Link(int a, int b) {
  if (Better(b, a)) {
    int t = a;
    a = b;
    b = t;
  }

  parent[b] = a;
  sibling[b] = child[a];
  child[a] = b;
  ++degree[a];

  return a;
}

void AddTree(int h, int t) {
  while (roots[h][degree[t]] != -1) {
    int j = roots[h][degree[t]];
    roots[h][degree[t]] = -1;
    t = Link(t, j);
  }

  roots[h][degree[t]] = t;
  parent[t] = -1;
  owner[t] = h;
}

void UpdateMin(int h) {
  minimum[h] = -1;

  for (int r : roots[h]) {
    if ((r != -1) && ((minimum[h] == -1) || Better(r, minimum[h]))) {
      minimum[h] = r;
    }
  }
}

void Merge(int a, int b) {
  if (a == b) {
    return;
  }

  for (int& root : roots[a]) {
    if (root != -1) {
      int r = root;
      root = -1;
      AddTree(b, r);
    }
  }

  minimum[a] = -1;
  UpdateMin(b);
}

int FindHeap(int i) {
  while (parent[i] != -1) {
    i = parent[i];
  }

  return owner[i];
}

void SiftUp(int i) {
  while ((parent[i] != -1) && Better(i, parent[i])) {
    int p = parent[i];
    Swap(i, p);
    i = p;
  }
}

int Remove(int i) {
  int r = pos[i];
  while (parent[r] != -1) {
    int p = parent[r];
    Swap(r, p);
    r = p;
  }

  int h = owner[r];
  roots[h][degree[r]] = -1;
  pos[i] = -1;

  int t = child[r];

  while (t != -1) {
    int next = sibling[t];
    parent[t] = -1;
    sibling[t] = -1;

    AddTree(h, t);
    t = next;
  }

  UpdateMin(h);
  return r;
}

void Change(int i, long long x) {
  int j = pos[i];
  int h = FindHeap(j);

  if (x <= value[j]) {
    value[j] = x;
    SiftUp(j);
  } else {
    int r = Remove(i);

    value[r] = x;
    parent[r] = -1;
    child[r] = -1;
    sibling[r] = -1;
    degree[r] = 0;
    pos[i] = r;

    AddTree(h, r);
  }

  UpdateMin(h);
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;

  int root_slots = 1;
  for (int remaining = q; remaining > 1; remaining /= 2) {
    ++root_slots;
  }

  roots.assign((n + 1), std::vector<int>(root_slots, -1));
  minimum.assign((n + 1), -1);
  pos.assign((q + 1), -1);

  int cnt = 0;

  for (int i = 0; i < q; ++i) {
    int type;
    std::cin >> type;

    if (type == 0) {
      int h;
      long long x;
      std::cin >> h >> x;

      ++cnt;
      int j = static_cast<int>(value.size());

      value.push_back(x);
      parent.push_back(-1);
      child.push_back(-1);
      sibling.push_back(-1);
      degree.push_back(0);
      ids.push_back(cnt);
      owner.push_back(h);

      pos[cnt] = j;
      AddTree(h, j);
      UpdateMin(h);
    } else if (type == 1) {
      int a;
      int b;
      std::cin >> a >> b;

      Merge(a, b);
    } else if (type == 2) {
      int id;
      std::cin >> id;

      if ((id >= 1) && (id <= cnt) && (pos[id] != -1)) {
        Remove(id);
      }
    } else if (type == 3) {
      int id;
      long long x;
      std::cin >> id >> x;

      Change(id, x);
    } else if (type == 4) {
      int h;
      std::cin >> h;

      std::cout << value[minimum[h]] << '\n';
    } else if (type == 5) {
      int h;
      std::cin >> h;

      Remove(ids[minimum[h]]);
    }
  }

  return 0;
}
