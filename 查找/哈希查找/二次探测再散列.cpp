#include <iostream>
#include <vector>
using namespace std;

int probe(int start, int cnt, int m)
{
    long long d = cnt / 2;
    if(cnt % 2 == 0)
        d = d * d;
    else
        d = -d * d;
    return ((start + d) % m + m) % m;
}

void insert(vector<int>& a, vector<int>& used, int m, int x)
{
    int start = (x % 11 + 11) % 11;
    for(int cnt = 1;cnt <= m;cnt++)
    {
        int pos = probe(start, cnt, m);
        if(used[pos] == 0)
        {
            a[pos] = x;
            used[pos] = 1;
            return;
        }
    }
}

void search(vector<int>& a, vector<int>& used, int m, int x)
{
    int start = (x % 11 + 11) % 11;
    for(int cnt = 1;cnt <= m;cnt++)
    {
        int pos = probe(start, cnt, m);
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
        // 构建哈希表
        cin >> m >> n;
        vector<int> a(m);
        vector<int> used(m, 0);
        for(int i = 0;i < n;i++)
        {
            cin >> x;
            insert(a, used, m, x);
        }

        // 输出哈希表
        for(int i = 0;i < m;i++)
        {
            if(i)
                cout << " ";
            if(used[i] == 0)
                cout << "NULL";
            else
                cout << a[i];
        }
        cout << endl;
        
        // 查找元素
        cin >> k;
        while(k--)
        {
            cin >> x;
            search(a, used, m, x);
        }
    }
    return 0;
}