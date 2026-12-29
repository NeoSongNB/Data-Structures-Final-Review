/*
    使用数组名传参，会退化为指针
    如果对传入的数组修改，main中的数组也会受影响
    所以如果想要输出优化版，使用vector（传参会复制一份vector）
    否则就创建一个新的数组保存原有的数组
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// a：待排序数组，n：元素个数
// opt：是否开启优化
void bubbleSort(vector<int> a, int n, bool opt)
{
    for(int i = 0; i < n - 1; i++)
    {
        bool flag = false; // 本趟是否发生交换
        // 这么一趟比较下来，就足以判断所有的元素对是否有序
        for(int j = 0; j < n - 1 - i; j++)
        {
            if(a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
                flag = true;
            }
        }

        // 输出本趟排序结果
        for(int k = 0; k < n; k++)
        {
            if(k > 0)
                cout << " ";
            cout << a[k];
        }
        cout << endl;

        // 优化：没有发生交换，提前结束
        if(opt && !flag)
            break;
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

        bubbleSort(a, n, false); // 普通版
        cout << endl;
        bubbleSort(a, n, true);  // 优化版

        if(t > 0)
            cout << endl;
    }
    return 0;
}