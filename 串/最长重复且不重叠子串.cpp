#include <iostream>
#include <string>
using namespace std;
int main()
{
	int t;
	cin >> t;
	while (t--)
	{
		// 待处理的字符串
		string s;
		cin >> s;

		int n = s.size(); // 字符串长度
		int ans = 0;	  // 最长重复子串长度

		// i：第一个子串的起始位置
		for (int i = 0; i < n; i++)
		{
			for (int j = i + 1; j < n; j++)		// j：第二个子串的起始位置
			{
				int len = 0;
				// 不越界			不重叠			对应字符相同			= 最长重复子串
				while (j + len < n && i + len < j && s[i + len] == s[j + len])  // 暴力循环判断子串是否相等
					len++;
				ans = max(ans, len);
			}
		}
		cout << (ans == 0 ? -1 : ans) << endl;
	}
	return 0;
}