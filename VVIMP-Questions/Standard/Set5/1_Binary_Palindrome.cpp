#include <bits/stdc++.h>
using namespace std;

#define int long long

vector<int> pal;    // pal[i] = (i+1)-th binary palindrome

// number -> binary string, e.g. 6 -> "110"
string toBinary(int x)
{
    string s = "";
    while (x > 0)
    {
        s += char('0' + (x % 2));
        x /= 2;
    }
    reverse(s.begin(), s.end());
    return s;
}

// binary string -> number, e.g. "110" -> 6
int toNumber(string s)
{
    int x = 0;
    for (char c : s)
        x = x * 2 + (c - '0');
    return x;
}

void precompute()
{
    int len = 1;                        // length of palindrome in bits
    while (pal.size() < 1000000)
    {
        int half = (len + 1) / 2;       // bits in the first half

        // every first half that starts with 1: 100..0 to 111..1
        for (int prefix = (1LL << (half - 1)); prefix < (1LL << half); prefix++)
        {
            string first = toBinary(prefix);        // e.g. "10"
            string second = first;
            reverse(second.begin(), second.end());  // e.g. "01"

            // odd length: middle bit is shared, so drop it from the mirror
            if (len % 2 == 1)
                second = second.substr(1);          // "01" -> "1"

            pal.push_back(toNumber(first + second)); // "10" + "01" = "1001"

            if (pal.size() == 1000000)
                break;
        }
        len++;
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    precompute();       // build all answers once

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;
        cout << pal[n - 1] << "\n";
    }

    return 0;
}