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

const char nl = '\n';

_vi compute_pi(const string &s) {
    int n = sz(s);
    
    _vi pi(n, 0);
    int len = 0;
    int i = 1;

    while(i < n) {
        debug(i, len);
        if(s[i] == s[len]) {
            pi[i++] = ++len;
        } else if (len > 0) {
            len = pi[len - 1];
        } else {
            i++;
        }
    }
    debug(pi);
    return pi;
}


void solve() {
    string s;
    cin >> s;
    
    const _vi &pi = compute_pi(s);
    int n = sz(pi);
    int len = pi[n - 1];
    
    bool found = false;
    
    if(len == 0) goto legend;

    F0R(i, n - 1) {
        if(pi[i] == len) {
            found = true;
            break;
        }
    }
    
    if(!found) {
        len = pi[len - 1];
    }

    if(len > 0) {
        F0R(i, len) {
            cout << s[i];
        }
        cout << nl;
        return;
    }

    legend:
        cout << "Just a legend" << nl;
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


