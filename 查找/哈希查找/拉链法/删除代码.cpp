#include <iostream>
#include <vector>
using namespace std;
struct Node
{
    int data;
    Node* next;
    Node(int x) : data(x), next(nullptr){}
};
vector<Node*> a(11, nullptr);

// x：待删除的关键字
bool remove(int x)
{
    int pos = x % 11; // 哈希地址

    Node* dummy = new Node(0); // 虚拟头结点指针
    dummy->next = a[pos];

    Node* p = dummy; // 当前待检查结点的前驱指针

    while(p->next != nullptr)
    {
        if(p->next->data == x)
        {
            p->next = p->next->next; // 跳过目标结点
            a[pos] = dummy->next;    // 更新头指针
            return true;
        }
        p = p->next;
    }
    return false;
}