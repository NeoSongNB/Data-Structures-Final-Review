#include <iostream>
using namespace std;
const int maxn = 1000;
int a[maxn + 1];  // 数组越界
int n;
int item[maxn + 1];

void print()
{
    // 空表记得返回！！！否则会重复输出
	if (n == 0)
	{
		cout << "0" << endl;
		return;
	}

	cout << n << " ";
	for (int i = 1; i <= n; i++)
	{
		cout << a[i] << " ";
	}
	cout << endl;
}

void multiInsert(int pos, int k, int item[])
{
	if (pos < 1 || pos > n + 1 || k <= 0||k > maxn - n)  // 位置不够
		return;
	// 向右移动k个位置
	for (int i = n; i >= pos; i--)
	{
		a[i + k] = a[i];
	}
	// 插入k个数据
	for (int i = 1; i <= k; i++)
	{
		a[pos + i - 1] = item[i];
	}
	n += k;
}

void multiDel(int pos, int k)
{
	if (pos < 1 || pos > n || k <= 0 || k > n - pos + 1) // 不够删（删太多了）
		return;
	// 向左移动k个位置
	for (int i = pos; i <= n - k; i++)  // 注意这里i的范围 不能越过末尾（删除之后末尾已经变成n-k）
	{
		a[i] = a[i + k];
	}
	n -= k;
}

int main()
{
	cin >> n;
	for (int i = 1; i <= n; i++)
		cin >> a[i];
	print();

	int pos, k, x;
	cin >> pos >> k;
    // 防止漏输入和数组越界
	for (int i = 1; i <= k; i++)
	{
		cin >> x;
		if (i <= maxn)
			item[i] = x;
	}
	multiInsert(pos, k, item);
	print(); // 任务失败也要输出！！！ 不能直接封装在原函数中

	cin >> pos >> k;
	multiDel(pos, k);
	print();

	return 0;
}