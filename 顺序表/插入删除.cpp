/*
 注意插入删除的范围
 格式问题：行尾有空格和换行
 插入：向后移动，从数组末尾开始
 删除：向前覆盖，从pos开始
*/

#include <iostream>
using namespace std;
const int maxn = 1000;
int a[maxn + 1];  // 数组越界
int n;

void print()
{
	cout << n << " ";
	for (int i = 1; i <= n; i++)
	{
		cout << a[i] << " ";
	}
	cout << endl;
}

int main()
{

	cin >> n;
	for (int i = 1; i <= n; i++)
		cin >> a[i];
	print();

	int pos, num;
	// 插入
	for (int k = 1; k <= 2; k++)
	{
		cin >> pos >> num;
		if (pos > n + 1 || pos < 1 || n == maxn + 1) // 爆满 无法再插入  
		{
			cout << "error" << endl;
			continue;
		}
		// 向后移动移出位置
		for (int i = n; i >= pos; i--)
		{
			a[i + 1] = a[i];
		}
		a[pos] = num;
		n += 1;
		print();
	}

	// 删除
	for (int k = 1; k <= 2; k++)
	{
		cin >> pos;
		if (pos > n || pos < 1)
		{
			cout << "error" << endl;
			continue;
		}
		for (int i = pos; i < n; i++)
		{
			a[i] = a[i + 1];
		}
		n -= 1;
		print();
	}

	// 查找
	for (int k = 1; k <= 2; k++)
	{
		cin >> pos;
		if (pos > n || pos < 1)
		{
			cout << "error" << endl;
			continue;
		}
		cout << a[pos];
		if (k == 1)
			cout << endl;
	}
	return 0;
}