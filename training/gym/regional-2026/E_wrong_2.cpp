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
    
    auto is_leaf = [&](int node) -> bool {
        return sz(nodes[node].children) == 0;
    };

    F0Rd(i, n) {
        if(is_leaf(i)) {
            nodes[i].leaf_cnt = 1;
        } else {
            nodes[i].leaf_cnt = 0;
            TRAV(child, nodes[i].children) {
                nodes[i].leaf_cnt += nodes[child].leaf_cnt;
            }
        }
    }

    _vi ans(n, -1);

    deque<int> available;

    auto get_main_node = [&](int node) -> int {
        if(nodes[node].leaf_cnt > 1) return node;

        int curr = node;
        while(!is_leaf(curr)) {
            curr = nodes[curr].children[0];
        }

        return curr;
    };
    
    auto compute_tree = [&](this auto && self, int root) -> bool {
        debug(root, available);

        if(is_leaf(root)) {
            if(sz(available)) {
                ans[root] = available.front();
                available.pop_front();
                return true;
            } else {
                return false;
            }
        }
        int parent = root;
        if(sz(available)) {
            parent = available.back();
            available.pop_back();
        }

        int start_available = sz(available);

        queue<int> bfs;
        bfs.push(root);

        while(sz(bfs)) {
            debug(bfs);
            int node = bfs.front();
            bfs.pop();

            Node &curr = nodes[node];

            if(is_leaf(node)) {
                assert(sz(bfs) == 0);
                ans[node] = parent;
                break;
            }
            
            if(node != parent) {
                available.push_front(node);
            }

            int best_child = -1;
            int max_leafs = -1;

            TRAV(child, curr.children) {
                if(max_leafs < nodes[child].leaf_cnt) {
                    max_leafs = nodes[child].leaf_cnt;
                    best_child = child;
                }
            }

            TRAV(child, curr.children) {
                if(child != best_child) {
                    if(!sz(available)) return false;
                    bool valid = self(get_main_node(child));
                    if(!valid) return false;
                }
            }

            bfs.push(best_child);
        }
        while(sz(available) > start_available) available.pop_front();
        return true;
    };

    bool valid = compute_tree(0);

    if(!valid) {
        cout << "*" << nl;
        return; 
    }

    F0R(i, n) {
        if(i) cout << ' ';
        cout << ans[i] + 1;
    }
    cout << nl;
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

