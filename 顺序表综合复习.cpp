#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
using namespace std;
int cnt = 0;
vector<int> a;  // 全局数组，记得加&，才能实现修改，否则就是复制

// a：原数组；n：元素数；start：逻辑首元素下标（初始为0）
// dir：0左移、1右移；k：移动位数；i：输出下标
int n, start = 0;
vector<int> a;

// 循环移位：左加右减
void move(int dir, int k)
{
    if(n == 0) return; // 防止模0
    k %= n;
    if(dir == 0)
        start = (start + k) % n;
    else if(dir == 1)
        start = (start + n - k) % n; // 加n防止负下标
}
void print()
{
    for(int i = 0; i < n; i++)
        cout << a[(start + i) % n] << " ";
    cout << endl;
}

// 单链表的创建、删除、查找
// data：结点数据
// next：后继结点指针
struct Node
{
    int data;
    Node* next;

    Node(int x) : data(x), next(nullptr) {}
    
};

// n：链表元素个数
// dummy：虚拟头结点
// tail：尾结点指针
Node* build(int n)
{
    Node* dummy = new Node(0);
    Node* tail = dummy;

    for(int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        tail->next = new Node(x);
        tail = tail->next;
    }

    return dummy;
}

// pos：目标位置（从1开始）
// pre：目标结点的前驱指针
Node* findPre(Node* dummy, int pos)
{
    if(pos < 1)
        return nullptr;

    Node* pre = dummy;

    for(int i = 0; i < pos - 1 && pre; i++)
        pre = pre->next;

    return pre;
}

// x：待插入数据
bool insert(Node* dummy, int pos, int x)
{
    Node* pre = findPre(dummy, pos);

    if(!pre)
        return false; // 插入允许pre->next为空

    Node* q = new Node(x);
    q->next = pre->next;
    pre->next = q;

    return true;
}

// 删除指定位置的结点
bool remove(Node* dummy, int pos)
{
    Node* pre = findPre(dummy, pos);

    if(!pre || !pre->next)
        return false; // 删除要求目标结点存在

    pre->next = pre->next->next;

    return true;
}

// 查找指定位置的结点
Node* search(Node* dummy, int pos)
{
    Node* pre = findPre(dummy, pos);
    if(!pre || !pre->next)
        return nullptr;
    return pre->next;
}

// 删除重复结点
void remove(Node* dummy, int& n)
{
    for(Node* p = dummy->next;p;p = p->next)
    {
        Node* pre = p;
        while(pre->next)
        {
            Node* cur = pre->next;
            if(cur->data == p->data)
            {
                pre->next = cur->next;
                n--;
            }
            else    // 删除后不能直接移动，否则会漏判
                pre = cur;
        }
    }
}

// 约瑟夫环
// n：人数；k：报数到k出列；s：起始编号（1~n）
// head、tail：首尾指针；pre：待出列结点前驱；cur：待出列结点
void josephus(int n, int k, int s)
{
    Node* head = new Node(1);
    Node* tail = head;
    for(int i = 2; i <= n; i++)
    {
        tail->next = new Node(i);
        tail = tail->next;
    }
    tail->next = head; // 成环
    Node* pre = tail;
    for(int i = 1; i < s; i++)
        pre = pre->next; // 定位起始结点的前驱
    while(pre->next != pre) // 只剩一个结点时停止
    {
        for(int i = 1; i < k; i++)
            pre = pre->next;
        Node* cur = pre->next;
        pre->next = cur->next;
        cout << cur->data << " ";
    }
    cout << pre->data << " ";
}


