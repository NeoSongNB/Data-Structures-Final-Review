#include <iostream>
using namespace std;

const int maxn = 1000;

struct SqList
{
    int a[maxn + 1];
    int len;
};

int main()
{
    SqList A, B;
    int c[2 * maxn + 1];

    // 输入第一个顺序表
    cin >> A.len;
    for (int i = 1; i <= A.len; i++)
        cin >> A.a[i];

    // 输入第二个顺序表
    cin >> B.len;
    for (int i = 1; i <= B.len; i++)
        cin >> B.a[i];

    int i = 1, j = 1, k = 1;

    // 双指针合并，谁小就先放谁
    while (i <= A.len && j <= B.len)
    {
        if (A.a[i] <= B.a[j])
            c[k++] = A.a[i++];
        else
            c[k++] = B.a[j++];
    }

    // 将A中剩余的元素放入c
    while (i <= A.len)
        c[k++] = A.a[i++];

    // 将B中剩余的元素放入c
    while (j <= B.len)
        c[k++] = B.a[j++];

    // 输出合并后的顺序表
    cout << k - 1 << " ";
    for (int t = 1; t < k; t++)
        cout << c[t] << " ";

    cout << endl;

    return 0;
}