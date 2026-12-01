#include <bits/stdc++.h>
using namespace std;

#define int long long

int n, q;
int target_sum;

int arr[105];
int dp[101][100001];    // dp[i][sum]: -1 = not computed, 0/1 = answer

// can items from index i to n-1 make exactly 'sum'?
int rec(int i, int sum)
{
    // base case
    if (sum == 0)
        return 1;

    // pruning
    if (i >= n || sum < 0)
        return 0;

    // cache check
    if (dp[i][sum] != -1)
        return dp[i][sum];

    // transition
    int take, not_take;
    take = rec(i + 1, sum - arr[i]);
    not_take = rec(i + 1, sum);

    // save and return
    return dp[i][sum] = take || not_take;
}

// prints the indices of ONE valid subset, in increasing order
void print_rec(int i, int sum)
{
    // base case: subset complete
    if (sum == 0 || i >= n)
        return;

    if (rec(i + 1, sum - arr[i]))       // taking i still leads to a solution
    {
        cout << i << " ";
        print_rec(i + 1, sum - arr[i]);
    }
    else                                // must skip i
    {
        print_rec(i + 1, sum);
    }
}

void solve()
{
    cin >> n >> q;

    for (int i = 0; i < n; i++)
        cin >> arr[i];

    memset(dp, -1, sizeof(dp));

    for (int k = 0; k < q; k++)
    {
        cin >> target_sum;

        if (rec(0, target_sum))
        {
            cout << 1 << "\n";
            // to see the subset while testing:
            // print_rec(0, target_sum); cout << "\n";
        }
        else
            cout << -1 << "\n";
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;

    while (t--)
        solve();

    return 0;
}