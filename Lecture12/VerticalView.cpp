#include <climits>
#include <cstring>
#include <iostream>
#include <map>
#include <queue>
#include <set>

using namespace std;

template <typename T> class TreeNode {
public:
  T val;
  TreeNode *left;
  TreeNode *right;

  TreeNode(T val) {
    this->val = val;
    left = nullptr;
    right = nullptr;
  }
};

// Preorder Traversal + Nullptr = -1;
TreeNode<int> *BuildTree() {
  int x;
  cin >> x;
  if (x == -1) {
    return nullptr;
  }

  TreeNode<int> *r = new TreeNode<int>(x);
  r->left = BuildTree();
  r->right = BuildTree();
  return r;
}

void bfs(TreeNode<int> *root) {
  queue<TreeNode<int> *> q;
  q.push(root);
  q.push(nullptr);

  while (!q.empty()) {
    TreeNode<int> *f = q.front();
    q.pop();
    if (f == nullptr) {
      if (!q.empty()) {
        q.push(nullptr);
      }
      cout << endl;
    } else {
      cout << f->val << " ";
      if (f->left != nullptr) {
        q.push(f->left);
      }
      if (f->right != nullptr) {
        q.push(f->right);
      }
    }
  }
  cout << endl << "------------------------------" << endl;
}

void dfs02(TreeNode<int> *root, int col, int level,
           map<int, map<int, multiset<int>>> &mp) {

  if (root == nullptr) {
    return;
  }

  // {} : Direct List Initialisation :
  mp[col][level].insert(root->val);

  dfs02(root->left, col - 1, level + 1, mp);
  dfs02(root->right, col + 1, level + 1, mp);

  return;
}

// This is column and Level and Value Wise sorted.
vector<int> VerticalView02(TreeNode<int> *root) {
  vector<int> ans;
  if (root == nullptr) {
    return ans;
  }

  map<int, map<int, multiset<int>>> mmap;
  // map<int, map<int, vector<int>>> mp2;
  // sort the vector:
  
  dfs02(root, 0, 0, mmap);

  for (map<int, map<int, multiset<int>>>::iterator it = mmap.begin();
       it != mmap.end(); it++) {

    int CurrentCol = it->first; // Current Col :

    for (auto x : it->second) {
      int level = x.first;
      for (auto y : x.second) {
        ans.push_back(y);
      }
    }
  }

  return ans;
}

int main() {
  TreeNode<int> *root = BuildTree();
  bfs(root);

  vector<int> ans02 = VerticalView02(root);
  for (auto x : ans02) {
    cout << x << " ";
  }
  cout << endl << "------------------------------" << endl;

  return 0;
}
