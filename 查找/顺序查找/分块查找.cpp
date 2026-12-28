#include <iostream>
#include <vector>
using namespace std;

void search(vector<int>& a, vector<int>& index, vector<int>& start, int x)
{
    int cnt = 0;            // 总查找次数
    int k = index.size();   // 块数

    // 索引表查找
    int b = 0;  // 当前查找的块编号
    for(; b < k;b++)
    {
        cnt++;
        if(index[b] >= x)
            break;  // 就在b这块
    }

    if(b == k)  // b 的范围是[0, k - 1] 越界说明产生错误了，直接返回
    {
        cout << "error" << endl;
        return;
    }

    // 块内查找
    for(int i = start[b]; i < start[b + 1]; i++)    // start[b]：当前块的起始位置 start[b + 1]：下一块的起始位置，再前一个就是b块的完整范围
    {
        cnt++;
        if(a[i] == x)
        {
            cout << i + 1 << "-" << cnt << endl;
            return;
        }
    }
    cout << "error" << endl;

}
int main()
{
    int n, t, k, x;
    // n：元素个数，k：块数
    // t：查找次数，x：目标值
    cin >> n;
    // 主表
    vector<int> a(n);
    for(int i = 0;i < n;i++)
        cin >> a[i];
    // 索引表：每个元素是该块的最大值
    cin >> k;       // 块数，也是索引表长度
    vector<int> index(k);
    for(int i = 0;i < k;i++)
        cin >> index[i];
    
    // 块：各块的起始下标
    vector<int> start(k + 1);
    int p = 0;      // 当前扫描的主表下标
    
    // 根据每个块的最大值确定块的边界
    for(int i = 0;i < k;i++)
    {
        start[i] = p;
        while(p < n && a[p] <= index[i])    // 最大值的下一个位置
            p++;
    }
    start[k] = n;   // 最后一个块的右边界（不包含该位置）

    cin >> t;
    while(t--)
    {
        cin >> x;
        search(a, index, start, x);
    }
    return 0;
}