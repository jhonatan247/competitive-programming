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

    int x_a = 0;
    int x_b = 0;

    F0R(i, n) {
        if(i % 2) {
            if(((x_b ^ A[i]) - (x_a ^ B[i])) > ((x_b ^ B[i]) - (x_a ^ A[i]))) {
                x_b ^= A[i];
                x_a ^= B[i];
            } else {
                x_b ^= B[i];
                x_a ^= A[i];
            }
        } else {
            if(((x_a ^ A[i]) - (x_b ^ B[i])) > ((x_a ^ B[i]) - (x_b ^ A[i]))) {
                x_a ^= A[i];
                x_b ^= B[i];
            } else {
                x_a ^= B[i];
                x_b ^= A[i];
            }
        }
    }

    if(x_a > x_b) {
        cout << "Ajisai" << nl;
    } else if(x_b > x_a) {
        cout << "Mai" << nl;
    } else {
        cout << "Tie" << nl;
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


