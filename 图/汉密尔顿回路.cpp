#include <iostream>
#include <vector>
using namespace std;

int N, M;               // 顶点数、边数
vector<vector<int>> g;  // 邻接矩阵

bool check(vector<int>& path)
{
    int n = path.size();         // 路径长度：path里面每个元素是顶点，需要包含所有顶点且不能重复（除了顶点是起点也是终点，能出现两次）所以长度必须为N + 1
    vector<int> vis(N + 1, 0);   // 访问标记

    // 1. 路径长度必须为 N + 1
    if(n != N + 1)
        return false;

    // 2. 起点与终点相同
    if(path[0] != path[n - 1])
        return false;

    for(int i = 0; i < n - 1; i++)      // 不要越界！！！最后一个顶点就是起点呀
    {
        int u = path[i];     // 当前顶点
        int v = path[i + 1]; // 下一个顶点

        // 3. 顶点不能重复访问
        if(vis[u])
            return false;

        vis[u] = 1;

        // 4. 相邻顶点之间必须存在边
        if(g[u][v] == 0)
            return false;
    }

    return true;
}

int main()
{
    cin >> N >> M;

    // 初始化邻接矩阵（顶点从1开始编号）
    g.assign(N + 1, vector<int>(N + 1, 0)); // 行数  每行再重新分配：每行的元素个数 初始值

    // 无向图建图
    for(int i = 0; i < M; i++)
    {
        int u, v;
        cin >> u >> v;
        g[u][v] = g[v][u] = 1;
    }

    int K;      // 待检验的回路数量
    cin >> K;

    while(K--)
    {
        int n; // 当前路径长度
        cin >> n;

        vector<int> path(n);
        for(int i = 0; i < n; i++)
            cin >> path[i];

        if(check(path))
            cout << "YES" << endl;
        else
            cout << "NO" << endl;
    }
    return 0;
}