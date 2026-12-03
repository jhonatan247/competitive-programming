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
#define rall(a) a.rbegin(), a.rend()
#define mp make_pair
#define pb push_back
#define fr first
#define sc second
#define lb lower_bound
#define ub upper_bound
#define ins insert

const char nl = '\n';

_vi compute_pi(const _vi &p) {
    int n = sz(p);
    _vi pi(n, 0);
    
    int len = 0;
    int i = 1;
    
    while(i < n) {
        if(p[i] == p[len]) {
            pi[i++] = ++len;
        } else if(len > 0) {
            len = pi[len - 1];
        } else {
            i++;
        }
    }

    return pi;
}

void solve() {
    int n, w;
    cin >> n >> w;
    
    _vi A(n);
    F0R(i, n) {
        cin >> A[i];
    }

    _vi B(w);
    F0R(i, w) {
        cin >> B[i];
    }
    
    if(w == 1) {
        cout << n << nl;
        return;
    }

    _vi p_diff(n + w - 1);
    
    int prev = B[0];
    FOR(i, 1, w) {
        p_diff[i - 1] = B[i] - prev;
        prev = B[i];
    }
    p_diff[w - 1] = INT_MAX;

    prev = A[0];
    FOR(i, 1, n) {
        p_diff[i + w - 1] = A[i] - prev;
        prev = A[i];
    }

    const _vi &pi = compute_pi(p_diff);

    int ans = 0;
    FOR(i, w, sz(pi)) {
        if(pi[i] == w - 1) ans++;
    }

    cout << ans << nl;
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


