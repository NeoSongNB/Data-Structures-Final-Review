#include <iostream>
#include <string>
using namespace std;

int main()
{
    int t;   // 测试组数
    cin >> t;

    while (t--)
    {
        string p;  // 原字符串
        int n;     // 待查找的字符串数量
        cin >> p >> n;

        for (int i = 0; i < n; i++)  // i：当前查询编号
        {
            string s;        // 待查找的字符串
            cin >> s;

            int cnt = 0;     // 出现次数
            size_t pos = 0;  // 查找的起始位置

            while ((pos = p.find(s, pos)) != string::npos)      // 注意更新pos
            {
                cnt++;
                pos++;  // 从匹配位置的下一个字符继续查找
            }

            cout << s << ":" << cnt << endl;
        }
    }
    return 0;
}