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