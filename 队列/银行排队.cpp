#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// q：某类顾客的办理时间队列
// 函数作用：计算该类顾客的平均办理时间
int average(queue<int>& q)
{
    int count = q.size();  // 顾客数量
    int sum = 0;           // 总办理时间

    if (count == 0)
        return 0;

    while (!q.empty())
    {
        sum += q.front();
        q.pop();
    }

    return sum / count;
}

int main()
{
    int n, time;         // n：顾客总数，time：当前顾客办理时间
    cin >> n;

    vector<char> type(n); // 存储每个顾客的类型
    queue<int> A, B, C;   // 三类顾客的办理时间队列

    // 读取顾客类型
    for (int i = 0; i < n; i++)
        cin >> type[i];

    // 读取办理时间，并按照顾客类型入队
    for (int i = 0; i < n; i++)
    {
        cin >> time;

        if (type[i] == 'A')
            A.push(time);
        else if (type[i] == 'B')
            B.push(time);
        else
            C.push(time);
    }

    cout << average(A) << endl;
    cout << average(B) << endl;
    cout << average(C) << endl;

    return 0;
}