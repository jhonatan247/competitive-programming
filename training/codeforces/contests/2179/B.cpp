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
#define F0Rd(i,a) for (int i = (a)-1; i >= 0; i--)
#define FOR(i, a, b) for (int i=a; i<(b); i++)
#define FORd(i,a,b) for (int i = (b)-1; i >= a; i--)
#define TRAV(a,x) for (auto& a : x)
#define TRAVd(a,x) for (auto a = x.rbegin(); a != x.rend(); ++a)
#define P_TRAV(k, a, x) for (auto& [k, a] : x)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()

const char nl = '\n';

void solve() {
    int n;
    cin >> n;
    
    deque<int> arr(n);
    F0R(i, n) {
        cin >> arr[i];
    }
   

    int max_diff = -1;
    int max_indx = -1;
    
    arr.push_front(arr[0]);
    arr.push_back(arr[n]);
    debug(arr);
    FOR(i, 1, n + 1) {
        if((arr[i] >= arr[i - 1] and arr[i] >= arr[i + 1]) or 
            (arr[i] <= arr[i - 1] and arr[i] <= arr[i + 1])) {
            int diff = abs(arr[i] - arr[i - 1]) + abs(arr[i] - arr[i + 1]);
            if(i != 1 and i != n) {
                 diff -= abs(arr[i - 1] - arr[i + 1]);
            }
            if(diff > max_diff) {
                max_diff = diff;
                max_indx = i - 1;
            }
        }
    }

    arr.pop_front();
    arr.pop_back();
    
    int sum = 0;
    int prev = arr[0];

    debug(max_indx);

    F0R(i, n) {
        if(i == max_indx) {
            if(max_indx == 0) prev = arr[1];
            continue;
        }
        sum += abs(prev - arr[i]);
        prev = arr[i];
    }

    cout << sum << nl;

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


