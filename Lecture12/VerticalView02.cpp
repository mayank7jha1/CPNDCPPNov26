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

map<pair<int, int>, vector<int>> mp1;
vector<int> ans1;
void dfs02(TreeNode<int> *root, int col, int level,
           map<pair<int, int>, multiset<int>> &mp) {

  if (root == nullptr) {
    return;
  }

  // {} : Direct List Initialisation :
  // mp.insert({{col, level}, {root->val}});
  mp[{col, level}].insert(root->val);
  // mp1.insert({{col, level}, {root->val}});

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

  // map<col,level,value>mp
  map<pair<int, int>, multiset<int>> mp;

  dfs02(root, 0, 0, mp);

  for (map<pair<int, int>, multiset<int>>::iterator it = mp.begin();
       it != mp.end(); it++) {

    int CurrentCol = it->first.first;
    int CurrentLevel = it->first.second;

    for (auto x : it->second) {
      ans.push_back(x);
    }
  }

  for (map<pair<int, int>, vector<int>>::iterator it = mp1.begin();
       it != mp1.end(); it++) {

    int CurrentCol = it->first.first;
    int CurrentLevel = it->first.second;
    for (auto x : it->second) {
      ans1.push_back(x);
    }
  }

  return ans;
}

vector<int> VerticalView04(TreeNode<int> *root) {
  vector<int> ans;

  queue<pair<TreeNode<int> *, pair<int, int>>> q;
  map<int, map<int, multiset<int>>> mp;
  q.push({root, {0, 0}});
  while (!q.empty()) {
    auto f = q.front();
    q.pop();
    int CurrentCol = f.second.first;
    int CurrentLevel = f.second.second;
    TreeNode<int> *CurrentNode = f.first;

    mp[CurrentCol][CurrentLevel].insert(CurrentNode->val);

    // Insert the left child:
    if (CurrentNode->left != nullptr) {
      q.push({CurrentNode->left, {CurrentCol - 1, CurrentLevel + 1}});
    }

    // Insert the right child:
    if (CurrentNode->right != nullptr) {
      q.push({CurrentNode->right, {CurrentCol + 1, CurrentLevel + 1}});
    }
  }

  for (pair<int, map<int, multiset<int>>> x : mp) {
    int CurrentCol = x.first;
    for (pair<int, multiset<int>> y : x.second) {
      int CurrentLevel = y.first;
      for (int z : y.second) {
        ans.push_back(z);
      }
    }
  }

  return ans;
}

int main() {
  TreeNode<int> *root = BuildTree();
  bfs(root);

  vector<int> ans02 = VerticalView04(root);
  for (auto x : ans02) {
    cout << x << " ";
  }

  cout << endl << "------------------------------" << endl;

  return 0;
}

// Bfs
//  Dfs
//  Krushkal
//  Prims
//  Dijkstras
//  Bellman Ford
//  Floyd warshall
//  DSU
//  Kahn's Algo
//  Topological Sort dfs
//  Kosaraju : COnnected Components in an directed graph. Strongly Connected
//  Components
// Graph ----> reverse graph:
