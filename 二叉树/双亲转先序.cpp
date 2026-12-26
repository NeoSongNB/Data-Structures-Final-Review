#include <iostream>
#include <vector>
using namespace std;

struct Node
{
    char data;
    int id;
    Node* parent;
    vector<Node*> kids; // 所有孩子结点

    Node(char d, int i) : data(d), id(i), parent(nullptr){}
};

// 先根遍历
void preorder(Node* node)
{
    if(node == nullptr)
        return;

    cout << node->data;

    for(Node* kid : node->kids)
        preorder(kid);
}

int main()
{
    int t;
    cin >> t;

    while(t--)
    {
        int n;
        cin >> n;

        vector<Node*> nodes(n);
        Node* root = nullptr;

        // 创建所有结点
        for(int i = 0; i < n; i++)
        {
            char c;
            cin >> c;
            nodes[i] = new Node(c, i);
        }

        // 建立父子关系
        for(int i = 0; i < n; i++)
        {
            int p; // 当前结点的父结点下标
            cin >> p;

            if(p == -1)
            {
                root = nodes[i];
                continue;
            }

            nodes[i]->parent = nodes[p];
            nodes[p]->kids.push_back(nodes[i]);
        }

        preorder(root);
        cout << endl;
    }

    return 0;
}