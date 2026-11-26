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

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()

const char nl = '\n';

void solve() {
    _ll n, x, y;
    cin >> n >> x >> y;
    
    string s;
    cin >> s;

    vector<_ll> P(n);
    F0R(i, n) {
        cin >> P[i];
    }
    
    _ll min_a = 0;
    _ll miss_a = 0;
    _ll a_cnt = 0;
    _ll min_b = 0;
    _ll miss_b = 0;
    F0R(i, n) {
        if(s[i] == '0') {
            _ll curr = P[i] / 2 + 1;
            min_a += curr;
            miss_a += P[i] - curr;
            a_cnt++;
        } else {
            _ll curr = P[i] / 2 + 1;
            min_b += curr;
            miss_b += P[i] - curr;
        }
    }

    debug(min_a, miss_a, min_b, miss_b);
    
    if(min_a > x or min_b > y) {
        cout << "NO" << nl;
        return;
    }

    _ll b_cnt = n - a_cnt;

    if(a_cnt == n and a_cnt - b_cnt > x - y) {
        cout << "NO" << nl;
        return;
    }
    if(b_cnt == n and b_cnt - a_cnt > y - x) {
        cout << "NO" << nl;
        return;
    }

    _ll diff_a = x - min_a;
    _ll diff_b = y - min_b;

    if(diff_a + diff_b < miss_a + miss_b) {
        cout << "NO" << nl;
        return;
    }

    cout << "YES" << nl;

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


