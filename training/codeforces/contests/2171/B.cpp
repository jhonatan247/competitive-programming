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
    int n;
    cin >> n;
    
    vector<int> arr(n);
    F0R(i, n) {
        cin >> arr[i];
        if(arr[i] == -1 and i != 0 and i != n -1) arr[i] = 0;
    }

    if(arr[0] == -1 and arr[n - 1] == -1) {
        arr[0] = 0;
        arr[n - 1] = 0;
    } else if(arr[0] == -1) {
        arr[0] = arr[n - 1];
    } else if(arr[n - 1] == -1) {
        arr[n - 1] = arr[0];
    }

    int ans = abs(arr[n - 1] - arr[0]);
    cout << ans << nl;
    F0R(i, n) {
        if(i) cout << ' ';
        cout << arr[i];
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


