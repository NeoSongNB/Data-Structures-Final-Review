#include <iostream>
#include <stack>
#include <string>
using namespace std;

void replace(string s)
{
	stack<char> st;
	// 构建栈：同时执行退格/变换@的操作
	for (char c : s)
	{
		if (c != '#')
		{
			st.push(c);
		}
		else if (!st.empty())
		{
			if (st.top() == '@')
				st.pop();
			else
				st.top() = '@';
		}
	}

	// 恢复顺序并输出
	stack<char> tmp;
	while (!st.empty())
	{
		tmp.push(st.top());
		st.pop();
	}
	while (!tmp.empty())
	{
		cout << tmp.top();
		tmp.pop();
	}
	cout << endl;
}
int main()
{
	int t;
	cin >> t;
	while (t--)
	{
		string s;
		cin >> s;
		replace(s);
	}
	return 0;
}