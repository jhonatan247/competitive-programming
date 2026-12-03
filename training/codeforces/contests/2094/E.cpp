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

#define F0R(i, a) for (_ll i=0; i<(a); i++)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()

const char nl = '\n';

void solve() {
    int n;
    cin >> n;
    
    vector<_ll> arr(n);
    F0R(i, n) {
        cin >> arr[i];
    }

    int bits = 30;
    
    _vl bitcnt(bits);
    
    F0R(i, n) {
        _ll curr = arr[i]; 
        F0R(j, bits) {
            if(curr & 1) {
                bitcnt[j]++;
            }
            curr >>= 1;
        }
    }

    _ll best = 0;

    F0R(i, n) {
        _ll sum = 0;
        _ll curr = arr[i];
        _ll pow = 1;
        F0R(j, bits) {
            _ll ones = bitcnt[j];
            _ll zeroes = n - ones;
            if(curr & 1) {
                sum += pow * zeroes;
            } else {
                sum += pow * ones;
            }
            curr >>= 1;
            pow <<= 1;
        }
        best = max(best, sum);
    }

    cout << best << nl;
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


