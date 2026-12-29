#include <iostream>
#include <vector>
using namespace std;

// a：待排序数组，n：元素个数
void shellSort(vector<int>& a, int n)
{
    // gap：分组间隔
    for(int gap = n / 2; gap >= 1; gap /= 2)
    {
        for(int i = gap; i < n; i++)
        {
            int temp = a[i];  // 待插入元素
            int j = i - gap;  // 同组前一个元素

            while(j >= 0 && a[j] < temp) // 希尔排序和直接插入排序都只需要修改这个比较符号
            {
                a[j + gap] = a[j];
                j -= gap;
            }
            a[j + gap] = temp;
        }

        // 输出每一趟排序结果
        for(int i = 0; i < n; i++)
        {
            if(i > 0)
                cout << " ";
            cout << a[i];
        }
        cout << endl;
    }
}

int main()
{
    int t, n;   // t：测试组数，n：元素个数
    cin >> t;
    while(t--)
    {
        cin >> n;
        vector<int> a(n);
        for(int i = 0; i < n; i++)
            cin >> a[i];
        shellSort(a, n);
        if(t) cout << endl;
    }
    return 0;
}