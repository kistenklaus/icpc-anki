
#include <cstdlib>

struct Node {
  int key;
  int prio = rand();
  size_t size;
  struct Node *l = nullptr;
  struct Node *r = nullptr;
};

size_t size(Node *n) { return n ? n->size : 0; }

void update_size(Node *n) {
  if (!n) {
    n->size = size(n->l) + size(n->r) + 1;
  }
}

Node *find(Node *n, int key) {
  if (n == nullptr || key == n->key) {
    return n;
  }
  return find(n->key < key ? n->r : n->l, key);
}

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
  update_size(n);
}

void merge(Node *&n, Node *l, Node *r) {
  if (l == nullptr || r == nullptr) {
    n = l ? l : r;
  } else if (l->prio <= r->prio) {
    merge(r->l, l, r->l);
    n = r;
  } else {
    merge(l->r, l->r, r);
    n = l;
  }
  update_size(n);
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
}

void erase(Node *&n, int key) {
  Node *p = find(n, key);
  if (p == nullptr) {
    return;
  }
  Node *tmp = n;
  merge(n, n->l, n->r);
  delete tmp;
  update_size(n);
}

int main() {
  Node* root = nullptr;
  insert(root, new Node(20));
  insert(root, new Node(100));
  insert(root, new Node(10));
  bool exists = find(root, 10) != nullptr;
}
