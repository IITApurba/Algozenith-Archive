#include <bits/stdc++.h>
using namespace std;

#define int long long

void solve()
{
    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<pair<int, int>>> adj(n);

    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        u--, v--;
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;

    vector<vector<int>> dist(n, vector<int>(k + 1, LLONG_MAX));

    pq.push({0, 0, 0});
    dist[0][0] = 0;

    while (!pq.empty())
    {
        auto [distance, u, steps] = pq.top();
        pq.pop();

        if (distance > dist[u][steps])
            continue;

        if (steps == k)
            continue;

        for (auto [w, v] : adj[u])
        {
            if (distance + w < dist[v][steps + 1])
            {
                dist[v][steps + 1] = distance + w;
                pq.push({distance + w, v, steps + 1});
            }
        }
    }

    long long ans = LLONG_MAX;
    for (int i = 0; i <= k; i++)
    {
        ans = min(ans, dist[n - 1][i]);
    }
    cout << ans << '\n';
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t = 1;
    cin >> t;

    while (t--)
        solve();

    return 0;
}