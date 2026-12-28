#include <iostream>
#include <vector>
using namespace std;

struct Node
{
    int data;   // 关键字
    Node* next; // 后继结点指针

    // x：结点的初始关键字
    Node(int x) : data(x), next(nullptr) {}
};

vector<Node*> a(11, nullptr); // 哈希表，存储各链表的头指针

// x：待插入的关键字
void insert(int x)
{
    int pos = x % 11;      // 哈希地址
    Node* p = new Node(x); // 新建结点

    // 情况一：链表为空
    if(a[pos] == nullptr)
    {
        a[pos] = p;
        return;
    }

    // 情况二：链表非空
    Node* q = a[pos]; // 用于寻找尾结点的指针

    while(q->next != nullptr)
        q = q->next;

    q->next = p; // 尾插
}

// x：待查找的关键字
void search(int x)
{
    int pos = x % 11; // 哈希地址
    int cnt = 0;      // 比较次数

    Node* p = a[pos]; // 当前查找的结点

    while(p != nullptr)
    {
        cnt++;

        if(p->data == x)
        {
            cout << pos << " " << cnt << endl;
            return;
        }

        p = p->next;
    }

    cout << "error" << endl;
    insert(x);
}

int main()
{
    int n, t, x; // n：关键字个数，t：查找次数，x：当前关键字

    cin >> n;
    for(int i = 0; i < n; i++) // i：输入编号
    {
        cin >> x;
        insert(x);
    }

    cin >> t;
    while(t--)
    {
        cin >> x;
        search(x);
    }

    return 0;
}