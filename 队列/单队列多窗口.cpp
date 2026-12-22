#include <iostream>
#include <queue>
#include <iomanip>
#include <algorithm>
using namespace std;
struct Customer
{
	int t;	// 到达时间
	int p;	// 业务处理所需时间
};

int main()
{
	int n, k; // n：顾客总数 k：窗口数量
	queue<Customer> q;	// 顾客等待队列
	cin >> n;

	// 所有顾客按到达顺序入队
	for (int i = 0; i < n; i++)
	{
		Customer c;
		cin >> c.t >> c.p;
		q.push(c);
	}

	cin >> k;
	int finish[10] = { 0 };		// 每个窗口当前业务的完成时间：记录每个窗口何时能接待下一位顾客
	int sumWait = 0;			// 总等待时间
	int maxWait = 0;			// 最长等待时间
	int lastFinish = 0;			// 最后完成时间

	while (!q.empty())
	{
		Customer c = q.front();
		q.pop();

		int pos = 0;			// 当前顾客选择的窗口下标（每次处理一个顾客，pos都会重新初始化为0）

		// 本质：遍历数组寻找最小值下标
		// 寻找可用窗口
		for (int i = 0; i < k; i++)
		{
			// 如果窗口空闲直接选择
			if (finish[i] <= c.t)  // 优先级：最早开始、最小编号
			{
				pos = i;	// 选择窗口
				break;
			}
			// 如果窗口忙碌，比较哪个窗口更早完成
			// 当前顾客遍历过程中，暂时找到的最佳窗口下标（i >= pos）：所有窗口都不空闲，就会选到最早完成的
			if (finish[i] < finish[pos])	
				pos = i;
		}

		int start = max(c.t, finish[pos]);	// 开始办理的时间（无缝衔接）
		int wait = start - c.t;				// 顾客等待时间
		finish[pos] = start + c.p;			// 更新窗口完成时间

		sumWait += wait;					// 求和，记录所有顾客的等待时长
		maxWait = max(maxWait, wait);		// 记录单个顾客的最长等待时间
		lastFinish = max(lastFinish, finish[pos]);
	}

	cout << fixed << setprecision(1)
		<< (double)sumWait / n << " "
		<< maxWait << " "
		<< lastFinish << endl;

	return 0;
}