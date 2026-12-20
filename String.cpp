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

//KMP
template <class T>
class kmp_policy{
public:
    static void build(span<const T>){}
    static bool build_chk(span<const T> pat, int cur, int state){
        return pat[cur] == pat[state];
    }
    static bool match_chk(span<const T> pat, span<const T> text, int idx, int state){
        return text[idx] == pat[state];
    }
};

// https://github.com/kss418/template/blob/master/docs/String.md#kmp
template <class T = ll, class policy = kmp_policy<T>>
class _kmp{ // 0-based index
private:
    int m;
    vector <T> pat; vector <int> arr; policy cmp;
    template <class F>
    int advance(int state, const F& check) const{
        while(!check(state)){
            if(!state) return 0;
            state = arr[state - 1];
        }
        return state + 1;
    }

    void build(){
        m = (int)pat.size(); cmp.build(span<const T>(pat));
        arr.assign(m, 0);
        for(int cur = 1;cur < m;cur++){
            arr[cur] = advance(arr[cur - 1], [&](int state){
                return as_const(cmp).build_chk(span<const T>(pat), cur, state);
            });
        }
    }

    static vector <T> tf(const string& s){
        vector <T> ret; ret.reserve(s.size());
        for(unsigned char c : s) ret.push_back(T(c));
        return ret;
    }
public:
    _kmp() : m(0){}
    _kmp(const string& s){ build(s); }
    _kmp(span<const T> v){ build(v); }
    void clear(){ pat.clear(); arr.clear(); m = 0; cmp.build(span<const T>(pat)); }
    void build(const string& s){ pat = tf(s); build(); }
    void build(span<const T> v){ pat.assign(all(v)); build(); }

    const vector<int>& fail() const{ return arr; } // O(1)
    int period() const{ return m ? m - arr.back() : 0; } // O(1)
    int repeat() const{ // O(1)
        if(!m) return 0;
        int p = period();
        return m % p ? 1 : m / p;
    }

    vector<int> count_each() const{ // O(m)
        vector<int> ret(m + 1, 1); ret[0] = 0;
        for(int i = m;i > 0;i--) if(arr[i - 1]) ret[arr[i - 1]] += ret[i];
        return ret;
    }

    template <class F>
    void it_match(const string& s, const F& f) const{ it_match(tf(s), f); } // O(|s| + m) checks
    template <class F>
    void it_match(span<const T> v, const F& f) const{ // O(|v| + m) checks
        int n = (int)v.size();
        if(!m) return; int state = 0;
        for(int i = 0;i < n;i++){
            state = go(state, v, i);
            if(state == m) f(i - m + 1);
        }
    }

    int go(int state, span<const T> v, int idx) const{ // O(m) checks, amortized O(1) checks
        if(!m) return 0;
        if(state == m) state = arr[m - 1];
        return advance(state, [&](int cur){
            return cmp.match_chk(span<const T>(pat), v, idx, cur);
        });
    }

    template <class F>
    void it_border(const F& f) const{ // O(m)
        if(!m) return;
        for(int x = arr[m - 1];x > 0;x = arr[x - 1]) f(x);
    }
};

//SUFFIX-ARRAY
// https://github.com/kss418/template/blob/master/docs/String.md#suffix-array
template <class T = ll>
class _sa{
private:
    vector <int> sa, pos, lcp;
    int start = 0, len = 0; ll distinct = 0;
    void build_sa(const auto& arr){
        int n = arr.size();
        vector <int> tmp(n), cnt, tmp_sa(n);
        auto counting_sort = [&](int sz, const auto& f){
            cnt.assign(sz, 0);
            for(int i : sa) cnt[f(i)]++;
            for(int i = 1;i < sz;i++) cnt[i] += cnt[i - 1];
            for(int i = n - 1;i >= 0;i--) tmp_sa[--cnt[f(sa[i])]] = sa[i];
            sa.swap(tmp_sa);
        };

        sa.resize(n); pos.resize(n);
        iota(all(sa), 0);
        sort(all(sa), [&](int a, int b){ return arr[a] < arr[b]; });
        int r = 0; pos[sa[0]] = 0;
        for(int i = 1;i < n;i++){
            if(arr[sa[i]] != arr[sa[i - 1]]) r++;
            pos[sa[i]] = r;
        }
        for(int d = 1; ;d <<= 1){
            int sz = r + 1;
            counting_sort(sz + 1, [&](int i){ return i + d < n ? pos[i + d] + 1 : 0; });
            counting_sort(sz + 1, [&](int i){ return pos[i] + 1; });
            tmp[sa[0]] = 0; int nr = 0;
            for(int i = 1;i < n;i++){
                int pre = sa[i - 1], cur = sa[i];
                int p1 = pos[pre], c1 = pos[cur];
                int p2 = pre + d < n ? pos[pre + d] : -1;
                int c2 = cur + d < n ? pos[cur + d] : -1;
                if(p1 != c1 || p2 != c2) nr++; tmp[cur] = nr;
            }
            pos.swap(tmp); r = nr;
            if(r == n - 1) break;
        }
    }

    void build_internal(const auto& arr){
        clear();
        int n = arr.size();
        if(!n) return;
        build_sa(arr);
        lcp.assign(n, 0);
        distinct = (ll)n * (n + 1) / 2;
        int k = 0;
        for(int cur = 0;cur < n;cur++){
            k = max(k - 1, 0);
            if(pos[cur] == n - 1) continue;
            int nxt = sa[pos[cur] + 1];
            while(cur + k < n && nxt + k < n && arr[cur + k] == arr[nxt + k]) k++;
            lcp[pos[cur]] = k; distinct -= k;
            if(k > len) len = k, start = min(cur, nxt);
            else if(k == len) start = min(start, nxt);
        }
    }
public:
    _sa() = default;
    _sa(const string& s){ build(s); } // O(n log n)
    _sa(span<const T> v){ build(v); } // O(n log n)
    void clear(){
        sa.clear(); pos.clear(); lcp.clear();
        start = len = 0; distinct = 0;
    }

    void build(const string& s){ // O(n log n)
        build_internal(s | views::transform([](unsigned char c){ return T(c); }));
    }
    void build(span<const T> v){ build_internal(v); } // O(n log n)

    ll distinct_count() const{ return distinct; } // O(1)
    int max_len() const{ return len; } // O(1)
    pair<int, int> longest() const{ return {start, start + len - 1}; } // O(1)
    const vector<int>& get_sa() const{ return sa; } // O(1)
    const vector<int>& get_pos() const{ return pos; } // O(1)
    const vector<int>& get_lcp() const{ return lcp; } // O(1)
}; 

//MANACHER
// https://github.com/kss418/template/blob/master/docs/String.md#manacher
template <class T = ll>
class _mnc{ // 0-based index
private:
    vector <int> rad;
    int m = 0, start = 0; ll even = 0, odd = 0;
    void build_internal(const auto& arr){ // O(n)
        int n = arr.size(); rad.assign(2 * n + 1, 0);
        even = odd = m = start = 0;
        int l = 0, r = -1;
        for(int i = 0;i < n;i++){
            int k = 1;
            if(i <= r) k = min(rad[2 * (l + r - i) + 1] / 2 + 1, r - i + 1);
            while(i - k >= 0 && i + k < n && arr[i - k] == arr[i + k]) k++;
            rad[2 * i + 1] = 2 * k - 1; odd += k;
            if(2 * k - 1 > m) m = 2 * k - 1, start = i - k + 1;
            if(i + k - 1 > r){ l = i - k + 1; r = i + k - 1; }
        }
        l = 0; r = -1;
        for(int i = 0;i < n;i++){
            int k = 0;
            if(i <= r) k = min(rad[2 * (l + r - i + 1)] / 2, r - i + 1);
            while(i - k - 1 >= 0 && i + k < n && arr[i - k - 1] == arr[i + k]) k++;
            rad[2 * i] = 2 * k; even += k;
            if(2 * k > m) m = 2 * k, start = i - k;
            if(i + k - 1 > r){ l = i - k; r = i + k - 1; }
        }
    }
public:
    _mnc(){} // O(1)
    _mnc(const string& s){ build(s); } // O(n)
    _mnc(span<const T> v){ build(v); } // O(n)
    void clear(){ rad.clear(); even = odd = m = start = 0; }
    void build(const string& s){ // O(n)
        build_internal(s | views::transform([](unsigned char c){ return T(c); }));
    }
    void build(span<const T> v){ build_internal(v); } // O(n)

    const vector<int>& get_rad() const{ return rad; } // O(1)
    ll cnt() const{ return odd + even; } // O(1)
    ll cnt_odd() const{ return odd; } // O(1)
    ll cnt_even() const{ return even; } // O(1)
    int max_len() const{ return m; } // O(1)
    pair<int, int> longest() const{ return {start, start + m - 1}; } // O(1)
    bool is_pal(int l, int r) const{ // O(1)
        int m = l + r + 1;
        return rad[m] >= r - l + 1;
    }

    pair<int, int> range_odd(int idx) const{ // O(1)
        int r = rad[2 * idx + 1] / 2;
        return { idx - r, idx + r };
    }

    pair<int, int> range_even(int idx) const{ // O(1)
        int r = rad[2 * idx] / 2;
        return { idx - r, idx + r - 1 };
    }
};

//z
// https://github.com/kss418/template/blob/master/docs/String.md#z-algorithm
template <class T = ll>
class _z{ // 0-based index
private:
    vector<int> z;
    void build_internal(const auto& arr){
        int n = (int)arr.size(); z.assign(n, 0);
        if(!n) return;
        z[0] = n; int l = 0, r = 0;
        for(int i = 1; i < n; i++){
            if(i <= r) z[i] = min(r - i + 1, z[i - l]);
            while(i + z[i] < n && arr[z[i]] == arr[i + z[i]]) z[i]++;
            if(i + z[i] - 1 > r){ l = i; r = i + z[i] - 1; }
        }
    }
public:
    _z() = default;
    _z(const string& s){ build(s); } // O(n)
    _z(span<const T> v){ build(v); } // O(n)
    void clear(){ z.clear(); }
    void build(const string& s){ // O(n)
        build_internal(s | views::transform([](unsigned char c){ return T(c); }));
    }
    void build(span<const T> v){ build_internal(v); } // O(n)
    const vector<int>& result() const{ return z; } // O(1)
};
