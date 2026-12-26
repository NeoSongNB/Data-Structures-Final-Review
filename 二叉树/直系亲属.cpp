#include <iostream>
#include <string>
using namespace std;

struct Node
{
    char data;
    int id;
    Node *left;
    Node *right;
    Node *parent;
    Node *grandparent;
    // 构造函数
    Node(char ch = 0, int idx = -1) : data(ch), id(idx), left(nullptr), right(nullptr),
                                      parent(nullptr), grandparent(nullptr)
    {}
};

// 下标0~25分别存放'A' ~ 'Z'对应的唯一Node* 地址
// 因为输入是分散的，确保同一个字母在整张关系网中只有一个节点实体，否则会断链
Node *nodes[26];

// 根据字母 ch 获取/创建对应节点指针
Node *getNode(char ch)
{
    if (ch == '-')
        return nullptr;

    int idx = ch - 'A';
    if (nodes[idx] == nullptr)
        nodes[idx] = new Node(ch, idx);
    return nodes[idx];
}
// 建树：这题和以往的不同，这道题是（二叉树图）下面是parent，上面是kid
// 同时这道题，虽然是先序遍历，但不是一行给完整棵树的遍历
// 而是羊拉屎一样，每次只给一个节点和它的两个parent
// 所以递归的时候就不能直接递归调用build
// 只能一个节点一个节点地getNode()
// 同时保存他们的parent关系
Node *build(string &s, int &i)
{
    if (i >= s.size())
        return nullptr;
    char c = s[i++];
    if (c == '-')
        return nullptr;
    // 取出当前节点
    Node *root = getNode(c);

    // 处理左孩子的parent
    if (i < s.size())
    {
        root->left = getNode(s[i++]);
        if (root->left != nullptr)
            root->left->parent = root;
    }

    // 处理右孩子的parent
    if (i < s.size())
    {
        root->right = getNode(s[i++]);
        if (root->right != nullptr)
            root->right->parent = root;
    }

    // 维护grandparent指针
    // 这道题用不到，但值得记住
    if (root->parent != nullptr)
    {
        if (root->left != nullptr)
            root->left->grandparent = root->parent;
        if (root->right != nullptr)
            root->right->grandparent = root->parent;
    }
    return root;
}
// 查找 target 与 cur 相差层数
int findDepth(Node *root, char target, int depth)
{
    // 走到空指针
    if (root == nullptr)
        return -1;

    if (root->data == target)
        return depth;

    // 左
    int left = findDepth(root->left, target, depth + 1);
    if (left != -1)
        return left;

    return findDepth(root->right, target, depth + 1);
}

// diff：两个人的代数差 base：基础称谓 长辈为parent 晚辈为child
void printRelation(int diff, const string &base)
{
    if (diff == 1)
        cout << base << endl;
    else
    {
        for (int i = 0; i < diff - 2; i++)
        {
            cout << "great-";
        }
        cout << "grand" << base << endl;
    }
}

int main()
{
    int n, m; // n：关系数 m：数据询问行数

    while (cin >> n >> m && (n != 0 || m != 0))
    {
        // 每组数据开始之前，清空节点池，避免上组数据的干扰
        for (int i = 0; i < 26; i++)
        {
            nodes[i] = nullptr;
        }

        // 循环读入 n 条关系并建树
        for (int k = 0; k < n; k++)
        {
            string s;
            cin >> s;
            int idx = 0;
            build(s, idx);
        }

        // 处理 m 个询问
        for (int k = 0; k < m; k++)
        {
            string q;
            cin >> q;
            char x = q[0];
            char y = q[1];

            // 取出两人在节点池里的对应指针
            Node *nodeX = getNode(x);
            Node *nodeY = getNode(y);
            // 题目问：x 是 y 的什么（parent/child）
            
            // 情况1：从 nodeY 向下搜到 x，按规则输出 parent
            int d = findDepth(nodeY, x, 0);
            if (d > 0)
            {
                printRelation(d, "parent");
                continue;
            }

            // 情况2：从 nodeX 向下搜到 y，按规则输出 child
            d = findDepth(nodeX, y, 0);
            if (d > 0)
            {
                printRelation(d, "child");
                continue;
            }
            cout << "-" << endl;
        }
    }
    return 0;
}