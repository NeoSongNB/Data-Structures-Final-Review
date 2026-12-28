#include <iostream>
#include <vector>
using namespace std;

int search(vector<int>& a, int n, int x)
{
    // n：元素个数，x：待查找的数值
    a[0] = x; // 设置哨兵

    int i = n;
    while(a[i] != x)    // 倒序查找 返回
        i--;

    return i;
}

int main()
{
    int n, t, x;
    cin >> n;   // 队列中的元素个数

    vector<int> a(n + 1);
    for(int i = 1; i <= n; i++)
        cin >> a[i];

    cin >> t;   // 查找次数
    while(t--)
    {
        cin >> x;   // 待查找元素
        int pos = search(a, n, x);

        if(pos == 0)
            cout << "error" << endl;
        else
            cout << pos << endl;
    }
}