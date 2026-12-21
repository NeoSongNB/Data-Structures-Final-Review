#include <iostream>
#include <stack>
using namespace std;

void convert(long long n, int k)
{
	stack<int> st;
	// 0在任何进制都是0
	if (n == 0)
	{
		cout << 0 << endl;
		return;
	}
	// 处理负数
	if (n < 0)
	{
		cout << "-";
		n = -n;
	}
	// 比如十进制转换为二进制：模二反向取余
	while (n != 0)
	{
		st.push(n % k);
		n /= k;
	}
	while (!st.empty())
	{
		int x = st.top();
		if (x < 10)
			cout << x;
		else
			cout << char('A' + x - 10);
		st.pop();
	}
	cout << endl;
}
// k：目标转换进制
// n：需要被转换的十进制数
int main()
{
	int t, k;
	long long n;
	cin >> t;
	while (t--)
	{
		cin >> n >> k;
		convert(n, k);
	}
	return 0;
}