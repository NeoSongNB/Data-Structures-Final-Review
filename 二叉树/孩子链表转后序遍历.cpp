#include <iostream>
#include <vector>
using namespace std;

vector<char> val;           // 存储节点的值（值的类型为字符）
vector<vector<int>> child;  // 存储每个结点的孩子下标

void dfs(int cur)
{
    // 先递归访问所有孩子
    for (int nxt : child[cur])
        dfs(nxt);

    // 最后访问当前结点
    cout << val[cur];
}

int main()
{
    int n, r; // 结点数、根结点下标
    cin >> n >> r;

    val.resize(n);
    child.resize(n);

    // 建树
    for (int i = 0; i < n; i++)
    {
        cin >> val[i];

        int x; // 孩子结点的下标
        while (cin >> x && x != -1)
            child[i].push_back(x);
    }

    dfs(r);
    cout << endl;
    return 0;
}