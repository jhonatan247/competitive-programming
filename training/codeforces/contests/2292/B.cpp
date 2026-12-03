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
    int n, k, p;
    cin >> n >> k >> p;
    
    deque<_ll> arr(n);
    F0R(i, n) {
        cin >> arr[i];
    }
    
    sort(all(arr));

    int i = 0;
    _ll ans = 0;
    while(i + k <= n) {
        _ll curr_sum = 0;
        FOR(j, i, i + k) {
            curr_sum += arr[j]; 
        }
        debug(curr_sum);
        if(curr_sum > p) break;
        i = i + k;
        ans += p;
        debug(ans);
    }

    FOR(j, i, n) {
        ans += arr[j];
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


