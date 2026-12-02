// Problem E: 252592. Cycle.
#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct edge {int u, v, w;};
int main() {
    int n; cin >> n;
    vector<edge> edges;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            int w; cin >> w;
            if(w != 100000) edges.push_back({i, j, w});
        }
    }
    vector<long long> d(n, 0);
    vector<int> p(n, -1);
    int x = -1;
    for(int i = 0; i < n; ++i) {
        x = -1;
        for(const auto& e : edges) {
            if(d[e.u] + e.w < d[e.v]) {
                d[e.v] = d[e.u] + e.w;
                p[e.v] = e.u;
                if(x == -1) x = e.v;
            }
        }
    }
    if(x == -1) {cout << "NO"; return 0;}
    else {
        for(int i = 0; i < n; ++i) x = p[x];
        vector<int> cycle;
        for(int v = x; ; v = p[v]) {
            cycle.push_back(v);
            if(v == x && cycle.size() > 1) break;
        }
        reverse(cycle.begin(), cycle.end());
        cout << "YES\n" << cycle.size() << '\n';
        for(int v : cycle) cout << v + 1 << ' ';
    }
}
