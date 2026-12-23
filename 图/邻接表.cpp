#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        char type; // 图的类型
        int n, m;  // 顶点数、边数
        cin >> type >> n;

        // 1. 顶点名称与下标的映射
        vector<string> name(n);
        map<string, int> mp;
        for (int i = 0; i < n; i++)
        {
            cin >> name[i];
            mp[name[i]] = i;
        }

        // 2. 建立邻接矩阵
        vector<vector<int>> g(n, vector<int>(n, 0));
        cin >> m;
        while (m--)
        {
            string a, b; // 起点、终点名称
            cin >> a >> b;

            int u = mp[a], v = mp[b]; // 对应下标
            g[u][v] = 1;
            if (type == 'U')
                g[v][u] = 1;
        }

        // 3. 输出邻接矩阵
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                cout << g[i][j] << (j == n - 1 ? "\n" : " ");

        // 4. 计算度
        string alone; // 拼接孤立点名称
        for (int i = 0; i < n; i++)
        {
            int out = 0, in = 0; // 出度、入度
            for (int j = 0; j < n; j++)
            {
                out += g[i][j];
                in += g[j][i];
            }

            if (out + in == 0)
            {
                if (!alone.empty())
                    alone += " ";
                alone += name[i];
                continue;
            }

            cout << name[i] << ": " << out;
            if (type == 'D')
                cout << " " << in << " " << out + in;
            cout << endl;
        }

        // 5. 输出孤立点
        if (!alone.empty())
            cout << alone << endl;
    }
    return 0;
}