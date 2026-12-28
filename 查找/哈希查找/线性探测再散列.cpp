#include <iostream>
#include <vector>
using namespace std;

// 哈希表插入
void insert(vector<int>& a, vector<int>& used, int m, int x)
{
    int pos = (x % 11 + 11) % 11;
    for(int cnt = 1;cnt <= m;cnt++) // cnt：比较次数
    {
        if(used[pos] == 0)
        {
            a[pos] = x;
            used[pos] = 1;
            return;
        }
        pos = (pos + 1) % m;
    }
}

// 查找
void search(vector<int>& a, vector<int>& used, int m, int x)
{
    int pos = (x % 11 + 11) % 11;
    for(int cnt = 1;cnt <= m;cnt++)
    {
        if(used[pos] == 0)
        {
            cout << "0 " << cnt << endl;
            return;
        }

        if(a[pos] == x)
        {
            cout << "1 " << cnt << " " << pos + 1 << endl;
            return;
        }
        pos = (pos + 1) % m;
    }
    cout << "0 " << m << endl;
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        int m, n, k, x;
        // m：哈希表长度 n：插入元素个数 k：查找次数 x：插入/查找元素
        // 哈希表构建
        cin >> m >>n;
        vector<int> a(m);       // 注意使用m还是n！！！
        vector<int> used(m, 0);
        for(int i = 0;i < n;i++)
        {
            cin >> x;
            insert(a, used, m, x);
        }
        // 输出哈希表
        for(int i = 0;i < m;i++)
        {
            if(i > 0)
                cout << " ";
            if(used[i] == 0)
                cout << "NULL";
            else
                cout << a[i];
        }
        cout << endl;

        // 查找
        cin >> k;
        while(k--)
        {
            cin >> x;
            search(a, used, m, x);
        }
        
    }
}