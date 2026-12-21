/*
对象用 .
指针用 ->
主要看定义：
加了*就是指针

核心思路：
	只保留第一次出现的结点
	使用双重循环去除重复结点
*/
#include <iostream>
using namespace std;
struct ListNode
{
	int data;
	ListNode* next;
};

// 双重循环去除重复元素
void remove(ListNode* dummy, int& n)
{
	// 外层：遍历所有结点
	for (ListNode* p = dummy->next; p; p = p->next)
	{
		// 内层：从当前节点p开始，遍历剩余的所有结点，看是否有重复，有就直接去掉
		ListNode* pre = p;
		while (pre->next)
		{
			ListNode* cur = pre->next;
			//如果有重复就删除（修改指向），否则移动
			if (cur->data == p->data)
			{
				pre->next = cur->next;
				delete cur;
				n--;
			}
			else
				pre = cur;
		}
	}
}
int main()
{
	int t;
	cin >> t;
	while(t--)
	{
		int n;
		cin >> n;
		ListNode* dummy = new ListNode{ 0,nullptr };
		ListNode* tail = dummy;

		// 创建链表
		int x;
		for (int i = 0; i < n; i++)
		{
			cin >> x;
			tail->next = new ListNode{ x,nullptr };
			tail = tail->next;
		}

		// 删除重复结点
		remove(dummy, n);

		// 输出链表
		cout << n << ":";
		while (dummy->next)
		{
			ListNode* cur = dummy->next;
			cout << " " << cur->data;
			dummy->next = cur->next;
		}
		if (t > 0)
			cout << endl;
	}
	return 0;
}