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

void dfs(TreeNode<int> *root, int col, int level,
         multimap<pair<int, int>, int> &mmap) {
  if (root == nullptr) {
    return;
  }

  mmap.insert({{col, level}, root->val});
  dfs(root->left, col - 1, level + 1, mmap);
  dfs(root->right, col + 1, level + 1, mmap);

  return;
}

vector<int> TopViewColumnAndLevelSorted(TreeNode<int> *root) {
  vector<int> ans;
  if (root == nullptr) {
    return ans;
  }

  multimap<pair<int, int>, int> mmap;
  dfs(root, 0, 0, mmap);

  int TopValueOfCol = INT_MIN;
  for (multimap<pair<int, int>, int>::iterator it = mmap.begin();
       it != mmap.end(); it++) {

    int CurrentCol = (*it).first.first;
    int CurrentLevel = it->first.second;
    int CurrentVal = it->second;

    // How do we know that i have already printed the first node of the current
    // col:

    if (TopValueOfCol != CurrentCol) {
      ans.push_back(CurrentVal);
      TopValueOfCol = CurrentCol;
    }
  }

  return ans;
}

vector<int> BottomViewColumnAndLevelSorted(TreeNode<int> *root) {
  vector<int> ans;
  if (root == nullptr) {
    return ans;
  }

  multimap<pair<int, int>, int> mmap;
  dfs(root, 0, 0, mmap);
  map<int, int> mp;

  for (multimap<pair<int, int>, int>::iterator it = mmap.begin();
       it != mmap.end(); it++) {

    int CurrentCol = (*it).first.first;
    int CurrentLevel = it->first.second;
    int CurrentVal = it->second;

    mp[CurrentCol] = CurrentVal; // Update
  }

  for (pair<int, int> x : mp) {
    ans.push_back(x.second);
  }

  return ans;
}

// This is column and Level Wise sorted.
vector<int> VerticalView(TreeNode<int> *root) {
  vector<int> ans;
  if (root == nullptr) {
    return ans;
  }

  multimap<pair<int, int>, int> mmap;
  dfs(root, 0, 0, mmap);

  for (multimap<pair<int, int>, int>::iterator it = mmap.begin();
       it != mmap.end(); it++) {

    int CurrentCol = (*it).first.first;
    int CurrentLevel = it->first.second;
    int CurrentVal = it->second;

    ans.push_back(CurrentVal);
  }

  return ans;
}

void dfs02(TreeNode<int> *root, int col, int level,
           multimap<pair<int, int>, multiset<int>> &mmap) {

  if (root == nullptr) {
    return;
  }

  // {} : Direct List Initialisation :
  mmap.insert({{col, level}, {root->val}});

  dfs02(root->left, col - 1, level + 1, mmap);
  dfs02(root->right, col + 1, level + 1, mmap);

  return;
}

// This is column and Level and Value Wise sorted.
vector<int> VerticalView02(TreeNode<int> *root) {
  vector<int> ans;
  if (root == nullptr) {
    return ans;
  }

  multimap<pair<int, int>, multiset<int>> mmap;
  dfs02(root, 0, 0, mmap);

  for (multimap<pair<int, int>, multiset<int>>::iterator it = mmap.begin();
       it != mmap.end(); it++) {

    int CurrentCol = it->first.first;
    int CurrentLevel = it->first.second;

    cout << CurrentCol << " " << CurrentLevel << " ";
    for (auto x : it->second) {
      ans.push_back(x);
      cout << x << endl;
    }
  }
  return ans;
}

int main() {
  TreeNode<int> *root = BuildTree();
  bfs(root);
  //
  //   vector<int> TopView = TopViewColumnAndLevelSorted(root);
  //   for (auto x : TopView) {
  //     cout << x << " ";
  //   }
  //   cout << endl << "------------------------------" << endl;
  //   vector<int> BottomView = BottomViewColumnAndLevelSorted(root);
  //   for (auto x : BottomView) {
  //     cout << x << " ";
  //   }
  //   cout << endl << "------------------------------" << endl;
  //   vector<int> ans = VerticalView(root);
  //   for (auto x : ans) {
  //     cout << x << " ";
  //   }
  //   cout << endl << "------------------------------" << endl;
  vector<int> ans02 = VerticalView02(root);
  for (auto x : ans02) {
    cout << x << " ";
  }
  cout << endl << "------------------------------" << endl;

  return 0;
}
