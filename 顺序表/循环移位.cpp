/*
核心：数组元素的位置不动，改变打印的起始位置start，即可实现循环移位
移动：
左加右减实现循环，减的时候可能出现负数，因此需要加上一个正数规避越界风险
*/
#include <iostream>
#include <vector>
using namespace std;
int n;
int start;
vector<int> a;
void print()
{
	for (int i = 0; i < n; i++)
		cout << a[(start + i) % n] << " ";

	cout << endl;
}
int main()
{
	cin >> n;
	a.resize(n);

	for (int i = 0; i < n; i++)
	{
		cin >> a[i];
	}
	print();
	int dir, k;
	for (int i = 1; i <= 2;i++)
	{
		cin >> dir >> k;

		k %= n;
		// 左移
		if (dir == 0)
			start = (start + k) % n;
		// 右移
		else if (dir == 1)
			start = (start + n - k) % n;
		print();
	}
	return 0;
}