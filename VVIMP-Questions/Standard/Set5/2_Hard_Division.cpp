#include <bits/stdc++.h>
using namespace std;

// divide two POSITIVE numbers using only shifts and subtraction
int dividePositive(int a, int b)
{
    int quotient = 0;

    // try the biggest chunks first: b*2^30, b*2^29, ..., b*2^0
    for (int i = 30; i >= 0; i--)
    {
        // does b * 2^i fit into a?  (a >> i is safe, b << i could overflow)
        if ((a >> i) >= b)
        {
            a -= (b << i);          // remove b * 2^i
            quotient += (1 << i);   // that's 2^i copies of b
        }
    }
    return quotient;
}

int divide(int dividend, int divisor)
{
    // ---------- all the -2^31 cases ----------

    // answer would be 2^31, which doesn't fit
    if (dividend == INT_MIN && divisor == -1)
        return INT_MAX;

    // divisor is -2^31: only -2^31 itself gives 1, everything else gives 0
    if (divisor == INT_MIN)
        return (dividend == INT_MIN) ? 1 : 0;

    // dividend is -2^31: move it one divisor closer to 0 so it can become positive
    if (dividend == INT_MIN)
    {
        if (divisor > 0)
            return divide(dividend + divisor, divisor) - 1;
        else
            return divide(dividend - divisor, divisor) + 1;
    }

    // ---------- normal case: both safe to make positive ----------

    bool negative = (dividend < 0) != (divisor < 0);

    int a = abs(dividend);
    int b = abs(divisor);

    int q = dividePositive(a, b);

    return negative ? -q : q;
}

void solve()
{
    int dividend, divisor;
    cin >> dividend >> divisor;
    cout << divide(dividend, divisor) << "\n";
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    cin >> t;

    while (t--)
        solve();

    return 0;
}