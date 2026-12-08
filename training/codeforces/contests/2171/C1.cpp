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
    
    vector<int> A(n);    
    F0R(i, n) {
        cin >> A[i];
    }
    
    vector<int> B(n);
    F0R(i, n) {
        cin >> B[i];
    }
    
    int total = 0;
    int last = -1;

    F0R(i, n) {
        if(A[i] != B[i]) { 
            last = i;
            total++;
        }
    }

    if(total % 2 == 0) {
        cout << "Tie" << nl;
    } else if(last % 2) {
        cout << "Mai" << nl;
    } else {
        cout << "Ajisai" << nl;
    }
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


