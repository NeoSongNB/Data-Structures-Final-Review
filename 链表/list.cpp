#include <iostream>
#include <list>
#include <string>
using namespace std;
int main()
{

        string s;
        while (getline(cin, s))
        {
            list<char> text;
            auto it = text.begin();
            for (char c : s)
            {
                if (c == '[')
                    it = text.begin();
                else if (c == ']')
                    it = text.end();
                else
                {
                    it = text.insert(it, c);
                    it++;
                }
            }
            for (char c : text)
            {
                cout << c;
            }
            cout << endl;
        }
  return 0;
}


