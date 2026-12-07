// github.com/mattblferrer/competitive-programming

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using ull = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
const ld PI = acosl(-1);
const ld EPS = 1e-9;
const ll INF = 2e18;
const ll MOD = 1'000'000'007;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << '\n'
#else
#define dbg(x)
#endif

// bridges, articulation points and biconnected components of an undirected graph; multi-edges are handled correctly
//   Biconnected(n)        empty graph on n vertices, O(n)
//   add_edge(u, v)        add the undirected edge u - v, returns its id, O(1)
//   run()                 fills is_bridge[id], artics, and blocks (vertex lists); iterative, O(V + E)
//   block_cut_tree(node)  tree whose nodes are the artics then the blocks; call run() first;
//                         node[u] is u's tree node (-1 if isolated), O(V + E)
//   bridge_tree(comp)     tree of 2-edge-connected components; call run() first; comp[u] is u's tree node, O(V + E)
// memory: about 25 bytes per edge (both adjacency entries, the edge, is_bridge) and 36 per vertex, plus the blocks (O(V
//         + E))
struct Biconnected {
    int n, m = 0, timer = 0;
    vector<vector<pair<int, int>>> adj;  // {to, edge id}
    vector<int> disc, low, stk, artics;
    vector<vector<int>> blocks;
    vector<char> is_bridge;
    vector<pair<int, int>> edges;

    Biconnected(int n = 0): n(n), adj(n) {}

    int add_edge(int u, int v) {
        adj[u].push_back({v, m});
        adj[v].push_back({u, m});
        edges.push_back({u, v});
        return m++;
    }

    void dfs(int root) {  // visit the component of root
        // frames {u, edge u was entered by (-1 for root), next index in adj[u], children v with disc[u] <= low[v]}
        // u is an articulation point if that count is >= 1 (>= 2 for the root, where every child counts)
        vector<array<int, 4>> call;
        auto enter = [&](int u, int pe) {
            disc[u] = low[u] = timer++;
            stk.push_back(u);
            call.push_back({u, pe, 0, 0});
            };
        enter(root, -1);
        while (!call.empty()) {
            auto [u, pe, i, cuts] = call.back();
            if (i < (int)adj[u].size()) {
                call.back()[2]++;
                auto [v, id] = adj[u][i];
                if (id == pe) continue;
                if (disc[v] == -1) enter(v, id);
                else low[u] = min(low[u], disc[v]);
                continue;
            }
            call.pop_back();  // u is finished: return to its parent p through edge pe
            if (cuts >= (pe == -1 ? 2 : 1)) artics.push_back(u);
            if (pe == -1) continue;
            int p = call.back()[0];
            low[p] = min(low[p], low[u]);
            if (disc[p] < low[u]) is_bridge[pe] = true;
            if (disc[p] <= low[u]) {
                call.back()[3]++;
                blocks.push_back({p});
                int x;
                do {
                    x = stk.back();
                    stk.pop_back();
                    blocks.back().push_back(x);
                } while (x != u);
            }
        }
    }

    void run() {
        disc.assign(n, -1);
        low.assign(n, 0);
        is_bridge.assign(m, false);
        for (int u = 0; u < n; u++) {
            if (disc[u] == -1) {
                dfs(u);
                stk.clear();
            }
        }
    }

    vector<vector<int>> block_cut_tree(vector<int> &node) {
        int a = artics.size();
        vector<vector<int>> tree(a + blocks.size());
        node.assign(n, -1);
        vector<char> is_art(n, false);
        for (int i = 0; i < a; i++) {
            node[artics[i]] = i;
            is_art[artics[i]] = true;
        }
        for (int i = 0; i < (int)blocks.size(); i++) {
            for (int u : blocks[i]) {
                if (is_art[u]) {
                    tree[node[u]].push_back(a + i);
                    tree[a + i].push_back(node[u]);
                }
                else {
                    node[u] = a + i;
                }
            }
        }
        return tree;
    }

    vector<vector<int>> bridge_tree(vector<int> &comp) {
        comp.assign(n, -1);
        int c = 0;
        for (int s = 0; s < n; s++) {
            if (comp[s] != -1) continue;
            vector<int> st{s};
            comp[s] = c;
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                for (auto [v, id] : adj[u]) {
                    if (!is_bridge[id] && comp[v] == -1) {
                        comp[v] = c;
                        st.push_back(v);
                    }
                }
            }
            c++;
        }
        vector<vector<int>> tree(c);
        for (int id = 0; id < m; id++) {
            if (!is_bridge[id]) continue;
            int a = comp[edges[id].first], b = comp[edges[id].second];
            tree[a].push_back(b);
            tree[b].push_back(a);
        }
        return tree;
    }
};

// lowest common ancestor with O(1) queries (sparse table over DFS order), 0-indexed
//   LCA(adj, root)   preprocess the tree, O(n log n)
//   lca(u, v)        lowest common ancestor, O(1)
//   dist(u, v)       number of edges on the path u - v, O(1)
//   on_path(a, b, c) true if c lies on the path a - b (endpoints included), O(1)
//   dep[u]           depth of u (the root has depth 0)
// memory: about n (floor(log2 n) + 1) ints of sparse table, plus 3n ints
struct LCA {
    int n;
    vector<int> tin, order, dep;
    vector<vector<int>> st;  // st[0][i] = tin of the parent of the vertex with tin i

    LCA(const vector<vector<int>> &adj, int root = 0): n(adj.size()), tin(n), order(n), dep(n) {
        st.assign(1, vector<int>(n, 0));
        vector<pair<int, int>> stk{{root, root}};
        int t = 0;
        while (!stk.empty()) {
            auto [u, p] = stk.back();
            stk.pop_back();
            order[t] = u;
            st[0][t] = tin[p];
            dep[u] = u == root ? 0 : dep[p] + 1;
            tin[u] = t++;
            for (int v : adj[u]) if (v != p) stk.push_back({v, u});
        }
        for (int j = 1; (1 << j) <= n; j++) {
            st.emplace_back(n - (1 << j) + 1);
            for (int i = 0; i + (1 << j) <= n; i++)
                st[j][i] = min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
        }
    }

    int lca(int u, int v) const {
        if (u == v) return u;
        int l = tin[u], r = tin[v];
        if (l > r) swap(l, r);
        l++;
        r++;
        int k = __lg(r - l);
        return order[min(st[k][l], st[k][r - (1 << k)])];
    }

    int dist(int u, int v) const { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }

    bool on_path(int a, int b, int c) const { return dist(a, c) + dist(c, b) == dist(a, b); }
};

void solve() {
    ll n, m, q;
    cin >> n >> m >> q;
    Biconnected bc(n);
    for (ll i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        bc.add_edge(a, b);
    }

    bc.run();
    vector<int> node(n);
    vector<vector<int>> bct = bc.block_cut_tree(node);
    set<ll> artic_set(bc.artics.begin(), bc.artics.end());
    LCA lca(bct, 0);

    for (ll i = 0; i < q; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        a--; b--; c--;
        if ((a == c) || (b == c)) cout << "NO\n";
        else if (!artic_set.count(c)) cout << "YES\n";
        else if (!lca.on_path(node[a], node[b], node[c])) cout << "YES\n";
        else cout << "NO\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}
