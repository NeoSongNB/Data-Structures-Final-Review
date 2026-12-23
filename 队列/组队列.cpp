#include <iostream>
#include <queue>
#include <map>
#include <string>
using namespace std;
int main()
{
	int t, n, x;	// t：组数 n：当前组的成员数量 x：成员编号
	cin >> t;

	map<int, int> group;	// key：成员编号 value：所属组编号  记录每一个成员的组号
	queue<int> q;			// 总队列，存储各组的排队顺序
	queue<int> team[10];	// 成员队列，存储每个组的内部成员。每个队列元素是一个组

	// 记录每一个组员的组号
	for (int i = 0; i < t; i++)
	{
		cin >> n;		// 当前组的成员数量
		for (int j = 0; j < n; j++)
		{
			cin >> x;	// 每个组员
			group[x] = i;	// 对应记录组号
		}
	}

	string op;			// 操作命令
	bool first = true;	// 是否为第一个输出的元素 控制输出空格
	while (cin >> op && op != "STOP")
	{
		if (op == "ENQUEUE")
		{
			cin >> x;
			int g = group[x];		// 入队成员的组号
			// 当前队列还没有 g 组
			if (team[g].empty())		
				q.push(g);		// 创建一个组

			team[g].push(x);	// 成员进组
		}
		else if (op == "DEQUEUE")
		{
			int g = q.front();		// 首当其冲
			if (!first)
				cout << " ";
			cout << team[g].front();
			team[g].pop();
			first = false;
			if (team[g].empty())
				q.pop();
		}
	}
	cout << endl;
	return 0;
}