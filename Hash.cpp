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

// https://github.com/kss418/template/blob/master/docs/Hash.md#hash
template <int mod1 = 1000000007, int mod2 = 1000000009>
class _hash{ // 0-based index
private:
    using pi = pair<int, int>;
    template <int mod>
    class _core{
    public:
        using mint = _mint<mod>;
        vector <int> pw, pre, ipw;
        mint key, inv;
        _core() = default;
        _core(int key) : key(key){ // O(n)
            assert(mod > 1); assert(this->key.get_value() > 0);
            pre.clear(); pw.clear(); ipw.clear();
            pw.push_back(1); ipw.push_back(1); inv = this->key.inv();
        }

        void ensure_pw(int k){
            while((int)pw.size() <= k){
                pw.push_back((mint(pw.back()) * key).get_value());
                ipw.push_back((mint(ipw.back()) * inv).get_value());
            }
        }

        int size() const{ return (int)pre.size(); }
        void push_back(int v){ // O(1)
            mint now = v; ensure_pw(size());
            if(pre.empty()) pre.push_back(now.get_value());
            else pre.push_back((mint(pre.back()) + now * pw[size()]).get_value());
        }

        void pop_back(){ // O(1)
            assert(!pre.empty());
            pre.pop_back();
        }

        ll ret(int l, int r) const{ // O(1)
            mint ret = pre[r];
            if(l > 0) ret -= pre[l - 1];
            ret *= ipw[l];
            return ret.get_value();
        }
    }; pair <_core<mod1>, _core<mod2>> arr;
public:
    _hash(pi key = {911382323, 972663749}){ clear(key); }
    void clear(pi key = {911382323, 972663749}){ // O(1)
        arr.x = {key.x}; arr.y = {key.y};
    }

    void reset(){ arr.x.pre.clear(); arr.y.pre.clear(); }
    void build(string_view s){ // O(n)
        reset();
        for(unsigned char c : s) push_back(c);
    }
    void build(span<const int> v){ // O(n)
        reset();
        for(int value : v) push_back(value);
    }
    void push_back(int v){ arr.x.push_back(v); arr.y.push_back(v); } // O(1)
    void pop_back(){ arr.x.pop_back(); arr.y.pop_back(); } // O(1)
    int size() const{ return arr.x.size(); } // O(1)
    ll ret(int l, int r) const{ // O(1)
        if(l > r) return 0;
        return ((ll)arr.x.ret(l, r) << 32) + arr.y.ret(l, r);
    }

    bool same(int l1, int r1, int l2, int r2) const{ // O(1)
        if(r1 - l1 != r2 - l2) return false;
        if(l1 > r1) return true;
        return arr.x.ret(l1, r1) == arr.x.ret(l2, r2) && arr.y.ret(l1, r1) == arr.y.ret(l2, r2);
    }

    int lcp(int i, int j) const{ // O(log n)
        int lo = 0, hi = size() - max(i, j);
        if(i == j) return hi;
        while(lo < hi){
            int mid = midpoint(hi, lo);
            if(same(i, i + mid - 1, j, j + mid - 1)) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    }
};

// https://github.com/kss418/template/blob/master/docs/Hash.md#deque-hash
template <int mod1 = 1000000007, int mod2 = 1000000009>
class _deque_hash{ // 0-based index
private:
    template <int mod>
    class _core{
    public:
        using mint = _mint<mod>;
        vector <int> bit, arr, pw, ipw;
        mint key, inv; int n, s, sz;
        _core() : n(0), s(0), sz(0){}
        _core(int n, int key) : key(key){
            assert(mod > 1); assert(key > 0);
            inv = this->key.inv();
            n = 2 * n + 5; s = sz = 0; this->n = n;
            bit.assign(n, 0); arr.assign(n, 0);
            pw.assign(n, 1); ipw.assign(n, 1);
            for(int i = 1;i < n;i++){
                pw[i] = (mint(pw[i - 1]) * this->key).get_value();
                ipw[i] = (mint(ipw[i - 1]) * inv).get_value();
            }
        }

        template <class F>
        void build(int size, const F& value){ // O(n)
            n = max(n, 2 * size + 5); s = 0; sz = size;
            while((int)pw.size() < n){
                pw.push_back((mint(pw.back()) * key).get_value());
                ipw.push_back((mint(ipw.back()) * inv).get_value());
            }
            bit.assign(n, 0); arr.assign(n, 0);
            for(int i = 0;i < size;i++){
                mint now = value(i); arr[i] = now.get_value(); bit[i] = (now * pw[i]).get_value();
            }
            for(int i = 0;i < n;i++){
                int j = i | (i + 1);
                if(j < n) bit[j] = (mint(bit[j]) + bit[i]).get_value();
            }
        }

        void set(int idx, ll v){ // O(log n)
            mint now = v, diff = now - arr[idx];
            arr[idx] = now.get_value(); add(idx, diff * pw[idx]);
        }

        void clear(int idx){ // O(log n)
            mint diff = -mint(arr[idx]);
            arr[idx] = 0; add(idx, diff * pw[idx]);
        }

        void add(int idx, mint v){ // O(log n)
            for(int i = idx;i < n;i = (i | (i + 1))){
                bit[i] = (mint(bit[i]) + v).get_value();
            }
        }
    private:
        mint sum(int idx) const{ // O(log n)
            mint ret = 0;
            for(int i = idx;i >= 0;i = (i & (i + 1)) - 1) ret += bit[i];
            return ret;
        }

        mint range(int l, int r) const{ // O(log n)
            mint ret = sum(r);
            if(l) ret -= sum(l - 1);
            return ret * ipw[l];
        }
    public:
        int size() const{ return sz; } // O(1)
        void push_back(int v){ set((s + sz) % n, v); sz++; } // O(log n)
        void push_front(int v){ s = (s + n - 1) % n; set(s, v); sz++; } // O(log n)
        void pop_back(){ clear((s + sz - 1) % n); sz--; } // O(log n)
        void pop_front(){ clear(s); s = (s + 1) % n; sz--; } // O(log n)

        int ret(int l, int r) const{ // O(log n)
            l = (s + l) % n; r = (s + r) % n;
            if(l <= r) return range(l, r).get_value();
            return (range(l, n - 1) + range(0, r) * pw[n - l]).get_value();
        }
    }; pair <_core<mod1>, _core<mod2>> arr;
public:
    using pi = pair<int, int>;
    _deque_hash(int n = 0, pi key = {911382323, 972663749}){ clear(n, key); }
    void clear(int n, pi key = {911382323, 972663749}){ // O(n)
        arr.x = {n, key.x}; arr.y = {n, key.y};
    }

    void build(string_view s){ // O(capacity)
        auto value = [&](int i){ return (unsigned char)s[i]; };
        arr.x.build(s.size(), value); arr.y.build(s.size(), value);
    }
    void build(span<const int> v){ // O(capacity)
        auto value = [&](int i){ return v[i]; };
        arr.x.build(v.size(), value); arr.y.build(v.size(), value);
    }

    void push_back(int v){ arr.x.push_back(v); arr.y.push_back(v); } // O(log n)
    void push_front(int v){ arr.x.push_front(v); arr.y.push_front(v); } // O(log n)
    void pop_back(){ arr.x.pop_back(); arr.y.pop_back(); } // O(log n)
    void pop_front(){ arr.x.pop_front(); arr.y.pop_front(); } // O(log n)
    int size() const{ return arr.x.size(); } // O(1)
    ll ret(int l, int r) const{ // O(log n)
        if(l > r) return 0;
        return ((ll)arr.x.ret(l, r) << 32) + arr.y.ret(l, r);
    }

    bool same(int l1, int r1, int l2, int r2) const{ // O(log n)
        if(r1 - l1 != r2 - l2) return false;
        if(l1 > r1) return true;
        return arr.x.ret(l1, r1) == arr.x.ret(l2, r2) && arr.y.ret(l1, r1) == arr.y.ret(l2, r2);
    }
};
