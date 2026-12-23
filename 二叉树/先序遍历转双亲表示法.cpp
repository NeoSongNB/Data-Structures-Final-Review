#include <iostream>
#include <string>
#include <queue>
#include <vector>
using namespace std;

struct Node
{
    char data;
    Node* left;
    Node* right;
};

// 1. 先序递归建树
Node* build(string& s, int& i)
{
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

// 2. 层序遍历，记录双亲下标
void bfs(Node* root)
{
    queue<Node*> q;
    vector<int> parent; // 存储各结点的双亲下标

    if (root != nullptr)
    {
        q.push(root);
        parent.push_back(-1); // 根结点没有双亲
    }

    int i = 0; // 当前结点的层序遍历下标

    while (!q.empty())
    {
        Node* p = q.front();
        q.pop();

        if (i > 0)
            cout << " ";
        cout << p->data;

        if (p->left)
        {
            q.push(p->left);
            parent.push_back(i);
        }

        if (p->right)
        {
            q.push(p->right);
            parent.push_back(i);
        }

        i++;
    }
    cout << endl;

    // 输出双亲下标
    for (int j = 0; j < parent.size(); j++)
    {
        if (j > 0)
            cout << " ";
        cout << parent[j];
    }
    cout << endl;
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
        bfs(root);
    }
    return 0;
}