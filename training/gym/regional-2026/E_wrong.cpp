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
#define F0Rd(i,a) for (int i = (a)-1; i >= 0; i--)
#define FOR(i, a, b) for (int i=a; i<(b); i++)
#define FORd(i,a,b) for (int i = (b)-1; i >= a; i--)
#define TRAV(a,x) for (auto& a : x)
#define TRAVd(a,x) for (auto& a : views::reverse(x))
#define P_TRAV(k, a, x) for (auto& [k, a] : x)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()
#define rall(a) a.rbegin(), a.rend()
#define mp make_pair
#define pb push_back
#define fr first
#define sc second
#define lb lower_bound
#define ub upper_bound
#define ins insert

const char nl = '\n';

struct Node {
    _vi children;
    int leaf_cnt;
};

void solve() {
    int n;
    cin >> n;
    vector<Node> nodes(n);
    FOR(i, 1, n) {
        int p;
        cin >> p;
        
        nodes[p - 1].children.pb(i);
    }

    auto count_leafs = [&](this auto&& self, int node) -> int {
        Node &curr = nodes[node];
        if(!sz(curr.children)) {
            curr.leaf_cnt = 1;
            return 1;
        }
        
        int leafs = 0;

        TRAV(child, curr.children) {
            leafs += self(child); 
        }
        curr.leaf_cnt = leafs;
        return leafs;
    };

    count_leafs(0);
    
    _vi ans(n, -1);

    queue<int> available;

    auto create_escape = [&](this auto&& self, int node) {
        Node &curr = nodes[node];
        if(!sz(curr.children)) {
            ans[node] = available.front();
            available.pop();
            return;
        }

        TRAV(child, curr.children) {
            self(child);
        }
    };

    queue<int> bfs;
    bfs.push(0);
    while(sz(bfs)) {
        int node = bfs.front();
        bfs.pop();

        Node &curr = nodes[node];
        if(node != 0) {
            available.push(node);
        }

        if(!sz(curr.children)) {
            assert(sz(bfs) == 0);
            ans[node] = 0;
            break;
        }

        int best_child = -1;
        int max_leafs = -1;

        TRAV(child, curr.children) {
            if(max_leafs < nodes[child].leaf_cnt) {
                max_leafs = nodes[child].leaf_cnt;
                best_child = child;
            }
        }

        int missing = curr.leaf_cnt - max_leafs;
        if(missing > sz(available)) goto impossible;
        
        TRAV(child, curr.children) {
            if(child != best_child) {
                create_escape(child);
            }
        }
        
        bfs.push(best_child);
    }
    
    F0R(i, n) {
        if(i) cout << ' ';
        cout << ans[i] + 1;
    }
    cout << nl;

    return;
    impossible:
        cout << "*" << nl;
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


