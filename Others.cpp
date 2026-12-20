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

//Binary Search
// https://github.com/kss418/template/blob/master/docs/Others.md#binary-search
class _bs{
private:
    template <bool R, class F>
    static constexpr ll bisect(ll l, ll r, const F& f){
        if(l > r) return l;
        ll ok = R ? l : r, bound = R ? r : l;
        while(ok != bound){
            ll mid = midpoint(bound, ok);
            if(f(mid)) ok = mid;
            else bound = mid + (R ? -1 : 1);
        }
        return ok;
    }
public:
    template <class F>
    static constexpr ll max_right(ll l, ll r, const F& f){ return bisect<true>(l, r, f); }

    template <class F>
    static constexpr ll min_left(ll l, ll r, const F& f){ return bisect<false>(l, r, f); }
};

// https://github.com/kss418/template/blob/master/docs/Others.md#real-binary-search
class _fbs{
private:
    template <bool R, class F>
    static constexpr ld bisect(ld l, ld r, const F& f, int iter){
        for(int i = 0;i < iter;i++){
            ld mid = midpoint(l, r);
            if(bool(f(mid)) == R) l = mid;
            else r = mid;
        }
        return l;
    }
public:
    template <class F>
    static constexpr ld max_right(ld l, ld r, const F& f, int iter = 80){
        return bisect<true>(l, r, f, iter);
    }

    template <class F>
    static constexpr ld min_left(ld l, ld r, const F& f, int iter = 80){
        return bisect<false>(l, r, f, iter);
    }
};

//Ternary Search
// https://github.com/kss418/template/blob/master/docs/Others.md#ternary-search
class _ts{
private:
    template <bool MAX, class F>
    static constexpr auto ternary(ll l, ll r, const F& f){
        while((i128)r - l > 3){
            ll d = ((i128)r - l) / 3, st = l + d, en = r - d;
            auto a = f(st), b = f(en);
            if(MAX ? a < b : a > b) l = st;
            else r = en;
        }

        ll pos = l; auto result = f(l);
        while(l < r){
            auto val = f(++l);
            if(MAX ? val > result : val < result) pos = l, result = val;
        }
        return pair{pos, result};
    }
public:
    template <class F>
    static constexpr auto max(ll l, ll r, const F& f){ return ternary<true>(l, r, f).y; }

    template <class F>
    static constexpr auto min(ll l, ll r, const F& f){ return ternary<false>(l, r, f).y; }

    template <class F>
    static constexpr ll argmax(ll l, ll r, const F& f){ return ternary<true>(l, r, f).x; }

    template <class F>
    static constexpr ll argmin(ll l, ll r, const F& f){ return ternary<false>(l, r, f).x; }
};

// https://github.com/kss418/template/blob/master/docs/Others.md#real-ternary-search
class _fts{
private:
    template <bool MAX, class F>
    static constexpr pair<ld, ld> ternary(ld l, ld r, const F& f, int iter){
        for(int i = 0;i < iter;i++){
            ld st = std::lerp(l, r, 1.L / 3), en = std::lerp(r, l, 1.L / 3);
            auto a = f(st), b = f(en);
            if(MAX ? a < b : a > b) l = st;
            else r = en;
        }
        ld a = f(l), b = f(r);
        if(MAX ? a < b : a > b) return {r, b};
        return {l, a};
    }
public:
    template <class F>
    static constexpr ld max(ld l, ld r, const F& f, int iter = 120){
        return ternary<true>(l, r, f, iter).y;
    }

    template <class F>
    static constexpr ld min(ld l, ld r, const F& f, int iter = 120){
        return ternary<false>(l, r, f, iter).y;
    }

    template <class F>
    static constexpr ld argmax(ld l, ld r, const F& f, int iter = 120){
        return ternary<true>(l, r, f, iter).x;
    }

    template <class F>
    static constexpr ld argmin(ld l, ld r, const F& f, int iter = 120){
        return ternary<false>(l, r, f, iter).x;
    }
};

// https://github.com/kss418/template/blob/master/docs/Others.md#longest-common-subsequence
class _lcs{
private:
    string result;
public:
    _lcs() = default;
    _lcs(const string& a, const string& b){ build(a, b); }

    static int length(string_view a, string_view b){ // O(nm)
        if(a.size() < b.size()) swap(a, b);
        if(b.empty()) return 0;
        vector<int> dp(b.size() + 1);
        for(char c : a){
            int pre = 0;
            for(int j = 1;j <= (int)b.size();j++){
                int tmp = dp[j];
                dp[j] = c == b[j - 1] ? pre + 1 : max(dp[j], dp[j - 1]);
                pre = tmp;
            }
        }
        return dp.back();
    }

    void build(const string& a, const string& b){ // O(nm)
        int n = a.size(), m = b.size();
        if(!n || !m){ string().swap(result); return; }
        vector<vector<int>> dp(n + 1, vector<int>(m + 1));
        for(int i = 0;i < n;i++){
            for(int j = 0;j < m;j++){
                dp[i + 1][j + 1] = a[i] == b[j] ? dp[i][j] + 1 : max(dp[i][j + 1], dp[i + 1][j]);
            }
        }

        string ret(dp[n][m], ' ');
        int k = ret.size();
        while(k){
            if(a[n - 1] == b[m - 1]){
                ret[--k] = a[n - 1]; n--; m--;
            }
            else if(dp[n - 1][m] > dp[n][m - 1]) n--;
            else m--;
        }
        result.swap(ret);
    }

    int ret() const{ return (int)result.size(); } // O(1)
    const string& track() const{ return result; } // O(1)
};

//MO's
class mos_policy{
public:
    struct node{
        ll v;
        node(ll v) : v(v){}
    };
    struct ret{
        ll v;
        ret(ll v) : v(v){}
    };
    static node leaf(){ return {0}; }
    static ret id(){ return {0}; }
    static void push_front(int idx, const node& v, ret& cur){ cur.v += v.v; }
    static void push_back(int idx, const node& v, ret& cur){
        push_front(idx, v, cur);
    }
    static void pop_front(int idx, const node& v, ret& cur){ cur.v -= v.v; }
    static void pop_back(int idx, const node& v, ret& cur){
        pop_front(idx, v, cur);
    }
};

// https://github.com/kss418/template/blob/master/docs/Others.md#mos-algorithm
template <class policy = mos_policy>
class _mos{
public:
    using node = typename policy::node;
    using ret  = typename policy::ret;
private:
    class query{
    public:
        int l, r, idx;
    };
    bool base;
    int n, b;
    vector <ret> result;
    vector <node> arr;
    vector <query> vq;
public:
    _mos(int n = 0, int b = 0, bool base = 1){ clear(n, b, base); } // O(n)
    void clear(int n, int b = 0, bool base = 1){ // O(n)
        this->n = n; this->base = base; this->b = b ? b : (int)sqrt(n + 1);
        vq.clear(); result.clear(); arr.assign(n + 1, policy::leaf());
    }

    const vector<ret>& get_result() const{ return result; } // O(1)
    decltype(auto) get_result(int id) const{ return result[id]; } // O(1)
    int add(int l, int r){ // O(1) amortized
        int id = vq.size();
        vq.push_back({l, r, id});
        return id;
    }

    void set(int idx, const node& v){ if(idx >= base && idx <= n) arr[idx] = v; } // O(1)
    void build(){ // O(q log q + (n^2 / b + qb) * update)
        int cl = base, cr = base - 1;
        ret cur = policy::id();
        auto apply = [&](int nl, int nr){
            while(cl > nl){ --cl; policy::push_front(cl, arr[cl], cur); }
            while(cr < nr){ ++cr; policy::push_back(cr, arr[cr], cur); }
            while(cl < nl){ policy::pop_front(cl, arr[cl], cur); ++cl; }
            while(cr > nr){ policy::pop_back(cr, arr[cr], cur); --cr; }
        };

        sort(all(vq), [this](const query& a, const query& c){
            int l = a.l / b, r = c.l / b;
            if(l != r) return l < r;
            return l & 1 ? a.r > c.r : a.r < c.r;
        });

        result.assign(vq.size(), cur);
        for(const auto& cq : vq){
            apply(cq.l, cq.r);
            result[cq.idx] = cur;
        }
        apply(cl, cl - 1);
    }
};

// https://github.com/kss418/template/blob/master/docs/Others.md#convex-hull-trick
class _cht{
public:
    class line{
    private:
        friend class _cht;
        template <class T>
        auto eval(const T& x) const{
            if constexpr(integral<T>) return (i128)a * (i128)x + b;
            else if constexpr(floating_point<T>) return (ld)a * (ld)x + b;
            else return (i128)a * x.num() + (i128)b * x.den();
        }
    public:
        ll a, b; line(){}
        line(ll a, ll b) : a(a), b(b){}
        line(pll p) : line(p.x, p.y){}

        ll f(integral auto x) const{ return (ll)eval(x); }
        ld f(floating_point auto x) const{ return eval(x); }

        template <template<class> class F, class U>
        F<i128> f(const F<U>& x) const{ return {eval(x), x.den()}; }
    };
private:
    bool is_min = 1; int idx = 0;
    vector<line> v;
    line id_line() const{ return is_min ? line(0, INF) : line(0, MINF); }
    bool chk(const line& a, const line& b, const line& c) const{
        i128 x1 = ((i128)a.b - b.b) * ((i128)c.a - b.a);
        i128 x2 = ((i128)b.b - c.b) * ((i128)b.a - a.a);
        return x1 >= x2;
    }

    template <class T>
    bool better(const line& a, const line& b, const T& x) const{
        auto y1 = a.eval(x), y2 = b.eval(x);
        return is_min ? y1 <= y2 : y1 >= y2;
    }
public:
    _cht(bool is_min = 1){ clear(is_min); }
    void clear(bool is_min = 1){ this->is_min = is_min; v.clear(); idx = 0; }

    // 기울기 a: 최소 모드에서는 비증가, 최대 모드에서는 비감소 순서
    void add(line cur){ // O(1) amortized
        if(!v.empty() && v.back().a == cur.a){
            if(!better(cur, v.back(), 0)) return;
            v.pop_back();
        }
        while(v.size() >= 2 && chk(v[v.size() - 2], v.back(), cur)) v.pop_back();
        v.push_back(cur);
        if(idx >= (int)v.size()) idx = (int)v.size() - 1;
    }

    // x는 비감소 순서
    template <class T>
    line query_monotone(const T& x){ // O(1) amortized
        if(v.empty()) return id_line();
        while(idx + 1 < (int)v.size() && better(v[idx + 1], v[idx], x)) idx++;
        return v[idx];
    }

    template <class T>
    line query(const T& x) const{ // O(log n)
        if(v.empty()) return id_line();
        int lo = 0, hi = (int)v.size() - 1;
        while(lo < hi){
            int mid = midpoint(lo, hi);
            if(better(v[mid + 1], v[mid], x)) lo = mid + 1;
            else hi = mid;
        }
        return v[lo];
    }

    template <class T>
    auto value(const T& x) const{ return query(x).f(x); } // O(log n)

    template <class T>
    auto value_monotone(const T& x){ return query_monotone(x).f(x); } // O(1) amortized
};

class pbs_policy{
public:
    class query{
    public:
        ll v;
        query(ll v) : v(v){}
    };
    static void reset(){}
    static void apply(ll t){}
    static bool check(const query& q){ return 0; }
};

// https://github.com/kss418/template/blob/master/docs/Others.md#parallel-binary-search
template<class policy = pbs_policy>
class _pbs{
public:
    using query = typename policy::query;
private:
    ll lo, hi;
    vector<query> q;
    vector<ll> result;
public:
    _pbs(ll lo = 0, ll hi = -1){ clear(lo, hi); } // O(1)
    void clear(ll lo = 0, ll hi = -1){ // O(q)
        this->lo = lo; this->hi = hi;
        q.clear(); result.clear();
    }

    int add(query a){ // O(1) amortized
        int id = q.size(); q.push_back(move(a));
        return id;
    }

    const vector<ll>& get_result() const{ return result; } // O(1)
    ll get_result(int id) const{ return result[id]; } // O(1)
    void build(bool first = 1){ // O(log(w + 1) * (reset + w * apply + q * check + w + q))
        result.assign(q.size(), first ? hi + 1 : lo - 1);
        if(q.empty() || lo > hi) return;
        ll w = hi - lo + 1;
        vector<ll> l(q.size(), 0), r(q.size(), w - 1);
        vector<int> head(w), nxt(q.size());
        while(1){
            fill(all(head), -1);
            ll last = -1;
            for(int i = (int)q.size() - 1;i >= 0;i--){
                if(l[i] > r[i]) continue;
                ll mid = midpoint(l[i], r[i]);
                nxt[i] = head[mid]; head[mid] = i; last = max(last, mid);
            }
            if(last == -1) break;
            policy::reset();
            for(ll mid = 0;mid <= last;mid++){
                ll t = lo + mid; policy::apply(t);
                for(int id = head[mid];id != -1;id = nxt[id]){
                    bool ok = policy::check(q[id]);
                    if(ok) result[id] = t;
                    if(ok == first) r[id] = mid - 1;
                    else l[id] = mid + 1;
                }
            }
        }
    }
};
