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
    int n, x, y;
    cin >> n >> x >> y;
    
    int min_md = n + 1;
    int min_pos = -1;
    
    deque<int> outer;
    vector<int> mid;
    F0R(i, n) {
        int val;
        cin >> val;
        if(i >= x and i < y) {
            if(val < min_md) {
                min_md = val;
                min_pos = sz(mid);
            }
            mid.pb(val);
        } else {
            outer.pb(val);
        }
    }


    bool first = true;
    while(sz(outer) and outer.front() < min_md) {
        if(!first) {
            cout << ' ';
        }
        first = false;
        cout << outer.front();
        outer.pop_front();
    }
    
    F0R(i, sz(mid)) {
        if(!first) {
            cout << ' ';
        }
        first = false;
        int curr = (i + min_pos) % sz(mid);
        cout << mid[curr];
    }

    while(sz(outer)) {
        cout << ' ' << outer.front();
        outer.pop_front();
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


