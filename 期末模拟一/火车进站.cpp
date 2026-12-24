#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;
int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        int n;          // 火车数量
        string in;      // 入站顺序
        string out;     // 出站顺序
        cin >> n >> in >> out;

        stack<char> s;      // 模拟火车轨道栈
        vector<string> ops; // 记录每次进站出站的操作序列
        int j = 0;          // 指向当前等待出站的火车

        // 模拟进站
        for(int i = 0;i < n;i++)
        {
            s.push(in[i]);
            ops.push_back("in");

            // 只要站内有车且栈顶火车恰好是当前需要出站的火车，就立即出站
            // 火车直接进站，如果当前这列在站中，且是能够出站的火车，刚好是出队序列栈顶的火车
            // 就直接让他出站。
            while(!s.empty() && j < n && s.top() == out[j])
            {
                s.pop();
                ops.push_back("out");
                j++;
            }
        }
        if(j == n)
        {
            cout << "Yes" << endl;
            for(string op : ops)
            {
                cout << op << endl;
            }
        }
        else
        {
            cout << "No" << endl;
        }
        cout << "FINISH" << endl;
    }
    return 0;
}