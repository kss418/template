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

//CCW
// https://github.com/kss418/template/blob/master/docs/Geometry.md#ccw
namespace _ccw{
    inline i128 cross(pll v1, pll v2, pll v3){ // O(1)
        i128 num = ((i128)v2.x - v1.x) * ((i128)v3.y - v1.y);
        num -= ((i128)v3.x - v1.x) * ((i128)v2.y - v1.y);
        return num;
    }

    inline i128 cross(ll x1, ll y1, ll x2, ll y2, ll x3, ll y3){ // O(1)
        return cross({x1, y1}, {x2, y2}, {x3, y3});
    }

    inline int ret(pll v1, pll v2, pll v3){ // O(1)
        i128 num = cross(v1, v2, v3);
        return (num > 0) - (num < 0);
    }

    inline int ret(ll x1, ll y1, ll x2, ll y2, ll x3, ll y3){ // O(1)
        return ret({x1, y1}, {x2, y2}, {x3, y3});
    }
}

//ANGLE SORT
// https://github.com/kss418/template/blob/master/docs/Geometry.md#angle_sort
namespace _angle_sort{
    using i128 = __int128_t;
    template <class T>
    concept coordinate = integral<remove_cvref_t<T>> || requires(const T& v){
        { v.num() } -> signed_integral;
        { v.den() } -> signed_integral;
    };

    template <class T>
    concept point = requires(const T& p){
        { p.x } -> coordinate;
        { p.y } -> coordinate;
    } || requires(const T& p){
        { p.get_x() } -> coordinate;
        { p.get_y() } -> coordinate;
    };

    template <point P>
    inline auto coords(const P& p){
        auto cast = [](auto v){
            if constexpr(integral<decltype(v)>) return (i128)v;
            else return v;
        };
        if constexpr(requires{ p.get_x(); p.get_y(); }) return pair{cast(p.get_x()), cast(p.get_y())};
        else return pair{cast(p.x), cast(p.y)};
    }

    template <point C>
    inline auto cmp(const C& center, bool is_clock = false){
        auto [cx, cy] = coords(center);
        return [=]<point A = pll, point B = pll>(const A& a, const B& b){
            auto [x1, y1] = coords(a);
            auto [x2, y2] = coords(b);
            auto ax = x1 - cx, ay = y1 - cy;
            auto bx = x2 - cx, by = y2 - cy;
            auto half = [=](const auto& x, const auto& y){
                if(x == 0 && y == 0) return -1;
                return ((is_clock ? y < 0 : y > 0) || (y == 0 && x > 0)) ? 0 : 1;
            };
            int ha = half(ax, ay), hb = half(bx, by);
            if(ha != hb) return ha < hb;
            auto cross = ax * by - ay * bx;
            if(cross != 0) return is_clock ? cross < 0 : cross > 0;
            if(ax != bx) return ax < 0 ? ax > bx : ax < bx;
            return ay < 0 ? ay > by : ay < by;
        };
    }

    inline auto cmp(ll cx = 0, ll cy = 0, bool is_clock = false){
        return cmp(pll{cx, cy}, is_clock);
    }

    template <ranges::contiguous_range R, class... Args>
    requires requires(R& arr, const Args&... args){ ranges::sort(arr, cmp(args...)); }
    inline void sort(R&& arr, const Args&... args){ // O(n log n)
        ranges::sort(arr, cmp(args...));
    }

    template <point A = pll, point B = pll, point C>
    inline bool is_same(const A& a, const B& b, const C& center){
        auto [cx, cy] = coords(center);
        auto [x1, y1] = coords(a);
        auto [x2, y2] = coords(b);
        auto ax = x1 - cx, ay = y1 - cy;
        auto bx = x2 - cx, by = y2 - cy;
        return ax * by - ay * bx == 0 && ax * bx + ay * by > 0;
    }

    template <point A = pll, point B = pll>
    inline bool is_same(const A& a, const B& b, ll cx = 0, ll cy = 0){
        return is_same(a, b, pll{cx, cy});
    }
}

//LINE INTERSECTION
// https://github.com/kss418/template/blob/master/docs/Geometry.md#li
namespace _li{
    enum class kind{ none = 0, touch = 1, cross = 2, overlap = 3 };
    struct result{
        kind type = kind::none;
        bool intersects() const{ return type != kind::none; }
        bool touches() const{ return type == kind::touch; }
        bool proper() const{ return type == kind::cross; }
        bool overlaps() const{ return type == kind::overlap; }
    };

    inline int ccw(const pll& v1, const pll& v2, const pll& v3){ return _ccw::ret(v1, v2, v3); } // O(1)

    // 점이 선분 위에 있는지 판정 (끝점과 점 선분 포함)
    inline bool on_segment(pll a, pll b, pll p){ // O(1)
        return !ccw(a, b, p) && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x)
            && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
    }
    inline bool on_segment(pair<pll, pll> a, pll p){ return on_segment(a.x, a.y, p); } // O(1)

    inline result intersect(pll av1, pll av2, pll bv1, pll bv2){ // O(1)
        int a1 = ccw(av1, av2, bv1), a2 = ccw(av1, av2, bv2);
        int b1 = ccw(bv1, bv2, av1), b2 = ccw(bv1, bv2, av2);
        if(!a1 && !a2 && !b1 && !b2){
            auto [l1, r1] = minmax(av1, av2);
            auto [l2, r2] = minmax(bv1, bv2);
            pll l = max(l1, l2), r = min(r1, r2);
            if(l > r) return {kind::none};
            return {l == r ? kind::touch : kind::overlap};
        }

        int ac = a1 * a2, bc = b1 * b2;
        if(ac > 0 || bc > 0) return {kind::none};
        return {ac < 0 && bc < 0 ? kind::cross : kind::touch};
    }
    inline result intersect(pair<pll, pll> a, pair<pll, pll> b){ return intersect(a.x, a.y, b.x, b.y); } // O(1)
}

// https://github.com/kss418/template/blob/master/docs/Geometry.md#frac
template <signed_integral T = i128>
class _frac{
    T p, q;
    template <bool Add, class F>
    _frac& calc(const _frac& a, const F& f){
        T r = a.p, s = a.q; f(r, s);
        if constexpr(Add){
            T g = gcd(q, s);
            T num = p * (s / g) + r * (q / g);
            T h = gcd(num < 0 ? -num : num, g);
            q = (q / g) * (s / h);
            p = num / h;
        }
        else{
            T g = gcd(p < 0 ? -p : p, s);
            T h = gcd(r < 0 ? -r : r, q);
            p = (p / g) * (r / h);
            q = (q / h) * (s / g);
            if(q < 0){ p = -p; q = -q; }
        }
        return *this;
    }
public:
    template <integral A = T, integral B = T>
    _frac(A p = 0, B q = 1){ set(p, q); }

    template <integral A, integral B>
    void set(A a, B b){
        T p = a, q = b;
        assert(q);
        if(q < 0){ p = -p; q = -q; }
        if(!p){ this->p = 0; this->q = 1; return; }
        T g = gcd(p < 0 ? -p : p, q);
        this->p = p / g; this->q = q / g;
    }

    T num() const{ return p; }
    T den() const{ return q; }
    ld to_ld() const{ return (ld)p / (ld)q; }
    explicit operator ld() const{ return to_ld(); }
    T floor() const{ return p / q - (p % q < 0); }
    T ceil() const{ return p / q + (p % q > 0); }

    _frac operator-() const{ return _frac(-p, q); }
    _frac inv() const{ assert(p != 0); return _frac(q, p); }
    _frac pow(u64 k) const{ // O(log k)
        _frac ret(1), a = *this;
        while(k){
            if(k & 1) ret *= a;
            k >>= 1;
            if(k) a *= a;
        }
        return ret;
    }

    _frac& operator+=(const _frac& a){ return calc<true>(a, [](T&, T&){}); }
    _frac& operator-=(const _frac& a){ return calc<true>(a, [](T& p, T&){ p = -p; }); }
    _frac& operator*=(const _frac& a){ return calc<false>(a, [](T&, T&){}); }
    _frac& operator/=(const _frac& a){
        assert(a.p != 0);
        return calc<false>(a, [](T& p, T& q){ swap(p, q); });
    }

    friend bool operator==(const _frac& a, const _frac& b) = default;
    friend auto operator<=>(const _frac& a, const _frac& b){ return a.p * b.q <=> b.p * a.q; }

    friend _frac operator+(_frac a, const _frac& b){ return a += b; }
    friend _frac operator-(_frac a, const _frac& b){ return a -= b; }
    friend _frac operator*(_frac a, const _frac& b){ return a *= b; }
    friend _frac operator/(_frac a, const _frac& b){ return a /= b; }
};

//CONVEX HULL
// https://github.com/kss418/template/blob/master/docs/Geometry.md#ch
class _ch{
public:
    class node{
    public:
        ll x, y, idx;
        node(pll a, ll idx) : node(a.x, a.y, idx) {};
        node(ll x, ll y, ll idx) : x(x), y(y), idx(idx){}
        operator pll() const{ return { x, y }; }
    };
private:
    vector <node> arr, st;
    vector <pll> p;
public:
    _ch() {}
    void clear(){ arr.clear(); st.clear(); p.clear(); } // O(n)
    static i128 dist2(pll v1, pll v2){
        i128 dx = (i128)v1.x - v2.x, dy = (i128)v1.y - v2.y;
        return dx * dx + dy * dy;
    }

    void make(span<const pll> v){ // O(n)
        arr.clear();
        for(const auto& i : v) add(i);
        st.clear(); p.clear();
    }

    int add(ll a, ll b){ return add({a, b}); }
    int add(pll a){
        int idx = (int)arr.size();
        arr.push_back({a, idx});
        return idx;
    }

    void build(){ // O(n log n)
        st.clear(); p.clear();
        vector <int> v(arr.size());
        iota(all(v), 0);
        sort(all(v), [&](int a, int b){
            return tie(arr[a].x, arr[a].y, a) < tie(arr[b].x, arr[b].y, b);
        });
        v.erase(unique(all(v), [&](int a, int b){
            return arr[a].x == arr[b].x && arr[a].y == arr[b].y;
        }), v.end());
        if(v.empty()) return;
        auto push = [&](const node& cur, size_t base){
            while(st.size() > base && _ccw::ret(st[st.size() - 2], st.back(), cur) <= 0) st.pop_back();
            st.push_back(cur);
        };
        for(int i : v) push(arr[i], 1);
        auto sz = st.size();
        for(int i = (int)v.size() - 2;i >= 0;i--) push(arr[v[i]], sz);
        if(st.size() > 1) st.pop_back();
        for(const auto& i : st) p.push_back(i);
    }

    const vector <pll>& ret() const{ return p; } // O(1)
    const vector <node>& idx() const{ return st; } // O(1)
};

// https://github.com/kss418/template/blob/master/docs/Geometry.md#mod_matrix
template <u64 mod = 998244353>
class _mod_matrix{ // 0-based index, Require _mint
public:
    using mint = _mint<mod>;
private:
    int n, m; vector <mint> arr;
public:
    _mod_matrix() : n(0), m(0){}
    _mod_matrix(int n, int m) : n(n), m(m), arr(1LL * n * m){}

    void clear(int n, int m){ // O(nm)
        arr.assign(1LL * n * m, 0);
        this->n = n; this->m = m;
    }

    int rows() const{ return n; } // O(1)
    int cols() const{ return m; } // O(1)

    mint& at(int i, int j){ return arr[1LL * i * m + j]; }
    const mint& at(int i, int j) const{ return arr[1LL * i * m + j]; }
    void add(int i, int j, i128 v){ at(i, j) += v; }
    void set(int i, int j, i128 v){ at(i, j) = v; }

    static _mod_matrix id(int n){
        _mod_matrix ret(n, n);
        for(int i = 0; i < n; i++) ret.at(i, i) = 1;
        return ret;
    }

    _mod_matrix& operator+=(const _mod_matrix& ot){
        assert(n == ot.n && m == ot.m);
        for(ll i = 0;i < arr.size();i++) arr[i] += ot.arr[i];
        return *this;
    }

    _mod_matrix& operator-=(const _mod_matrix& ot){
        assert(n == ot.n && m == ot.m);
        for(ll i = 0;i < arr.size();i++) arr[i] -= ot.arr[i];
        return *this;
    }

    _mod_matrix& operator*=(const _mod_matrix& ot){
        assert(m == ot.n);
        _mod_matrix ret(n, ot.m);
        for(int i = 0; i < n; i++){
            for(int k = 0; k < m; k++){
                const mint v = at(i, k);
                if(!v.get_value()) continue;
                for(int j = 0; j < ot.m; j++) ret.at(i, j) += v * ot.at(k, j);
            }
        }
        m = ret.m; arr.swap(ret.arr);
        return *this;
    }

    friend _mod_matrix operator+(_mod_matrix a, const _mod_matrix& b){ a += b; return a; }
    friend _mod_matrix operator-(_mod_matrix a, const _mod_matrix& b){ a -= b; return a; }
    friend _mod_matrix operator*(_mod_matrix a, const _mod_matrix& b){ a *= b; return a; }
    friend bool operator==(const _mod_matrix& a, const _mod_matrix& b) = default;

    _mod_matrix pow(u64 k) const{ // n*n matrix
        assert(n == m);
        _mod_matrix base = *this, ret = id(n);
        while(k > 0){
            if(k & 1) ret *= base;
            k >>= 1;
            if(k) base *= base;
        }
        return ret;
    }

    _mod_matrix pow_sum(u64 k) const{ // O(n^3 log k)
        assert(n == m);
        if(!k) return _mod_matrix(n, n);
        if(k == 1) return id(n);
        _mod_matrix base = *this, sum = id(n), ret(n, n);
        while(k){
            if(k & 1) ret = sum + base * ret;
            k >>= 1;
            if(!k) break;
            sum += base * sum;
            base *= base;
        }
        return ret;
    }

    _mod_matrix transpose() const{
        _mod_matrix ret(m, n);
        for(int i = 0;i < n;i++) for(int j = 0;j < m;j++) ret.at(j, i) = at(i, j);
        return ret;
    }

    friend ostream& operator<<(ostream& out, const _mod_matrix& cur){
        for(int i = 0; i < cur.n; i++){
            for(int j = 0; j < cur.m; j++) out << cur.at(i, j) << " ";
            out << "\n";
        }
        return out;
    }
};

// https://github.com/kss418/template/blob/master/docs/Geometry.md#vec
template <class T = i128>
class _vec{
private:
    T x, y;
public:
    _vec() : x(0), y(0){}
    _vec(T x, T y) : x(x), y(y){}
    _vec(pair<T, T> p) : _vec(p.x, p.y){}
    _vec(pair<T, T> a, pair<T, T> b) : _vec(b.x - a.x, b.y - a.y){}

    template <class U>
    explicit _vec(const _vec<U>& v) : x((T)v.get_x()), y((T)v.get_y()){}

    const T& get_x() const{ return x; }
    const T& get_y() const{ return y; }

    operator pair<T, T>() const{ return {x, y}; }

    _vec& operator+=(const _vec& v){ x += v.x; y += v.y; return *this; }
    _vec& operator-=(const _vec& v){ x -= v.x; y -= v.y; return *this; }
    _vec& operator*=(T k){ x *= k; y *= k; return *this; }
    _vec& operator/=(T k){ x /= k; y /= k; return *this; }

    friend _vec operator+(_vec a, const _vec& b){ return a += b; }
    friend _vec operator-(_vec a, const _vec& b){ return a -= b; }
    friend _vec operator*(_vec a, T k){ return a *= k; }
    friend _vec operator*(T k, _vec a){ return a *= k; }
    friend _vec operator/(_vec a, T k){ return a /= k; }

    _vec operator-() const{ return {-x, -y}; }
    auto operator<=>(const _vec& v) const = default;

    T dot(const _vec& v) const{ return x * v.x + y * v.y; }
    T cross(const _vec& v) const{ return x * v.y - y * v.x; }
    T norm2() const{ return dot(*this); }
    ld norm() const{ return hypotl((ld)x, (ld)y); }

    T dist2(const _vec& v) const{ return (*this - v).norm2(); }
    ld dist(const _vec& v) const{ return (*this - v).norm(); }

    _vec<ld> unit() const{
        ld len = norm();
        if(!len) return {};
        return _vec<ld>(*this) / len;
    }

    _vec reduce() const requires signed_integral<T>{
        T g = gcd(x, y);
        return g ? *this / g : _vec();
    }

    _vec perp() const{ return {-y, x}; }

    _vec<ld> rotate(ld rad) const{
        ld cs = cosl(rad), sn = sinl(rad);
        return {(ld)x * cs - (ld)y * sn, (ld)x * sn + (ld)y * cs};
    }

    ld angle() const{ return atan2l((ld)y, (ld)x); }
    ld angle(const _vec& v) const{ return fabsl(signed_angle(v)); }
    ld signed_angle(const _vec& v) const{ return atan2l((ld)cross(v), (ld)dot(v)); }

    bool parallel(const _vec& v) const{ return cross(v) == 0; }
    bool orthogonal(const _vec& v) const{ return dot(v) == 0; }

    _vec project(const _vec& v) const requires (!integral<T>){
        T d = v.norm2();
        if(d == 0) return {};
        return v * (dot(v) / d);
    }
};

//LINE
// https://github.com/kss418/template/blob/master/docs/Geometry.md#line
template <class T = i128>
class _line{
public:
    using frac = decltype([]{
        if constexpr(signed_integral<T>) return _frac<T>();
        else return T();
    }());
    using point = _vec<T>; using exact = _vec<frac>;
    enum class relation_type{ point, parallel, coincident };
private:
    frac a, b; T x = 0;
    bool vert = false;
public:
    _line() = default;
    _line(const point& p1, const point& p2){
        if(p1.get_x() == p2.get_x()){
            vert = true;
            x = p1.get_x();
            return;
        }

        auto v = p2 - p1;
        *this = from_slope(frac(v.get_y()) / v.get_x(), p1);
    }

    static _line from_slope(const frac& slope, const point& p){
        _line ret;
        ret.a = slope;
        ret.b = frac(p.get_y()) - slope * p.get_x();
        return ret;
    }

    static _line vertical(const T& x){
        _line ret;
        ret.vert = true; ret.x = x;
        return ret;
    }

    _line parallel(const point& p) const{
        if(vert) return vertical(p.get_x());
        return from_slope(a, p);
    }

    _line perpendicular(const point& p) const{
        if(vert) return from_slope(0, p);
        if(a == 0) return vertical(p.get_x());
        return from_slope(-a.inv(), p);
    }

    bool is_vertical() const{ return vert; }
    const frac& slope() const{ return a; }
    const frac& intercept() const{ return b; }
    const T& vertical_x() const{ return x; }

    point direction() const{
        if(vert) return {0, 1};
        return {a.den(), a.num()};
    }

    exact project(const exact& p) const{
        if(vert) return {x, p.get_y()};
        exact base(0, b);
        return base + (p - base).project(exact(direction()));
    }

    _vec<ld> project_ld(const _vec<ld>& p) const{
        if(vert) return {(ld)x, p.get_y()};
        _vec<ld> base(0, (ld)b);
        return base + (p - base).project(_vec<ld>(direction()));
    }

    frac dist2(const exact& p) const{ return p.dist2(project(p)); }
    ld dist(const exact& p) const{ return p.dist(project(p)); }
    exact reflect(const exact& p) const{ return project(p) * 2 - p; }

    frac f(const frac& x) const{ return a * x + b; }

    relation_type relation(const _line& ot) const{
        if(vert != ot.vert) return relation_type::point;
        if(vert) return x == ot.x ? relation_type::coincident : relation_type::parallel;
        if(a != ot.a) return relation_type::point;
        return b == ot.b ? relation_type::coincident : relation_type::parallel;
    }

    int side(const exact& p) const{
        auto cmp = vert ? (frac(x) <=> p.get_x()) : (p.get_y() <=> f(p.get_x()));
        return (cmp > 0) - (cmp < 0);
    }

    bool contains(const exact& p) const{ return side(p) == 0; }

    optional<exact> intersect(const _line& ot) const{
        if(relation(ot) != relation_type::point) return nullopt;
        if(vert) return exact(x, ot.f(x));

        frac px = ot.vert ? frac(ot.x) : (ot.b - b) / (a - ot.a);
        return exact(px, f(px));
    }

    bool same(const _line& ot) const{
        return relation(ot) == relation_type::coincident;
    }
};

//ROTATING CALIPUS
// https://github.com/kss418/template/blob/master/docs/Geometry.md#rc
class _rc{
public:
    using node = _ch::node;
private:
    vector <node> p;
    pair <pll, pll> result{}; pll ids = {-1, -1};
    i128 mx = 0; ld len = 0;

    i128 area(ll a, ll b, ll c) const{
        i128 ret = _ccw::cross(p[a], p[b], p[c]);
        return ret < 0 ? -ret : ret;
    }

    void update(ll l, ll r){
        i128 now = _ch::dist2(p[l], p[r]);
        if(p[l].idx > p[r].idx) swap(l, r);
        pll id = {p[l].idx, p[r].idx};
        if(now < mx || (now == mx && id >= ids)) return;
        mx = now; result = {pll(p[l]), pll(p[r])}; ids = id;
    }
public:
    void build(span<const node> arr){ p.assign(all(arr)); build(); } // O(n)
    void build(span<const pll> arr){ // O(n)
        p.clear(); p.reserve(arr.size());
        for(ll i = 0;i < arr.size();i++) p.push_back({arr[i], i});
        build();
    }

    void build(){ // O(n)
        auto same = [](const node& a, const node& b){ return a.x == b.x && a.y == b.y; };
        ll cnt = 0;
        for(auto i : p){
            if(cnt && same(p[cnt - 1], i)) p[cnt - 1].idx = min(p[cnt - 1].idx, i.idx);
            else p[cnt++] = i;
        }
        p.erase(p.begin() + cnt, p.end());
        if(p.size() > 1 && same(p.front(), p.back())){
            p.front().idx = min(p.front().idx, p.back().idx);
            p.pop_back();
        }
        mx = 0; len = 0; result = {}; ids = {-1, -1};
        ll sz = p.size(); if(!sz) return;
        result = {pll(p[0]), pll(p[0])}; ids = {p[0].idx, p[0].idx};
        if(sz == 1) return;
        bool line = 1;
        for(ll i = 2;i < sz;i++) if(area(0, 1, i)){ line = 0; break; }
        if(line){
            ll l = 0, r = 0;
            for(ll i = 1;i < sz;i++){
                if(tie(p[i].x, p[i].y, p[i].idx) < tie(p[l].x, p[l].y, p[l].idx)) l = i;
                if(tie(p[i].x, p[i].y) > tie(p[r].x, p[r].y) || (same(p[i], p[r]) && p[i].idx < p[r].idx)) r = i;
            }
            update(l, r);
        }
        else{
            ll r = 1;
            for(ll l = 0;l < sz;l++){
                ll nxt = (l + 1) % sz;
                r = max(r, l + 1);
                while(r + 1 < l + sz && area(l, nxt, (r + 1) % sz) >= area(l, nxt, r % sz)){
                    update(l, r % sz); update(nxt, r % sz); r++;
                }
                update(l, r % sz); update(nxt, r % sz);
            }
        }
        len = sqrtl(mx);
    }

    const pair <pll, pll>& ret() const{ return result; } // O(1)
    const pll& idx() const{ return ids; } // O(1)
    ll dist2() const{ return (ll)mx; } // O(1)
    ld dist() const{ return len; } // O(1)
};

// https://github.com/kss418/template/blob/master/docs/Geometry.md#gf2
template <size_t m>
class _gf2{ // 0-based index
public:
    enum class state{ inconsistent, unique, multiple };
    class result{
    private:
        friend class _gf2;
        state status;
        bitset <m> value; int rk;
        vector <bitset <m>> basis;
    public:
        bool inconsistent() const{ return status == state::inconsistent; } // O(1)
        bool unique() const{ return status == state::unique; } // O(1)
        bool multiple() const{ return status == state::multiple; } // O(1)
        const bitset <m>& get_value() const{ return value; } // O(1)
        const vector <bitset <m>>& get_basis() const{ return basis; } // O(1)
        int rank() const{ return rk; } // O(1)
        int free_count() const{ return (int)m - rk; } // O(1)
    };
private:
    vector <bitset <m + 1>> bs;
    result ans{};
public:
    _gf2(int n = 0) : bs(n){}
    int rows() const{ return bs.size(); } // O(1)
    const bitset <m + 1>& get_row(int cy) const{ return bs[cy]; } // O(1)
    void set_row(int cy, const bitset <m + 1>& v){ bs[cy] = v; }
    void set_a(int cy, int cx, bool v){ bs[cy][cx] = v; }
    void set_b(int cy, bool v){ bs[cy][m] = v; }
    void clear(){ for(auto& i : bs) i.reset(); }
    void clear(int n){ bs.assign(n, {}); }

    void build(bool with_basis = 0){
        int n = bs.size();
        auto arr = bs; vector <int> pos(m, -1);
        int cy = 0;
        for(int cx = 0;cx < m && cy < n;cx++){
            int now = -1;
            for(int i = cy;i < n;i++){
                if(!arr[i][cx]) continue;
                now = i; break;
            }
            if(now == -1) continue;

            swap(arr[now], arr[cy]);
            pos[cx] = cy;
            for(int i = 0;i < n;i++){
                if(i == cy || !arr[i][cx]) continue;
                arr[i] ^= arr[cy];
            }
            cy++;
        }

        ans = {}; ans.rk = cy;
        ans.status = cy == m ? state::unique : state::multiple;
        for(int i = cy;i < n;i++){
            if(!arr[i][m]) continue;
            ans.status = state::inconsistent; break;
        }
        if(!ans.inconsistent()){
            for(int i = 0;i < m;i++) if(pos[i] != -1) ans.value[i] = arr[pos[i]][m];
        }
        if(!with_basis) return;
        ans.basis.reserve(ans.free_count());
        for(int j = 0;j < m;j++){
            if(pos[j] != -1) continue;
            bitset <m> v; v[j] = 1;
            for(int i = 0;i < m;i++) if(pos[i] != -1) v[i] = arr[pos[i]][j];
            ans.basis.push_back(v);
        }
    }

    const result& ret() const{ return ans; } // O(1)
};

// https://github.com/kss418/template/blob/master/docs/Geometry.md#xor_basis
template <size_t N = 64> requires (N <= 64)
class _xor_basis{
private:
    array<u64, N> basis{}; int rk = 0;

    pair<u64, bool> locate(u64 x) const{ // O(max_bit)
        if constexpr(N < 64) if(x >> N) return {1ull << rk, 0};
        u64 ret = 0, cur = 0; int bit = rk;
        for(int i = (int)N - 1;i >= 0;i--){
            bool target = (x >> i) & 1ull, diff = ((x ^ cur) >> i) & 1ull;
            if(!basis[i]){
                if(diff) return {ret + (target ? 1ull << bit : 0), 0};
                continue;
            }
            bit--;
            if(target) ret |= 1ull << bit;
            if(diff) cur ^= basis[i];
        }
        return {ret, 1};
    }
public:
    _xor_basis(){ clear(); } // O(max_bit)
    void clear(){ basis.fill(0); rk = 0; } // O(max_bit)

    bool insert(u64 x){ // O(max_bit)
        for(int i = (int)N - 1; i >= 0; i--){
            if(((x >> i) & 1ull) == 0) continue;
            if(!basis[i]){
                basis[i] = x; rk++;
                return 1;
            }
            x ^= basis[i];
        }
        return 0;
    }

    void merge(const _xor_basis& ot){ // O(max_bit^2)
        for(auto v : ot.basis) if(v) insert(v);
    }

    bool can_make(u64 x) const{ // O(max_bit)
        for(int i = (int)N - 1; i >= 0; i--){
            if(((x >> i) & 1ull) == 0) continue;
            if(!basis[i]) return 0;
            x ^= basis[i];
        }
        return x == 0;
    }

    u64 max_xor(u64 x = 0) const{ // O(max_bit)
        u64 ret = x;
        for(int i = (int)N - 1; i >= 0; i--) ret = max(ret, ret ^ basis[i]);
        return ret;
    }

    u64 min_xor(u64 x = 0) const{ // O(max_bit)
        u64 ret = x;
        for(int i = (int)N - 1; i >= 0; i--) ret = min(ret, ret ^ basis[i]);
        return ret;
    }

    optional<u64> kth(u64 k) const{ // O(max_bit)
        if(rk < 64 && (k >> rk)) return nullopt;
        u64 ret = 0; int bit = rk - 1;
        for(int i = (int)N - 1; i >= 0; i--){
            if(!basis[i]) continue;
            if(((ret >> i) & 1ull) != ((k >> bit) & 1ull)) ret ^= basis[i];
            bit--;
        }
        return ret;
    }

    optional<u64> index(u64 x) const{ // O(max_bit)
        auto [idx, ok] = locate(x);
        if(!ok) return nullopt;
        return idx;
    }

    u64 less(u64 x) const{ return locate(x).first; } // O(max_bit)
    const array<u64, N>& get_basis() const{ return basis; } // O(1)
    int rank() const{ return rk; } // O(1)
};

// https://github.com/kss418/template/blob/master/docs/Geometry.md#circle
template <class T = i128>
class _circle{
public:
    using point = _vec<T>; using real = _vec<ld>;
    enum class location{ outside, boundary, inside };
    enum class relation_type{ separate, external_touch, intersect, internal_touch, contain, coincident };
private:
    point c; T r;

    static ld segment_area(ld r, ld d){
        ld rad = acosl(clamp(d / r, -1.0L, 1.0L));
        return r * r * rad - d * sqrtl(max(0.0L, (r - d) * (r + d)));
    }

    static ld chord_offset(ld a, ld b, ld d){
        return (d * d + (a - b) * (a + b)) / (2 * d);
    }
public:
    _circle(const point& c = {}, T r = 0) : c(c), r(r){}
    _circle(T x, T y, T r) : _circle({x, y}, r){}

    const point& center() const{ return c; }
    const T& radius() const{ return r; }

    ld area() const{ return numbers::pi_v<ld> * (ld)r * (ld)r; }
    ld perimeter() const{ return 2 * numbers::pi_v<ld> * (ld)r; }
    bool contains(const point& p) const{ return locate(p) != location::outside; }

    location locate(const point& p) const{
        T d2 = c.dist2(p), r2 = r * r;
        if(d2 > r2) return location::outside;
        if(d2 < r2) return location::inside;
        return location::boundary;
    }

    relation_type relation(const _circle& ot) const{
        if(c == ot.c && r == ot.r) return relation_type::coincident;
        T d2 = c.dist2(ot.c), sum = r + ot.r, diff = r - ot.r;
        if(d2 > sum * sum) return relation_type::separate;
        if(d2 == sum * sum) return relation_type::external_touch;
        if(d2 < diff * diff) return relation_type::contain;
        if(d2 == diff * diff) return relation_type::internal_touch;
        return relation_type::intersect;
    }

    vector<real> intersect(const _circle& ot) const{
        auto type = relation(ot);
        if(type == relation_type::separate || type == relation_type::contain ||
           type == relation_type::coincident) return {};

        real dir(ot.c - c);
        ld d = dir.norm(), a = (ld)r;
        ld l = chord_offset(a, (ld)ot.r, d);

        dir /= d;
        auto p = real(c) + dir * l;
        if(type != relation_type::intersect) return {p};

        ld h = sqrtl(max(0.0L, (a - l) * (a + l)));
        auto offset = dir.perp() * h;
        return {p + offset, p - offset};
    }

    template <class Line>
    requires requires(const Line& l, real p){
        l.project_ld(p);
        l.direction().unit();
    }
    vector<real> intersect(const Line& line) const{
        auto q = line.project_ld(real(c));
        ld d2 = q.dist2(real(c)), r2 = (ld)r * (ld)r;
        if(d2 > r2) return {};
        if(d2 == r2) return {q};

        auto offset = line.direction().unit() * sqrtl(r2 - d2);
        return {q + offset, q - offset};
    }

    ld overlap_area(const _circle& ot) const{
        auto type = relation(ot);
        if(type == relation_type::separate || type == relation_type::external_touch) return 0;
        if(type != relation_type::intersect) return min(area(), ot.area());

        ld d = c.dist(ot.c), a = (ld)r, b = (ld)ot.r;
        ld l = chord_offset(a, b, d);
        return segment_area(a, l) + segment_area(b, d - l);
    }

    vector<real> tangent(const point& p) const{
        auto type = locate(p);
        if(type == location::inside) return {};
        if(type == location::boundary) return {real(p)};
        if(r == 0) return {real(c)};

        real v(p - c);
        ld a = (ld)r, d2 = v.norm2(), r2 = a * a;
        auto q = real(c) + v * (r2 / d2);
        auto offset = v.perp() * (a * sqrtl(max(0.0L, d2 - r2)) / d2);
        return {q + offset, q - offset};
    }
};

// https://github.com/kss418/template/blob/master/docs/Geometry.md#segment
template <class T = i128>
class _segment{
public:
    using frac = decltype([]{
        if constexpr(signed_integral<T>) return _frac<T>();
        else return T();
    }());
    using point = _vec<T>; using exact = _vec<frac>;
    enum class kind{ none, touch, cross, overlap };
    class result{
    public:
        kind type = kind::none; exact l, r;
        bool intersects() const{ return type != kind::none; }
        bool touches() const{ return type == kind::touch; }
        bool proper() const{ return type == kind::cross; }
        bool overlaps() const{ return type == kind::overlap; }
    };
private:
    point a, b;

    int side(const point& p) const{
        T c = direction().cross(p - a);
        return (c > 0) - (c < 0);
    }

    kind classify(const _segment& ot, result* out) const{
        int a1 = side(ot.a), a2 = side(ot.b);
        if(a1 * a2 > 0) return kind::none;
        int b1 = ot.side(a), b2 = ot.side(b);
        if(b1 * b2 > 0) return kind::none;

        if(!a1 && !a2 && !b1 && !b2){
            auto [l1, r1] = minmax(a, b);
            auto [l2, r2] = minmax(ot.a, ot.b);
            const auto& l = max(l1, l2), &r = min(r1, r2);
            if(r < l) return kind::none;
            if(out){ out->l = exact(l); out->r = exact(r); }
            return l == r ? kind::touch : kind::overlap;
        }

        if(!a1 || !a2 || !b1 || !b2){
            if(out){
                const auto& p = !a1 ? ot.a : !a2 ? ot.b : !b1 ? a : b;
                out->l = out->r = exact(p);
            }
            return kind::touch;
        }

        if(out){
            auto u = direction(), v = ot.direction();
            frac t = frac((ot.a - a).cross(v)) / u.cross(v);
            out->l = out->r = exact(a) + exact(u) * t;
        }
        return kind::cross;
    }
public:
    _segment() = default;
    _segment(const point& a, const point& b) : a(a), b(b){}
    const point& start() const{ return a; }
    const point& end() const{ return b; }

    point direction() const{ return b - a; }
    exact midpoint() const{ return exact(a + b) / 2; }
    T length2() const{ return a.dist2(b); }
    ld length() const{ return a.dist(b); }

    template <class U = T> requires (same_as<U, T> || same_as<U, frac>)
    bool contains(const _vec<U>& p) const{
        auto [lx, rx] = minmax(a.get_x(), b.get_x());
        auto [ly, ry] = minmax(a.get_y(), b.get_y());
        if(p.get_x() < lx || p.get_x() > rx || p.get_y() < ly || p.get_y() > ry) return false;
        return _vec<U>(direction()).cross(p - _vec<U>(a)) == 0;
    }

    exact project(const point& p) const{
        auto v = direction();
        T d2 = v.norm2();
        if(d2 == 0) return exact(a);
        T t = (p - a).dot(v);
        if(t <= 0) return exact(a);
        if(t >= d2) return exact(b);
        return exact(a) + exact(v) * (frac(t) / d2);
    }

    frac dist2(const point& p) const{
        auto v = direction(), w = p - a;
        T t = w.dot(v);
        if(t <= 0) return w.norm2();
        T d2 = v.norm2();
        if(t >= d2) return b.dist2(p);

        frac c = v.cross(w);
        return c * (c / d2);
    }

    ld dist(const point& p) const{ return sqrtl((ld)dist2(p)); }

    kind relation(const _segment& ot) const{ return classify(ot, nullptr); }
    bool intersects(const _segment& ot) const{ return relation(ot) != kind::none; }

    result intersect(const _segment& ot) const{
        result ret;
        ret.type = classify(ot, &ret);
        return ret;
    }

    frac dist2(const _segment& ot) const{
        if(intersects(ot)) return 0;
        return min({dist2(ot.a), dist2(ot.b), ot.dist2(a), ot.dist2(b)});
    }

    ld dist(const _segment& ot) const{ return sqrtl((ld)dist2(ot)); }
};

// https://github.com/kss418/template/blob/master/docs/Geometry.md#polygon
template <class T = i128>
class _polygon{
public:
    using frac = decltype([]{
        if constexpr(signed_integral<T>) return _frac<T>();
        else return T();
    }());
    using point = _vec<T>;
    enum class location{ outside, boundary, inside };
private:
    vector<point> v;
    static T cross(const point& a, const point& b, const point& c){
        return (b - a).cross(c - a);
    }
    static bool in_box(const point& a, const point& b, const point& p){
        auto [lx, rx] = minmax(a.get_x(), b.get_x());
        auto [ly, ry] = minmax(a.get_y(), b.get_y());
        return lx <= p.get_x() && p.get_x() <= rx && ly <= p.get_y() && p.get_y() <= ry;
    }
public:
    _polygon() = default;
    _polygon(span<const point> arr){ make(arr); }
    _polygon(span<const pll> arr){ make(arr); }

    void clear(){ v.clear(); }
    void make(span<const point> arr){ v.assign(all(arr)); } // O(n)
    void make(span<const pll> arr){ // O(n)
        clear();
        for(const auto& [x, y] : arr) add(x, y);
    }

    int add(const point& p){
        v.push_back(p);
        return size() - 1;
    }
    int add(const T& x, const T& y){ return add({x, y}); }

    int size() const{ return (int)v.size(); }
    const point& operator[](int idx) const{ return v[idx]; }
    const vector<point>& ret() const{ return v; }
    auto begin(){ return v.begin(); }
    auto end(){ return v.end(); }
    auto begin() const{ return v.begin(); }
    auto end() const{ return v.end(); }

    template <class F>
    void it_edge(const F& f) const{ // O(n)
        int n = size();
        for(int i = 0;i < n;i++) f(v[i], v[(i + 1) % n]);
    }

    T signed_area2() const{ // O(n)
        T ret = 0;
        it_edge([&](const point& a, const point& b){
            ret += a.cross(b);
        });
        return ret;
    }

    T area2() const{ // O(n)
        T ret = signed_area2();
        return ret < 0 ? -ret : ret;
    }
    frac area() const{ return frac(area2()) / 2; } // O(n)

    ld perimeter() const{ // O(n)
        ld ret = 0;
        it_edge([&](const point& a, const point& b){
            ret += a.dist(b);
        });
        return ret;
    }

    int orientation() const{ // O(n)
        T ret = signed_area2();
        return (ret > 0) - (ret < 0);
    }

    void normalize(){ // O(n)
        v.erase(unique(all(v)), v.end());
        if(size() > 1 && v.front() == v.back()) v.pop_back();
        int n = size();
        if(n < 3) return;

        vector<point> tmp;
        for(int i = 0;i < n;i++){
            const auto& a = v[i ? i - 1 : n - 1], &b = v[i], &c = v[(i + 1) % n];
            if(cross(a, b, c) == 0 && in_box(a, c, b)) continue;
            tmp.push_back(b);
        }
        v.swap(tmp);
    }

    bool is_convex(bool strict = false) const{ // O(n)
        int n = size(), dir = 0;
        if(n < 3) return false;
        for(int i = 0;i < n;i++){
            T c = cross(v[i], v[(i + 1) % n], v[(i + 2) % n]);
            if(c == 0){
                if(strict) return false;
                continue;
            }

            int cur = c > 0 ? 1 : -1;
            if(dir && dir != cur) return false;
            dir = cur;
        }
        return dir != 0;
    }

    optional<_vec<frac>> centroid() const{ // O(n)
        point ret;
        T sum = 0;
        it_edge([&](const point& a, const point& b){
            T c = a.cross(b);
            ret += (a + b) * c;
            sum += c;
        });

        if(sum == 0) return nullopt;
        return _vec<frac>(ret) / (frac(sum) * 3);
    }

    location locate(const point& p) const{ // O(n)
        int n = size();
        if(n < 3) return location::outside;
        bool inside = false;

        for(int i = 0;i < n;i++){
            const auto& a = v[i];
            const auto& b = v[(i + 1) % n];
            T c = cross(a, b, p);

            if(c == 0 && in_box(a, b, p)){
                return location::boundary;
            }

            if((a.get_y() > p.get_y()) != (b.get_y() > p.get_y()) &&
               (c > 0) == (b.get_y() > a.get_y())){
                inside = !inside;
            }
        }
        return inside ? location::inside : location::outside;
    }

    // 반시계 방향의 엄격한 볼록 다각형
    location locate_convex(const point& p) const{ // O(log n)
        int n = size();
        if(n < 3) return location::outside;
        T l = cross(v[0], v[1], p), r = cross(v[0], v[n - 1], p);
        if(l < 0 || r > 0) return location::outside;

        if(l == 0) return in_box(v[0], v[1], p) ? location::boundary : location::outside;
        if(r == 0) return in_box(v[0], v[n - 1], p) ? location::boundary : location::outside;

        int lo = 1, hi = n - 2;
        while(lo < hi){
            int mid = midpoint(hi, lo);
            if(cross(v[0], v[mid], p) >= 0) lo = mid;
            else hi = mid - 1;
        }

        T c = cross(v[lo], v[lo + 1], p);
        if(c > 0) return location::inside;
        return c < 0 ? location::outside : location::boundary;
    }

    bool contains(const point& p) const{ // O(n)
        return locate(p) != location::outside;
    }

    bool contains_convex(const point& p) const{ // O(log n)
        return locate_convex(p) != location::outside;
    }

    T boundary_count() const requires signed_integral<T>{ // O(n log M)
        T ret = 0;
        it_edge([&](const point& a, const point& b){
            auto d = b - a;
            ret += gcd(d.get_x(), d.get_y());
        });
        return ret;
    }

    T interior_count() const requires signed_integral<T>{ // O(n log M)
        return (area2() - boundary_count() + 2) / 2;
    }
};
