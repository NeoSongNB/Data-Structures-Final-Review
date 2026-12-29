#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<long long> a; 

// 输出当前数组
void print()
{
    for(int i = 0; i < a.size(); i++)
    {
        if(i) cout << " ";
        cout << a[i];
    }
    cout << endl;
}

void radixSort(int n)
{

    // 负数处理
    // offset：将负数转换为非负数的偏移量
    long long offset = 0;
    for(long long x : a)
        offset = max(offset, -x);
    for(int i = 0;i < n;i++)
    {
        a[i] += offset; // 给元素加上偏移量，使其变正
    }

    // maxNum：用于确定需要排序多少趟
    // 寻找数组最大值，从而确定需要处理多少位。
    // 例如最大值是 930，那么需要进行个位、十位、百位共三趟排序。
    long long maxNum = 0;
    for(long long x : a)
        maxNum = max(maxNum, x);

    // exp：当前排序的位，1、10、100……  当前的权值
    for(long long exp = 1; ; exp *= 10)
    {
        vector<long long> bucket[10]; // 10个桶
        // 分配
        for(long long x : a)
        {
            int pos = (x / exp) % 10; // 取出对应权值下的尾数 放入对应编号桶
            bucket[pos].push_back(x);
        }
        // 输出分配结果
        for(int i = 0; i < 10; i++)
        {
            cout << i << ":";
            if(bucket[i].empty())
                cout << "NULL";
            else
            {
                for(long long x : bucket[i])
                    cout << "->" << x;
                cout << "->^";
            }
            cout << endl;
        }

        // 2. 收集
        a.clear();

        for(int i = 0; i < 10; i++)
        {
            for(long long x : bucket[i])
                a.push_back(x);
        }
        print();

        // 已经处理完最高位
        if(maxNum / exp < 10)
            break;
    }

    // 如果原序列存在负数，恢复原始数值
    if(offset > 0)
    {
        for(long long& x : a)
            x -= offset;
        print();
    }
}

int main()
{
    int t, n;
    cin >> t;

    while(t--)
    {
        cin >> n;
        a.assign(n, 0);

        for(int i = 0; i < n; i++)
            cin >> a[i];

        radixSort(n);

        if(t) cout << endl;
    }
    return 0;
}