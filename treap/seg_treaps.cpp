#include <algorithm>
#include <cstdlib>

struct Node {
  int key;
  // aggregates
  size_t size = 1;
  int sum = key; // only really works with non-negative keys
                 // otherwise the prefix sum is not monotone!
  int prio = rand();
  struct Node *l = nullptr;
  struct Node *r = nullptr;
};

size_t size(Node *n) { return n ? n->size : 0; }

int sum(Node *n) { return n ? n->sum : 0; }

// Universal
void update(Node *n) {
  if (n) {
    n->sum = sum(n->l) + sum(n->r) + n->key;
    n->size = size(n->l) + size(n->r) + 1;
  }
}

// Requires BST-Invariant
Node *find(Node *n, int key) {
  if (n == nullptr || key == n->key) {
    return n;
  }
  return find(n->key < key ? n->r : n->l, key);
}

// Requires BST-Invariant
void split_key(Node *n, Node *&l, Node *&r, int key) {
  if (n == nullptr) {
    l = r = n;
  } else if (n->key <= key) {
    split_key(n->r, n->r, r, key);
    l = n;
  } else {
    split_key(n->l, l, n->l, key);
    r = n;
  }
  update(n);
}

void split_size(Node *n, Node *&l, Node *&r, size_t x) {
  if (n == nullptr) {
    l = r = nullptr;
    return;
  }
  size_t ix = size(n->l) + 1;
  if (ix <= x) {
    split_size(n->r, n->r, r, x - ix);
    l = n;
  } else {
    split_size(n->l, l, n->l, x);
    r = n;
  }
  update(n);
}

void split_sum(Node *n, Node *&l, Node *&r, int s) {
  if (n == nullptr) {
    l = r = nullptr;
    return;
  }
  int sx = sum(n->l) + n->key;
  if (sx <= s) {
    split_sum(n->r, n->r, r, s - sx);
    l = n;
  } else {
    split_sum(n->l, l, n->l, s);
    r = n;
  }
  update(n);
}

// Universal
Node *merge(Node *a, Node *b) {
  if (!a) {
    return b;
  }
  if (!b) {
    return a;
  }
  if (a->prio > b->prio) {
    a->r = merge(a->r, b);
    update(a);
    return a;
  } else {
    b->l = merge(a, b->l);
    update(b);
    return b;
  }
}

void insert(Node *&n, Node *it) {
  if (n == nullptr) {
    n = it;
  } else if (n->prio <= it->prio) {
    split_key(n, it->l, it->r, it->key);
    n = it;
  } else {
    insert(n->key <= it->key ? n->r : n->l, it);
  }
  update(n);
}

void erase(Node *&n, int key) {
  if (!n)
    return;
  if (n->key == key) {
    Node *tmp = n;
    n = merge(n->l, n->r);
    delete tmp;
  } else if (key < n->key) {
    erase(n->l, key);
  } else {
    erase(n->r, key);
  }
  update(n);
}


// Breaks BST-Invariant
void insert_at(Node *&root, size_t pos, Node *it) {
  size_t n = size(root);
  pos = std::min(pos, n);
  Node *a, *b;
  split_size(root, a, b, pos);
  root = merge(merge(a, it), b);
}

void erase_at(Node *&root, size_t pos) {
  if (pos >= size(root))
    return;
  Node *a, *b, *mid, *c;
  split_size(root, a, b, pos);
  split_size(b, mid, c, 1);
  delete mid;
  root = merge(a, c);
}

int main() {
  Node *root = nullptr;
  insert(root, new Node(20));
  insert(root, new Node(100));
  insert(root, new Node(-10));
  bool exists = find(root, 10) != nullptr;
  size_t sz = size(root);
  int s = sum(root);
}
