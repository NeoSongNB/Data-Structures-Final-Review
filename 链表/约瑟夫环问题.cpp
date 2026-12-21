#include <iostream>
using namespace std;
struct ListNode
{
	int data;
	ListNode* next;
};
int main()
{
	int t;
	cin >> t;
	while (t--)
	{
		// 有N个人参与游戏，编号从1到N，从第S个人开始 数到K的人出列。
		int n, k, s;
		cin >> n >> k >> s;

		ListNode* head = new ListNode{ 1,nullptr };
		ListNode* tail = head;  // 只是初始化，尚未成环

		// 创建链表（未成环）
		for (int i = 2; i <= n; i++)
		{
			tail->next = new ListNode{ i, nullptr };
			tail = tail->next;
		}
		tail->next = head;  // 形成闭环

		// 找到起始位置的前驱结点
		ListNode* pre = tail;
		for (int i = 1; i < s; i++)
		{
			pre = pre->next;
		}

		// 只要剩余人数 > 1 就继续报数
		while (pre->next != pre)
		{
			for (int i = 1; i < k; i++)
				pre = pre->next;
			// 删除结点
			ListNode* cur = pre->next;
			pre->next = cur->next;
			cout << cur->data << " ";
			delete cur;
		}
		cout << pre->data << " " << endl;
	}
	return 0;
}