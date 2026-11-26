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

void solve() {
    int n;
    cin >> n;
    
    vector<int> arr(n);
    _vi colors;
    colors.pb(-1);
    _vi dist(n);
    int _prev = -1;
    F0R(i, n) {
        cin >> arr[i];

        if(arr[i] != _prev) {
            colors.pb(i);
        }
        dist[i] = sz(colors) - 1;
        _prev = arr[i];
    }
    colors.pb(-1);


    F0R(i, n) {
        if(i) cout << ' ';

        int color = dist[i];
        int prev = colors[color - 1];
        int next = colors[color + 1];

        if(prev == -1) {
            cout << next - i;
            continue;
        }
        prev = colors[color] - 1;
        if(next == -1) {
            cout << i - prev;
            continue;
        }

        int ans = min(next - i, i - prev);
        cout << ans;
    }
    cout << nl;
    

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


