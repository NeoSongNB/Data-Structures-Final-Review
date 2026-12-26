#include <iostream>
#include <vector>
using namespace std;

struct Node
{
    char data;
    int id;
    Node* parent;
    vector<Node*> kids;

    Node(char d, int i) : data(d), id(i), parent(nullptr){}
};

// 后根遍历
void postorder(Node* node)
{
    if(node == nullptr)
        return;

    for(Node* kid : node->kids)
        postorder(kid);

    cout << node->data;
}

int main()
{
    int n, r;
    cin >> n >> r; // 结点数量、根结点下标

    vector<Node*> nodes(n);

    // 提前创建所有结点
    for(int i = 0; i < n; i++)
        nodes[i] = new Node(' ', i);

    // 读取结点数据，建立父子关系
    for(int i = 0; i < n; i++)
    {
        cin >> nodes[i]->data;

        int k; // 孩子结点下标
        while(cin >> k && k != -1)
        {
            nodes[i]->kids.push_back(nodes[k]);
            nodes[k]->parent = nodes[i];
        }
    }

    Node* root = nodes[r];

    postorder(root);
    cout << endl;

    return 0;
}