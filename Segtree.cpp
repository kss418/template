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

// https://github.com/kss418/template/blob/master/docs/Segtree.md#monoid-policy
struct monoid{
    struct node {
        ll v;
        node(ll v) : v(v){}
    };
    static node id(){ return {0}; }
    static node leaf(){ return {0}; }
    static node op(const node& l, const node& r){
        return {
            l.v + r.v
        };
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#segment-tree
template <class policy = monoid>
class _seg {
    bool base;
public:
    using node = typename policy::node;
    node op(const node& l, const node& r) const{ return policy::op(l, r); }
    node id() const{ return policy::id(); }
private:
    int n, sz; vector <node> seg;
    node join(const node& a, const node& b, bool right) const{ return right ? op(a, b) : op(b, a); }
    void reset_storage(int n){
        this->n = n; sz = 1; while(sz < n + 1) sz <<= 1;
        seg.assign(2 * sz, id());
    }

    template<class F>
    int bisect(int p, bool right, const F& f) const{
        assert(right ? base <= p && p <= n + 1 : base - 1 <= p && p <= n); assert(f(id()));
        if(right) { if (p == n + 1) return n; }
        else { if (p == base - 1) return base; }
        int i = right ? (p + sz) : (p + 1 + sz); node v = id();
        while(1){
            if(!right) --i;
            if(right) while ((i & 1) == 0) i >>= 1;
            if(!right) while (i > 1 && (i & 1)) i >>= 1;
            node tmp1 = join(v, seg[i], right);
            if (!f(tmp1)) {
                while (i < sz) {
                    i = (i << 1) | (!right);         
                    node tmp2 = join(v, seg[i], right);
                    if(f(tmp2)){ v = tmp2; i += right ? 1 : -1; }
                }
                return right ? (i - sz - 1) : (i + 1 - sz);
            }
            v = tmp1;
            if(right) ++i; if((i & -i) == i) break;
        }
        return right ? n : base;
    }
public:
    _seg(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _seg(span<const node> arr, bool base = 1) : base(base){ make(arr); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->base = base; reset_storage(n);
        for(int i = base;i <= n;i++) seg[i + sz] = policy::leaf();
        for(int i = sz - 1;i >= 1;i--) seg[i] = op(seg[i << 1], seg[i << 1 | 1]);
    }

    void make(span<const node> arr){ // O(n)
        reset_storage(arr.empty() ? base - 1 : (int)arr.size() - 1);
        for(int i = base;i < (int)arr.size();i++) seg[i + sz] = arr[i];
        for(int i = sz - 1;i >= 1;i--) seg[i] = op(seg[i << 1], seg[i << 1 | 1]);
    }

    node query(int st, int en) const{ // O(log n)
        st = max((int)base, st); en = min(n, en);
        if(st > en) return id();
        node l = id(), r = id();
        st += sz; en += sz;
        while(st <= en){
            if(st & 1) l = op(l, seg[st++]);
            if(!(en & 1)) r = op(seg[en--], r);
            st >>= 1; en >>= 1; 
        }
        return op(l, r);
    }

    void set(int idx, const node& v){ // O(log n)
        if(idx < base || idx > n) return;
        int p = idx + sz; seg[p] = v;
        for(p >>= 1; p; p >>= 1) seg[p] = op(seg[p << 1], seg[p << 1 | 1]);
    }

    template<class F>
    int max_right(int l, const F& f) const{ return bisect(l, 1, f); } // O(log n)

    template<class F>
    int min_left(int r, const F& f) const{  return bisect(r, 0, f); } // O(log n)
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#action-policy
struct action{
    struct node {
        ll v; int sz;
        node(ll v, int sz = 1) : v(v), sz(sz){}
    };
    struct lazy{
        ll v;
        lazy(ll v) : v(v){}
        bool operator==(const lazy&) const = default;
    };
    static node id(){ return {0, 0}; }
    static node leaf(){ return {0, 1}; }
    static lazy lz_id(){ return {0}; }
    static node op(const node& l, const node& r){
        return node{
            l.v + r.v,
            l.sz + r.sz
        };
    }
    static void apply(node& seg, const lazy& lz){ seg.v += lz.v * seg.sz; }
    static void compose(lazy& s, const lazy& p){ s.v += p.v; }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#lazy-segment-tree
template <class policy = action>
class _prop {
    bool base;
public:
    using node = typename policy::node;
    using lazy = typename policy::lazy;
    node op(const node& l, const node& r) const{ return policy::op(l, r); }
    node id() const{ return policy::id(); }
private:
    vector <node> seg; vector <lazy> lz; int sz, h, n;
    lazy lz_id() const{ return policy::lz_id(); }
    void prop(node& seg, const lazy& lz) const{ policy::apply(seg, lz); }
    void comp(lazy& s, const lazy& p) const{ policy::compose(s, p); }
    node join(const node& a, const node& b, bool right) const{ return right ? op(a, b) : op(b, a); }

    void reset_storage(int n){
        this->n = n; sz = 1; while(sz < n + 1) sz <<= 1;
        h = __lg(sz);
        seg.assign(2 * sz, id());
        lz.assign(2 * sz, lz_id());
    }

    void push(int idx){
        if(lz[idx] == lz_id()) return;
        apply(idx << 1, lz[idx]);
        apply(idx << 1 | 1, lz[idx]);
        lz[idx] = lz_id();
    }

    void propagate(int idx){
        for(int i = h;i > 0;i--){
            int cur = idx >> i;
            push(cur);
        }
    }

    void apply(int idx, const lazy& now){
        prop(seg[idx], now);
        if(idx < sz) comp(lz[idx], now); 
    }

    void rebuild(int idx){
        while(idx > 1){
            idx >>= 1;
            seg[idx] = op(seg[idx << 1], seg[idx << 1 | 1]);
            if(lz[idx] == lz_id()) continue;
            prop(seg[idx], lz[idx]);
        }
    }

    template<class F>
    int bisect(int p, bool right, const F& f) {
        assert(right ? base <= p && p <= n + 1 : base - 1 <= p && p <= n); assert(f(id()));
        if(right) { if (p == n + 1) return n; }
        else { if (p == base - 1) return base; }
        int i = right ? (p + sz) : (p + 1 + sz);
        if(right) propagate(i); else propagate(i - 1);
        node v = id();
        while(1){
            if(!right) --i;
            if(right) while ((i & 1) == 0) i >>= 1;
            if(!right) while (i > 1 && (i & 1)) i >>= 1;
            node tmp1 = join(v, seg[i], right);
            if (!f(tmp1)) {
                while (i < sz) {
                    push(i);
                    i = (i << 1) | (!right);
                    node tmp2 = join(v, seg[i], right);
                    if(f(tmp2)){ v = tmp2; i += right ? 1 : -1; }
                }
                return right ? (i - sz - 1) : (i + 1 - sz);
            }
            v = tmp1;
            if(right) ++i; if((i & -i) == i) break;
        }
        return right ? n : base;
    }
public:
    _prop(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _prop(span<const node> arr, bool base = 1) : base(base){ make(arr); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->base = base; reset_storage(n);
        for(int i = base;i <= n;i++) seg[i + sz] = policy::leaf();
        for(int i = sz - 1;i >= 1;i--) seg[i] = op(seg[i << 1], seg[i << 1 | 1]);
    }

    void make(span<const node> arr){ // O(n)
        reset_storage(arr.empty() ? base - 1 : (int)arr.size() - 1);
        for(int i = base;i < (int)arr.size();i++) seg[i + sz] = arr[i];
        for(int i = sz - 1;i >= 1;i--) seg[i] = op(seg[i << 1], seg[i << 1 | 1]);
    }

    node query(int idx){ // O(log n)
        assert(base <= idx && idx <= n); idx += sz;
        propagate(idx);
        return seg[idx];
    }
    node query(int st, int en) { // O(log n)
        st = max((int)base, st); en = min(n, en);
        if(st > en) return id();

        int l = (int)st + sz, r = (int)en + sz;
        propagate(l); propagate(r);

        node nl = id(), nr = id();
        while(l <= r){
            if(l & 1) nl = op(nl, seg[l++]);
            if(!(r & 1)) nr = op(seg[r--], nr);
            l >>= 1; r >>= 1;
        }

        return op(nl, nr);
    }

    void update(int idx, const lazy& lz){ update(idx, idx, lz); } // O(log n)
    void update(int st, int en, const lazy& lz){ // O(log n)
        st = max((int)base, st); en = min(n, en);
        if(st > en) return;

        int l = (int)st + sz, r = (int)en + sz;
        int tl = l, tr = r;
        propagate(l); propagate(r);

        while(l <= r){
            if(l & 1) apply(l++, lz);
            if(!(r & 1)) apply(r--, lz);
            l >>= 1; r >>= 1;
        }
        
        rebuild(tl); rebuild(tr);
    }

    template<class F>
    int max_right(int l, const F& f){ return bisect(l, 1, f); } // O(log n)

    template<class F>
    int min_left(int r, const F& f){  return bisect(r, 0, f); } // O(log n)
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#heavy-light-decomposition
class _hld {
protected:
    bool base;
    vector<vector<int>> adj, tmp;
    vector<int> sz, top, d, in, out, p, at;
    int n, m, cnt = 0;
private:
    void build_tree(int cur, int pre = -1){
        for(auto& nxt : tmp[cur]){
            if(pre == nxt) continue;
            adj[cur].push_back(nxt);
            build_tree(nxt, cur);
        }
    }

    void dfs1(int cur){
        sz[cur] = 1;
        for(auto& nxt : adj[cur]){
            d[nxt] = d[cur] + 1; p[nxt] = cur;
            dfs1(nxt); sz[cur] += sz[nxt];
            if(sz[nxt] > sz[adj[cur][0]]) swap(nxt, adj[cur][0]);
        }
    }

    void dfs2(int cur){
        in[cur] = cnt++; at[in[cur]] = cur;
        for(auto& nxt : adj[cur]){
            top[nxt] = (nxt == adj[cur][0] ? top[cur] : nxt);
            dfs2(nxt);
        }
        out[cur] = cnt - 1;
    }
public:
    _hld(int n = 0, int m = 0, bool base = 1){ clear(n, m, base); } // O(n)
    void clear(int n, int m = 0, bool base = 1){ // O(n)
        this->n = n; this->base = base; this->m = m; cnt = 0;
        adj.assign(n + 1, {}); tmp.assign(n + 1, {});
        top.assign(n + 1, -1); d.assign(n + 1, 0);
        in.assign(n + 1, 0); out.assign(n + 1, 0);
        p.assign(n + 1, -1); sz.assign(n + 1, 0); at.assign(n + 1, -1);
    }

    void addsol(int s, int e){ tmp[s].push_back(e); } // O(1)
    void add(int s, int e){ addsol(s, e); addsol(e, s); } // O(1)
    void build(){ // O(n)
        cnt = 0; adj.assign(n + 1, {});
        fill(all(sz), 0); fill(all(top), -1); fill(all(d), 0);
        fill(all(in), 0); fill(all(out), 0); fill(all(p), -1); fill(all(at), -1);
        for(int i = base; i <= n; i++){
            if(sz[i]) continue;
            top[i] = i; build_tree(i); dfs1(i); dfs2(i);
        }
    }

    int index(int v) const{ return in[v]; } // O(1)
    int vertex(int i) const{ return at[i]; } // O(1)
    int parent(int v) const{ return p[v]; } // O(1)
    int depth(int v) const{ return d[v]; } // O(1)
    pair<int,int> subtree(int v) const{ return {in[v] + m, out[v]}; } // O(1)

    template<class F>
    void it_path(int st, int en, const F& f) const{ // O(log n)
        vector<pair<int,int>> tail;
        while(top[st] != top[en]){
            if(d[top[st]] >= d[top[en]]){
                int cur = top[st], l = in[cur], r = in[st];
                if(m == 1 && p[cur] == -1) l++;
                if(l <= r) f(l, r, 1);
                st = p[cur];
            }
            else{
                int cur = top[en], l = in[cur], r = in[en];
                if(m == 1 && p[cur] == -1) l++;
                if(l <= r) tail.push_back({l, r});
                en = p[cur];
            }
        }
        bool rev = d[st] > d[en];
        int l = in[rev ? en : st] + m, r = in[rev ? st : en];
        if(l <= r) f(l, r, rev);
        for(auto it = tail.rbegin();it != tail.rend();++it) f(it->first, it->second, 0);
    }
};

template<class P>
concept is_action = requires(P s, int l, int r, const typename P::lazy& z){ s.update(l, r, z); };

// https://github.com/kss418/template/blob/master/docs/Segtree.md#heavy-light-path-operations
template<class backend>
class _hld_path : public _hld {
public:
    using node = typename backend::node;
    backend seg;
private:
    static constexpr bool can_const_query = requires(const backend& s, int l, int r, const node& a){
        { s.query(l, r) } -> std::convertible_to<node>;
        { s.id() } -> std::convertible_to<node>;
        { s.op(a, a) } -> std::convertible_to<node>;
    };
    bool built = 0;
    void reset_seg(){
        if constexpr (requires(backend& s){ s.clear(n, 0); }) seg.clear(n, 0);
        else seg.clear(n);
    }

    template<class S>
    node query_path(S& s, int st, int en) const{
        node ret = s.id();
        it_path(st, en, [&](int l, int r, bool rev){
            node part = s.query(l, r);
            if constexpr (requires(const node& v){ { v.reversed() } -> std::same_as<node>; }){
                if(rev) part = part.reversed();
            }
            ret = s.op(ret, part);
        });
        return ret;
    }
public:
    _hld_path(int n = 0, int m = 0, bool base = 1) : _hld(n, m, base){ reset_seg(); }
    void clear(int n, int m = 0, bool base = 1){
        _hld::clear(n, m, base); reset_seg(); built = 0;
    }

    void build(){
        vector<node> values;
        if(built){
            values.assign(n + 1, seg.id());
            for(int v = base; v <= n; ++v) values[v] = seg.query(in[v], in[v]);
        }
        _hld::build();
        if(built) make(values);
        built = 1;
    }

    void make(span<const node> values){
        vector<node> ordered(n + 1, seg.id());
        for(int v = base; v <= n && v < (int)values.size(); ++v) ordered[in[v]] = values[v];
        if constexpr (requires(backend& s, span<const node> a){ s.make(a); }) seg.make(ordered);
        else {
            reset_seg();
            for(int v = base; v <= n; ++v) seg.set(in[v], ordered[in[v]]);
        }
    }

    node query(int x){
        return seg.query(in[x], in[x]);
    }

    node query(int x) const requires can_const_query{
        return seg.query(in[x], in[x]);
    }

    node query(int st, int en){ // O(log^2 n)
        return query_path(seg, st, en);
    }

    node query(int st, int en) const requires can_const_query{ // O(log^2 n)
        return query_path(seg, st, en);
    }

    node query_sub(int x){ auto [l, r] = subtree(x); return seg.query(l, r); }
    node query_sub(int x) const requires can_const_query{ auto [l, r] = subtree(x); return seg.query(l, r); }
    void set(int x, const node& v)
        requires requires(backend s, int i, const node& nv){ s.set(i, nv); }
    { seg.set(in[x], v); }

    void update(int x, const node& v)
        requires requires(backend s, int i, const node& nv){ s.update(i, nv); }
    { seg.update(in[x], v); }

    template<is_action P = backend>
    void update(int st, int en, const typename P::lazy& lz)
    {
        it_path(st, en, [&](int l, int r, bool){ seg.update(l, r, lz); });
    }

    template<is_action P = backend>
    void update_sub(int x, const typename P::lazy& lz)
    { auto [l, r] = subtree(x); seg.update(l, r, lz); }
};

class mt_policy{
public:
    class node{
    public:
        ll v;
        node(ll v) : v(v){}
        bool operator < (const node& ot) const{ return v < ot.v; }
    };
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#merge-sort-tree
template <class policy = mt_policy>
class _mt{
    bool base;
public:
    using node = typename policy::node;
private:
    vector <vector <node>> seg;
    int n, sz = 1;
    static int count_node(const vector<node>& cur, const node& v, bool is_greater, bool is_less, bool is_eq){
        int ret = 0;
        auto lb = lower_bound(all(cur), v);
        auto ub = upper_bound(all(cur), v);
        if(is_eq) ret += (int)(ub - lb);                  
        if(is_greater) ret += (int)(cur.end() - ub);
        if(is_less) ret += (int)(lb - cur.begin());
        return ret; 
    }

    int query(int st, int en, const node& v, bool is_greater, bool is_less, bool is_eq) const{
        st = max(st, (int)base); en = min(en, n);
        if(n < base || st > en) return 0;
        int l = sz + st, r = sz + en, ret = 0;
        while(l <= r){
            if(l & 1) ret += count_node(seg[l++], v, is_greater, is_less, is_eq);
            if(!(r & 1)) ret += count_node(seg[r--], v, is_greater, is_less, is_eq);
            l >>= 1; r >>= 1;
        }
        return ret;
    }
public:
    _mt(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _mt(span<const node> arr, bool base = 1) : base(base){ make(arr); } // O(n log n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; sz = 1; while(sz < n + 1) sz <<= 1;
        seg.assign(2 * sz, {});
    }

    void make(span<const node> arr){ // O(n log n)
        if(arr.empty()){ clear(base - 1, base); return; }
        clear((int)arr.size() - 1, base);
        for(int i = base; i <= n; i++) seg[sz + i].assign(1, arr[i]);
        for(int i = sz - 1; i >= 1; i--){
            auto &l = seg[i << 1], &r = seg[i << 1 | 1], &cur = seg[i];
            cur.clear(); cur.reserve(l.size() + r.size());
            merge(all(l), all(r), back_inserter(cur));
        }
    }

    void update(int idx, const node& v){ // O(n)
        if(idx < base || idx > n) return;
        int p = sz + idx; seg[p].assign(1, v); 
        for(int i = p >> 1;i >= 1;i >>= 1){
            auto &l = seg[i << 1], &r = seg[i << 1 | 1], &cur = seg[i];
            cur.clear(); cur.reserve(l.size() + r.size());
            merge(all(l), all(r), back_inserter(cur));
        }
    }

    int greater(int st, int en, const node& v) const{ return query(st, en, v, 1, 0, 0); } // O(log^2 n)
    int less(int st, int en, const node& v) const{ return query(st, en, v, 0, 1, 0); } // O(log^2 n)
    int geq(int st, int en, const node& v) const{ return query(st, en, v, 1, 0, 1); } // O(log^2 n)
    int leq(int st, int en, const node& v) const{ return query(st, en, v, 0, 1, 1); } // O(log^2 n)
    int eq(int st, int en, const node& v) const{ return query(st, en, v, 0, 0, 1); } // O(log^2 n)
};

template <class policy>
concept has_inv = requires(const typename policy::node& a){
    { policy::inv(a) } -> std::same_as<typename policy::node>;
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#group-policy
struct group{
    struct node{
        ll v;
        node(ll v) : v(v){}
    };
    static node id(){ return {0}; }
    static node leaf(){ return {0}; }
    static node op(const node& l, const node& r){
        return {l.v + r.v};
    }
    static node inv(const node& a){
        return {-a.v};
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#persistent-segment-tree
template <class policy = monoid>
class _pst{
protected:
    bool base;
public:
    using node = typename policy::node;
    node op(const node& l, const node& r) const{ return policy::op(l, r); }
    node id() const{ return policy::id(); }
protected:
    vector <int> lv, rv;
    vector <node> seg;
    ll n;
private:
    int clone(int idx){
        int l = lv[idx], r = rv[idx];
        node v = seg[idx];

        lv.push_back(l); rv.push_back(r);
        seg.push_back(v);
        return (int)seg.size() - 1;
    }

    int set(int idx, ll s, ll e, ll pos, const node& v){
        int cur = clone(idx);
        if(s == e){ seg[cur] = v; return cur; }
        ll m = midpoint(s, e);
        if(pos <= m) lv[cur] = set(lv[cur], s, m, pos, v);
        else rv[cur] = set(rv[cur], m + 1, e, pos, v);
        seg[cur] = op(seg[lv[cur]], seg[rv[cur]]);
        return cur;
    }

    node query(int idx, ll s, ll e, ll l, ll r) const{
        if(!idx || r < s || e < l) return id();
        if(l <= s && e <= r) return seg[idx];
        ll m = midpoint(s, e);
        node ln = query(lv[idx], s, m, l, r);
        node rn = query(rv[idx], m + 1, e, l, r);
        return op(ln, rn);
    }

    template<class F>
    ll bisect(int idx, ll s, ll e, ll p, bool right, const F& f, node& v) const{
        if(right && e < p) return p - 1;
        if(!right && p < s) return p + 1;
        if(!idx) return right ? e : s;
        if((right && p <= s) || (!right && e <= p)){
            node nxt = right ? op(v, seg[idx]) : op(seg[idx], v);
            if(f(nxt)){ v = nxt; return right ? e : s; }
            if(s == e) return right ? s - 1 : s + 1;
        }
        ll m = midpoint(s, e);
        if(right){
            ll ret = bisect(lv[idx], s, m, p, right, f, v);
            if(ret < m) return ret;
            return bisect(rv[idx], m + 1, e, p, right, f, v);
        }
        ll ret = bisect(rv[idx], m + 1, e, p, right, f, v);
        if(ret > m + 1) return ret;
        return bisect(lv[idx], s, m, p, right, f, v);
    }
public:
    _pst(ll n = 0, bool base = 1){ clear(n, base); }

    void clear(ll n, bool base = 1){
        this->n = n; this->base = base;
        lv.assign(1, 0); rv.assign(1, 0);
        seg.assign(1, id());
    }

    int node_count() const{
        return (int)seg.size() - 1;
    }

    int set(int rt, ll idx, const node& v){ // O(log n)
        assert(base <= idx && idx <= n);
        return set(rt, base, n, idx, v);
    }

    node get(int rt, ll idx) const{ // O(log n)
        return query(rt, idx, idx);
    }

    node query(int rt, ll l, ll r) const{ // O(log n)
        l = max((ll)base, l); r = min(n, r);
        if(l > r) return id();
        return query(rt, base, n, l, r);
    }

    template<class F>
    ll max_right(int rt, ll l, const F& f) const{
        assert(base <= l && l <= n + 1); assert(f(id()));
        if(l > n) return n;
        node v = id();
        return bisect(rt, base, n, l, 1, f, v);
    }

    template<class F>
    ll min_left(int rt, ll r, const F& f) const{
        assert(base - 1 <= r && r <= n); assert(f(id()));
        if(r < base) return base;
        node v = id();
        return bisect(rt, base, n, r, 0, f, v);
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#persistent-segment-tree-difference
template<has_inv policy = group>
class _pst_diff : public _pst<policy> {
private:
    using tree = _pst<policy>;
    using tree::base;
    using tree::n;
    using tree::lv;
    using tree::rv;
    using tree::seg;
public:
    using node = typename tree::node;
    using tree::op;
    using tree::id;
    node inv(const node& a) const{ return policy::inv(a); }
private:
    node diff_seg(int idx1, int idx2) const{
        return op(seg[idx2], inv(seg[idx1]));
    }

    template<class F>
    ll bisect_diff(int idx1, int idx2, ll s, ll e, ll p, bool right, const F& f, node& v) const{
        if(right && e < p) return p - 1;
        if(!right && p < s) return p + 1;
        if(!idx1 && !idx2) return right ? e : s;
        if((right && p <= s) || (!right && e <= p)){
            node diff = diff_seg(idx1, idx2);
            node nxt = right ? op(v, diff) : op(diff, v);
            if(f(nxt)){ v = nxt; return right ? e : s; }
            if(s == e) return right ? s - 1 : s + 1;
        }
        ll m = midpoint(s, e);
        if(right){
            ll ret = bisect_diff(lv[idx1], lv[idx2], s, m, p, right, f, v);
            if(ret < m) return ret;
            return bisect_diff(rv[idx1], rv[idx2], m + 1, e, p, right, f, v);
        }
        ll ret = bisect_diff(rv[idx1], rv[idx2], m + 1, e, p, right, f, v);
        if(ret > m + 1) return ret;
        return bisect_diff(lv[idx1], lv[idx2], s, m, p, right, f, v);
    }
public:
    _pst_diff(ll n = 0, bool base = 1) : tree(n, base){}

    node diff_get(int rt1, int rt2, ll idx) const{
        return diff_query(rt1, rt2, idx, idx);
    }

    node diff_query(int rt1, int rt2, ll l, ll r) const{
        l = max((ll)base, l); r = min(n, r);
        if(l > r) return id();
        return op(this->query(rt2, l, r), inv(this->query(rt1, l, r)));
    }

    template<class F>
    ll diff_max_right(int rt1, int rt2, ll l, const F& f) const{
        assert(base <= l && l <= n + 1); assert(f(id()));
        if(l > n) return n;
        node v = id();
        return bisect_diff(rt1, rt2, base, n, l, 1, f, v);
    }

    template<class F>
    ll diff_min_left(int rt1, int rt2, ll r, const F& f) const{
        assert(base - 1 <= r && r <= n); assert(f(id()));
        if(r < base) return base;
        node v = id();
        return bisect_diff(rt1, rt2, base, n, r, 0, f, v);
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#fenwick-tree
template <class policy = group>
class _fw{
    bool base;
public:
    using node = typename policy::node;
    node op(const node& l, const node& r) const{ return policy::op(l, r); }
    node id() const{ return policy::id(); }
private:
    vector <node> bit; int n;
    node inv(const node& a) const{ return policy::inv(a); }
public:
    _fw(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _fw(span<const node> arr, bool base = 1) : base(base){ make(arr); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base;
        bit.assign(n + 2, id());
    }

    void make(span<const node> arr){ // O(n)
        if(arr.empty()){ clear(base - 1, base); return; }
        clear((int)arr.size() - 1, base);
        for(int i = base;i <= n;i++) bit[i + 1] = arr[i];
        for(int i = 1;i <= n + 1;i++){
            int j = i + (i & -i);
            if(j <= n + 1) bit[j] = op(bit[j], bit[i]);
        }
    }

    // range query -> need inv
    node query(int idx) const requires has_inv<policy> { return query(idx, idx); } // O(log n)
    node query(int l, int r) const requires has_inv<policy> { // O(log n)
        l = max(l, (int)base); r = min(r, n);
        if(l > r) return id();
        return op(pre(r), inv(pre(l - 1))); 
    }

    // return 0 ~ idx
    node pre(int idx) const{ // O(log n)
        node ret = id(); if(idx < base) return ret; idx = min(idx, n);
        for(int i = idx + 1;i > 0;i -= i & -i) ret = op(ret, bit[i]);
        return ret;
    }

    template <class F>
    int max_right(const F& f) const{ // O(log n)
        node ret = id(); int idx = 0;
        for(int step = bit_floor((unsigned)(n + 1));step;step >>= 1){
            int nxt = idx + step;
            if(nxt > n + 1) continue;
            node tmp = op(ret, bit[nxt]);
            if(f(tmp)) idx = nxt, ret = tmp;
        }
        return idx - 1;
    }

    void set(int idx, const node& v) requires has_inv<policy> { // O(log n)
        if(idx < base || idx > n) return;
        node cur = query(idx, idx), d = op(v, inv(cur));         
        update(idx, d);                
    }

    void update(int idx, const node& v){ // O(log n)
        if(idx < base || idx > n) return;
        for(int i = idx + 1;i <= n + 1;i += i & -i) bit[i] = op(bit[i], v);
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#2d-fenwick-tree
template <class policy = group>
class _fw2d{
    bool base;
public:
    using node = typename policy::node;
    node op(const node& l, const node& r) const { return policy::op(l, r); }
    node id() const { return policy::id(); }
private:
    vector<vector<node>> bit; int n, m;
    node inv(const node& a) const { return policy::inv(a); }
public:
    _fw2d(int n = 0, int m = 0, bool base = 1){ clear(n, m, base); } // O(nm)
    void clear(int n, int m, bool base = 1){ // O(nm)
        this->n = n; this->base = base; this->m = m;
        bit.assign(n + 2, vector<node>(m + 2, id()));
    }

    // return (0,0) ~ (y,x)
    node pre(int y, int x) const{ // O(log n log m)
        if(y < base || x < base) return id();
        node ret = id(); x = min(x, m); y = min(y, n);
        for(int i = y + 1; i > 0; i -= i & -i){
            for(int j = x + 1; j > 0; j -= j & -j){
                ret = op(ret, bit[i][j]);
            }
        }
        return ret;
    }

    // range query -> need inv
    node query(int y, int x) const requires has_inv<policy> { return query(y, x, y, x); } // O(log n log m)
    node query(int y1, int x1, int y2, int x2) const requires has_inv<policy> { // O(log n log m)
        x1 = max(x1, (int)base); y1 = max(y1, (int)base);
        x2 = min(x2, m); y2 = min(y2, n);
        if(x1 > x2 || y1 > y2) return id();
        node a = pre(y2, x2), b = pre(y2, x1 - 1);
        node c = pre(y1 - 1, x2), d = pre(y1 - 1, x1 - 1);
        node ab = op(a, inv(b)), cd = op(inv(c), d);
        return op(ab, cd);
    }

    void update(int y, int x, const node& v){ // O(log n log m)
        if(y < base || y > n || x < base || x > m) return;
        for(int i = y + 1; i <= n + 1; i += i & -i){
            for(int j = x + 1; j <= m + 1; j += j & -j){
                bit[i][j] = op(bit[i][j], v);
            }
        }
    }

    void set(int y, int x, const node& v) requires has_inv<policy> { // O(log n log m)
        if(y < base || y > n || x < base || x > m) return;
        node cur = query(y, x), d = op(v, inv(cur));
        update(y, x, d);
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#bidirectional-monoid
template <class P>
class bidirectional{
public:
    using value = typename P::node;
    class node{
    public:
        value forward, backward;
        node(value forward, value backward)
            : forward(std::move(forward)), backward(std::move(backward)){}
        node reversed() const{ return {backward, forward}; }
    };
    static node lift(const value& v){ return {v, v}; }
    static node id(){ return lift(P::id()); }
    static node leaf(){ return lift(P::leaf()); }
    static node op(const node& l, const node& r){
        return {P::op(l.forward, r.forward), P::op(r.backward, l.backward)};
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#bidirectional-action
template <class P>
class bidirectional_action : public bidirectional<P>{
public:
    using node = typename bidirectional<P>::node;
    using lazy = typename P::lazy;
    static lazy lz_id(){ return P::lz_id(); }
    static void apply(node& value, const lazy& tag){
        P::apply(value.forward, tag); P::apply(value.backward, tag);
    }
    static void compose(lazy& old, const lazy& next){ P::compose(old, next); }
};
