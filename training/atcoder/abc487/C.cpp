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

typedef tuple<int,int,int> _ti;
typedef tuple<_ll,_ll,_ll> _tl;
typedef vector<_ti> _vti;
typedef vector<_tl> _vtl;

#define _fr(x) get<0>(x)
#define _sc(x) get<1>(x)
#define _th(x) get<2>(x)
#define _fo(x) get<3>(x)
#define mt(...) make_tuple(__VA_ARGS__)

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

void solve() {
    int n;
    cin >> n;
    
    _vvi bread(n, _vi(n));
    F0R(i, n) {
        F0R(j, n) {
            cin >> bread[i][j];
        }
    }

    _vvb visited(n, _vb(n, false));

    queue<_ti> bfs;
    bfs.push(mt(0, 0, 1));

    _vpi moves;
    moves.pb(mp(1, 0));
    moves.pb(mp(0, 1));
    moves.pb(mp(-1, 0));
    moves.pb(mp(0, -1));

    while(sz(bfs)) {
        auto [y, x, cnt] = bfs.front();
        bfs.pop();

        if(y == n - 1 and x == n - 1) {
            cout << cnt << nl;
            return;
        }
        
        P_TRAV(dy, dx, moves) {
            int next_y = y + dy;
            int next_x = x + dx;
            int next_cnt = cnt + 1;

            if(next_y < 0 or next_y >= n) continue;
            if(next_x < 0 or next_x >= n) continue;
            if(visited[next_y][next_x]) continue;

            if(next_cnt % 2 and bread[next_y][next_x] <= bread[y][x]) continue;
            if(next_cnt % 2 == 0 and bread[next_y][next_x] >= bread[y][x]) continue;

            bfs.push(mt(next_y, next_x, next_cnt));
            visited[next_y][next_x] = true;
        }
    }

    cout << -1 << nl;
    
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


