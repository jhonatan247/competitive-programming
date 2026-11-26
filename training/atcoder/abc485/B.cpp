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
    int n, m;
    cin >> n >> m;
    
    vector<string> arr(n);
    F0R(i, n) {
        cin >> arr[i];
    }
    

    F0R(i, n) {
        F0R(j, m) {
            if(arr[i][j] == 'o') goto skip;
        }
        cout << "Faucet " << i + 1 << nl;
        return;
        skip:
            continue;
    }
    F0R(j, m) {
        F0R(i, n) {
            if(arr[i][j] == 'o') goto skip2;
        }
        cout << "Drain " << j + 1 << nl;
        return;
        skip2:
            continue;
    }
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


