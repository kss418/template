#include <bits/stdc++.h>
#define all(x) (x).begin(), (x).end()
#define x first 
#define y second
using namespace std; using ll = long long; using u64 = uint64_t;
using ld = long double; using pld = pair<ld, ld>;
using i128 = __int128_t; using f128 = __float128; 
using pll = pair<ll, ll>; using tll = tuple<ll, ll, ll>;
constexpr ll INF = 0x3f3f3f3f3f3f3f3f;
constexpr ll MINF = 0xc0c0c0c0c0c0c0c0;

// LCA
// https://github.com/kss418/template/blob/master/docs/Graph.md#lca
class _lca{
protected:
    bool base;
    int n, lg;
    vector<vector<int>> p, adj;
    vector<int> d, comp, ord;
private:
    vector<int> in, sz;

    void build_comp(int root, int cid){
        stack<int> st; st.push(root); d[root] = 0; comp[root] = cid;
        while(!st.empty()){
            int cur = st.top(); st.pop();
            in[cur] = base + (int)ord.size(); ord.push_back(cur);
            for(int nxt : adj[cur]){
                if(d[nxt] != -1) continue;
                p[0][nxt] = cur; d[nxt] = d[cur] + 1; comp[nxt] = cid;
                st.push(nxt);
            }
        }
    }

    int shift(int cur, int diff) const{
        for(int i = lg; i >= 0; i--) if(diff & (1ll << i)) cur = p[i][cur];
        return cur;
    }
public:
    _lca(int n = 0, bool base = 1){ clear(n, base); } // O(n log n)
    void clear(int n, bool base = 1){ // O(n log n)
        this->n = n; this->base = base; lg = 1;
        while((1ll << lg) <= n) lg++;
        p.assign(lg + 1, vector<int>(n + 1, -1));
        adj.assign(n + 1, {}); d.assign(n + 1, -1); comp.assign(n + 1, 0);
        in.assign(n + 1, -1); sz.assign(n + 1, 0);
        ord.clear(); ord.reserve(n + 1);
    }

    void add(int a, int b){ addsol(a, b); addsol(b, a); } // O(1)
    void addsol(int a, int b){ adj[a].push_back(b); } // O(1)
    void build(int root = -1){ // O(n log n)
        for(auto& row : p) fill(all(row), -1);
        fill(all(d), -1); fill(all(comp), 0); ord.clear();
        fill(all(in), -1); fill(all(sz), 1);
        int cid = 0;
        if(root != -1) build_comp(root, ++cid);
        for(int i = base; i <= n; i++) if(d[i] == -1) build_comp(i, ++cid);
        for(auto iter = ord.rbegin(); iter != ord.rend(); ++iter){
            int v = *iter;
            if(p[0][v] != -1) sz[p[0][v]] += sz[v];
        }
        for(int i = 1; i <= lg; i++) for(int v = base; v <= n; v++){
            int mid = p[i - 1][v];
            if(mid != -1) p[i][v] = p[i - 1][mid];
        }
    }

    int component(int v) const{ return comp[v]; } // O(1)
    bool same_comp(int a, int b) const{ return comp[a] == comp[b]; } // O(1)
    int depth(int v) const{ return d[v]; } // O(1)
    int parent(int v) const{ return p[0][v]; } // O(1)
    int subtree_size(int v) const{ return sz[v]; } // O(1)
    pair<int, int> subtree_range(int v) const{ return {in[v], in[v] + sz[v] - 1}; } // O(1)
    bool is_ancestor(int a, int b) const{ // O(1)
        return same_comp(a, b) && in[a] <= in[b] && in[b] < in[a] + sz[a];
    }

    int ancestor(int v, int k) const{ // O(log n)
        if(k < 0 || k > d[v]) return -1;
        return shift(v, k);
    }

    template<class F>
    void it(const F& f, bool rev = true) const{ // O(n)
        if(!rev) for(int v : ord) f(v);
        else for(auto iter = ord.rbegin(); iter != ord.rend(); ++iter) f(*iter);
    }

    int ret(int a, int b) const{ // O(log n)
        if(!same_comp(a, b)) return -1;
        if(d[a] < d[b]) swap(a, b);
        a = shift(a, d[a] - d[b]);
        if(a == b) return a;
        for(int i = lg; i >= 0; i--){
            if(p[i][a] == p[i][b]) continue;
            a = p[i][a]; b = p[i][b];
        }
        return p[0][a];
    }

    int ret(int a, int b, int root) const{ // O(log n)
        if(!same_comp(a, b) || !same_comp(a, root)) return -1;
        int ab = ret(a, b), ar = ret(a, root), br = ret(b, root);
        if(d[ar] > d[ab]) ab = ar;
        return d[br] > d[ab] ? br : ab;
    }

    bool on_path(int a, int b, int v) const{ // O(log n)
        int l = ret(a, b);
        return l != -1 && is_ancestor(l, v) && (is_ancestor(v, a) || is_ancestor(v, b));
    }

    int dist(int a, int b) const{ // O(log n)
        int l = ret(a, b);
        return l == -1 ? -1 : d[a] + d[b] - 2 * d[l];
    }

    int jump(int a, int b, int k) const{ // O(log n)
        int l = ret(a, b);
        if(l == -1) return -1;
        int da = d[a] - d[l], db = d[b] - d[l];
        if(k < 0 || k > da + db) return -1;
        return k <= da ? shift(a, k) : shift(b, da + db - k);
    }
};

// https://github.com/kss418/template/blob/master/docs/Graph.md#lca-policy
class lca_policy{
public:
    struct node{
        ll v;
        node(ll v) : v(v){}
    };
    struct cost{
        ll v;
        cost(ll v = 0) : v(v){}
    };
    static node id(){ return {numeric_limits<ll>::lowest()}; }
    static node lift(const cost& c){ return {c.v}; }
    static node merge(const node& a, const node& b){ return {max(a.v, b.v)}; }
};

// https://github.com/kss418/template/blob/master/docs/Graph.md#lca-path
template<class policy = lca_policy, bool edge = true>
class _lca_path : public _lca{
public:
    using node = typename policy::node;
    using cost = typename policy::cost;
private:
    struct path{
        node up, down;
    };
    vector<vector<pair<cost,cost>>> weight;
    vector<vector<path>> arr;
    vector<node> value;

    static path merge(const path& a, const path& b){
        return {policy::merge(a.up, b.up), policy::merge(b.down, a.down)};
    }

    node fold(int& v, int k, bool rev) const{
        node ret = policy::id();
        for(int i = lg; i >= 0; i--) if(k & (1ll << i)){
            ret = rev ? policy::merge(arr[i][v].down, ret) : policy::merge(ret, arr[i][v].up);
            v = p[i][v];
        }
        return ret;
    }
public:
    _lca_path(int n = 0, bool base = 1) : _lca(n, base), weight(edge ? n + 1 : 0), value(edge ? 0 : n + 1, policy::id()){} // O(n log n)
    void clear(int n, bool base = 1){ // O(n log n)
        _lca::clear(n, base); weight.assign(edge ? n + 1 : 0, {}); arr.clear();
        value.assign(edge ? 0 : n + 1, policy::id());
    }

    void add(int a, int b, cost co = cost()) requires (edge){ add(a, b, co, co); } // O(1)
    void add(int a, int b, cost ab, cost ba) requires (edge){ addsol(a, b, ab, ba); addsol(b, a, ba, ab); } // O(1)
    void addsol(int a, int b, cost co = cost()) requires (edge){ addsol(a, b, co, co); } // O(1)
    void addsol(int a, int b, cost ab, cost ba) requires (edge){ // O(1)
        _lca::addsol(a, b); weight[a].push_back({ab, ba});
    }

    void add(int a, int b) requires (!edge){ _lca::add(a, b); } // O(1)
    void addsol(int a, int b) requires (!edge){ _lca::addsol(a, b); } // O(1)
    void set(int v, const cost& co) requires (!edge){ value[v] = policy::lift(co); } // O(1)
    void make(span<const cost> v) requires (!edge){ // O(n)
        fill(all(value), policy::id());
        for(int i = base; i <= n && i < (int)v.size(); i++) set(i, v[i]);
    }

    void build(int root = -1){ // O(n log n)
        _lca::build(root);
        arr.assign(lg + 1, vector<path>(n + 1, {policy::id(), policy::id()}));
        if constexpr(edge){
            vector<bool> used(n + 1, 0);
            for(int a = base; a <= n; a++) for(int i = 0; i < (int)adj[a].size(); i++){
                int b = adj[a][i];
                if(p[0][b] != a || used[b]) continue;
                used[b] = 1;
                const auto& [ab, ba] = weight[a][i];
                arr[0][b] = {policy::lift(ba), policy::lift(ab)};
            }
        }
        else for(int v = base; v <= n; v++) if(p[0][v] != -1){
            arr[0][v] = {value[v], value[v]};
        }
        for(int i = 1; i <= lg; i++) for(int v = base; v <= n; v++){
            int mid = p[i - 1][v];
            if(mid != -1) arr[i][v] = merge(arr[i - 1][v], arr[i - 1][mid]);
        }
    }

    node query_up(int v, int k) const{ // O(log n)
        node ret = fold(v, k, 0);
        if constexpr(!edge) ret = policy::merge(ret, value[v]);
        return ret;
    }

    node query_down(int v, int k) const{ // O(log n)
        node ret = fold(v, k, 1);
        if constexpr(!edge) ret = policy::merge(value[v], ret);
        return ret;
    }

    node query(int a, int b) const{ // O(log n)
        int l = ret(a, b);
        if(l == -1) return policy::id();
        node left = query_up(a, d[a] - d[l]);
        node right = fold(b, d[b] - d[l], 1);
        return policy::merge(left, right);
    }

    template<class F>
    int bisect(int a, int b, const F& f) const{ // O(log n)
        int l = ret(a, b);
        if(l == -1) return -1;
        int da = d[a] - d[l], db = d[b] - d[l], cur = a, steps = 0;
        node acc = policy::id();
        for(int i = lg; i >= 0; i--){
            if(da & (1ll << i)){
                node tmp = policy::merge(acc, arr[i][cur].up);
                if(!f(tmp)){
                    for(int j = i - 1; j >= 0; j--){
                        tmp = policy::merge(acc, arr[j][cur].up);
                        if(f(tmp)){ acc = tmp; cur = p[j][cur]; steps += 1 << j; }
                    }
                    return jump(a, b, steps - !edge);
                }
                acc = tmp; cur = p[i][cur]; steps += 1 << i;
            }
        }
        if constexpr(!edge){
            node tmp = policy::merge(acc, value[l]);
            if(!f(tmp)) return jump(a, b, steps - 1);
            acc = tmp; steps++;
        }
        vector<pair<int, int>> parts; cur = b;
        for(int i = lg; i >= 0; i--) if(db & (1ll << i)){
            parts.push_back({cur, i}); cur = p[i][cur];
        }
        for(auto iter = parts.rbegin(); iter != parts.rend(); ++iter){
            auto [v, i] = *iter;
            node tmp = policy::merge(acc, arr[i][v].down);
            if(!f(tmp)){
                for(int j = i - 1; j >= 0; j--){
                    int mid = p[j][v];
                    tmp = policy::merge(acc, arr[j][mid].down);
                    if(f(tmp)){ acc = tmp; steps += 1 << j; }
                    else v = mid;
                }
                return jump(a, b, steps - !edge);
            }
            acc = tmp; steps += 1 << i;
        }
        return b;
    }
};

// Virtual Tree
// https://github.com/kss418/template/blob/master/docs/Graph.md#virtual-tree
class _vtree : public _lca{
private:
    using _lca::adj;
    using _lca::addsol;
    vector<vector<ll>> weight;
    vector<vector<pair<int, ll>>> vt;
    vector<i128> distance;
    vector<int> used;

    void sort_node(vector<int>& node) const{
        sort(all(node), [&](int a, int b){
            return subtree_range(a).first < subtree_range(b).first;
        });
    }

    void clear_vt(){
        for(auto& v : used) vt[v].clear();
        used.clear();
    }
public:
    _vtree(int n = 0, bool base = 1) : _lca(n, base), weight(n + 1), vt(n + 1), distance(n + 1, 0){} // O(n log n)
    void clear(int n, bool base = 1){ // O(n log n)
        _lca::clear(n, base);
        weight.assign(n + 1, {}); vt.assign(n + 1, {}); distance.assign(n + 1, 0);
        used.clear();
    }

    void add(int a, int b, ll c = 1){ // O(1)
        _lca::add(a, b); weight[a].push_back(c); weight[b].push_back(c);
    }

    void build(int root = -1){ // O(n log n)
        clear_vt(); _lca::build(root); fill(all(distance), 0);
        _lca::it([&](int v){
            for(int i = 0; i < (int)adj[v].size(); i++){
                int nxt = adj[v][i];
                if(parent(nxt) == v) distance[nxt] = distance[v] + weight[v][i];
            }
        }, false);
    }

    ll dist_root(int v) const{ return (ll)distance[v]; } // O(1)
    const vector<int>& nodes() const{ return used; } // O(1)
    int root() const{ return used.empty() ? -1 : used[0]; } // O(1)

    ll dist_tree(int a, int b) const{ // O(log n)
        int c = ret(a, b);
        return c == -1 ? -1 : (ll)(distance[a] + distance[b] - 2 * distance[c]);
    }

    template<class F>
    void it_child(int v, const F& f) const{ // O(deg_vt(v))
        for(const auto& [nxt, c] : vt[v]) f(nxt, c);
    }

    template<class F>
    void it_edge(const F& f) const{ // O(k)
        for(int v : used) it_child(v, [&](int nxt, ll c){ f(v, nxt, c); });
    }

    vector<int> make(span<const int> v){ // O(k_prev + k log k + k log n)
        vector<int> node(all(v));
        clear_vt();
        if(node.empty()) return {};
        sort_node(node);

        int sz = node.size();
        for(int i = 0; i < sz - 1; i++) node.push_back(ret(node[i], node[i + 1]));

        sort_node(node);
        node.erase(unique(all(node)), node.end());
        used = node;

        vector<int> st = {node[0]};
        for(int i = 1; i < (int)node.size(); i++){
            int v = node[i];
            while(!st.empty() && !is_ancestor(st.back(), v)){
                st.pop_back();
            }

            vt[st.back()].push_back({v, (ll)(distance[v] - distance[st.back()])});
            st.push_back(v);
        }
        return node;
    }
};

// Sparse Table
// https://github.com/kss418/template/blob/master/docs/Graph.md#binary-lifting-table
class _st{
    bool base;
private:
    vector <vector<i128>> sum;
    vector <vector<int>> lift; u64 m; int n, lg;
public:
    _st(int n = 0, u64 max_step = 1ULL << 63, bool base = 1){ clear(n, max_step, base); }; // O(n log m)
    void clear(int n, u64 m = 1ULL << 63, bool base = 1){ // O(n log m)
        lg = max(0, (int)bit_width(m) - 1); this->n = n; this->base = base; this->m = m;
        lift.assign(lg + 1, vector<int>(n + 2, n + 1));
        sum.assign(lg + 1, vector<i128>(n + 2, 1));
        for(auto& row : sum) row[n + 1] = 0;
    }

    void set(int st, int en, ll co = 1){ lift[0][st] = en; sum[0][st] = co; } // O(1)
    void build(){ // O(n log m)
        for(int i = 1;i <= lg;i++){
            for(int j = base;j <= n;j++){
                int mid = lift[i - 1][j];
                lift[i][j] = lift[i - 1][mid];
                sum[i][j] = sum[i - 1][j] + sum[i - 1][mid];
            }
        }
    }

    int next(int v) const{ return lift[0][v]; } // O(1)
    pair<int, ll> ret(int cur, ll co) const{ // O(log m)
        ll cost = 0;
        for(int i = lg; i >= 0; i--){
            if(co < sum[i][cur]) continue;
            cost += sum[i][cur]; co -= sum[i][cur]; cur = lift[i][cur];
        }
        return {cur, cost}; // 도착 정점, 사용한 비용
    }

    pair<int, ll> jump(int cur, u64 k) const{ // O(log m)
        i128 cost = 0;
        for(int i = lg; i >= 0; i--) if(k & (1ULL << i)){
            cost += sum[i][cur]; cur = lift[i][cur];
        }
        return {cur, (ll)cost};
    }
};

// MST
// https://github.com/kss418/template/blob/master/docs/Graph.md#mst
template<class T = ll>
requires requires(T& a, const T& b){
    a += b;
    { a < b } -> convertible_to<bool>;
}
class _mst{
public:
    struct edge{
        int s, e; T c;
    };
private:
    bool base;
    T result{}; int n;
    _uf uf; vector<edge> adj; vector<int> selected;
public:
    _mst(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; result = T{};
        uf.clear(n, base); adj.clear(); selected.clear();
    }

    int add(int st, int en, T c){ // O(1)
        int id = adj.size(); adj.push_back({st, en, c});
        return id;
    }

    const edge& get_edge(int id) const{ return adj[id]; } // O(1)

    bool build(int components = 1, bool maximum = false){ // O(n + m log m)
        uf.clear(n, base); result = T{}; selected.clear();
        vector<int> order(adj.size()); iota(all(order), 0);
        sort(all(order), [&](int a, int b){
            if(adj[a].c < adj[b].c) return !maximum;
            if(adj[b].c < adj[a].c) return maximum;
            return a < b;
        });
        int need = n - base + 1 - components;
        for(int id : order){
            if((int)selected.size() >= need) break;
            const auto& [st, en, c] = adj[id];
            if(!uf.merge(st, en)) continue;
            result += c; selected.push_back(id);
        }
        return (int)selected.size() >= need;
    }

    T ret() const{ return result; } // O(1)
    template<class F>
    void it_edge(const F& f) const{ // O(k)
        for(int id : selected){
            const auto& [st, en, c] = adj[id];
            f(id, st, en, c);
        }
    }

    template<class F>
    void it_unused_edge(const F& f) const{ // O(m)
        vector<bool> used(adj.size());
        for(int id : selected) used[id] = 1;
        for(int id = 0;id < (int)adj.size();id++){
            if(used[id]) continue;
            const auto& [st, en, c] = adj[id];
            f(id, st, en, c);
        }
    }
};

//SCC
// https://github.com/kss418/template/blob/master/docs/Graph.md#scc
class _scc{
protected:
    vector<vector<int>> adj, group;
    vector<int> comp; int cc;
private:
    vector<vector<int>> rev;
    vector<int> ord; int n; bool base;

    void dfs1(int cur){
        comp[cur] = 0;
        for(auto& nxt : adj[cur]) if(comp[nxt] == -1) dfs1(nxt);
        ord.push_back(cur);
    }

    void dfs2(int cur, int cid){
        comp[cur] = cid; group[cid].push_back(cur);
        for(auto& nxt : rev[cur]) if(comp[nxt] == -1) dfs2(nxt, cid);
    }
public:
    _scc(int max_index = 0, bool base = 1){ clear(max_index, base); } // O(n)
    void clear(int max_index, bool base = 1){ // O(n)
        this->n = max_index; this->base = base;
        cc = 0; adj.assign(n + 1, {}); rev.assign(n + 1, {});
        comp.assign(n + 1, -1); group.clear(); ord.clear();
        ord.reserve(n + 1);
    }

    void addsol(int s, int e){ adj[s].push_back(e); rev[e].push_back(s); } // O(1)
    void build(){ // O(n + m)
        cc = 0; ord.clear(); group.clear(); fill(all(comp), -1);
        for(int i = base;i <= n;i++) if(comp[i] == -1) dfs1(i);
        fill(all(comp), -1);
        for(int i = (int)ord.size() - 1;i >= 0;i--){
            int cur = ord[i]; if(comp[cur] != -1) continue;
            group.push_back({});
            dfs2(cur, cc); cc++;
        }
    }

    int group_size(int cid) const{ return (int)group[cid].size(); } // O(1)
    int component(int x) const{ return comp[x]; } // O(1)
    bool same(int a, int b) const{ return comp[a] == comp[b]; } // O(1)
    int comp_cnt() const{ return cc; } // O(1)
    int root(int cid) const{ return group[cid][0]; } // O(1)
    const vector<int>& get_group(int cid) const{ return group[cid]; } // O(1)
    const vector<vector<int>>& groups() const{ return group; } // O(1)

    template<class F>
    void it_cid(const F& f, bool rev = false) const{ // O(k)
        if(!rev) for(int i = 0;i < cc;i++) f(i);
        else for(int i = cc - 1;i >= 0;i--) f(i);
    }

    template<class F>
    void it_all(const F& f, bool rev = false) const{ // O(n)
        it_cid([&](int cid){ it_group(cid, f); }, rev);
    }

    template<class F>
    void it_group(int cid, const F& f) const{ // O(group_size(cid))
        for(auto& cur : group[cid]) f(cur);
    }
};

// https://github.com/kss418/template/blob/master/docs/Graph.md#scc-dag
class _scc_dag : public _scc{
private:
    array<vector<vector<int>>, 2> edges;
    array<vector<int>, 2> degree;
public:
    _scc_dag(int max_index = 0, bool base = 1) : _scc(max_index, base){} // O(n)
    void clear(int max_index, bool base = 1){ // O(n + m)
        _scc::clear(max_index, base);
        for(auto& g : edges) g.clear();
        for(auto& d : degree) d.clear();
    }

    void build(){ // O(n + m)
        _scc::build();
        for(auto& g : edges) g.assign(cc, {});
        for(auto& d : degree) d.assign(cc, 0);
        vector<int> mark(cc, -1);
        for(int i = 0; i < cc; i++) for(int cur : group[i]) for(int nxt : adj[cur]){
            int j = comp[nxt];
            if(i == j || mark[j] == i) continue;
            mark[j] = i;
            edges[0][i].push_back(j); edges[1][j].push_back(i);
            degree[0][j]++; degree[1][i]++;
        }
    }

    const vector<vector<int>>& dag(bool rev = false) const{ return edges[rev]; } // O(1)
    const vector<int>& ind() const{ return degree[0]; } // O(1)
    const vector<int>& outd() const{ return degree[1]; } // O(1)

    template<class F>
    void it_dag(const F& f, bool rev = false) const{ // O(k + e)
        for(int i = 0; i < cc; i++) for(int j : edges[rev][i]) f(i, j);
    }

    template<class F, class G>
    void it_top(const F& merge, const G& done, bool rev = true) const{ // O(k + e)
        it_cid([&](int cur){
            done(cur);
            for(int nxt : edges[rev][cur]) merge(cur, nxt);
        }, rev);
    }
};

//2SAT
// https://github.com/kss418/template/blob/master/docs/Graph.md#2-sat
class _2sat{
private:
    int n = 0, vars = 0; bool base = 1, result = false;
    _scc scc;
    vector<bool> answer;

    void add(int a, int b){ scc.addsol(a, b); } // O(1)
public:
    _2sat(int max_index = 0, bool base = 1){ clear(max_index, base); } // O(n)
    void clear(int max_index, bool base = 1){ // O(n)
        this->n = max_index; this->base = base;
        vars = n - base + 1;
        scc.clear(n + vars, base);
        answer.assign(n + 1, false); result = false;
    }

    int pos(int x) const{ return x; } // O(1)
    int neg(int x) const{ return x + vars; } // O(1)
    int op(int x) const{ return x <= n ? x + vars : x - vars; } // O(1)

    void add_imp(int a, int b){ add_or(op(a), b); } // O(1)
    void add_or(int a, int b){ add(op(a), b); add(op(b), a); } // O(1)
    void add_true(int x){ add(op(x), x); } // O(1)
    void add_false(int x){ add_true(op(x)); } // O(1)
    void add_eq(int a, int b){ add_imp(a, b); add_imp(b, a); } // O(1)
    void add_xor(int a, int b){ add_or(a, b); add_or(op(a), op(b)); } // O(1)
    void add_most1(int a, int b){ add_or(op(a), op(b)); } // O(1)
    
    void add_most1(int a, int b, int c){ add_most1(a, b); add_most1(b, c); add_most1(a, c); } // O(1)
    void add_least2(int a, int b, int c){ add_or(a, b); add_or(a, c); add_or(b, c); } // O(1)

    void build(){ // O(n + m)
        scc.build(); result = true;
        for(int i = base;i <= n;i++){
            if(scc.same(pos(i), neg(i))){ result = false; return; }
        }
        for(int i = base; i <= n; i++) answer[i] = scc.component(pos(i)) > scc.component(neg(i));
    }

    bool ret() const{ return result; } // O(1)
    bool value(int x) const{ return answer[x]; } // O(1)

    template<class F>
    void it(const F& f) const{ // O(n)
        for(int i = base; i <= n; i++) f(i, value(i));
    }

    template<class F>
    void it_literal(const F& f) const{ // O(n)
        for(int i = base; i <= n + vars; i++) f(i, i <= n ? value(i) : !value(i - vars));
    }
};


//이분 매칭
// https://github.com/kss418/template/blob/master/docs/Graph.md#bipartite-matching
class _bm{
private:
    bool base;
    vector<vector<int>> adj; int as, bs, result, mn;
    vector<int> av, bv, dist;
    static constexpr int INF = 0x3f3f3f3f;
    bool bfs(){
        queue <int> q;
        for(int i = base;i <= as;i++){
            if(av[i] == -1) dist[i] = 0, q.push(i);
            else dist[i] = INF;
        }
        mn = INF;
        while(!q.empty()){
            int cur = q.front(); q.pop();
            if(dist[cur] >= mn) continue;
            for(auto& nxt : adj[cur]){
                int tmp = bv[nxt];
                if(tmp == -1) mn = dist[cur] + 1;
                else if(dist[tmp] >= INF) dist[tmp] = dist[cur] + 1, q.push(tmp);
            }
        }
        return mn < INF;
    }

    bool dfs(int cur){
        for(auto& nxt : adj[cur]){
            int tmp = bv[nxt];
            if(tmp == -1 ? dist[cur] + 1 == mn : dist[tmp] == dist[cur] + 1 && dfs(tmp)){
                av[cur] = nxt; bv[nxt] = cur;
                return true;
            }
        }
        dist[cur] = INF; return false;
    }
public:
    _bm(int a = 0, int b = 0, bool base = 1){ clear(a, b, base); } // O(n)
    void clear(int a, int b, bool base = 1){ // O(n)
        as = a; bs = b; result = 0; this->base = base;
        adj.assign(as + 1, {}); dist.assign(as + 1, 0);
        av.assign(as + 1, -1); bv.assign(bs + 1, -1);
    }

    void addsol(int s, int e){ adj[s].push_back(e); } // O(1)
    void build(){ // O((n + m) sqrt n)
        result = 0; fill(all(av), -1); fill(all(bv), -1);
        augment();
    }

    void augment(){ // O((n + m) sqrt n)
        while(bfs()){
            for(int i = base;i <= as;i++){
                if(av[i] != -1) continue;
                result += dfs(i);
            }
        }
    }

    int ret() const{ return result; } // O(1)
    int match_left(int v) const{ return av[v]; } // O(1)
    int match_right(int v) const{ return bv[v]; } // O(1)

    template <class F>
    void it_all(const F& f) const{
        for(int i = base;i <= as;i++) f(i, av[i]);
    }

    template <class F>
    void it_matched(const F& f) const{
        for(int i = base;i <= as;i++) if(av[i] != -1) f(i, av[i]);
    }

    template <class F, class G>
    void it_cover(const F& left, const G& right) const{ // O(n)
        for(int i = base;i <= as;i++) if(dist[i] == INF) left(i);
        for(int i = base;i <= bs;i++) if(bv[i] != -1 && dist[bv[i]] != INF) right(i);
    }
};

//BCC
// https://github.com/kss418/template/blob/master/docs/Graph.md#bcc
class _bcc{
private:
    using edge = pair<int, int>;
    bool base;
    int n, cnt;
    vector<edge> edges;
    vector<vector<int>> adj, block_edges, memberships, vertices;
    vector<int> points, mn, seq, num;
    vector<int> bridges, component, mark;
    stack<int> st;

    void make_block(int last){
        int cid = block_edges.size();
        block_edges.emplace_back(); vertices.emplace_back();
        while(true){
            int id = st.top(); st.pop();
            auto [s, e] = edges[id];
            block_edges.back().push_back(id); component[id] = cid;
            for(int v : {s, e}) if(mark[v] != cid){
                mark[v] = cid; vertices.back().push_back(v); memberships[v].push_back(cid);
            }
            if(id == last) break;
        }
    }

    void dfs(int cur, int pre = -1){
        seq[cur] = mn[cur] = ++cnt;
        num[cur] = pre == -1 ? 0 : 1;
        for(int id : adj[cur]){
            if(id == pre) continue;
            auto [s, e] = edges[id]; int nxt = s == cur ? e : s;
            if(seq[nxt]){
                mn[cur] = min(mn[cur], seq[nxt]);
                if(seq[nxt] < seq[cur]) st.push(id);
                continue;
            }

            st.push(id); dfs(nxt, id);
            mn[cur] = min(mn[cur], mn[nxt]);
            if(mn[nxt] > seq[cur]) bridges.push_back(id);
            if(mn[nxt] >= seq[cur]){ num[cur]++; make_block(id); }
        }
        if(num[cur] > 1) points.push_back(cur);
    }
public:
    _bcc(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    int add(int s, int e){ // O(1)
        int id = edges.size(); edges.push_back({s, e});
        adj[s].push_back(id); adj[e].push_back(id); return id;
    }

    void clear(int n, bool base = 1){ // O(n + m)
        this->n = n; this->base = base;
        adj.assign(n + 1, {}); edges.clear(); clear();
    }
    void clear(){ // O(n + m)
        seq.assign(n + 1, 0); mn.assign(n + 1, 0); num.assign(n + 1, 0); cnt = 0;
        mark.assign(n + 1, -1); component.assign(edges.size(), -1); memberships.assign(n + 1, {});
        while(!st.empty()) st.pop();
        points.clear(); bridges.clear(); block_edges.clear(); vertices.clear();
    }

    void build(){ // O(n + m)
        clear();
        for(int i = base;i <= n;i++) if(!seq[i]) dfs(i);
    }
    bool is_cut(int v) const{ return num[v] > 1; } // O(1)
    int split_count(int v) const{ return num[v]; } // O(1)
    const edge& get_edge(int id) const{ return edges[id]; } // O(1)
    int edge_block(int id) const{ return component[id]; } // O(1)
    int block_count() const{ return block_edges.size(); } // O(1)
    bool is_cycle(int cid) const{ return block_edges[cid].size() == vertices[cid].size(); } // O(1)
    const vector<int>& vertex_blocks(int v) const{ return memberships[v]; } // O(1)

    template <class F>
    void it_point(const F& f) const{ // O(points.size())
        for(int v : points) f(v);
    }

    template <class F>
    void it_bridge_id(const F& f) const{ // O(bridges.size())
        for(int id : bridges) f(id);
    }

    template <class F>
    void it_block_edge(int cid, const F& f) const{ // O(block_edges[cid].size())
        for(int id : block_edges[cid]) f(id);
    }

    template <class F>
    void it_block_vertex(int cid, const F& f) const{ // O(vertices[cid].size())
        for(int v : vertices[cid]) f(v);
    }
};

// https://github.com/kss418/template/blob/master/docs/Graph.md#3-cycle
class _3cycle{
private:
    bool base;
    vector <vector<int>> tmp, adj;
    vector<ll> participation;
    int n; ll result = 0;
    bool higher(int a, int b) const{
        if(tmp[a].size() != tmp[b].size()) return tmp[a].size() > tmp[b].size();
        return a > b;
    }
public:
    _3cycle(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; adj.assign(n + 1, {}); result = 0;
        participation.assign(n + 1, 0); tmp.assign(n + 1, {});
    }

    void add(int st, int en){ tmp[st].push_back(en); tmp[en].push_back(st); } // O(1)

    void build(ll mod = 0){ // O(n + m sqrt m)
        adj.assign(n + 1, {}); participation.assign(n + 1, 0); result = 0;
        for(int i = base;i <= n;i++){
            for(int j : tmp[i]) if(higher(i, j)) adj[i].push_back(j);
        }

        auto inc = [&](ll& v){ if(++v == mod) v = 0; };
        it_triangle([&](int a, int b, int c){
            inc(result); inc(participation[a]); inc(participation[b]); inc(participation[c]);
        });
    }
    ll ret() const{ return result; } // O(1)
    ll count(int v) const{ return participation[v]; } // O(1)

    template <class F>
    void it_triangle(const F& f) const{ // O(n + m sqrt m)
        vector<int> mark(n + 1, -1);
        for(int i = base;i <= n;i++){
            for(auto& j : adj[i]) mark[j] = i;
            for(auto& j : adj[i]){
                for(auto& k : adj[j]) if(mark[k] == i) f(i, j, k);
            }
        }
    }
};

// https://github.com/kss418/template/blob/master/docs/Graph.md#4-cycle
class _4cycle{
private:
    bool base;
    vector <vector<int>> tmp, adj;
    vector<ll> participation;
    int n; ll result = 0;
    bool higher(int a, int b) const{
        if(tmp[a].size() != tmp[b].size()) return tmp[a].size() > tmp[b].size();
        return a > b;
    }

    template <class F>
    void it_path(int cur, const F& f) const{
        for(auto& j : adj[cur]){
            for(auto& k : tmp[j]) if(higher(cur, k)) f(j, k);
        }
    }
public:
    _4cycle(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; adj.assign(n + 1, {}); result = 0;
        participation.assign(n + 1, 0); tmp.assign(n + 1, {});
    }

    void add(int st, int en){ tmp[st].push_back(en); tmp[en].push_back(st); } // O(1)

    void build(ll mod = 0){ // O(n + m sqrt m)
        adj.assign(n + 1, {}); participation.assign(n + 1, 0); result = 0;
        for(int i = base;i <= n;i++){
            for(int j : tmp[i]) if(higher(i, j)) adj[i].push_back(j);
        }

        vector<int> cnt(n + 1, 0), use;
        auto accumulate = [&](ll& v, ll delta){
            if(mod) v = (i128(v) + delta) % mod;
            else v += delta;
        };
        for(int i = base;i <= n;i++){
            use.clear();
            it_path(i, [&](int, int k){ if(!cnt[k]) use.push_back(k); cnt[k]++; });
            for(int k : use){
                ll ways = 1ll * cnt[k] * (cnt[k] - 1) / 2;
                accumulate(result, ways); accumulate(participation[i], ways); accumulate(participation[k], ways);
            }
            it_path(i, [&](int j, int k){ accumulate(participation[j], cnt[k] - 1); });
            for(int k : use) cnt[k] = 0;
        }
    }
    ll ret() const{ return result; } // O(1)
    ll count(int v) const{ return participation[v]; } // O(1)

    template <class F>
    void it_cycle(const F& f) const{ // O(n + m sqrt m + C4)
        vector<int> head(n + 1, -1), use;
        vector<pair<int, int>> path;
        for(int i = base;i <= n;i++){
            use.clear(); path.clear();
            it_path(i, [&](int j, int k){
                if(head[k] == -1) use.push_back(k);
                for(int idx = head[k];idx != -1;idx = path[idx].second) f(i, j, k, path[idx].first);
                path.push_back({j, head[k]}); head[k] = (int)path.size() - 1;
            });
            for(int k : use) head[k] = -1;
        }
    }
};

// https://github.com/kss418/template/blob/master/docs/Graph.md#compressed-edge-list
template <class T>
class _clist{
    bool base;
private:
    vector <T> to;
    vector <int> head, nxt, deg; int n;

    template <class G>
    class view_base{
    public:
        G* g; int u;
        struct it{
            G* g; int ei;
            using ref_t = conditional_t<is_const_v<G>, const T&, T&>;
            ref_t operator*() const{ return g->to[ei]; }
            it& operator++(){ ei = g->nxt[ei]; return *this; }
            bool operator!=(const it& ot) const{ return ei != ot.ei; }
        };
        it begin() const{ return {g, g->head[u]}; }
        it end() const{ return {g, -1}; }
        int size() const{ return g->deg[u]; }
        bool empty() const{ return g->deg[u] == 0; }

        auto front() const -> conditional_t<is_const_v<G>, const T&, T&>{
            return g->to[g->head[u]];
        }
    };

    struct view : view_base<_clist>{
        void clear() const{ this->g->clear_node(this->u); }
        void push_front(const T& v) const{ this->g->push_front(this->u, v); }
        void pop_front() const{ this->g->pop_front(this->u); }
    };

    void clear_node(int u){ head[u] = -1; deg[u] = 0; }
public:
    _clist(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; deg.assign(n + 1, 0);
        head.assign(n + 1, -1); to.clear(); nxt.clear();
    }

    int size() const{ return n - base + 1; } // O(1)
    void push_front(int x, const T& v){
        assert(base <= x && x <= n); // O(1)
        nxt.push_back(head[x]); to.push_back(v);
        head[x] = (int)to.size() - 1; deg[x]++;
    }

    void pop_front(int x){ // O(1)
        int h = head[x]; if(h == -1) return;
        head[x] = nxt[h]; deg[x]--;
    }

    view_base <const _clist> operator[](int u) const{ return {this, u}; } // O(1)
    view operator[](int u){ return {this, u}; } // O(1)
};

// https://github.com/kss418/template/blob/master/docs/Graph.md#hungarian-algorithm
template <class C = ll, C CINF = numeric_limits<C>::max()>
class _hungarian{
private:
    bool base;
    vector <vector <C>> cost;
    vector <C> row, col;
    vector <int> match, pre, inv; int sz;
public:
    _hungarian(int n = 0, bool base = 1){ clear(n, base); }
    void clear(int n, bool base = 1){
        this->base = base; sz = n - base + 1; col.assign(sz + 1, 0);
        row.assign(sz + 1, 0); match.assign(sz + 1, 0);
        pre.assign(sz + 1, 0); cost.assign(sz + 1, vector<C>(sz + 1, 0));
    }

    void set(int i, int j, C v){
        cost[i - base + 1][j - base + 1] = v;
    }

    void build(){ // O(n^3)
        fill(all(row), 0); fill(all(col), 0); fill(all(match), 0); fill(all(pre), 0);
        vector <C> mn(sz + 1);
        vector <bool> use(sz + 1);
        for(int i = 1;i <= sz;i++){
            fill(all(mn), CINF); fill(all(use), false);
            match[0] = i;
            int j0 = 0;
            while(1){
                use[j0] = 1;
                int i0 = match[j0], j1 = 0;
                C delta = CINF;
                for(int j = 1;j <= sz;j++){
                    if(use[j]) continue;
                    C cur = cost[i0][j] - row[i0] - col[j];
                    if(cur < mn[j]){
                        mn[j] = cur;
                        pre[j] = j0;
                    }

                    if(mn[j] < delta){
                        delta = mn[j];
                        j1 = j;
                    }
                }

                for(int j = 0;j <= sz;j++){
                    if(use[j]){ row[match[j]] += delta; col[j] -= delta; }
                    else mn[j] -= delta;
                }

                j0 = j1;
                if(!match[j0]) break;
            }

            while(1){
                int j1 = pre[j0];
                match[j0] = match[j1];
                j0 = j1;
                if(!j0) break;
            }
        }
        inv.resize(sz + 1);
        for(int j = 1;j <= sz;j++) inv[match[j]] = j;
    }

    C ret() const{ return -col[0]; } // O(1)
    int match_left(int i) const{ return inv[i - base + 1] + base - 1; } // O(1)
    int match_right(int j) const{ return match[j - base + 1] + base - 1; } // O(1)

    template <class F>
    void it_matched(const F& f) const{ // O(n)
        for(int i = base;i < base + sz;i++) f(i, match_left(i));
    }
};

// https://github.com/kss418/template/blob/master/docs/Graph.md#grid
class _grid{
private:
    static constexpr int dy4[4] = {-1, 0, 1, 0}, dx4[4] = {0, 1, 0, -1};
    static constexpr int dy8[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
    static constexpr int dx8[8] = {0, 1, 1, 1, 0, -1, -1, -1};
    ll mn_y = 0, mn_x = 0, mx_y = -1, mx_x = -1;
    ll width() const{ return mx_x - mn_x + 1; }

    template <int N, class F>
    void it_neighbors(ll cy, ll cx, const int (&dy)[N], const int (&dx)[N], const F& f) const{
        for(int i = 0;i < N;i++){
            ll ny = cy + dy[i], nx = cx + dx[i];
            if(!contains(ny, nx)) continue;
            f(ny, nx);
        }
    }
public:
    _grid() = default;
    _grid(ll mx_y, ll mx_x){ clear(mx_y, mx_x); }
    _grid(ll mn_y, ll mn_x, ll mx_y, ll mx_x){ clear(mn_y, mn_x, mx_y, mx_x); }

    void clear(ll mx_y, ll mx_x){ clear(0, 0, mx_y, mx_x); }
    void clear(ll mn_y, ll mn_x, ll mx_y, ll mx_x){
        this->mn_y = mn_y; this->mn_x = mn_x;
        this->mx_y = mx_y; this->mx_x = mx_x;
    }

    bool contains(ll cy, ll cx) const{ return mn_y <= cy && cy <= mx_y && mn_x <= cx && cx <= mx_x; }
    ll id(ll cy, ll cx) const{ return (cy - mn_y) * width() + (cx - mn_x); }
    pll pos(ll id) const{ return {mn_y + id / width(), mn_x + id % width()}; }

    template <class F>
    void it4(ll cy, ll cx, const F& f) const{ it_neighbors(cy, cx, dy4, dx4, f); }

    template <class F>
    void it8(ll cy, ll cx, const F& f) const{ it_neighbors(cy, cx, dy8, dx8, f); }
};
