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

typedef vector<_vi> _vvi;
typedef vector<_vb> _vvb;
typedef vector<_vs> _vvs;
typedef vector<_vd> _vvd;
typedef vector<_vl> _vvl;
typedef vector<_vcd> _vvcd;
typedef vector<_vpi> _vvpi;
typedef vector<_vpl> _vvpl;

#define F0R(i, a) for (int i=0; i<(a); i++)
#define F0Rd(i,a) for (int i = (a)-1; i >= 0; i--)
#define FOR(i, a, b) for (int i=a; i<(b); i++)
#define FORd(i,a,b) for (int i = (b)-1; i >= a; i--)
#define TRAV(a,x) for (auto& a : x)
#define TRAVd(a,x) for (auto a = x.rbegin(); a != x.rend(); ++a)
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

const _ll MX = 200001;

void solve() {
    int n, m;
    cin >> n >> m;
    n++; 
    _vvpl adj(n);
    _vvl dp(n);
    F0R(i, m) {
        _ll u, v, c;
        cin >> u >> v >> c;
        
        adj[u].pb(mp(c, v));
        adj[v].pb(mp(c, u));
        dp[u].pb(-1);
        dp[v].pb(-1);
    }

    F0R(i, n) {
        sort(all(adj[i]));
    }

    debug(dp);
    debug(adj);

    auto dfs = [&](this auto const& self, int i, int j) -> _ll {
        if (j >= sz(adj[i])) return 0;
        if (dp[i][j] != -1) return dp[i][j];

        int nxt_v = (int)adj[i][j].sc;
        _ll w = adj[i][j].fr;

        auto start_it = upper_bound(all(adj[nxt_v]), mp(w, MX));
        int start_j = (int)(start_it - adj[nxt_v].begin());

        _ll take = w + self(nxt_v, start_j);
        _ll skip = self(i, j + 1);
        dp[i][j] = max(take, skip);

        return dp[i][j];
    };


    _ll ans = 0;
    FOR(i, 1, n) {
        ans = max(ans, dfs(i, 0));
    }

    cout << ans << nl;
}

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int T = 1;
    cin >> T;

    while(T--) {
        solve();
        debug_print("TEST_CASE_DIV_LINE");
    }

    debug_print("EXECUTION_TIME");
    return 0;
}


