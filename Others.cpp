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
    static constexpr pair<ll, ll> ternary(ll l, ll r, const F& f){
        while((i128)r - l > 3){
            ll d = ((i128)r - l) / 3, st = l + d, en = r - d;
            auto a = f(st), b = f(en);
            if(MAX ? a < b : a > b) l = st;
            else r = en;
        }

        ll pos = l, result = f(l);
        while(l < r){
            ll val = f(++l);
            if(MAX ? val > result : val < result) pos = l, result = val;
        }
        return {pos, result};
    }
public:
    template <class F>
    static constexpr ll max(ll l, ll r, const F& f){ return ternary<true>(l, r, f).second; }

    template <class F>
    static constexpr ll min(ll l, ll r, const F& f){ return ternary<false>(l, r, f).second; }

    template <class F>
    static constexpr ll argmax(ll l, ll r, const F& f){ return ternary<true>(l, r, f).first; }

    template <class F>
    static constexpr ll argmin(ll l, ll r, const F& f){ return ternary<false>(l, r, f).first; }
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
        return ternary<true>(l, r, f, iter).second;
    }

    template <class F>
    static constexpr ld min(ld l, ld r, const F& f, int iter = 120){
        return ternary<false>(l, r, f, iter).second;
    }

    template <class F>
    static constexpr ld argmax(ld l, ld r, const F& f, int iter = 120){
        return ternary<true>(l, r, f, iter).first;
    }

    template <class F>
    static constexpr ld argmin(ld l, ld r, const F& f, int iter = 120){
        return ternary<false>(l, r, f, iter).first;
    }
};

// https://github.com/kss418/template/blob/master/docs/Others.md#longest-common-subsequence
class _lcs{
private:
    string a, b;
    vector <vector<int>> dp;
    int n, m;
public:
    _lcs() : _lcs("", ""){}
    _lcs(const string& a, const string& b){ build(a, b); }

    void build(const string& s, const string& t){
        a = s; b = t;
        n = a.size(); m = b.size(); dp.assign(n + 1, vector<int>(m + 1, 0));
        for(int i = 0;i < n;i++){
            for(int j = 0;j < m;j++){
                if(a[i] == b[j]){
                    dp[i + 1][j + 1] = dp[i][j] + 1;
                }
                else{
                    dp[i + 1][j + 1] = max(dp[i][j + 1], dp[i + 1][j]);
                }
            }
        }
    }

    int ret() const{ return dp[n][m]; } // lcs 길이 반환

    string track() const{ // lcs string 반환
        string ret; int cy = n, cx = m;
        while(cy && cx){
            if(a[cy - 1] == b[cx - 1]){
                ret.push_back(a[cy - 1]); cy--; cx--;
            }
            else if(dp[cy - 1][cx] > dp[cy][cx - 1]) cy--;
            else cx--;
        }
        reverse(ret.begin(), ret.end());
        return ret;
    }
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
    static void push_front(int idx, const node& v, ret& cur){}
    static void push_back(int idx, const node& v, ret& cur){
        push_front(idx, v, cur);
    }
    static void pop_front(int idx, const node& v, ret& cur){}
    static void pop_back(int idx, const node& v, ret& cur){
        pop_front(idx, v, cur);
    }
};

// https://github.com/kss418/template/blob/master/docs/Others.md#mos-algorithm
template <class policy = mos_policy>
class _mos{
    bool base;
public:
    using node = typename policy::node;
    using ret  = typename policy::ret;
private:
    int n, b, cl = 0, cr = -1; ret cur = id();
    static void push_front(int idx, const node& v, ret& cur){ policy::push_front(idx, v, cur); }
    static void push_back(int idx, const node& v, ret& cur){ policy::push_back(idx, v, cur); }
    static void pop_front(int idx, const node& v, ret& cur){ policy::pop_front(idx, v, cur); }
    static void pop_back(int idx, const node& v, ret& cur){ policy::pop_back(idx, v, cur); }
    static node leaf(){ return policy::leaf(); }
    static ret id(){ return policy::id(); }
    class query{
    public:
        int l, r, idx;
    };

    class cmp{
    public:
        int b;
        bool operator()(const query& a, const query& c) const {
            int ab = a.l / b, cb = c.l / b;
            if(ab != cb) return ab < cb;
            if(ab & 1) return a.r > c.r;
            return a.r < c.r;
        }
    };
    void apply(int nl, int nr){
        while(cl > nl){ --cl; push_front(cl, arr[cl], cur); }
        while(cr < nr){ ++cr; push_back(cr, arr[cr], cur); }
        while(cl < nl){ pop_front(cl, arr[cl], cur); ++cl; }
        while(cr > nr){ pop_back(cr, arr[cr], cur); --cr; }
    }
public:
    vector <ret> result; vector <node> arr; vector <query> vq;
    _mos(int n = 0, int b = 0, bool base = 1){ clear(n, b, base); } // O(n)
    void clear(int n, int b = 0, bool base = 1){ // O(n)
        this->n = n; this->base = base; this->b = b;
        if(!b) this->b = sqrt(n + 1); vq.clear();
        arr.assign(n + 1, leaf()); result.clear();
        cl = base; cr = base - 1; cur = id();
    }

    const vector<ret>& get_result() const{ return result; } // O(1)
    void add(int l, int r){ vq.push_back({l, r, (int)vq.size()}); } // O(1)
    void set(int idx, const node& v){ if(idx >= base && idx <= n) arr[idx] = v; } // O(1)
    void build(){ // O(q log q + (n^2 / b + qb) * update)
        cl = base; cr = base - 1; cur = id();
        if (vq.empty()) { result.clear(); return; } 
        sort(all(vq), cmp{b}); result.assign(vq.size(), id());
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
    struct line{
        ll a, b; line(){}
        line(ll a, ll b) : a(a), b(b){}
        ll f(ll x) const{ return (ll)((i128)a * x + b); }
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

    bool better(const line& a, const line& b, ll x) const{
        i128 y1 = (i128)a.a * x + a.b, y2 = (i128)b.a * x + b.b;
        return is_min ? y1 <= y2 : y1 >= y2;
    }

    bool better_same(const line& a, const line& b) const{
        return is_min ? a.b <= b.b : a.b >= b.b;
    }
public:
    _cht(bool is_min = 1){ clear(is_min); }
    void clear(bool is_min = 1){ this->is_min = is_min; v.clear(); idx = 0; }

    // 기울기 a: 최소 모드에서는 비증가, 최대 모드에서는 비감소 순서
    void add(line cur){ // O(1) amortized
        if(!v.empty() && v.back().a == cur.a){
            if(!better_same(cur, v.back())) return;
            v.pop_back();
        }
        while(v.size() >= 2 && chk(v[v.size() - 2], v.back(), cur)) v.pop_back();
        v.push_back(cur);
        if(idx >= (int)v.size()) idx = (int)v.size() - 1;
    }

    // x는 비감소 순서
    line query_monotone(ll x){ // O(1) amortized
        if(v.empty()) return id_line();
        while(idx + 1 < (int)v.size() && better(v[idx + 1], v[idx], x)) idx++;
        return v[idx];
    }

    line query(ll x) const{ // O(log n)
        if(v.empty()) return id_line();
        int lo = 0, hi = (int)v.size() - 1;
        while(lo < hi){
            int mid = midpoint(lo, hi);
            if(better(v[mid + 1], v[mid], x)) lo = mid + 1;
            else hi = mid;
        }
        return v[lo];
    }

    ll value(ll x) const{ return query(x).f(x); } // O(log n)
    ll value_monotone(ll x){ return query_monotone(x).f(x); } // O(1) amortized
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
    void build(bool first = 1){ // O(log(w + 1) * (reset + w * apply + q * check + w + q))
        result.assign(q.size(), first ? hi + 1 : lo - 1);
        if(q.empty() || lo > hi) return;
        ll w = hi - lo + 1;
        vector<ll> l(q.size(), 0), r(q.size(), w - 1);
        vector<int> head(w), nxt(q.size());
        while(1){
            fill(all(head), -1);
            bool pending = 0;
            for(int i = (int)q.size() - 1;i >= 0;i--){
                if(l[i] > r[i]) continue;
                ll mid = midpoint(l[i], r[i]);
                nxt[i] = head[mid]; head[mid] = i; pending = 1;
            }
            if(!pending) break;
            policy::reset();
            for(ll mid = 0; mid < w; mid++){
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

// https://github.com/kss418/template/blob/master/docs/Others.md#gauss-jordan-elimination
template <signed_integral T = i128>
class _gauss{
public:
    using F = _frac<T>;
    enum class state{ inconsistent, unique, multiple };
    class result{
    private:
        friend class _gauss;
        state status;
        vector <F> value; int rk;
        vector <vector<F>> basis;
    public:
        bool inconsistent() const{ return status == state::inconsistent; } // O(1)
        bool unique() const{ return status == state::unique; } // O(1)
        bool multiple() const{ return status == state::multiple; } // O(1)
        const vector <F>& get_value() const{ return value; } // O(1)
        const vector <vector<F>>& get_basis() const{ return basis; } // O(1)
        int rank() const{ return rk; } // O(1)
        int free_count() const{ return (int)value.size() - rk; } // O(1)
    };
private:
    int m; result ans{};
    vector <vector<F>> arr;
public:
    _gauss(int n = 0, int m = 0){ clear(n, m); }
    void clear(int n, int m){
        this->m = m; ans = {};
        arr.assign(n, vector<F>(m + 1));
    }

    void make(span<const span<const F>> v){
        m = v.empty() ? 0 : (int)v.front().size() - 1;
        arr.clear(); ans = {};
        arr.reserve(v.size());
        for(auto row : v){
            arr.emplace_back(all(row));
        }
    }

    void set_a(int cy, int cx, const F& v){ arr[cy][cx] = v; } // O(1)
    void set_b(int cy, const F& v){ arr[cy][m] = v; } // O(1)

    void build(bool with_basis = 0){ // O(n * m * min(n, m) + m * free_count) with basis
        auto tmp = arr;
        int n = tmp.size(), cy = 0;
        vector <int> pos(m, -1);

        for(int cx = 0;cx < m && cy < n;cx++){
            int p = cy;
            while(p < n && !tmp[p][cx].num()) p++;
            if(p == n) continue;

            swap(tmp[p], tmp[cy]);
            F pivot = tmp[cy][cx];
            for(int j = cx;j <= m;j++) tmp[cy][j] /= pivot;

            for(int i = 0;i < n;i++){
                if(i == cy || !tmp[i][cx].num()) continue;
                F v = tmp[i][cx];
                for(int j = cx;j <= m;j++) tmp[i][j] -= v * tmp[cy][j];
            }
            pos[cx] = cy++;
        }

        ans = {}; ans.rk = cy; ans.value.resize(m);
        ans.status = cy == m ? state::unique : state::multiple;
        for(int i = cy;i < n;i++){
            if(!tmp[i][m].num()) continue;
            ans.status = state::inconsistent; break;
        }
        if(!ans.inconsistent()){
            for(int i = 0;i < m;i++) if(pos[i] != -1) ans.value[i] = tmp[pos[i]][m];
        }
        if(!with_basis) return;
        ans.basis.reserve(ans.free_count());
        for(int j = 0;j < m;j++){
            if(pos[j] != -1) continue;
            auto& v = ans.basis.emplace_back(m);
            v[j] = 1;
            for(int i = 0;i < m;i++) if(pos[i] != -1) v[i] = -tmp[pos[i]][j];
        }
    }

    const result& ret() const{ return ans; } // O(1)
};
