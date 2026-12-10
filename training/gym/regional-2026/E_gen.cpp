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

#define F0R(i, a) for (_ll i=0; i<(a); i++)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()

#define uid(a, b) uniform_int_distribution<int>(a, b)(rng)
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

const char nl = '\n';

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    #ifdef LOCAL
    cout << 1 << nl;
    #endif

    int n = uid(5, 500000);
    cout << n << nl;

    F0R(i, n - 1) {
        int p = uid(1, (int)i + 1);
        cout << p << (i + 2 == n ? "" : " ");
    }
    cout << nl;

    return 0;
}

