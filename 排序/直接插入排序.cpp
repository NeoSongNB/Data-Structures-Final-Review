#include <iostream>
using namespace std;
int arr[10000];
void insertSort(int a[], int n)
{
    for(int i = 1;i < n;i++)
    {
        int tmp = a[i];     // 待插入元素
        int j = i - 1;      // 有序区最后一个元素的下标
        // 比tmp大的元素都退后
        while(j >= 0 && a[j] > tmp)
        {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = tmp; // 插入正确位置

        // 输出每一趟的排序结果
        for(int k = 0;k < n;k++)
        {
            if(k)
                cout << " ";
            cout << a[k];
        }
        cout << endl;
    }
}
int main()
{
    int n;  // n：要插入的元素个数
    cin >> n;
    for(int i = 0;i < n;i++)
        cin >> arr[i];
    insertSort(arr, n);
    return 0;
}