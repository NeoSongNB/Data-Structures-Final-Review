#include <iostream>
#include <queue>
using namespace std;
// n：入队操作次数（n个入队字母）
// k：出队操作次数
int main()
{
	queue<char> q;
	int n, k;
	char c;
	// 入队
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cin >> c;
		q.push(c);
	}
	// 输出队头队尾
	if (!q.empty())
		cout << q.front() << " " << q.back();
	cout << endl;

	// 出队
	cin >> k;
	while (k-- && !q.empty())
		q.pop();
	// 输出剩余元素
	while (!q.empty())
	{
		cout << q.front() << " ";
		q.pop();
	}
	cout << endl;
	return 0;
}