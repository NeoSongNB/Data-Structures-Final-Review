#include <iostream>
using namespace std;
void print(int a[], int n)
{
    for(int i = 0;i < n;i++)
    {
        if(i) cout << " ";
        cout << a[i];
    }
    cout << endl;
}
// low、high：子序列的左右边界
int partition(int a[], int low, int high)
{
    int pivot = a[low];
    while(low < high)
    {
        // 哪里取等，就放入哪一侧
        // 从右向左寻找较小元素，填入左坑
        while(low < high && a[high] >= pivot)
            high--;
        a[low] = a[high];
        // 从左往右寻找较大元素，填入右坑
        while(low < high && a[low] <= pivot)
            low++;
        a[high] = a[low];
    }
    // 最终两个指针相遇
    a[low] = pivot;
    return low;     // 返回基准值的最终位置
}

void quickSort(int a[], int l, int r, int n)
{
    if(l >= r)  // 只有一个元素的时候，天然有序
        return;
    int pos = partition(a, l, r);
    print(a, n);
    quickSort(a, l, pos - 1, n);    // 排序左区间
    quickSort(a, pos + 1, r, n);    // 排序右区间
}
int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        int n;
        cin >> n;
        int* a = new int[n];
        for(int i = 0;i < n;i++)
            cin >> a[i];
        quickSort(a, 0, n - 1, n);
    }
}