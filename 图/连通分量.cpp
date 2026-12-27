#include <iostream>
#include <vector>
#include <string>
#include <map>
using namespace std;

int n;                  // 顶点数
vector<vector<int>> g;  // 邻接矩阵
vector<int> vis;        // 访问标记
// 当前访问的节点下标
void dfs(int cur)
{
    vis[cur] = 1;
    for(int nxt = 0;nxt < n;nxt++)
    {
        if(g[cur][nxt] == 1 && !vis[nxt])
            dfs(nxt);
    }
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        cin >> n;
        g.assign(n, vector<int>(n, 0)); // 清理剩余数据
        vis.assign(n, 0);
        
        // 顶点名称与下标的映射
        vector<string> name(n);
        map<string, int> mp;
        for(int i = 0;i < n;i++)
        {
            cin >> name[i];
            mp[name[i]] = i;
        }

        // 建立邻接矩阵
        int m;  // 边数
        cin >> m;
        for(int i = 0;i < m;i++)
        {
            string a, b;
            cin >> a >> b;
            int u = mp[a], v = mp[b];
            g[u][v] = 1;
            g[v][u] = 1;
        }

        // 输出顶点信息
        for(int i = 0;i < n;i++)
        {
            cout << name[i] << (i == n - 1 ? "\n" : " "); 
        }
        // 输出邻接矩阵
        for(int i = 0;i < n;i++)
        {
            for(int j = 0;j < n;j++)
            {
                cout << g[i][j] << (j == n - 1 ? "\n" : " ");
            }
        }

        // 统计连通分量
        int cnt = 0;
        for(int i = 0;i < n;i++)
        {
            if(!vis[i])
            {
                cnt++;      // 外层循环每发起一次 DFS，就意味着发现了一个新的连通分量。
                dfs(i);
            }
        }
        cout << cnt << endl;
        if(t)
            cout << endl;
    }
    return 0;
}
/* if(!vis[i])
能统计连通分量的原因：
如果说这张图只有一个连通分量，那么一次dfs的调用就足以遍历完整张图。
但是如果有多个连通分量，那么只调用一次是不够的。
需要从其他还没有被遍历过的节点进入那还没有被遍历过的连通分量。
*/