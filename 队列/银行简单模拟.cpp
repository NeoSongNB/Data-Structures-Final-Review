#include <iostream>
#include <queue>
using namespace std;

void print(queue<int>& q, bool& first)
{
	if (q.empty())
		return;
	if (!first)
		cout << " ";

	cout << q.front();
	q.pop();
	first = false;
}

int main()
{
	queue<int> A, B;
	int n, x;  // n：顾客总数  x：顾客编号
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cin >> x;
		if (x % 2 == 1)  // 奇数编号去 A
			A.push(x);
		else
			B.push(x);	 // 偶数编号去 B
	}
	bool first = true;

	while (!A.empty() || !B.empty())
	{
		print(A, first);
		print(A, first);
		print(B, first);
	}
	cout << endl;
	return 0;
}