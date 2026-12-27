#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(nullptr), right(nullptr){}
};
// 插入建树法：自上而下去寻找位置插入，最终返回的时候一定是整棵树的根节点
Node* insert(Node* node, int x)
{
    if(node == nullptr)
    {
        Node* p = new Node(x);
        return p;
    }
    if(x < node->data)
        node->left = insert(node->left, x);
    else
        node->right = insert(node->right, x);
    return node;
}

void preorder(Node* root)
{
    if(root == nullptr)
        return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

int main()
{
    int n;
    while(cin >> n)
    {
        Node* root = nullptr;
        for(int i = 0;i < n;i++)
        {
            int x;
            cin >> x;
            root = insert(root, x);
        }
        preorder(root);
        cout << endl;
        int m;
        cin >> m;
        for(int i = 0;i < m;i++)
        {
            int x;
            cin >> x;
            root = insert(root, x);
            preorder(root);
            cout << endl; 
        }
    }
    return 0;
}