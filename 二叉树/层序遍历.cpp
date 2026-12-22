#include <iostream>
#include <string>
#include <queue>
using namespace std;

struct Node
{
    char data;
    Node* left;
    Node* right;
};

Node* build(string& s, int& i)
{
    // 新增越界判断
    if (i >= s.size())
        return nullptr;

    char c = s[i++];
    if (c == '0')
        return nullptr;

    Node* p = new Node;
    p->data = c;        // 别忘记赋值
    p->left = build(s, i);
    p->right = build(s, i);

    return p;       // 记得返回根节点
}

// 层次遍历
void levelOrder(Node* root)
{
    if (root == nullptr)    // 不要忘记判空
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty())
    {
        Node* p = q.front();
        q.pop();

        cout << p->data;

        if (p->left)
            q.push(p->left);

        if (p->right)
            q.push(p->right);
    }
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

        levelOrder(root);
        cout << endl;
    }

    return 0;
}