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

// https://github.com/kss418/template/blob/master/docs/DSU.md#uf
class _uf{
private:
    bool base;
    vector<int> p; int n, cc;
protected:
    bool merge_internal(int& a, int& b){ // O(alpha(n)) amortized
        a = find(a); b = find(b);
        if(a == b) return false;
        if(p[a] > p[b]) swap(a, b);
        p[a] += p[b]; p[b] = a; cc--;
        return true;
    }
public:
    _uf(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; cc = n - base + 1;
        p.assign(n + 1, -1);
    }

    int find(int x){ // O(alpha(n)) amortized
        if(p[x] < 0) return x;
        return p[x] = find(p[x]);
    }

    bool merge(int a, int b){ return merge_internal(a, b); } // O(alpha(n)) amortized
    int count() const{ return cc; } // O(1)
    int size(int x){ return -p[find(x)]; } // O(alpha(n)) amortized
    bool root(int x) const{ return p[x] < 0; } // O(1)
    bool same(int a, int b){ return find(a) == find(b); } // O(alpha(n)) amortized

    template<class F>
    void it_root(const F& f) const{ // O(n)
        for(int i = base;i <= n;i++) if(root(i)) f(i);
    }

    template<class F>
    void it_group(int x, const F& f){ // O(n)
        int r = find(x);
        for(int i = base;i <= n;i++) if(find(i) == r) f(i);
    }

    vector<vector<int>> groups(){ // O(n)
        vector<int> id(n + 1, -1);
        vector<vector<int>> ret; ret.reserve(cc);
        it_root([&](int r){
            id[r] = (int)ret.size(); ret.emplace_back();
            ret.back().reserve(-p[r]);
        });
        for(int i = base;i <= n;i++) ret[id[find(i)]].push_back(i);
        return ret;
    }
};

// https://github.com/kss418/template/blob/master/docs/DSU.md#uf_policy
class uf_policy{
public:
    struct node{ ll sum; };
    static node leaf(){ return {0}; }
    static void merge(node& a, node& b){ a.sum += b.sum; }
};

// https://github.com/kss418/template/blob/master/docs/DSU.md#uf_value
template <class policy = uf_policy>
class _uf_value : public _uf{
private:
    using node = typename policy::node;
    vector<node> arr;
public:
    _uf_value(int n = 0, bool base = 1) : _uf(n, base), arr(n + 1, policy::leaf()){} // O(n)
    void clear(int n, bool base = 1){ // O(n)
        _uf::clear(n, base);
        arr.assign(n + 1, policy::leaf());
    }

    void make(span<const node> v, bool base = 1){ // O(n)
        vector<node> tmp(v.size(), policy::leaf());
        for(int i = base;i < (int)v.size();i++) tmp[i] = v[i];
        _uf::clear(v.empty() ? base - 1 : (int)v.size() - 1, base);
        arr.swap(tmp);
    }

    bool merge(int a, int b){ // O(alpha(n)) amortized + policy::merge
        if(!merge_internal(a, b)) return false;
        policy::merge(arr[a], arr[b]);
        return true;
    }

    node& get(int x){ return arr[find(x)]; } // O(alpha(n)) amortized
    void set(int x, const node& v){ arr[find(x)] = v; } // O(alpha(n)) amortized

    template<class F>
    void it_component(const F& f){ // O(n)
        it_root([&](int root){ f(root, arr[root]); });
    }
};

// https://github.com/kss418/template/blob/master/docs/DSU.md#weighted-uf
template <class T = ll>
class _wuf{
private:
    using wide = conditional_t<signed_integral<T>, i128, T>;
    bool base;
    vector<int> p;
    vector<T> d;
    vector<char> dis; int n, cc;
public:
    enum class state{ disconnected, inconsistent, known };
    class result{
    private:
        state status;
        T value;
    public:
        result(state status = state::disconnected, T value = T{}) : status(status), value(value){} // O(1)
        bool disconnected() const{ return status == state::disconnected; } // O(1)
        bool inconsistent() const{ return status == state::inconsistent; } // O(1)
        T get_value() const{ return value; } // O(1)
    };

    _wuf(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; cc = n - base + 1;
        p.assign(n + 1, -1); d.assign(n + 1, T{}); dis.assign(n + 1, 0);
    }

    pair<int, T> find(int num){ // O(alpha(n)) amortized
        if(p[num] < 0) return {num, T{}};
        auto [pa, diff] = find(p[num]);
        p[num] = pa; d[num] += diff;
        return {p[num], d[num]};
    }

    bool merge(int a, int b, T c){ // O(alpha(n)) amortized
        auto [pa, da] = find(a);
        auto [pb, db] = find(b);
        if(pa == pb){ dis[pb] |= (wide(db) - da != c); return false; }
        wide delta = wide(db) - da - c;
        if(p[pa] < p[pb]){ swap(pa, pb); delta = -delta; }
        p[pb] += p[pa]; p[pa] = pb; d[pa] = T(delta);
        dis[pb] |= dis[pa]; cc--;
        return true;
    }

    bool inconsistent(int x){ return dis[find(x).x]; } // O(alpha(n)) amortized
    result diff(int a, int b){ // O(alpha(n)) amortized
        auto [pa, da] = find(a);
        auto [pb, db] = find(b);
        if(pa != pb) return {state::disconnected, T{}};
        if(dis[pa]) return {state::inconsistent, T{}};
        return {state::known, T(db - da)};
    }

    bool same(int a, int b){ return find(a).x == find(b).x; } // O(alpha(n)) amortized
    int count() const{ return cc; } // O(1)
    int size(int x){ return -p[find(x).x]; } // O(alpha(n)) amortized
    bool root(int x) const{ return p[x] < 0; } // O(1)

    template<class F>
    void it_root(const F& f) const{ // O(n)
        for(int i = base;i <= n;i++) if(root(i)) f(i);
    }

    template<class F>
    void it_group(int x, const F& f){ // O(n)
        int r = find(x).x;
        for(int i = base;i <= n;i++) if(find(i).x == r) f(i);
    }

    vector<vector<int>> groups(){ // O(n)
        vector<int> id(n + 1, -1);
        vector<vector<int>> ret; ret.reserve(cc);
        it_root([&](int r){
            id[r] = (int)ret.size(); ret.emplace_back();
            ret.back().reserve(-p[r]);
        });
        for(int i = base;i <= n;i++) ret[id[find(i).x]].push_back(i);
        return ret;
    }
};

// https://github.com/kss418/template/blob/master/docs/DSU.md#ufset
class _ufset{
private:
    bool base;
    vector <int> p, l; int n, cc;
    int find_internal(int num){ // O(alpha(n)) amortized
        if(p[num] < 0) return num;
        return p[num] = find_internal(p[num]);
    }

    int right_internal(int a) const{ return l[a] - p[a] - 1; } // O(1)
    void merge_root(int a, int b){ // O(1)
        if(p[a] > p[b]) swap(a, b);
        p[a] += p[b]; p[b] = a; cc--;
        l[a] = min(l[a], l[b]);
    }
public:
    _ufset(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; cc = n - base + 1;
        p.assign(n + 3, -1);
        l.resize(n + 3); iota(all(l), 0);
    }

    int find(int num){ // O(alpha(n)) amortized
        return find_internal(num + 1) - 1;
    }

    bool merge_prv(int x){ // O(alpha(n)) amortized
        int a = find_internal(x + 1), b = l[a] - 1;
        if(b <= base) return false;
        merge_root(a, find_internal(b));
        return true;
    }

    bool merge_nxt(int x){ // O(alpha(n)) amortized
        int a = find_internal(x + 1), b = right_internal(a) + 1;
        if(b > n + 1) return false;
        merge_root(a, find_internal(b));
        return true;
    }

    int count() const{ return cc; } // O(1)
    int size(int x){ return -p[find_internal(x + 1)]; } // O(alpha(n)) amortized
    bool root(int x) const{ return p[x + 1] < 0; } // O(1)
    bool same(int a, int b) { return find(a) == find(b); } // O(alpha(n)) amortized
    int left(int x){ return l[find_internal(x + 1)] - 1; } // O(alpha(n)) amortized
    int right(int x){ return right_internal(find_internal(x + 1)) - 1; } // O(alpha(n)) amortized
    int prv(int x){ return find(left(x) - 1); } // O(alpha(n)) amortized
    int nxt(int x){ return find(right(x) + 1); } // O(alpha(n)) amortized

    template<class F>
    void it_root(const F& f) const{ // O(n)
        for(int i = base;i <= n;i++) if(root(i)) f(i);
    }

    template<class F>
    void it_interval(const F& f){ // O(1 + k * alpha(n)) amortized
        for(int lo = base;lo <= n;){
            const int hi = right(lo);
            f(lo, hi);
            lo = hi + 1;
        }
    }
};
