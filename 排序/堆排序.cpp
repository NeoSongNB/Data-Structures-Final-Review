#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> a; // 全局数组，存储完全二叉树

// 输出整个数组，包括已经排好序的元素
void print()
{
    cout << a.size();
    for(int i = 0; i < a.size(); i++)
        cout << " " << a[i];
    cout << endl;
}

// 小顶堆向下调整
// 千叮咛万嘱咐：这里的 n 不是原数组长度
// 而是数组中尚未排序的元素个数（堆的有效长度）
// i：当前需要调整的节点下标
void adjust(int n, int i)
{
    // 完全二叉树中，如果没有左孩子，就一定没有右孩子
    // 说明到达叶子节点，不需要继续调整
    while(2 * i + 1 < n)
    {
        int j = 2 * i + 1; // 左孩子下标，j+1就是右孩子下标

        // 如果右孩子存在且小于左孩子，就选择右孩子
        if(j + 1 < n && a[j + 1] < a[j])
            j++;

        // 此时 j 指向较小的孩子

        // 如果已经满足小顶堆性质，直接退出
        // 因为左右子树已经满足小顶堆的性质
        // 此时只需要判断当前根节点即可
        if(a[i] <= a[j])
            break;

        // 交换父节点与较小的孩子
        swap(a[i], a[j]);

        // 向下一层调整：从父节点移动到子节点
        i = j;
    }
}

// n：原数组总长度
void heapSort(int n)
{
    // 1. 建立初始小顶堆
    // 建堆 ≠ 排序，只是为了能够快速找到当前最小值
    // 从最后一个非叶子节点开始，自底向上调整
    for(int i = n / 2 - 1; i >= 0; i--)
        adjust(n, i);

    // 此时整棵树满足小顶堆性质
    // 数组第一个元素是最小值
    // 其他元素并非整体有序，但满足父节点 <= 子节点
    print();

    // 2. 交换堆顶，然后重新调整
    // i：当前未排序区的最后一个元素下标
    // 注意循环边界！！！i=0就不用排序了！！！
    for(int i = n - 1; i > 0; i--)
    {
        // 最小元素交换到未排序区末尾，使其就位
        swap(a[0], a[i]);

        // 不断缩小堆的规模，从根节点继续调整
        // 此时堆的有效区间为 [0, i-1]
        adjust(i, 0);

        print();
    }
}

int main()
{
    int n; // 数据个数
    cin >> n;

    a.assign(n, 0);

    for(int i = 0; i < n; i++)
        cin >> a[i];

    heapSort(n);

    return 0;
}