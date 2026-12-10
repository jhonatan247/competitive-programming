#ifdef LOCAL
    #include <local/debug.h>
#else
    #define debug(...) ((void)0)
    #define debug_print(...) ((void)0)
#endif

#include <bits/stdc++.h>
#include <cassert>

using namespace std;

typedef int64_t _ll;
typedef long double _ld;
typedef complex<_ld> _cd;

typedef pair<int, int> _pi;
typedef pair<_ll,_ll> _pl;
typedef pair<_ld,_ld> _pd;

typedef vector<int> _vi;
typedef vector<bool> _vb;
typedef vector<string> _vs;
typedef vector<_ld> _vd;
typedef vector<_ll> _vl;
typedef vector<_cd> _vcd;
typedef vector<_pi> _vpi;
typedef vector<_pl> _vpl;

#define F0R(i, a) for (int i=0; i<(a); i++)
#define F0Rd(i,a) for (int i = (a)-1; i >= 0; i--)
#define FOR(i, a, b) for (int i=a; i<(b); i++)
#define FORd(i,a,b) for (int i = (b)-1; i >= a; i--)
#define TRAV(a,x) for (auto& a : x)
#define TRAVd(a,x) for (auto& a : views::reverse(x))
#define P_TRAV(k, a, x) for (auto& [k, a] : x)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()
#define rall(a) a.rbegin(), a.rend()
#define mp make_pair
#define pb push_back
#define fr first
#define sc second
#define lb lower_bound
#define ub upper_bound
#define ins insert

const char nl = '\n';

int solve() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> p(n, -1);
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) {
        cin >> p[i];
        p[i]--;
        adj[p[i]].push_back(i);
    }

    vector<int> leaves;
    for (int i = 0; i < n; i++) {
        if (adj[i].empty()) leaves.push_back(i);
    }

    // For each leaf, collect all its strict ancestors
    vector<vector<int>> ancestors(leaves.size());
    for (int idx = 0; idx < (int)leaves.size(); idx++) {
        int curr = p[leaves[idx]];
        while (curr != -1) {
            ancestors[idx].push_back(curr);
            curr = p[curr];
        }
    }

    vector<bool> used_dest(n, false);
    vector<int> ans(n, -1);

    auto check_valid = [&]() -> bool {
        // Build reverse graph to check if every node can reach 0
        vector<vector<int>> rev(n);
        for (int u = 0; u < n; u++) {
            for (int v : adj[u]) rev[v].push_back(u);
            if (ans[u] != -1) rev[ans[u]].push_back(u);
        }
        vector<bool> vis(n, false);
        queue<int> q;
        q.push(0);
        vis[0] = true;
        int cnt = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cnt++;
            for (int prev : rev[u]) {
                if (!vis[prev]) {
                    vis[prev] = true;
                    q.push(prev);
                }
            }
        }
        return cnt == n;
    };

    auto backtrack = [&](auto& self, int idx) -> bool {
        if (idx == (int)leaves.size()) {
            return check_valid();
        }
        int leaf = leaves[idx];
        for (int dest : ancestors[idx]) {
            if (!used_dest[dest]) {
                used_dest[dest] = true;
                ans[leaf] = dest;
                if (self(self, idx + 1)) return true;
                used_dest[dest] = false;
                ans[leaf] = -1;
            }
        }
        return false;
    };

    if (backtrack(backtrack, 0)) {
        for (int i = 0; i < n; i++) {
            cout << ans[i] + 1 << (i + 1 == n ? "" : " ");
        }
        cout << "\n";
    } else {
        cout << "*\n";
    }
    return 0;
}

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int T = 1;
    #ifdef LOCAL
    debug_print("LOCAL_MULTI_TEST_CASE_WARNING");
    cin >> T;
    #endif

    while(T--) {
        solve();
        debug_print("TEST_CASE_DIV_LINE");
    }

    debug_print("EXECUTION_TIME");
    return 0;
}

