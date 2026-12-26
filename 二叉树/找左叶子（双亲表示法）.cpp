#include <iostream>
#include <vector>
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

int main()
{
    int t;
    cin >> t;

    while(t--)
    {
        int n;
        cin >> n;

        vector<Node*> nodes(n); // 存储所有结点的指针

        // 创建所有结点
        for(int i = 0; i < n; i++)
        {
            char c;
            cin >> c;
            nodes[i] = new Node(c);
        }

        // 建立父子关系：只能给当前节点确定parent
        // 你不能同时确定 left and right 两个孩子的 parent
        for(int i = 0; i < n; i++)
        {
            int p; // 当前结点的父结点下标
            cin >> p;

            if(p == -1)
                continue;

            nodes[i]->parent = nodes[p];

            if(i % 2 == 1)
                nodes[p]->left = nodes[i];
            else
                nodes[p]->right = nodes[i];
        }

        // 查找所有左叶子
        for(int i = 1; i < n; i += 2)
        {
            Node* cur = nodes[i];

            if(cur->parent != nullptr &&
               cur->left == nullptr &&
               cur->right == nullptr)
            {
                cout << cur->data << " ";
            }
        }

        cout << endl;
    }
    return 0;
}