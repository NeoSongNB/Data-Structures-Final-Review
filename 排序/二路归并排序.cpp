/*
    核心思想：
    不断将两个有序序列 合并成 一个更大的有序序列
*/
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

void print(vector<string> a, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (i)
            cout << " ";
        cout << a[i];
    }
    cout << endl;
}

void merge(vector<string> &a, int left, int mid, int right)
{
    vector<string> tmp; // 归并后的临时序列
    int i = left;       // 左序列指针
    int j = mid + 1;    // 右序列指针
    // 归并排序
    while (i <= mid && j <= right)
    {
        if (a[i] > a[j])
            tmp.push_back(a[i++]);
        else
            tmp.push_back(a[j++]);
    }
    while (i <= mid)
        tmp.push_back(a[i++]);

    while (j <= right)
        tmp.push_back(a[j++]);

    // 将归并结果放回原数组
    for (int k = 0; k < tmp.size(); k++)
        a[left + k] = tmp[k];
}

void mergeSort(vector<string> &a, int n)
{
    // len：每个有序子序列的长度
    for (int len = 1; len < n; len *= 2)    // len：每次归并的两个区间，每个区间的长度 = len
    {
        /*
            left = 0：从数组开头开始归并。
            left + len < n：保证右子序列至少存在一个元素。
            left += 2 * len：跳过刚刚合并的两个子序列，处理下一对。
        */
        for (int left = 0; left + len < n; left += 2 * len)
        {
            // left：左子序列起点。
            // mid：左子序列终点。
            // mid + 1：右子序列起点。
            // right：右子序列终点。
            int mid = left + len - 1;
            int right = min(left + 2 * len - 1, n - 1);
            merge(a, left, mid, right);
        }
        print(a, n);
    }
}

int main()
{
    int t, n;
    cin >> t;
    while (t--)
    {
        cin >> n;   // n：元素总数
        vector<string> a(n);

        for (int i = 0; i < n; i++)
            cin >> a[i];

        mergeSort(a, n);

        if (t) cout << endl;
    }
    return 0;
}