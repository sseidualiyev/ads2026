// Problem A: 196769. Nugman and Graph

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n; cin >> n;
    vector<vector<long long>> d(n, vector<long long>(n));
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            cin >> d[i][j];
    vector<int> a(n);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        a[i]--;
    }
    vector<bool> used(n, false);
    vector<long long> ans(n);
    for(int k = 0; k < n; k++) {
        int v = a[k];
        used[v] = true;
        for(int i = 0; i < n; i++)
            for(int j = 0; j < n; j++)
                d[i][j] = min(d[i][j], d[i][v] + d[v][j]);
        long long mx = 0;
        for(int i = 0; i < n; i++)
            if(used[i])
                for(int j = 0; j < n; j++)
                    if(used[j])
                        mx = max(mx, d[i][j]);
        ans[k] = mx;    
    }
    for(int i = 0; i < n; i++)
        cout << ans[i] << '\n';
}
