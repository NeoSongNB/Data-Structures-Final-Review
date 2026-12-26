#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

struct Node
{
    char data;
    int id;        // 层序遍历下标
    Node* left;
    Node* right;
    Node* parent;

    Node(char d) : data(d), left(nullptr),
        right(nullptr), parent(nullptr){}
};

Node* build(string& s, int& i)
{
    if(i >= s.size())
        return nullptr;

    char c = s[i++];
    if(c == '#')
        return nullptr;

    Node* p = new Node(c);
    p->left = build(s, i);
    p->right = build(s, i);

    // 建立父结点指针
    if(p->left)
        p->left->parent = p;
    if(p->right)
        p->right->parent = p;

    return p;
}

// order：按照层序遍历顺序存储结点
void levelOrder(Node* root, vector<Node*>& order)
{
    if(root == nullptr)
        return;

    queue<Node*> q;
    q.push(root);

    while(!q.empty())
    {
        Node* cur = q.front();
        q.pop();

        cur->id = order.size();
        order.push_back(cur);

        if(cur->left)
            q.push(cur->left);
        if(cur->right)
            q.push(cur->right);
    }
}

int main()
{
    int t;
    cin >> t;

    while(t--)
    {
        string s;
        cin >> s;

        int i = 0;
        Node* root = build(s, i);

        vector<Node*> order; // 层序遍历结果
        levelOrder(root, order);

        // 输出所有结点的数据
        for(int i = 0; i < order.size(); i++)
        {
            if(i > 0)
                cout << " ";
            cout << order[i]->data;
        }
        cout << endl;

        // 输出所有结点的父结点下标
        for(int i = 0; i < order.size(); i++)
        {
            if(i > 0)
                cout << " ";

            if(order[i]->parent == nullptr)
                cout << -1;
            else
                cout << order[i]->parent->id;
        }
        cout << endl;
    }

    return 0;
}