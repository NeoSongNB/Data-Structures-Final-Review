#include <iostream>
#include <stack>
#include <string>
#include <algorithm>
using namespace std;


int main()
{
	int t;
	cin >> t;
	cin.ignore();		// 忽略换行符，避免误读
	while (t--)
	{
		string s, result;
		getline(cin, s);
		stack<char> st;

		// 装栈，并执行退格/压入操作
		for (char c : s)
		{
			if (c == '#')
			{
				if (!st.empty())
					st.pop();		// 如果是空的就不执行任何操作
			}
			else
				st.push(c);
		}
		// 倒着装进字符串中
		while (!st.empty())
		{
			result += st.top();  
			st.pop();
		}
		// 反转字符串
		reverse(result.begin(), result.end());
		
		// 输出
		if (result.empty())
			cout << "NULL" << endl;
		else
			cout << result << endl;
	}
	return 0;
}