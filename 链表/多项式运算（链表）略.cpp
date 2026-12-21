#include <iostream>
using namespace std;

struct ListNode
{
    long long c;     // 系数
    int e;           // 指数
    ListNode* next;
};

// 插入一项，并合并同类项
void addTerm(ListNode* dummy, long long c, int e)
{
    if (c == 0)
        return;

    ListNode* pre = dummy;

    // 寻找插入位置的前驱结点
    while (pre->next && pre->next->e < e)
        pre = pre->next;

    ListNode* cur = pre->next;

    // 没有相同指数，直接插入
    if (!cur || cur->e != e)
    {
        pre->next = new ListNode{c, e, cur};
        return;
    }

    // 指数相同，合并系数
    cur->c += c;

    // 系数抵消为0，删除结点
    if (cur->c == 0)
    {
        pre->next = cur->next;
        delete cur;
    }
}

// 创建多项式链表
ListNode* readPoly()
{
    ListNode* dummy = new ListNode{0, 0, nullptr};

    int n, e;
    long long c;
    cin >> n;

    while (n--)
    {
        cin >> c >> e;
        addTerm(dummy, c, e);
    }

    return dummy;
}

// 打印多项式
void print(ListNode* dummy)
{
    if (!dummy->next)
        cout << 0;

    for (ListNode* p = dummy->next; p; p = p->next)
    {
        long long c = p->c;
        int e = p->e;

        // 非首项且系数为正
        if (p != dummy->next && c > 0)
            cout << "+";

        // 常数项
        if (e == 0)
        {
            cout << c;
            continue;
        }

        // 输出系数
        if (c == -1)
            cout << "-";
        else if (c != 1)
            cout << c;

        cout << "x";

        // 输出指数
        if (e < 0)
            cout << "^(" << e << ")";
        else if (e > 1)
            cout << "^" << e;
    }

    cout << endl;
}

// 释放链表
void clearList(ListNode* p)
{
    while (p)
    {
        ListNode* nxt = p->next;
        delete p;
        p = nxt;
    }
}

int main()
{
    int t;
    cin >> t;

    while (t--)
    {
        ListNode* A = readPoly();
        ListNode* B = readPoly();

        print(A);
        print(B);

        // A + B
        for (ListNode* p = B->next; p; p = p->next)
            addTerm(A, p->c, p->e);

        print(A);

        // 此时A已经变成A+B
        // A+B-2B = A-B
        for (ListNode* p = B->next; p; p = p->next)
            addTerm(A, -2 * p->c, p->e);

        print(A);

        cout << endl;

        clearList(A);
        clearList(B);
    }

    return 0;
}