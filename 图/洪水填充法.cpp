#include <iostream>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int m, n; // 行数、列数
        cin >> m >> n;

        // 在原矩阵的外围补一圈0
        vector<vector<int>> g(m + 2, vector<int>(n + 2, 0));

        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++)
                cin >> g[i][j];

        // 四个搜索方向：上、下、左、右
        int dx[4] = {-1, 1, 0, 0};
        int dy[4] = {0, 0, -1, 1};

        queue<pair<int, int>> q; // 存储坐标
        q.push({0, 0});
        g[0][0] = 2;

        // BFS搜索外围的0
        while (!q.empty())
        {
            int x = q.front().first;  // 当前行号
            int y = q.front().second; // 当前列号
            q.pop();

            for (int k = 0; k < 4; k++)
            {
                int nx = x + dx[k]; // 下一个点的行号
                int ny = y + dy[k]; // 下一个点的列号

                // 判断是否越界，以及是否为未访问的0
                if (nx >= 0 && nx < m + 2 &&
                    ny >= 0 && ny < n + 2 &&
                    g[nx][ny] == 0)
                {
                    g[nx][ny] = 2; // 入队时标记
                    q.push({nx, ny});
                }
            }
        }

        // 统计剩余的0
        int ans = 0;
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++)
                if (g[i][j] == 0)
                    ans++;

        cout << ans << endl;
    }
    return 0;
}