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

void solve(int n, int m) {
    string s;
    cin >> s;
    
    _vl evens;
    _vl odds;

    F0R(i, n) {
        if(i % 2) {
            odds.pb(s[i] - '0');
        } else {
            evens.pb(s[i] - '0');
        }
    }

    _ll ans = 0;

    _ll curr = 0;
    int count = 0;
    F0R(i, sz(evens)) {
        curr += evens[i];
        if(count >= m) {
            curr -= evens[i - m];
        } else {
            count++;
        }
        ans = max(ans, curr);
    }
    
    curr = 0;
    count = 0;
    F0R(i, sz(odds)) {
        curr += odds[i];
        if(count >= m) {
            curr -= odds[i - m];
        } else {
            count ++;
        }
        ans = max(ans, curr);
    }

    cout << ans << nl;
}

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int n , m;
    cin >> n >> m;

    while(n != 0 and m != 0) {
        solve(n, m);
        cin >> n >> m;
        debug_print("TEST_CASE_DIV_LINE");
    }

    debug_print("EXECUTION_TIME");
    return 0;
}


