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

// https://github.com/kss418/template/blob/master/docs/Shortest_Path.md#dijkstra
template<class Dist = ll, class Cost = Dist>
class _dij{
private:
    bool base;
    struct edge{ Cost w; int nxt, id; bool rev; }; struct node{ Dist d; int v; };
    struct cmp{ bool operator()(const node& a, const node& b) const{ return _dij::less(b.d, a.d); } };
    vector<vector<edge>> adj; int n;
    vector <Dist> d; vector<int> pre, pre_edge, origin;
    vector<bool> selected;
    priority_queue<node, vector<node>, cmp> pq;

    static Dist inf(){
        if constexpr(is_arithmetic_v<Dist>) return numeric_limits<Dist>::max();
        else return Dist::inf();
    }
    static bool less(const Dist& a, const Dist& b){ return a <= b && !(b <= a); } // O(1)
    static bool eq(const Dist& a, const Dist& b){ return a <= b && b <= a; } // O(1)
    void cal(){
        while(!pq.empty()){
            auto [cd, cur] = pq.top(); pq.pop();
            if(!eq(cd, d[cur])) continue;
            for(int i = 0;i < (int)adj[cur].size();i++){
                const auto& e = adj[cur][i];
                int nxt = e.nxt;
                Dist nd = cd + e.w;
                if(d[nxt] <= nd) continue;
                d[nxt] = nd; pre[nxt] = cur; pre_edge[nxt] = i; origin[nxt] = origin[cur];
                pq.push({nd, nxt});
            }
        }
    }
    void reset(int n){
        pre.assign(n + 1, -1); pre_edge.assign(n + 1, -1); origin.assign(n + 1, -1);
        d.assign(n + 1, inf());
    }
public:
    _dij(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n + m)
        this->n = n; this->base = base; adj.assign(n + 1, {}); selected.clear(); reset(n);
        while(!pq.empty()) pq.pop();
    }

    int addsol(int st, int en, Cost c){ // O(1)
        int id = selected.size(); selected.push_back(0);
        adj[st].push_back({c, en, id, false});
        return id;
    }
    int add(int st, int en, Cost c){ // O(1)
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
            d[i] = Dist{}; origin[i] = i;
            pq.push({d[i], i});
        }
        cal();
        fill(all(selected), false);
        for(int i = base;i <= n;i++) if(pre[i] != -1) selected[parent_edge(i)] = true;
    }

    Dist ret(int x) const{ // O(1)
        return d[x];
    }
    int parent(int x) const{ return pre[x]; } // O(1)
    int parent_edge(int x) const{ // O(1)
        return pre[x] == -1 ? -1 : adj[pre[x]][pre_edge[x]].id;
    }
    bool used(int id) const{ return selected[id]; } // O(1)
    int source(int x) const{ return origin[x]; } // O(1)

    bool reachable(int x) const{ // O(1)
        return !eq(d[x], inf());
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
template<class Dist = ll, class Cost = Dist>
class _floyd{
private:
    bool base;
    vector <vector<Dist>> d, input; vector <vector<int>> nxt;
    int n;

    static Dist inf(){
        if constexpr(is_arithmetic_v<Dist>) return numeric_limits<Dist>::max();
        else return Dist::inf();
    }
    static bool less(const Dist& a, const Dist& b){ return a <= b && !(b <= a); }
    static bool eq(const Dist& a, const Dist& b){ return a <= b && b <= a; }
public:
    _floyd(int n = 0, bool base = 1){ clear(n, base); } // O(n^2)
    void clear(int n, bool base = 1){ // O(n^2)
        this->n = n; this->base = base;
        input.assign(n + 1, vector<Dist>(n + 1, inf()));
        d = input;
        nxt.assign(n + 1, vector<int>(n + 1, 0));
        for(int i = base; i <= n; i++){
            input[i][i] = d[i][i] = Dist{};
            nxt[i][i] = i;
        }
    }

    void add(int st, int en, Cost c) { // O(1)
        addsol(st, en, c); addsol(en, st, c);
    }

    void addsol(int st, int en, Cost c) { // O(1)
        Dist nd = Dist{} + c;
        if(!less(nd, input[st][en])) return;
        input[st][en] = nd;
    }

    void build() { // O(n^3)
        d = input; nxt.assign(n + 1, vector<int>(n + 1, 0));
        for(int i = base; i <= n; ++i) for(int j = base; j <= n; ++j)
            if(!eq(d[i][j], inf())) nxt[i][j] = j;
        for (int k = base; k <= n; k++) {
            for (int i = base; i <= n; i++) {
                for (int j = base; j <= n; j++) {
                    if(eq(d[i][k], inf()) || eq(d[k][j], inf())) continue;
                    Dist nd = d[i][k] + d[k][j];
                    if (d[i][j] <= nd) continue;
                    d[i][j] = nd; nxt[i][j] = nxt[i][k];
                }
            }
        }
    }

    Dist ret(int st, int en) const{ // O(1)
        return d[st][en];
    }

    bool reachable(int st, int en) const{ // O(1)
        return !eq(d[st][en], inf());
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
template<class Dist = ll, class Cost = Dist>
class _spfa{
private:
    bool base;
    struct edge{ Cost w; int nxt; };
    vector <int> pre, cnt; deque <int> q;
    vector <Dist> d; vector <bool> in, cy;
    vector <vector <edge>> adj; int n;

    static Dist inf(){
        if constexpr(is_arithmetic_v<Dist>) return numeric_limits<Dist>::max();
        else return Dist::inf();
    }
    static bool eq(const Dist& a, const Dist& b){ return a <= b && b <= a; }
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
            in[cur] = 0; Dist cd = d[cur];
            if(cy[cur]) continue;
            for (auto& e : adj[cur]) {
                auto [co, nxt] = e;
                if(cy[nxt]) continue;
                Dist nd = cd + co;
                if (d[nxt] <= nd) continue;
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
        pre.assign(n + 1, -1); cnt.assign(n + 1, 0);
        d.assign(n + 1, inf()); q.clear();
        in.assign(n + 1, false); cy.assign(n + 1, false);
    }
public:
    _spfa(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n + m)
        this->n = n; this->base = base;
        reset(n); adj.assign(n + 1, {});
    }

    void addsol(int st, int en, Cost c) { // O(1)
        adj[st].push_back({ c, en });
    }
    void add(int st, int en, Cost c) { // O(1)
        addsol(st, en, c); addsol(en, st, c);
    }

    // cycle existed -> return 0 
    bool build(int source, Dist fi = Dist{}){ return build(span<const int>(&source, 1), fi); } // O(nm)

    // cycle existed -> return 0 
    bool build(span<const int> source, Dist fi = Dist{}){ // O(k + n + nm)
        reset(n);
        for(int st : source){
            if(in[st]) continue;
            d[st] = fi; in[st] = 1;
            q.push_back(st);
        }
        return cal();
    }

    Dist ret(int x) const{ // O(1)
        return d[x];
    }

    bool reachable(int x) const{ // O(1)
        return !is_cycle(x) && !eq(d[x], inf());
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
