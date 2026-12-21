#include <iostream>
#include <map>
using namespace std;

using Poly = map<int, long long>;

// 多项式读取
// 指数：e
// 系数：c
// 项数：n
void readPoly(Poly& p)
{
	int n, e;	
	long long c;
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cin >> c >> e;
		p[e] += c;	// 指数相同，合并同类项
	}
}
// 多项式打印
void print(Poly& p)
{
	bool first = true;
	for (auto term : p)  // 遍历每一项
	{
		int e = term.first;			// 指数
		long long c = term.second;  // 系数
		
		if (c == 0)
			continue;
		// 非首项且系数为正，输出加号，负号会自动输出
		if (!first && c > 0)
		{
			cout << "+";
		}
		first = false;

		// 常数项
		if (e == 0)
		{
			cout << c;
			continue;
		}

		// 系数
		if (c == -1)
			cout << "-";
		else if (c != 1)
			cout << c;

		// 输出变量
		cout << "x";

		// 输出指数
		if (e < 0)
			cout << "^(" << e << ")";
		else if (e > 1)
			cout << "^" << e;
	}
	// 所有项的系数都为 0
	if (first)
		cout << 0;

	cout << endl;
}
int main()
{
	int t;
	cin >> t;
	while (t--)
	{
		Poly A, B;
		readPoly(A);
		readPoly(B);

		Poly sum = A, diff = A;

		// 加减法
		for (auto term : B)
		{
			int e = term.first;
			long long c = term.second;

			sum[e] += c;
			diff[e] -= c;
		}

		print(A);
		print(B);
		print(sum);
		print(diff);
		cout << endl;
	}
	return 0;
}