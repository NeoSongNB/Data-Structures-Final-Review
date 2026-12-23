#include <iostream>
#include <vector>
using namespace std;

int n;                  // 顶点数
vector<vector<int>> g;  // 邻接矩阵
vector<int> visited;    // 访问标记
// cur：当前访问的顶点
void dfs(int cur)
{
    visited[cur] = 1;
    cout << cur << " ";

    for(int nxt = 0; nxt < n;nxt++)
    {
        if(g[cur][nxt] == 1 && !visited[nxt])
            dfs(nxt);   // 到了nxt所在层（下一层），又递归到下一层 = DFS
    }
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        cin >> n;
        g.assign(n, vector<int>(n,0));  // 重新设置已有 vector 的大小和元素值，并覆盖原来的内容。
        visited.assign(n,0);

        // 读入邻接矩阵
        for(int i = 0;i < n;i++)
            for(int j = 0;j < n;j++)
                cin >> g[i][j];

        // 从顶点0开始
        for(int i = 0;i < n;i++)
        {
            if(!visited[i])
                dfs(i);
        }
        cout << endl;
    }
    return 0;
}