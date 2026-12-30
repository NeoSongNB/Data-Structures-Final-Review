#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
vector<int> a;
int target;
// 顺序查找
int search(int x)
{
    a[0] = x;
    int i = a.size();
    while(a[i] != x)
        i--;
    return i;   // 返回哨兵就是没找到
}

// 二分
int search(int target, int n)
{
    int left = 0, right = n -1;
    while(left <= right)
    {
        int mid = left + (right - left) / 2;
        if(a[mid] >= target)
            right = mid - 1;
        else
            left = mid + 1;
    }
    return left;
}
int pos = search(target);
if(pos < n && a[pos] == target) 
cout << pos + 1;    // 1 到 n
else 
cout << "error";


// 分块查找
int main()
{
    int n, k;
    cin >> n;

    vector<int> a(n);
    vector<int> index(k);
    for(int i = 0;i < n;i++)
        cin >> a[i];
    cin >> k;
    for(int i = 0;i < k;i++)
        cin >> index[i];
}