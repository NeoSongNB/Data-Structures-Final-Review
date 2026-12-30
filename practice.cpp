#include <iostream>
#include <vector>
using namespace std;

void search(vector<int>& a, vector<int>& index, vector<int>& start, int x)
{
    int k = index.size();
    int b = 0;
    for(;b < k;b++)
    {
        if(index[b] >= x)
            break;
    }
    if(b == k)
    {
        cout << "error" << endl;
        return;
    }
    for(int i = start[b]; i < start[b+1];i++)
    {
        if(a[i] == x)
        {
            // 找到的信息
            return;
        }
    }
    cout << "error" << endl;
}
int main()
{
    int n, t, k, x;
    // 主表
    cin >> n;
    vector<int> a(n);
    for(int i = 0;i < n;i++)
        cin >> a[i];
    // 索引表
    cin >> k;
    vector<int> index(k);
    for(int i = 0;i < k;i++)
        cin >> index[i];
    // 分块区间端点表
    vector<int> start(k + 1);
    int p = 0;
    for(int i = 0;i < k;i++)
    {
        start[i] = p;
        while(p < n && a[p] <= index[i])    // 区间最大值的后面
            p++;
    }
    start[k] = n;
}