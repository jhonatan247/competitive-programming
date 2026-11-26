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
    string s;
    cin >> s;
    
    char prev = '*';
    int currln = 0;
    int maxln = 0;
    F0R(i, n) {
        char curr = s[i];
        if(prev == '*' and curr == '#') {
            currln = 1;
        }
        else if(prev == '#' and curr == '#') {
            currln++;
        }
        else {
            currln = 0;
        }
        maxln = max(maxln, currln);
        prev = curr;
    }

    int ans = (maxln + 1) / 2;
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


