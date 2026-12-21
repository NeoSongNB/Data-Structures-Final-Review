#include <iostream>
#include <queue>
#include <iomanip>
#include <algorithm>
using namespace std;

// 顾客信息
struct Customer
{
    int t;  // 到达时间
    int p;  // 业务处理所需时间
};

int main()
{
    int n, k;           // n：顾客总数，k：窗口数量
    queue<Customer> q;  // 顾客等待队列

    cin >> n;

    // 所有顾客按到达顺序入队
    for (int i = 0; i < n; i++)
    {
        Customer c;
        cin >> c.t >> c.p;
        q.push(c);
    }

    cin >> k;

    int finish[10] = {0}; // 每个窗口当前业务的完成时间
    int sumWait = 0;      // 总等待时间
    int maxWait = 0;      // 最长等待时间
    int lastFinish = 0;   // 最后完成时间

    while (!q.empty())
    {
        Customer c = q.front(); // 当前顾客
        q.pop();

        int pos = 0; // 当前顾客选择的窗口下标

        // 寻找可用窗口
        for (int i = 0; i < k; i++)
        {
            // 有空闲窗口，优先选择编号最小的
            if (finish[i] <= c.t)
            {
                pos = i;
                break;
            }

            // 没有空闲窗口，选择最早结束业务的
            if (finish[i] < finish[pos])
                pos = i;
        }

        int start = max(c.t, finish[pos]); // 开始办理时间
        int wait = start - c.t;            // 顾客等待时间

        finish[pos] = start + c.p;         // 更新窗口完成时间

        sumWait += wait;
        maxWait = max(maxWait, wait);
        lastFinish = max(lastFinish, finish[pos]);
    }

    cout << fixed << setprecision(1)
         << (double)sumWait / n << " "
         << maxWait << " "
         << lastFinish << endl;

    return 0;
}