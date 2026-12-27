// 平衡因子 = 左子树高度 - 右子树高度
#include <iostream>
#include <string>
using namespace std;
struct Node
{
    char data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(nullptr), right(nullptr){}
};

// 数组存储 / 层序遍历建树
Node* build(string& s, int i)
{
    if(i >= s.size() || s[i] == '0')
        return nullptr;
    Node* p = new Node(s[i]);
    p->left = build(s, 2 * i + 1);
    p->right = build(s, 2 * i + 2);
    return p;
}
// 计算平衡因子
int postorder(Node* node)
{
    if(node == nullptr) // 返回空树的高度
        return 0;
    int left = postorder(node->left);
    int right = postorder(node->right);
    cout << node->data << " " << left - right << endl;
    return max(left, right) + 1;
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        int n;
        string s;
        cin >> n >> s;
        Node* root = build(s, 0);
        postorder(root);
    }
    return 0;
}

// 使用char数组的写法
/*

#include <iostream>
#include <algorithm>
using namespace std;

int n;           // 数组元素个数
char s[100005];  // 预分配字符数组

struct Node
{
    char data;
    Node* left;
    Node* right;
    Node(char x) : data(x), left(nullptr), right(nullptr){}
};

// i：当前结点在数组中的下标
Node* build(int i)
{
    if(i >= n || s[i] == '0')
        return nullptr;

    Node* p = new Node(s[i]);
    p->left = build(2 * i + 1);
    p->right = build(2 * i + 2);

    return p;
}

// 后序遍历，返回子树高度
int dfs(Node* node)
{
    if(node == nullptr)
        return 0;

    int left = dfs(node->left);    // 左子树高度
    int right = dfs(node->right);  // 右子树高度

    cout << node->data << " " << left - right << endl;

    return max(left, right) + 1;
}

int main()
{
    int t;
    cin >> t;

    while(t--)
    {
        cin >> n;

        for(int i = 0; i < n; i++)
            cin >> s[i];

        Node* root = build(0);
        dfs(root);
    }

    return 0;
}
    
*/