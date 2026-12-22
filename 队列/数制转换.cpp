#include <iostream>
#include <stack>
#include <queue>
using namespace std;

int main()
{
    int t;
    cin >> t;

    while (t--)
    {
        double n;
        int k;
        cin >> n >> k;

        stack<int> s;  // 存储整数部分
        queue<int> q;  // 存储小数部分

        string digit = "0123456789ABCDEF";

        // 处理负数
        if (n < 0)
        {
            cout << "-";
            n = -n;
        }

        // 拆分整数部分和小数部分
        long long a = (long long)n;
        double b = n - a;

        // 整数部分：除k取余
        if (a == 0)
            s.push(0);

        while (a > 0)
        {
            s.push(a % k);
            a /= k;
        }

        // 小数部分：乘k取整
        for (int i = 0; i < 3; i++)
        {
            b *= k;
            int x = (int)b;
            q.push(x);
            b -= x;
        }

        // 输出整数部分
        while (!s.empty())
        {
            cout << digit[s.top()];
            s.pop();
        }

        cout << ".";

        // 输出小数部分
        while (!q.empty())
        {
            cout << digit[q.front()];
            q.pop();
        }

        cout << endl;
    }

    return 0;
}