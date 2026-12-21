/*
题目还要求了嵌套的顺序必须正确，所以匹配的一定是相邻的。
不能越过栈顶去和栈底的括号进行匹配。

*/
#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool check(const string& s)
{
    stack<char> st;

    for (char c : s)
    {
        // 左括号直接入栈
        if (c == '(' || c == '[' || c == '{')
        {
            st.push(c);
        }
        // 右括号进行匹配
        else if (c == ')' || c == ']' || c == '}')
        {
            if (st.empty())     // 不要漏到这里的判空操作，不然会执行异常。
                return false;

            char left = st.top();

            // 括号类型不匹配
            if ((c == ')' && left != '(') ||
                (c == ']' && left != '[') ||
                (c == '}' && left != '{'))
            {
                return false;
            }

            st.pop();
        }
    }

    return st.empty();
}

int main()
{
    int t;
    cin >> t;
    cin.ignore();

    while (t--)
    {
        string s;
        getline(cin, s);

        cout << (check(s) ? "ok" : "error") << '\n';
    }

    return 0;
}