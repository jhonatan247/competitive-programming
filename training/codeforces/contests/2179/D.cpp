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

bool comparator(int a, int b) {
    int cnt_a = 0;
    while(a & 1) {
        cnt_a ++;
        a >>= 1;
    }

    int cnt_b = 0;
    while(b & 1) {
        cnt_b ++;
        b >>= 1;
    }

    if(cnt_a == cnt_b) {
        return a < b;
    }
    return cnt_a > cnt_b;
}

void solve() {
    int n;
    cin >> n;
    
    int pow = 1 << n;
    _vi ans(pow);
    F0R(i, pow) {
        ans[i] = i;
    }

    sort(all(ans), comparator);

    F0R(i, pow) {
        if(i) cout << ' ';
        cout << ans[i];
    }
    cout << nl;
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


