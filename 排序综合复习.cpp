#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
int cnt = 0;
vector<int> a;  // 全局数组，记得加&，才能实现修改，否则就是复制

// 冒泡
void bubbleSort(vector<int>& a, int n)
{
    for(int i = 0;i < n - 1;i++)
    {
        bool flag = false;
        for(int j = 0;j < n - i - 1;j++)
        {
            if(a[j+1] < a[j])   // 升序，降序改为 > 
            {
                cnt++;  // 记录交换次数
                swap(a[j+1], a[j]);
                flag= true;
            }
        }
        if(!flag)   // 没有交换才提前退出
            break;  // 优化版本
    }
}


// 快排
int partition(vector<int>& a, int low, int high)
{
    int pivot = a[low];
    while(low < high)
    {
        while(low < high && a[high] >= pivot)
            high--;
        a[low] = a[high];
        
        while(low < high && a[low] <= pivot)
            low++;
        a[high] = a[low];
    }
    a[low] = pivot;
    return low;
}

void quick(vector<int>& a, int l, int r, int n)
{
    if(l >= r)
        return;
    int pos = partition(a, l, r);
    quick(a, l, pos - 1, n);
    quick(a, pos + 1, r, n);
}



// 选择排序本质：未排序区的最小值 与 未排序区的第一个值交换位置，循环往复
void selectSort(vector<int>& a)
{
    int n = a.size();
    for(int i = 0;i < n - 1;i++)
    {
        int pos = i;
        for(int j = i + 1;j < n;j++)
        {
            if(a[j] < a[pos])
                pos = j;
        }
        swap(a[i], a[pos]);
    }
}



// 堆排序
// 本质：不断自底向上调整为小顶堆（在heapSort里面），反复交换堆顶和未排序区的末尾，缩小未排序区，继续向下调整
// 在adjust里面，是自顶向下交换（parent 和 kid 交换）
// 小顶堆
void adjust(int n, int i)
{
    while(2 * i + 1 < n)
    {
        int j = 2 * i + 1;
        if(j + 1 < n && a[j+1] < a[j]) // 边界判断 j+1才是右孩子
            j++;
        if(a[i] <= a[j])     // 相等的时候也不用继续调整了，直接break
            break;
        swap(a[i], a[j]);
        i = j;
    }
}
// 大顶堆只需要改两个地方
void adjust(int n, int i)
{
    while(2 * i + 1 < n)
    {
        int j = 2 * i + 1;
        if(j + 1 < n && a[j + 1] > a[j])  // 选取较大的孩子
            j++;
        if(a[i] >= a[j])    // 堆顶已经够大了
            break;
        swap(a[i],a[j]);
        i = j;
    }
}

void heapSort(int n)
{
    for(int i = n / 2 - 1;i >= 0;i--)
        adjust(n, i);
    for(int i = n - 1;i > 0;i--)    // i = 0 不需要再排序，因为就只剩这一个元素，天然有序的呀
    {
        swap(a[0], a[i]);
        adjust(i, 0);   // 需要调整的始终是根节点
    }
}



// 二路归并排序
void merge(vector<string>& a, int l, int mid, int r)
{
    vector<string> tmp;
    int i = l;
    int j = mid + 1;
    while(i <= mid && j <= r)
    {
        if(a[i] < a[j])     // 现在是升序 降序改为 >
            tmp.push_back(a[i++]);
        else
            tmp.push_back(a[j++]);
    }
    while(i <= mid)
        tmp.push_back(a[i++]);
    while(j <= r)
        tmp.push_back(a[j++]);
    for(int k = 0;k < tmp.size();k++)
    {
        a[l + k] = tmp[k];
    }
}

void mergeSort(vector<string>& a, int n)   // n是数组长度
{
    for(int len = 1;len < n; len *= 2)
    {
        for(int left = 0; left + len < n;left += 2 * len)
        {
            int mid = left + len - 1;
            int right = min(left + 2 * len - 1, n - 1);
            merge(a, left, mid, right);
        }
    }
}


// 基数排序
void radixSort(int n)
{
    // 负数调整
    long long offset = 0;
    for(long long x : a)
        offset = max(offset, -x);
    for(int i = 0;i < n;i++)
        a[i] += offset;
    
    // 寻找最大数，结束标志
    long long maxNum = 0;
    for(long long x : a)
        maxNum = max(maxNum, x);
    // 核心逻辑
    for(long long exp = 1;; exp *= 10)
    {
        // 桶
        vector<long long> bucket[10];
        // 装桶
        for(long long x : a)
        {
            int pos = (x / exp) % 10;
            bucket[pos].push_back(x);
        }
        // 收集
        a.clear();
        for(int i = 0;i < 10;i++)
        {
            for(long long x : bucket[i])
                a.push_back(x);
        }
        // 结束判断
        if(maxNum / exp < 10)
            break;
    }
    // 负数偏移回调
    for(int i = 0;i < n;i++)    // 直接用迭代器要加引用long long& x才能修改这个元素
        a[i] -= offset;
}