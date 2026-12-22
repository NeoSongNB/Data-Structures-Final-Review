#include <iostream>
#include <vector>
using namespace std;
void dfs(vector<int>& a,int i)
{
    // 注意我们开的vector数组大小为n+1，但是实际数组元素只能取1 ~ n，所以>=均不成立
    if(i >= a.size() || a[i] == 0)  // 数字0表示空节点
        return;
    cout << a[i] << " ";
    dfs(a, 2 * i);
    dfs(a, 2 * i + 1);
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        for(int i = 1;i <= n;i++)  // 数组表示
            cin >> a[i];
        dfs(a, 1);
        cout << endl;
    }
    return 0;
}