#include <iostream>
#include <stack>
#include <string>
using namespace std;

void reversePrint(string s)
{
    stack<char> st;

    // 所有字符依次入栈
    for (char c : s)
        st.push(c);

    // 依次输出栈顶元素并出栈
    while (!st.empty())
    {
        cout << st.top();
        st.pop();
    }

    cout << endl;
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
        reversePrint(s);
    }

    return 0;
}