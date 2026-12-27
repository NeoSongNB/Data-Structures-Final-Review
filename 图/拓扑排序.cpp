/*
    拓扑排序：
    将有先后依赖关系的节点排成一个线性序列
*/
#include <iostream>
using namespace std;
int n;              // 顶点数
int g[1000][1000];  // 邻接矩阵
int vis[1000];      // 访问标记

void topo()
{
    // 一共需要选出 n 个顶点
    for(int k = 0; k < n; k++)
    {
        int v = -1; // 本轮选中的顶点
        // 寻找入度为 0 且 编号最小的顶点：是为了选其当做出发顶点（指向尚未排序子图）|| 另一种理解：选择没有剩余前置依赖的顶点，作为拓扑序列的下一个元素
        for(int i = 0;i < n;i++)
        {
            if(vis[i])
                continue;
            int in = 0;     // 顶点 i 的入度
            for(int j = 0;j < n;j++)
                in += g[j][i];
            if(in == 0)
            {
                v = i;      //为什么找到后就 break？因为 i 从 0 开始递增，找到的第一个入度为 0 的未访问顶点，一定是符合条件且编号最小的顶点。
                break;
            }
        }
        // 找不到入度为0的顶点，说明剩余部分存在环
        if(v == -1)     // 存在环的图：不存在合法的拓扑序列
            break;
        // 输出并标记：表示这个顶点已经处理完成，后续不再需要它了
        cout << v << " ";
        vis[v] = 1;

        // 删除从顶点 v 出发的所有边：解除依赖关系，为选取下一个出发顶点（入度为0）做准备 || 解除其他顶点对当前顶点 v 的依赖，使后续顶点的入度减少。
        for(int j = 0;j < n;j++)
            g[v][j] = 0;
    }
    cout << endl;
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        cin >> n;
        // 初始化访问标记
        for(int i = 0; i < n; i++)
            vis[i] = 0;
        // 输入邻接矩阵
        for(int i = 0;i < n;i++)
            for(int j = 0;j < n;j++)
                cin >> g[i][j];
        topo();
    }
    return 0;
}