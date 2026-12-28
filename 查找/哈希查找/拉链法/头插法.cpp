#include <iostream>
#include <vector>
using namespace std;
struct Node
{
    int data;
    Node* next;
    Node(int x) : data(x), next(nullptr){}
};

vector<Node*> a(11, nullptr);   // 每一个元素都是一个链表的头节点指针
void insert(int x)
{
    int pos = x % 11; // 哈希地址
    Node* p = new Node(x);
    // 表头插入
    p->next = a[pos];   // 头插
    a[pos] = p;         // 更新头节点指针
}

void search(int x)
{
    int pos = x % 11;   // 哈希地址
    int cnt = 0;
    Node* p = a[pos];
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
    insert(x);  // 查找失败需要执行头插
}

int main()
{
    int n, t, x;    // n：关键字个数 t：查找次数 x：当前关键字
    // 构建哈希表
    cin >> n;
    for(int i = 0;i < n;i++)
    {
        cin >> x;
        insert(x);
    }
    // 查找
    cin >> t;
    while(t--)
    {
        cin >> x;
        search(x);
    }
    return 0;
}