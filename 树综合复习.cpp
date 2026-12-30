#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <queue>
using namespace std;

// Node：结点结构；data：结点值；left、right：左右孩子指针
// s：含空标记0的序列；i：下标（build2/3必须引用）
struct Node
{
    char data;
    Node* left;
    Node* right;
    Node(char x) : data(x), left(nullptr), right(nullptr){}
};

// 1. 数组存储：根下标0，孩子位置固定
Node* build1(string& s, int i)
{
    if(i >= s.size() || s[i] == '0') return nullptr;
    Node* p = new Node(s[i]);
    p->left = build1(s, 2 * i + 1);
    p->right = build1(s, 2 * i + 2);
    return p;
}
// 初次调用：build1(s, 0)

// 2. 先序：从前向后读
Node* build2(string& s, int& i)
{
    if(i >= s.size()) return nullptr;
    char c = s[i++];
    if(c == '0') return nullptr;
    Node* p = new Node(c);
    p->left = build2(s, i);
    p->right = build2(s, i);
    return p;
}
// 初次调用：int i=0; build2(s,i);

// 3. 后序：从后向前读
Node* build3(string& s, int& i)
{
    if(i < 0) return nullptr;
    char c = s[i--];
    if(c == '0') return nullptr;
    Node* p = new Node(c);
    p->right = build3(s, i); // 反向读取后序，必须先建右子树
    p->left = build3(s, i);
    return p;
}
// 初次调用：int i=(int)s.size()-1; build3(s,i);



// s：先序或后序序列；i：当前读取位置（引用）
// l、r：当前子树在中序中的闭区间；mp：结点值->中序下标
// c：根结点数据；p：新根结点；mid：根在中序的位置
map<char, int> mp;
// 初始化：for(int i=0;i<n;i++) mp[in[i]]=i;

Node* build(string& s, int& i, int l, int r)
{
    if(l > r) return nullptr;
    char c = s[i++];
    Node* p = new Node(c);
    int mid = mp[c];
    p->left = build(s, i, l, mid - 1);
    p->right = build(s, i, mid + 1, r);
    return p;
}
// 初次调用：i=0; build(pre,i,0,n-1);

// 后序+中序（同一思路的补充模板）
Node* buildPost(string& s, int& i, int l, int r)
{
    if(l > r) return nullptr;
    char c = s[i--];
    Node* p = new Node(c);
    int mid = mp[c];
    p->right = buildPost(s, i, mid + 1, r);
    p->left = buildPost(s, i, l, mid - 1);
    return p;
}
// 初次调用：i=n-1; buildPost(post,i,0,n-1);

// root：根结点；q：待访问结点队列；p：当前结点
void levelOrder(Node* root)
{
    if(root == nullptr) return;
    queue<Node*> q;
    q.push(root);
    while(!q.empty())
    {
        Node* p = q.front(); q.pop();
        cout << p->data << " ";
        if(p->left) q.push(p->left);
        if(p->right) q.push(p->right);
    }
}
// cur、nxt：当前层、下一层；cnt、k：对应结点数
void levelOrderArray(Node* root)
{
    if(root == nullptr) return;
    Node* cur[1000]; Node* nxt[1000];
    int cnt = 1;
    cur[0] = root;
    while(cnt != 0)
    {
        int k = 0; // 每层重新计数，数组容量须足够
        for(int i = 0; i < cnt; i++)
        {
            Node* p = cur[i];
            cout << p->data << " ";
            if(p->left) nxt[k++] = p->left;
            if(p->right) nxt[k++] = p->right;
        }
        for(int i = 0; i < k; i++) cur[i] = nxt[i];
        cnt = k;
    }
}

// 数组转先序
// a：数组存储的二叉树，下标1~n，0表示空结点
// i：当前结点下标
void dfs(vector<int>& a, int i)
{
    if(i >= a.size() || a[i] == 0) return; // 必须先判越界
    cout << a[i] << " ";
    dfs(a, 2 * i);      // 下标从1开始的左孩子， 从 0开始就2*i+1 
    dfs(a, 2 * i + 1);
}
// 初始调用：dfs(a,1)

// 双亲表示法转孩子链表
// data：结点值；id：结点编号；parent：父结点；kids：孩子指针序列
// nodes：全部结点指针；n：结点数；root：根；p：父下标
struct TreeNode
{
    char data;
    int id;
    TreeNode* parent;
    vector<TreeNode*> kids;
    TreeNode(char d,int i):data(d),id(i),parent(nullptr){}
};
void preorder(TreeNode* node)
{
    if(!node) return;
    cout << node->data;
    for(TreeNode* kid : node->kids) preorder(kid);
}
// 先创建nodes[0]~nodes[n-1]，再读取每个结点的父下标
TreeNode* root = nullptr;
for(int i = 0; i < n; i++)
{
    int p; cin >> p;
    if(p == -1) { root = nodes[i]; continue; }
    nodes[i]->parent = nodes[p];
    nodes[p]->kids.push_back(nodes[i]); // 在父结点孩子序列中增加自己
}