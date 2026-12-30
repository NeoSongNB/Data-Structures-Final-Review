#include <iostream>
#include <queue>
using namespace std;
int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        int n;      // 顶点数
        cin >> n;
        // 读取邻接表
        vector<vector<int>> g(n, vector<int>(n,0));  // 邻接表
        for(int i = 0;i < n;i++)
            for(int j = 0;j < n;j++)
                cin >> g[i][j];

        // 初始化BFS
        vector<int> visited(n, 0); // 因为图可能会有环，就会导致BFS递归过程陷入死循环，所以需要visit数组跳过
        queue<int> q;
        // 只需要遍历n个顶点
        for(int i = 0;i < n;i++)
        {
            if(visited[i])
                continue;
            
            q.push(i);      // 第i个顶点
            visited[i] = 1; // 只要入队，就是被访问过了
            while(!q.empty())
            {
                int cur = q.front();
                q.pop();
                cout << cur << " ";   // 直接输出当前顶点编号

                for(int nxt = 0; nxt < n;nxt++) // 代表当前节点的下一个节点（在下一层）   
                {
                    if(g[cur][nxt] == 1 && !visited[nxt])
                    {
                        q.push(nxt);
                        visited[nxt] = 1;
                    }
                }
            }
        }
        cout << endl;
    }
    return 0;
}


// n：顶点数；g：邻接矩阵；visited：访问标记；q：队列
// i：连通分量起点；cur：当前顶点；nxt：邻接顶点
vector<int> visited(n,0);
queue<int> q;
for(int i = 0; i < n; i++)
{
    if(visited[i]) continue;
    q.push(i);
    visited[i] = 1;
    while(!q.empty())
    {
        int cur = q.front(); 
        q.pop();
        cout << cur << " ";
        for(int nxt = 0; nxt < n; nxt++)
        {
            if(g[cur][nxt] == 1 && !visited[nxt])
            {
                q.push(nxt);
                visited[nxt] = 1; // 入队就标记，不能等出队再标记
            }
        }
    }
}

// 汉密尔顿回路判定
// N：顶点数（编号1~N）；g：邻接矩阵；path：待判断路径
// n：路径长度；vis：访问标记；u、v：相邻顶点
bool check(vector<int>& path)
{
    int n = path.size();
    vector<int> vis(N + 1,0);
    if(n != N + 1) return false;
    if(path[0] != path[n-1]) return false;
    for(int i = 0; i < n - 1; i++)
    {
        int u = path[i], v = path[i+1];
        if(u < 1 || u > N || v < 1 || v > N) return false;
        if(vis[u]) return false;
        vis[u] = 1;
        if(g[u][v] == 0) return false;
    }
    return true; // 全部条件检查通过
}