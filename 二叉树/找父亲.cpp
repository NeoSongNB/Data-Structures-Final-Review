#include <iostream>
#include <string>
using namespace std;

struct Node
{
    char data;
    Node* left;
    Node* right;
};

string leaves, parents;

Node* build(string& s, int& i)
{
    // 新增越界判断
    if (i >= s.size())
        return nullptr;

    char c = s[i++];
    if (c == '0')
        return nullptr;

    Node* p = new Node;
    p->data = c;
    p->left = build(s, i);
    p->right = build(s, i);
    return p;
}

void dfs(Node* node, char parent)
{
    if (node == nullptr)
        return;

    if (node->left == nullptr && node->right == nullptr)
    {
        leaves += node->data;
        parents += parent;
    }

    dfs(node->left, node->data);
    dfs(node->right, node->data);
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

        leaves.clear();
        parents.clear();

        dfs(root, '0');

        if (root == nullptr)
        {
            cout << "0 " << endl;
            cout << "0 " << endl;
            continue;
        }

        for (char c : leaves)
            cout << c << " ";
        cout << endl;

        for (char c : parents)
            cout << c << " ";
        cout << endl;
    }

    return 0;
}