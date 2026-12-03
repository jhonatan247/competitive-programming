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
#define TRAVd(a,x) for (auto a = x.rbegin(); a != x.rend(); ++a)
#define P_TRAV(k, a, x) for (auto& [k, a] : x)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()

const char nl = '\n';

void solve() {
    _ll a, x, k;
    cin >> a >> x >> k;

    int p_cnt = 40;
    _vl p_sum(p_cnt + 1);
    p_sum[0] = 0;

    FOR(i, 1, p_cnt + 1) {
        p_sum[i] = p_sum[i - 1] + (1ll << (i - 1));
    }

    _ll currS = a;
    _ll currA = 0;
    while(currS > currA) {
        _ll nextS = currS + x;

        auto it = p_sum.begin();
        while(currA + *it < nextS) {
            _ll miss = nextS - currA;
            it = lower_bound(all(p_sum), miss);
            int cnt = (it - p_sum.begin());
            nextS += x * cnt;
        }
        it--;
        int cnt = it - p_sum.begin();
        currA += *it;
        currS += cnt * x;
        if(!k) break;
        else k--;
    }

    cout << currS << nl;
    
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


