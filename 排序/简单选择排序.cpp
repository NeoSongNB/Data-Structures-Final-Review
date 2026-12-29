/*
    选择排序核心思想：
    核心思想：每一趟从未排序区找到最小的元素，与未排序区的第一个元素交换。
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void print(vector<int> a, int n)
{
    for(int i = 0;i < n;i++)
    {
        if(i) cout << " ";
        cout << a[i];
    }
    cout << endl;
}
void selectSort(vector<int>& a, int n)
{
    for(int i = 0;i < n - 1;i++)  // 冒泡排序、直接插入排序、简单选择排序 最多执行 n - 1 次 
    {
        int pos = i;    // 未排序区的最小元素下标
        for(int j = i + 1;j < n;j++)
        {
            if(a[j] < a[pos])
                pos = j;
        }    
        swap(a[pos], a[i]);
        print(a, n);
    }
}

int main()
{
    int t, n;
    cin >> t;
    while(t--)
    {
        cin >> n;
        vector<int> a(n);

        for(int i = 0; i < n; i++)
            cin >> a[i];

        selectSort(a, n);

        if(t) cout << endl;
    }
    return 0;
}