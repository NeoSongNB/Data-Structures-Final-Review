#include <iostream>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

struct Node
{
    char data;
    Node* left;
    Node* right;
    Node* parent;

    Node(char d) : data(d), left(nullptr),
        right(nullptr), parent(nullptr){}
};

map<char, int> mp; // 结点数据 -> 中序遍历下标

// s：先序遍历序列
// i：先序遍历当前下标
// l、r：当前子树在中序遍历中的左右边界
Node* build(string& s, int& i, int l, int r)
{
    if(l > r)
        return nullptr;

    char c = s[i++];
    Node* p = new Node(c);

    int mid = mp[c];    // 根结点在中序遍历中的下标

    p->left = build(s, i, l, mid - 1);
    p->right = build(s, i, mid + 1, r);

    return p;
}

// 计算二叉树高度
int height(Node* root)
{
    if(root == nullptr)
        return 0;

    return max(height(root->left), height(root->right)) + 1;
}

int main()
{
    int n;
    cin >> n;

    string pre, in; // 先序、中序遍历序列
    cin >> pre >> in;

    for(int i = 0; i < n; i++)
        mp[in[i]] = i;

    int i = 0;
    Node* root = build(pre, i, 0, n - 1);

    cout << height(root) << endl;

    return 0;
}