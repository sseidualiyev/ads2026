// Problem B: 194603. Red Riding Hood and Long Journey
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
using ll = long long;

const ll inf = 1e18;
vector<ll> dij(int s, vector<vector<pair<int, int>>>& g) {
    vector<ll> d(g.size(), inf);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;
    d[s] = 0;
    q.push({0, s});
    while(!q.empty()) {
        auto [w, v] = q.top();
        q.pop();
        if(w != d[v]) continue;
        for(auto [u, c] : g[v]) {
            if(d[v] + c < d[u]) {
                d[u] = d[v] + c;
                q.push({d[u], u});
            }
        }
    }
    return d;
}
int main() {
    int n, m; cin >> n >> m;
    vector<vector<pair<int, int>>> g(n);
    while(m--) {
        int u, v, w; cin >> u >> v >> w;
        u--; v--;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    int s, a, b, t; cin >> s >> a >> b >> t;
    s--; a--; b--; t--;
    auto x = dij(s, g);
    auto y = dij(a, g);
    auto z = dij(b, g);
    ll ans = min(x[a] + y[b] + z[t], x[b] + z[a] + y[t]);
    cout << (ans >= inf ? -1 : ans);
}
