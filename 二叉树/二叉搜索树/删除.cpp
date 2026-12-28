#include <iostream>
using namespace std;
struct Node
{
    int data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(nullptr), right(nullptr){}
};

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

// p：当前子树的根节点 x：待删除的数据
Node* remove(Node* p, int x)
{
    // 没有找到待删除节点
    if(p == nullptr)
        return nullptr;
    
    if(x < p->data)
        p->left = remove(p->left, x);
    else if(x > p->data)
        p->right = remove(p->right, x);
    else    // 找到了待删除节点
    {
        // 没有左/右孩子的情况：就相当于直接平移整棵子树上去，不会影响到顺序的 、
        // 同样的，如果同时拥有左右孩子，就必须要按照顺序，去找到右子树的最小值

        // 没有左孩子：右孩子接替p的位置
        if(p->left == nullptr)
        {
            Node* q = p->right;
            return q;
        }

        // 没有右孩子：左孩子接替返回
        if(p->right == nullptr)
        {
            Node* q = p->left;
            return q;
        }

        // 同时拥有左右孩子
        Node* q = p->right; // 寻找右子树的最小节点，接替当前要被删除的p
        while(q->left != nullptr)
            q = q->left;
        p->data = q->data;  // 直接覆盖数据
        p->right = remove(p->right, q->data);   // 因为数据覆盖已经实现了q替代p的目的，接下来就要删除这个在右子树重复的q
    }
    return p;
}

void inorder(Node* node)
{
    if(node == nullptr)
        return;
    inorder(node->left);
    cout << node->data << " ";
    inorder(node->right);
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        Node* root = nullptr;
        int n;  // n：节点个数
        cin >> n;
        for(int i = 0;i < n;i++)
        {
            int x;
            cin >> x;
            root = insert(root, x);
        }
        inorder(root);  // 我这个递归只是去遍历、搜索，并没有做任何的修改操作，所以root自然没有变化
        cout << endl;

        int m; // 删除节点个数
        cin >> m;
        while(m--)
        {
            int x;
            cin >> x;
            root = remove(root, x);
            inorder(root);
            cout << endl;
        }
    }
    return 0;
}