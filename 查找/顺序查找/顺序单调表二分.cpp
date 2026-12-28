#include <iostream>
#include <vector>
using namespace std;

// a：有序数组
// n：元素个数
// x：待查找的目标值
int search(vector<int>& a, int n, int x)
{
    int left = 0;       // 左边界
    int right = n - 1;  // 右边界

    while(left <= right)
    {
        int mid = left + (right - left) / 2; // 中间位置

        if(a[mid] >= x)
            right = mid - 1;    // 向左找，找到的不一定是第一个 >= x 可能是第二第三第四
        else
            left = mid + 1;
    }
    return left;
}

int main()
{
    int n, t, x; // n：元素个数，t：查找次数，x：目标值
    cin >> n;

    vector<int> a(n); 
    for(int i = 0; i < n; i++) 
        cin >> a[i];

    cin >> t;
    while(t--)
    {
        cin >> x;
        int pos = search(a, n, x); // pos：第一个大于等于x的元素下标

        /*
        因为 find() 返回的是第一个大于等于 x 的元素下标，
        而不是第一个等于 x 的元素下标。
        存在两个问题：
        1. pos 可能等于 n，此时已经越界。
        2. 即使 pos 没有越界，a[pos] 也不一定等于 x。
        if(pos < 0 || pos >= n + 1)
        */
        if(pos < n && a[pos] == x)
            cout << pos + 1 << endl;
        else
            cout << "error" << endl;
    }
}