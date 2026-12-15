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

// https://github.com/kss418/template/blob/master/docs/Shortest_Path.md#sp-policy
struct sp_policy{
    using dist = ll;
    using cost = ll;

    static dist id(){ return 0; }
    static dist op(const dist& a, const cost& b){ return a + b; }
};

// https://github.com/kss418/template/blob/master/docs/Shortest_Path.md#dijkstra
template <class Policy = sp_policy>
class _dij{
public:
    using policy = Policy;
    using dist = typename policy::dist;
    using cost = typename policy::cost;
private:
    bool base;
    struct edge{ cost w; int nxt, id; bool rev; }; struct node{ dist d; int v; };
    struct cmp{ bool operator()(const node& a, const node& b) const{ return a.d > b.d; } };
    vector<vector<edge>> adj; int n;
    vector <dist> d; vector<int> pre, pre_edge, origin;
    vector<bool> selected;
    priority_queue<node, vector<node>, cmp> pq;

    void cal(){
        while(!pq.empty()){
            auto [cd, cur] = pq.top(); pq.pop();
            if(cd != d[cur]) continue;
            for(int i = 0;i < (int)adj[cur].size();i++){
                const auto& e = adj[cur][i];
                int nxt = e.nxt;
                dist nd = policy::op(cd, e.w);
                if(origin[nxt] != -1 && d[nxt] <= nd) continue;
                d[nxt] = nd; pre[nxt] = cur; pre_edge[nxt] = i; origin[nxt] = origin[cur];
                pq.push({nd, nxt});
            }
        }
    }
    void reset(int n){
        pre.assign(n + 1, -1); pre_edge.assign(n + 1, -1); origin.assign(n + 1, -1);
        d.assign(n + 1, policy::id());
    }
public:
    _dij(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n + m)
        this->n = n; this->base = base; adj.assign(n + 1, {}); selected.clear(); reset(n);
        while(!pq.empty()) pq.pop();
    }

    int addsol(int st, int en, cost c){ // O(1)
        int id = selected.size(); selected.push_back(0);
        adj[st].push_back({c, en, id, false});
        return id;
    }
    int add(int st, int en, cost c){ // O(1)
        if(st > en) swap(st, en);
        int id = addsol(st, en, c);
        adj[en].push_back({c, st, id, true});
        return id;
    }

    void build(int source){ build(span<const int>(&source, 1)); } // O((n + m) log n)
    void build(span<const int> source){ // O(k + (n + m) log n)
        while(!pq.empty()) pq.pop();
        reset(n);
        for(int i : source){
            if(origin[i] != -1) continue;
            origin[i] = i;
            pq.push({d[i], i});
        }
        cal();
        fill(all(selected), false);
        for(int i = base;i <= n;i++) if(pre[i] != -1) selected[parent_edge(i)] = true;
    }

    dist ret(int x) const{ // O(1)
        return d[x];
    }
    int parent(int x) const{ return pre[x]; } // O(1)
    int parent_edge(int x) const{ // O(1)
        return pre[x] == -1 ? -1 : adj[pre[x]][pre_edge[x]].id;
    }
    bool used(int id) const{ return selected[id]; } // O(1)
    int source(int x) const{ return origin[x]; } // O(1)

    bool reachable(int x) const{ // O(1)
        return origin[x] != -1;
    }

    template<class F>
    void it_used_edge(const F& f) const{ // O(n)
        for(int i = base;i <= n;i++){
            int p = pre[i];
            if(p != -1) f(p, i, adj[p][pre_edge[i]].w);
        }
    }

    template<class F>
    void it_unused_edge(const F& f) const{ // O(n + m)
        for(int i = base;i <= n;i++){
            for(const auto& [c, nxt, id, rev] : adj[i]){
                if(rev || used(id)) continue;
                f(i, nxt, c);
            }
        }
    }

    template<class F>
    void it_path(int x, const F& f) const{ // O(n)
        if(!reachable(x)) return;
        vector<int> ret;
        for(int cur = x; cur != -1; cur = pre[cur]) ret.push_back(cur);
        reverse(all(ret));
        for(const auto& v : ret) f(v);
    }
};

// https://github.com/kss418/template/blob/master/docs/Shortest_Path.md#floyd-warshall
template <class Policy = sp_policy>
class _floyd{
public:
    using policy = Policy;
    using dist = typename policy::dist;
    using cost = typename policy::cost;
private:
    bool base;
    vector <vector<dist>> d, input; vector <vector<int>> nxt;
    vector <vector<bool>> direct;
    int n;
public:
    _floyd(int n = 0, bool base = 1){ clear(n, base); } // O(n^2)
    void clear(int n, bool base = 1){ // O(n^2)
        this->n = n; this->base = base;
        input.assign(n + 1, vector<dist>(n + 1, policy::id()));
        d = input;
        direct.assign(n + 1, vector<bool>(n + 1));
        nxt.assign(n + 1, vector<int>(n + 1, -1));
        for(int i = base; i <= n; i++){
            direct[i][i] = true;
            nxt[i][i] = i;
        }
    }

    void add(int st, int en, cost c) { // O(1)
        addsol(st, en, c); addsol(en, st, c);
    }

    void addsol(int st, int en, cost c) { // O(1)
        dist nd = policy::op(policy::id(), c);
        if(direct[st][en] && input[st][en] <= nd) return;
        direct[st][en] = true;
        input[st][en] = nd;
    }

    void build() { // O(n^3)
        d = input; nxt.assign(n + 1, vector<int>(n + 1, -1));
        for(int i = base; i <= n; ++i) for(int j = base; j <= n; ++j)
            if(direct[i][j]) nxt[i][j] = j;
        for (int k = base; k <= n; k++) {
            for (int i = base; i <= n; i++) {
                if(nxt[i][k] == -1) continue;
                for (int j = base; j <= n; j++) {
                    if(nxt[k][j] == -1) continue;
                    dist nd = policy::op(d[i][k], d[k][j]);
                    if (nxt[i][j] != -1 && d[i][j] <= nd) continue;
                    d[i][j] = nd; nxt[i][j] = nxt[i][k];
                }
            }
        }
    }

    dist ret(int st, int en) const{ // O(1)
        return d[st][en];
    }

    bool reachable(int st, int en) const{ // O(1)
        return nxt[st][en] != -1;
    }

    template<class F>
    void it_path(int st, int en, const F& f) const{ // O(n)
        if(!reachable(st, en)) return;
        for(int cur = st;; cur = nxt[cur][en]){
            f(cur);
            if(cur == en) break;
        }
    }
};

// https://github.com/kss418/template/blob/master/docs/Shortest_Path.md#spfa
template <class Policy = sp_policy>
class _spfa{
public:
    using policy = Policy;
    using dist = typename policy::dist;
    using cost = typename policy::cost;
private:
    bool base;
    struct edge{ cost w; int nxt; };
    vector <int> pre, cnt; deque <int> q;
    vector <dist> d; vector <bool> in, cy;
    vector <vector <edge>> adj; int n;

    void cal_cy(int x){
        if(cy[x]) return; cy[x] = 1;
        deque <int> q; q.push_back(x);
        while(!q.empty()){
            int cur = q.front(); q.pop_front();
            for(auto& e : adj[cur]){
                if(cy[e.nxt]) continue;
                cy[e.nxt] = 1; q.push_back(e.nxt);
            }
        }
    }
    
    bool cal(){
        bool ret = 1;
        while (!q.empty()) {
            int cur = q.front(); q.pop_front();
            in[cur] = 0; dist cd = d[cur];
            if(cy[cur]) continue;
            for (auto& e : adj[cur]) {
                auto [co, nxt] = e;
                if(cy[nxt]) continue;
                dist nd = policy::op(cd, co);
                if (cnt[nxt] != -1 && d[nxt] <= nd) continue;
                d[nxt] = nd; pre[nxt] = cur;

                cnt[nxt] = cnt[cur] + 1;
                if(cnt[nxt] >= n - base + 1){
                    ret = 0; cal_cy(nxt);
                    continue;
                }
                if(!in[nxt]){ in[nxt] = 1; q.push_back(nxt); }
            }
        }
        return ret;
    }
    void reset(int n){
        pre.assign(n + 1, -1); cnt.assign(n + 1, -1);
        d.assign(n + 1, policy::id()); q.clear();
        in.assign(n + 1, false); cy.assign(n + 1, false);
    }
public:
    _spfa(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n + m)
        this->n = n; this->base = base;
        reset(n); adj.assign(n + 1, {});
    }

    void addsol(int st, int en, cost c) { // O(1)
        adj[st].push_back({ c, en });
    }
    void add(int st, int en, cost c) { // O(1)
        addsol(st, en, c); addsol(en, st, c);
    }

    // cycle existed -> return 0 
    bool build(int source, dist fi = policy::id()){ return build(span<const int>(&source, 1), fi); } // O(nm)

    // cycle existed -> return 0 
    bool build(span<const int> source, dist fi = policy::id()){ // O(k + n + nm)
        reset(n);
        for(int st : source){
            if(in[st]) continue;
            d[st] = fi; cnt[st] = 0; in[st] = 1;
            q.push_back(st);
        }
        return cal();
    }

    dist ret(int x) const{ // O(1)
        return d[x];
    }

    bool reachable(int x) const{ // O(1)
        return cnt[x] != -1 && !is_cycle(x);
    }

    bool is_cycle(int x) const{ // O(1)
        return cy[x];
    }

    template<class F>
    void it_path(int x, const F& f) const{ // O(n) 
        if(!reachable(x)) return;
        vector <int> ret;
        for(int cur = x; cur != -1; cur = pre[cur]) ret.push_back(cur);
        for(auto it = ret.rbegin(); it != ret.rend(); ++it) f(*it);
    }
};
