#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* left;
    Node* right;
    Node(int x): data(x), left(nullptr), right(nullptr){}
};
// 本质：建树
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

void inorder(Node* node)
{
    if(node == nullptr)
        return;
    inorder(node->left);
    cout << node->data << " ";
    inorder(node->right);
}

// node：当前节点 x：要查找的节点值 cnt：查找次数
int searchBST(Node* node, int x, int cnt)
{
    if(node == nullptr)
        return -1;
    if(node->data == x)
        return cnt;
    return x < node->data ? 
            searchBST(node->left, x, cnt + 1) :
            searchBST(node->right, x, cnt + 1);
}
int main()
{
    int n;
    while(cin >> n)
    {
        // 插入、建树：共 n 个节点
        Node* root = nullptr;
        for(int i = 0;i < n;i++)
        {
            int x;
            cin >> x;
            root = insert(root, x);
        }

        // 输出建树后的中序遍历结果
        inorder(root);
        cout << endl;

        // m 次查找
        int m;
        cin >> m;
        for(int i = 0;i < m;i++)
        {
            int x;
            cin >> x;
            cout << searchBST(root, x, 1) << endl; 
        }
    }
    return 0;
}