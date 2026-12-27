/*
    建树代码模板一共三种：
    - 数组存储/层序遍历
    - 先序遍历 ++
    - 后序遍历 --
*/

#include <iostream>
#include <string>
using namespace std;
struct Node
{
    char data;    // 结点值
    Node* left;   // 左孩子
    Node* right;  // 右孩子

    Node(char x) : data(x), left(nullptr), right(nullptr){}
};

// 数组存储遍历结果（层序遍历）的建树代码
// s：数组存储序列，i：当前结点下标
Node* build1(string& s, int i)
{
    if(i >= s.size() || s[i] == '0')
        return nullptr;

    Node* p = new Node(s[i]);
    p->left = build1(s, 2 * i + 1);
    p->right = build1(s, 2 * i + 2);

    return p;
}
// 初始调用
// Node* root = build1(s, 0);


// 先序遍历序列（带空结点标记）的建树代码
// s：先序序列，i：共享的读取位置
Node* build2(string& s, int& i)
{
    if(i >= s.size())
        return nullptr;

    char c = s[i++];
    if(c == '0')
        return nullptr;

    Node* p = new Node(c);
    p->left = build2(s, i);
    p->right = build2(s, i);
    return p;
}
// 初始调用
// int i = 0;
// Node* root = build2(s, i);



// 后序遍历序列（带空结点标记）的建树代码
// s：后序序列，i：共享的读取位置
Node* build3(string& s, int& i)
{
    if(i < 0)
        return nullptr;

    char c = s[i--];
    if(c == '0')
        return nullptr;

    Node* p = new Node(c);
    p->right = build3(s, i);
    p->left = build3(s, i);
    return p;
}
// 初始调用
// int i = s.size() - 1;
// Node* root = build3(s, i);