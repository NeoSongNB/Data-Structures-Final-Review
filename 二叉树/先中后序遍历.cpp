/*
遍历方式	访问顺序	
先序遍历	根 → 左 → 右	
中序遍历	左 → 根 → 右	
后序遍历	左 → 右 → 根
看根的位置决定遍历顺序	
*/
#include <iostream>
#include <string>
using namespace std;

struct Node
{
    char data;
    Node* left;
    Node* right;
};

// 先序递归建树
Node* build(string& s, int& i)
{
    // 新增越界判断
    if (i >= s.size())
        return nullptr;

    char c = s[i++];
    if (c == '#')
        return nullptr;

    Node* p = new Node;
    p->data = c;
    p->left = build(s, i);
    p->right = build(s, i);

    return p;
}

// 先序遍历
void preOrder(Node* p)
{
    if (p == nullptr)
        return;

    cout << p->data;
    preOrder(p->left);
    preOrder(p->right);
}

// 中序遍历
void inOrder(Node* p)
{
    if (p == nullptr)
        return;

    inOrder(p->left);
    cout << p->data;
    inOrder(p->right);
}

// 后序遍历
void postOrder(Node* p)
{
    if (p == nullptr)
        return;

    postOrder(p->left);
    postOrder(p->right);
    cout << p->data;
}

int main()
{
    int t;
    cin >> t;

    while (t--)
    {
        string s;
        cin >> s;

        int i = 0;
        Node* root = build(s, i);

        preOrder(root);
        cout << endl;

        inOrder(root);
        cout << endl;

        postOrder(root);
        cout << endl;
    }

    return 0;
}