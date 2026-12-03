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

template<class T> using pq = priority_queue<T>;
template<class T> using pqg = priority_queue<T, vector<T>, greater<T>>;

#define F0R(i, a) for (int i=0; i<(a); i++)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()

const char nl = '\n';

void solve() {
    int n;
    cin >> n;
    
    vector<_ll> B(n);
    map<_ll, _ll> cnt;
    pqg<_ll> nums;
    F0R(i, n) {
        cin >> B[i];
        if(!cnt.count(B[i])) {
            cnt[B[i]] = 1;
            nums.push(B[i]);
        } else {
            cnt[B[i]]++;
        }
    }

    map<_ll, _ll> ans;

    _ll prev = 0;
    _ll accum = 0;
    
    if(nums.top() != 0) {
        goto invalid;
    }
    
    while(sz(nums)) {
        _ll curr = nums.top();
        nums.pop();
        
        if(nums.empty()) {
            ans[curr] = prev + 1;
            break;
        }

        _ll next = nums.top();

        _ll curr_value = next - accum;
        _ll curr_cnt = cnt[curr];

        if(curr_value % curr_cnt != 0) {
            goto invalid;
        }

        _ll curr_ans = curr_value / curr_cnt;
        if(curr_ans <= prev) {
            goto invalid;
        }
        ans[curr] = curr_ans;
        prev = curr_ans;
        accum += curr_value;
    }

    F0R(i, n) {
        if(i) cout << ' ';
        cout << ans[B[i]];
    }
    cout << nl;

    return;
    invalid:
        cout << -1 << nl;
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


