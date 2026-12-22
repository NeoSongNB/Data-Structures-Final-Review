#include <iostream>
#include <queue>
#include <map>
#include <string>
using namespace std;

int main()
{
    int t, n, x;
    cin >> t;

    map<int, int> group;  // 元素 -> 所属组编号
    queue<int> q;         // 组编号队列
    queue<int> team[10];  // 每个组自己的成员队列

    // 记录每个元素属于哪个组
    for (int i = 0; i < t; i++)
    {
        cin >> n;
        for (int j = 0; j < n; j++)
        {
            cin >> x;
            group[x] = i;
        }
    }

    string op;
    bool first = true;

    while (cin >> op && op != "STOP")
    {
        if (op == "ENQUEUE")
        {
            cin >> x;
            int g = group[x];

            // 如果该组没有成员在排队，将组编号入队
            if (team[g].empty())
                q.push(g);

            // 将成员加入所属组的队尾
            team[g].push(x);
        }
        else if (op == "DEQUEUE")
        {
            int g = q.front();

            if (!first)
                cout << " ";

            cout << team[g].front();
            first = false;

            team[g].pop();

            // 如果该组所有成员均已出队，组编号也出队
            if (team[g].empty())
                q.pop();
        }
    }

    cout << endl;
    return 0;
}