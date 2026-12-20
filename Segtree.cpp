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
template <class Policy = monoid>
class _seg{
public:
    using policy = Policy;
    using node = typename policy::node;
private:
    bool base;
    int n, sz; vector <node> seg;
    void pull(int i){
        seg[i] = policy::op(seg[i << 1], seg[i << 1 | 1]);
    }

    void reset_storage(int n){
        this->n = n; sz = bit_ceil((unsigned)(n + 1));
        seg.assign(2 * sz, policy::id());
    }

    template <bool Right, class F>
    int bisect(int p, const F& f) const{
        assert(Right ? base <= p && p <= n + 1 : base - 1 <= p && p <= n);
        assert(f(policy::id()));
        if(Right && p > n) return n;
        if(!Right && p < base) return base;

        int i = p + sz + !Right;
        node v = policy::id();
        auto join = [&](int idx){
            return Right ? policy::op(v, seg[idx]) : policy::op(seg[idx], v);
        };
        do{
            if constexpr(!Right) --i;
            while(i > 1 && (i & 1) == !Right) i >>= 1;
            node cur = join(i);
            if(!f(cur)){
                while(i < sz){
                    i = (i << 1) | !Right;
                    node nxt = join(i);
                    if(f(nxt)){ v = nxt; i += Right ? 1 : -1; }
                }
                return i - sz + (Right ? -1 : 1);
            }
            v = cur;
            if constexpr(Right) ++i;
        }while((i & -i) != i);
        return Right ? n : base;
    }
public:
    _seg(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _seg(span<const node> arr, bool base = 1) : base(base){ make(arr); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->base = base; reset_storage(n);
        for(int i = base;i <= n;i++) seg[i + sz] = policy::leaf();
        for(int i = sz - 1;i >= 1;i--) pull(i);
    }

    void make(span<const node> arr){ // O(n)
        reset_storage(arr.empty() ? base - 1 : (int)arr.size() - 1);
        for(int i = base;i < (int)arr.size();i++) seg[i + sz] = arr[i];
        for(int i = sz - 1;i >= 1;i--) pull(i);
    }

    node query() const{ return seg[1]; } // O(1)
    node query(int idx) const{ // O(1)
        assert(base <= idx && idx <= n);
        return seg[idx + sz];
    }

    node query(int st, int en) const{ // O(log n)
        st = max((int)base, st); en = min(n, en);
        if(st > en) return policy::id();
        node l = policy::id(), r = policy::id();
        st += sz; en += sz;
        while(st <= en){
            if(st & 1) l = policy::op(l, seg[st++]);
            if(!(en & 1)) r = policy::op(seg[en--], r);
            st >>= 1; en >>= 1; 
        }
        return policy::op(l, r);
    }

    template <class F> requires invocable<const F&, node&>
    void update(int idx, const F& f){ // O(log n)
        if(idx < base || idx > n) return;
        int p = idx + sz; invoke(f, seg[p]);
        for(p >>= 1;p;p >>= 1) pull(p);
    }

    void set(int idx, const node& v){ // O(log n)
        update(idx, [&](node& a){ a = v; });
    }

    template<class F>
    int max_right(int l, const F& f) const{ return bisect<true>(l, f); } // O(log n)

    template<class F>
    int min_left(int r, const F& f) const{ return bisect<false>(r, f); } // O(log n)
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
template <class Policy = action>
class _prop{
public:
    using policy = Policy;
    using node = typename policy::node;
    using lazy = typename policy::lazy;
    using update_type = lazy;
private:
    bool base;
    vector <node> seg; vector <lazy> lz; int sz, h, n;
    void pull(int i){
        seg[i] = policy::op(seg[i << 1], seg[i << 1 | 1]);
        if(!(lz[i] == policy::lz_id())) policy::apply(seg[i], lz[i]);
    }

    void reset_storage(int n){
        this->n = n; sz = bit_ceil((unsigned)(n + 1));
        h = countr_zero((unsigned)sz);
        seg.assign(2 * sz, policy::id());
        lz.assign(sz, policy::lz_id());
    }

    void push(int idx){
        if(lz[idx] == policy::lz_id()) return;
        apply(idx << 1, lz[idx]);
        apply(idx << 1 | 1, lz[idx]);
        lz[idx] = policy::lz_id();
    }

    void propagate(int idx){
        for(int i = h;i > 0;i--){
            int cur = idx >> i;
            push(cur);
        }
    }

    void apply(int idx, const lazy& now){
        policy::apply(seg[idx], now);
        if(idx < sz) policy::compose(lz[idx], now);
    }

    void rebuild(int idx){
        for(idx >>= 1;idx;idx >>= 1) pull(idx);
    }

    template <bool Right, class F>
    int bisect(int p, const F& f){
        assert(Right ? base <= p && p <= n + 1 : base - 1 <= p && p <= n);
        assert(f(policy::id()));
        if(Right && p > n) return n;
        if(!Right && p < base) return base;

        propagate(p + sz);
        int i = p + sz + !Right;
        node v = policy::id();
        auto join = [&](int idx){
            return Right ? policy::op(v, seg[idx]) : policy::op(seg[idx], v);
        };
        do{
            if constexpr(!Right) --i;
            while(i > 1 && (i & 1) == !Right) i >>= 1;
            node cur = join(i);
            if(!f(cur)){
                while(i < sz){
                    push(i);
                    i = (i << 1) | !Right;
                    node nxt = join(i);
                    if(f(nxt)){ v = nxt; i += Right ? 1 : -1; }
                }
                return i - sz + (Right ? -1 : 1);
            }
            v = cur;
            if constexpr(Right) ++i;
        }while((i & -i) != i);
        return Right ? n : base;
    }
public:
    _prop(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _prop(span<const node> arr, bool base = 1) : base(base){ make(arr); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->base = base; reset_storage(n);
        for(int i = base;i <= n;i++) seg[i + sz] = policy::leaf();
        for(int i = sz - 1;i >= 1;i--) pull(i);
    }

    void make(span<const node> arr){ // O(n)
        reset_storage(arr.empty() ? base - 1 : (int)arr.size() - 1);
        for(int i = base;i < (int)arr.size();i++) seg[i + sz] = arr[i];
        for(int i = sz - 1;i >= 1;i--) pull(i);
    }

    node query() const{ return seg[1]; } // O(1)
    node query(int idx){ // O(log n)
        assert(base <= idx && idx <= n); idx += sz;
        propagate(idx);
        return seg[idx];
    }
    node query(int st, int en) { // O(log n)
        st = max((int)base, st); en = min(n, en);
        if(st > en) return policy::id();

        int l = (int)st + sz, r = (int)en + sz;
        propagate(l); propagate(r);

        node nl = policy::id(), nr = policy::id();
        while(l <= r){
            if(l & 1) nl = policy::op(nl, seg[l++]);
            if(!(r & 1)) nr = policy::op(seg[r--], nr);
            l >>= 1; r >>= 1;
        }

        return policy::op(nl, nr);
    }

    template <class F> requires invocable<const F&, node&>
    void update(int idx, const F& f){ // O(log n)
        if(idx < base || idx > n) return;
        idx += sz; propagate(idx);
        invoke(f, seg[idx]); rebuild(idx);
    }

    void set(int idx, const node& v){ // O(log n)
        update(idx, [&](node& a){ a = v; });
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
    int max_right(int l, const F& f){ return bisect<true>(l, f); } // O(log n)

    template<class F>
    int min_left(int r, const F& f){ return bisect<false>(r, f); } // O(log n)
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#heavy-light-decomposition
class _hld{
protected:
    bool base;
    vector<vector<int>> adj;
    vector<int> sz, top, d, in, out, p, at;
    int n, m, cnt = 0;
private:
    vector<int> heavy;
    void dfs1(int cur){
        sz[cur] = 1;
        int& best = heavy[cur];
        for(int nxt : adj[cur]){
            if(nxt == p[cur]) continue;
            d[nxt] = d[cur] + 1; p[nxt] = cur;
            dfs1(nxt); sz[cur] += sz[nxt];
            if(best == -1 || sz[nxt] > sz[best]) best = nxt;
        }
    }

    void dfs2(int cur, int head){
        in[cur] = cnt++; at[in[cur]] = cur; top[cur] = head;
        if(heavy[cur] != -1) dfs2(heavy[cur], head);
        int best = -1;
        for(int nxt : adj[cur]){
            if(nxt == p[cur]) continue;
            if(best == -1 || sz[nxt] > sz[best]) swap(nxt, best);
            if(nxt != -1) dfs2(nxt, nxt);
        }
        out[cur] = cnt - 1;
    }
public:
    _hld(int n = 0, int m = 0, bool base = 1){ clear(n, m, base); } // O(n)
    void clear(int n, int m = 0, bool base = 1){ // O(n)
        this->n = n; this->base = base; this->m = m; cnt = 0;
        adj.assign(n + 1, {}); heavy.assign(n + 1, -1);
        top.assign(n + 1, -1); d.assign(n + 1, 0);
        in.assign(n + 1, 0); out.assign(n + 1, 0);
        p.assign(n + 1, -1); sz.assign(n + 1, 0); at.assign(n + 1, -1);
    }

    void addsol(int s, int e){ adj[s].push_back(e); } // O(1)
    void add(int s, int e){ addsol(s, e); addsol(e, s); } // O(1)
    void build(){ // O(n)
        cnt = 0; fill(all(heavy), -1);
        fill(all(sz), 0); fill(all(top), -1); fill(all(d), 0);
        fill(all(in), 0); fill(all(out), 0); fill(all(p), -1); fill(all(at), -1);
        for(int i = base; i <= n; i++){
            if(sz[i]) continue;
            dfs1(i); dfs2(i, i);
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
                int cur = top[st];
                f(in[cur], in[st], 1);
                st = p[cur];
            }
            else{
                int cur = top[en];
                tail.push_back({in[cur], in[en]});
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
    using policy = typename backend::policy;
    using node = typename backend::node;
    backend seg;
private:
    static constexpr bool can_const_query = requires(const backend& s, int l, int r, const node& a){
        { s.query(l, r) } -> std::convertible_to<node>;
        { policy::id() } -> std::convertible_to<node>;
        { policy::op(a, a) } -> std::convertible_to<node>;
    };
    bool built = 0;
    void reset_seg(){
        int last = n - base;
        if constexpr(requires{ seg.clear(last, 0); }) seg.clear(last, 0);
        else seg.clear(last);
    }

    template<class S>
    static node query_point(S& s, int i){
        if constexpr(requires{ { s.query(i) } -> convertible_to<node>; }) return s.query(i);
        else return s.query(i, i);
    }

    template<class S>
    node query_path(S& s, int st, int en) const{
        node ret = policy::id();
        it_path(st, en, [&](int l, int r, bool rev){
            node part = s.query(l, r);
            if constexpr (requires(const node& v){ { v.reversed() } -> std::same_as<node>; }){
                if(rev) part = part.reversed();
            }
            ret = policy::op(ret, part);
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
            values.assign(n + 1, policy::id());
            for(int v = base; v <= n; ++v) values[v] = query(v);
        }
        _hld::build();
        if(built) make(values);
        built = 1;
    }

    void make(span<const node> values){
        vector<node> ordered(n + 1 - base, policy::id());
        for(int v = base; v <= n && v < (int)values.size(); ++v) ordered[in[v]] = values[v];
        if constexpr (requires(backend& s, span<const node> a){ s.make(a); }) seg.make(ordered);
        else {
            reset_seg();
            for(int v = base; v <= n; ++v) seg.set(in[v], ordered[in[v]]);
        }
    }

    node query(int x){
        return query_point(seg, in[x]);
    }

    node query(int x) const requires can_const_query{
        return query_point(seg, in[x]);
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

    template <class F> requires invocable<const F&, node&> && requires(backend& s, int i, const F& f){ s.update(i, f); }
    void update(int x, const F& f){ seg.update(in[x], f); }

    template <class P = backend>
    void update(int x, const typename P::update_type& v){ seg.update(in[x], v); }

    template<is_action P = backend>
    void update(int st, int en, const typename P::lazy& lz)
    {
        it_path(st, en, [&](int l, int r, bool){ seg.update(l, r, lz); });
    }

    template<is_action P = backend>
    void update_sub(int x, const typename P::lazy& lz)
    { auto [l, r] = subtree(x); seg.update(l, r, lz); }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#merge-sort-tree
template <class T = ll>
requires is_copy_constructible_v<T> && is_copy_assignable_v<T> && requires(const T& a, const T& b){
    { a < b } -> convertible_to<bool>;
}
class _mt{
private:
    bool base;
    vector <vector <T>> seg;
    int n, sz = 1;
    void pull(int i){
        auto &l = seg[i << 1], &r = seg[i << 1 | 1], &cur = seg[i];
        cur.clear(); cur.reserve(l.size() + r.size());
        merge(all(l), all(r), back_inserter(cur));
    }

    template <class F>
    int query(int st, int en, const F& f) const{
        st = max(st, (int)base); en = min(en, n);
        if(n < base || st > en) return 0;
        int l = sz + st, r = sz + en, ret = 0;
        while(l <= r){
            if(l & 1) ret += f(seg[l++]);
            if(!(r & 1)) ret += f(seg[r--]);
            l >>= 1; r >>= 1;
        }
        return ret;
    }
public:
    _mt(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _mt(span<const T> arr, bool base = 1) : base(base){ make(arr); } // O(n log n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; sz = bit_ceil((unsigned)(n + 1));
        seg.assign(2 * sz, {});
    }

    void make(span<const T> arr){ // O(n log n)
        if(arr.empty()){ clear(base - 1, base); return; }
        clear((int)arr.size() - 1, base);
        for(int i = base; i <= n; i++) seg[sz + i].assign(1, arr[i]);
        for(int i = sz - 1; i >= 1; i--) pull(i);
    }

    void set(int idx, const T& v){ // O(n)
        if(idx < base || idx > n) return;
        int p = sz + idx; seg[p].assign(1, v); 
        for(int i = p >> 1;i >= 1;i >>= 1) pull(i);
    }

    int greater(int st, int en, const T& v) const{ // O(log^2 n)
        return query(st, en, [&](const auto& cur){ return cur.end() - upper_bound(all(cur), v); });
    }

    int less(int st, int en, const T& v) const{ // O(log^2 n)
        return query(st, en, [&](const auto& cur){ return lower_bound(all(cur), v) - cur.begin(); });
    }

    int geq(int st, int en, const T& v) const{ // O(log^2 n)
        return query(st, en, [&](const auto& cur){ return cur.end() - lower_bound(all(cur), v); });
    }

    int leq(int st, int en, const T& v) const{ // O(log^2 n)
        return query(st, en, [&](const auto& cur){ return upper_bound(all(cur), v) - cur.begin(); });
    }

    int count(int st, int en, const T& lo, const T& hi) const{ // O(log^2 n)
        if(hi < lo) return 0;
        return query(st, en, [&](const auto& cur){
            auto l = lower_bound(all(cur), lo);
            return upper_bound(l, cur.end(), hi) - l;
        });
    }

    int eq(int st, int en, const T& v) const{ return count(st, en, v, v); } // O(log^2 n)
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
template <class Policy = monoid>
class _pst{
public:
    using policy = Policy;
    using node = typename policy::node;
protected:
    class entry{
    public:
        int l, r;
        node v;
        entry(int l, int r, const node& v) : l(l), r(r), v(v){}
    };
    bool base;
    ll n;
    vector <entry> seg;
private:
    int clone(int idx){
        seg.push_back(seg[idx]);
        return (int)seg.size() - 1;
    }

    template <class F>
    int modify(int idx, ll s, ll e, ll pos, const F& f){
        int cur = clone(idx);
        if(s == e){ invoke(f, seg[cur].v); return cur; }
        ll m = midpoint(s, e);
        if(pos <= m) seg[cur].l = modify(seg[cur].l, s, m, pos, f);
        else seg[cur].r = modify(seg[cur].r, m + 1, e, pos, f);
        auto& cur_node = seg[cur];
        cur_node.v = policy::op(seg[cur_node.l].v, seg[cur_node.r].v);
        return cur;
    }

    node query(int idx, ll s, ll e, ll l, ll r) const{
        if(!idx || r < s || e < l) return policy::id();
        if(l <= s && e <= r) return seg[idx].v;
        ll m = midpoint(s, e);
        node ln = query(seg[idx].l, s, m, l, r);
        node rn = query(seg[idx].r, m + 1, e, l, r);
        return policy::op(ln, rn);
    }

    template <bool Right, class F>
    ll bisect(int idx, ll s, ll e, ll p, const F& f, node& v) const{
        if(Right && e < p) return p - 1;
        if(!Right && p < s) return p + 1;
        if(!idx) return Right ? e : s;
        if(Right ? p <= s : e <= p){
            node nxt = Right ? policy::op(v, seg[idx].v) : policy::op(seg[idx].v, v);
            if(f(nxt)){ v = nxt; return Right ? e : s; }
            if(s == e) return Right ? s - 1 : s + 1;
        }
        ll m = midpoint(s, e);
        if constexpr(Right){
            ll ret = bisect<Right>(seg[idx].l, s, m, p, f, v);
            if(ret < m) return ret;
            return bisect<Right>(seg[idx].r, m + 1, e, p, f, v);
        }
        else{
            ll ret = bisect<Right>(seg[idx].r, m + 1, e, p, f, v);
            if(ret > m + 1) return ret;
            return bisect<Right>(seg[idx].l, s, m, p, f, v);
        }
    }
public:
    _pst(ll n = 0, bool base = 1){ clear(n, base); }

    void clear(ll n, bool base = 1){
        this->n = n; this->base = base;
        seg.assign(1, entry(0, 0, policy::id()));
    }

    int node_count() const{
        return (int)seg.size() - 1;
    }

    template <class F> requires invocable<const F&, node&>
    int update(int rt, ll idx, const F& f){ // O(log n)
        assert(base <= idx && idx <= n);
        return modify(rt, base, n, idx, f);
    }

    int set(int rt, ll idx, const node& v){ // O(log n)
        return update(rt, idx, [&](node& a){ a = v; });
    }

    node get(int rt, ll idx) const{ // O(log n)
        return query(rt, idx, idx);
    }

    node query(int rt, ll l, ll r) const{ // O(log n)
        l = max((ll)base, l); r = min(n, r);
        if(l > r) return policy::id();
        return query(rt, base, n, l, r);
    }

    template<class F>
    ll max_right(int rt, ll l, const F& f) const{
        assert(base <= l && l <= n + 1); assert(f(policy::id()));
        if(l > n) return n;
        node v = policy::id();
        return bisect<true>(rt, base, n, l, f, v);
    }

    template<class F>
    ll min_left(int rt, ll r, const F& f) const{
        assert(base - 1 <= r && r <= n); assert(f(policy::id()));
        if(r < base) return base;
        node v = policy::id();
        return bisect<false>(rt, base, n, r, f, v);
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#persistent-segment-tree-difference
template<has_inv Policy = group>
class _pst_diff : public _pst<Policy> {
private:
    using tree = _pst<Policy>;
    using tree::base;
    using tree::n;
    using tree::seg;
public:
    using policy = Policy;
    using node = typename tree::node;
private:
    node diff_seg(int idx1, int idx2) const{
        return policy::op(seg[idx2].v, policy::inv(seg[idx1].v));
    }

    template <bool Right, class F>
    ll bisect_diff(int idx1, int idx2, ll s, ll e, ll p, const F& f, node& v) const{
        if(Right && e < p) return p - 1;
        if(!Right && p < s) return p + 1;
        if(!idx1 && !idx2) return Right ? e : s;
        if(Right ? p <= s : e <= p){
            node diff = diff_seg(idx1, idx2);
            node nxt = Right ? policy::op(v, diff) : policy::op(diff, v);
            if(f(nxt)){ v = nxt; return Right ? e : s; }
            if(s == e) return Right ? s - 1 : s + 1;
        }
        ll m = midpoint(s, e);
        if constexpr(Right){
            ll ret = bisect_diff<Right>(seg[idx1].l, seg[idx2].l, s, m, p, f, v);
            if(ret < m) return ret;
            return bisect_diff<Right>(seg[idx1].r, seg[idx2].r, m + 1, e, p, f, v);
        }
        else{
            ll ret = bisect_diff<Right>(seg[idx1].r, seg[idx2].r, m + 1, e, p, f, v);
            if(ret > m + 1) return ret;
            return bisect_diff<Right>(seg[idx1].l, seg[idx2].l, s, m, p, f, v);
        }
    }
public:
    _pst_diff(ll n = 0, bool base = 1) : tree(n, base){}

    node diff_get(int rt1, int rt2, ll idx) const{
        return diff_query(rt1, rt2, idx, idx);
    }

    node diff_query(int rt1, int rt2, ll l, ll r) const{
        l = max((ll)base, l); r = min(n, r);
        if(l > r) return policy::id();
        return policy::op(this->query(rt2, l, r), policy::inv(this->query(rt1, l, r)));
    }

    template<class F>
    ll diff_max_right(int rt1, int rt2, ll l, const F& f) const{
        assert(base <= l && l <= n + 1); assert(f(policy::id()));
        if(l > n) return n;
        node v = policy::id();
        return bisect_diff<true>(rt1, rt2, base, n, l, f, v);
    }

    template<class F>
    ll diff_min_left(int rt1, int rt2, ll r, const F& f) const{
        assert(base - 1 <= r && r <= n); assert(f(policy::id()));
        if(r < base) return base;
        node v = policy::id();
        return bisect_diff<false>(rt1, rt2, base, n, r, f, v);
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#fenwick-tree
template <class Policy = group>
class _fw{
    bool base;
public:
    using policy = Policy;
    using node = typename policy::node;
    using update_type = node;
private:
    vector <node> bit; int n;
public:
    _fw(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _fw(span<const node> arr, bool base = 1) : base(base){ make(arr); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base;
        bit.assign(n + 2, policy::id());
    }

    void make(span<const node> arr){ // O(n)
        if(arr.empty()){ clear(base - 1, base); return; }
        clear((int)arr.size() - 1, base);
        for(int i = base;i <= n;i++) bit[i + 1] = arr[i];
        for(int i = 1;i <= n + 1;i++){
            int j = i + (i & -i);
            if(j <= n + 1) bit[j] = policy::op(bit[j], bit[i]);
        }
    }

    // range query -> need inv
    node query(int idx) const requires has_inv<policy> { return query(idx, idx); } // O(log n)
    node query(int l, int r) const requires has_inv<policy> { // O(log n)
        l = max(l, (int)base); r = min(r, n);
        if(l > r) return policy::id();
        return policy::op(pre(r), policy::inv(pre(l - 1)));
    }

    // return 0 ~ idx
    node pre(int idx) const{ // O(log n)
        node ret = policy::id(); if(idx < base) return ret; idx = min(idx, n);
        for(int i = idx + 1;i > 0;i -= i & -i) ret = policy::op(ret, bit[i]);
        return ret;
    }

    template <class F>
    int max_right(const F& f) const{ // O(log n)
        node ret = policy::id(); int idx = 0;
        for(int step = bit_floor((unsigned)(n + 1));step;step >>= 1){
            int nxt = idx + step;
            if(nxt > n + 1) continue;
            node tmp = policy::op(ret, bit[nxt]);
            if(f(tmp)) idx = nxt, ret = tmp;
        }
        return idx - 1;
    }

    void set(int idx, const node& v) requires has_inv<policy> { // O(log n)
        if(idx < base || idx > n) return;
        node cur = query(idx, idx), d = policy::op(v, policy::inv(cur));
        update(idx, d);                
    }

    void update(int idx, const node& v){ // O(log n)
        if(idx < base || idx > n) return;
        for(int i = idx + 1;i <= n + 1;i += i & -i) bit[i] = policy::op(bit[i], v);
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#2d-fenwick-tree
template <class Policy = group>
class _fw2d{
    bool base;
public:
    using policy = Policy;
    using node = typename policy::node;
private:
    vector<vector<node>> bit; int n, m;
public:
    _fw2d(int n = 0, int m = 0, bool base = 1){ clear(n, m, base); } // O(nm)
    void clear(int n, int m, bool base = 1){ // O(nm)
        this->n = n; this->base = base; this->m = m;
        bit.assign(n + 2, vector<node>(m + 2, policy::id()));
    }

    // return (0,0) ~ (y,x)
    node pre(int y, int x) const{ // O(log n log m)
        if(y < base || x < base) return policy::id();
        node ret = policy::id(); x = min(x, m); y = min(y, n);
        for(int i = y + 1; i > 0; i -= i & -i){
            for(int j = x + 1; j > 0; j -= j & -j){
                ret = policy::op(ret, bit[i][j]);
            }
        }
        return ret;
    }

    // range query -> need inv
    node query(int y, int x) const requires has_inv<policy> { return query(y, x, y, x); } // O(log n log m)
    node query(int y1, int x1, int y2, int x2) const requires has_inv<policy> { // O(log n log m)
        x1 = max(x1, (int)base); y1 = max(y1, (int)base);
        x2 = min(x2, m); y2 = min(y2, n);
        if(x1 > x2 || y1 > y2) return policy::id();
        node a = pre(y2, x2), b = pre(y2, x1 - 1);
        node c = pre(y1 - 1, x2), d = pre(y1 - 1, x1 - 1);
        node ab = policy::op(a, policy::inv(b)), cd = policy::op(policy::inv(c), d);
        return policy::op(ab, cd);
    }

    void update(int y, int x, const node& v){ // O(log n log m)
        if(y < base || y > n || x < base || x > m) return;
        for(int i = y + 1; i <= n + 1; i += i & -i){
            for(int j = x + 1; j <= m + 1; j += j & -j){
                bit[i][j] = policy::op(bit[i][j], v);
            }
        }
    }

    void set(int y, int x, const node& v) requires has_inv<policy> { // O(log n log m)
        if(y < base || y > n || x < base || x > m) return;
        node cur = query(y, x), d = policy::op(v, policy::inv(cur));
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
