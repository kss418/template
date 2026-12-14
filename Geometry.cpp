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
    concept point = requires(const T& p){
        requires integral<remove_cvref_t<decltype(p.x)>>;
        requires integral<remove_cvref_t<decltype(p.y)>>;
    };

    inline auto cmp(ll cx = 0, ll cy = 0, bool is_clock = false){ // O(1)
        return [=]<point A = pll, point B = pll>(const A& a, const B& b){
            i128 ax = (i128)a.x - cx, ay = (i128)a.y - cy;
            i128 bx = (i128)b.x - cx, by = (i128)b.y - cy;
            auto half = [=](i128 x, i128 y){
                return ((is_clock ? y < 0 : y > 0) || (y == 0 && x >= 0)) ? 0 : 1;
            };
            int ha = half(ax, ay), hb = half(bx, by);
            if(ha != hb) return ha < hb;
            i128 cross = ax * by - ay * bx;
            if(cross) return is_clock ? cross < 0 : cross > 0;

            i128 da = ax * ax + ay * ay;
            i128 db = bx * bx + by * by;
            return da < db;
        };
    }

    template <ranges::contiguous_range R>
    requires sortable<ranges::iterator_t<R>, decltype(cmp())>
    inline void sort(R&& arr, ll cx = 0, ll cy = 0, bool is_clock = false){ // O(n log n)
        ranges::sort(arr, cmp(cx, cy, is_clock));
    }

    template <point A = pll, point B = pll>
    inline bool is_same(const A& a, const B& b, ll cx = 0, ll cy = 0){ // O(1)
        i128 ax = (i128)a.x - cx, ay = (i128)a.y - cy;
        i128 bx = (i128)b.x - cx, by = (i128)b.y - cy;
        return ax * by - ay * bx == 0 && ax * bx + ay * by > 0;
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
private:
    T p, q;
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

    _frac& operator+=(const _frac& a){
        T g = gcd(q, a.q);
        T num = p * (a.q / g) + a.p * (q / g);
        T h = gcd(num < 0 ? -num : num, g);
        T den = (q / g) * (a.q / h);
        p = num / h; q = den;
        return *this;
    }

    _frac& operator-=(const _frac& a){
        T g = gcd(q, a.q);
        T num = p * (a.q / g) - a.p * (q / g);
        T h = gcd(num < 0 ? -num : num, g);
        T den = (q / g) * (a.q / h);
        p = num / h; q = den;
        return *this;
    }

    _frac& operator*=(const _frac& a){
        T g = gcd(p < 0 ? -p : p, a.q), h = gcd(a.p < 0 ? -a.p : a.p, q);
        T num = (p / g) * (a.p / h), den = (q / h) * (a.q / g);
        p = num; q = den;
        return *this;
    }

    _frac& operator/=(const _frac& a){
        assert(a.p != 0);
        T g = gcd(p < 0 ? -p : p, a.p < 0 ? -a.p : a.p), h = gcd(q, a.q);
        T num = (p / g) * (a.q / h), den = (q / h) * (a.p / g);
        if(den < 0){ num = -num; den = -den; }
        p = num; q = den;
        return *this;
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

//AREA
// https://github.com/kss418/template/blob/master/docs/Geometry.md#area
namespace _area{
    inline ll ret(span<const pll> v){ // div by 2
        i128 num = 0;
        for(int i = 0;i < v.size();i++){
            auto [x1, y1] = v[i];
            auto [x2, y2] = v[(i + 1) % v.size()];
            num += (i128)x1 * y2 - (i128)x2 * y1;
        }

        return (ll)abs(num);
    }
}

// https://github.com/kss418/template/blob/master/docs/Geometry.md#vec
template <class T = i128>
class _vec{
private:
    T x, y;
public:
    _vec(T x = 0, T y = 0) : x(x), y(y){}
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
    bool operator==(const _vec& v) const = default;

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
template <signed_integral T = i128>
class _line{
public:
    using frac = _frac<T>;
    using point = _vec<frac>;
    enum class relation_type{ point, parallel, coincident };
private:
    frac a, b; T x = 0; bool vert = false;
public:
    _line() = default;
    _line(const pair<T, T>& p1, const pair<T, T>& p2){
        if(p1.x == p2.x){ vert = true; x = p1.x; return; }
        *this = from_slope(frac(p2.y - p1.y, p2.x - p1.x), p1);
    }

    static _line from_slope(const frac& slope, const pair<T, T>& p){
        _line ret;
        ret.a = slope; ret.b = frac(p.y) - slope * p.x;
        return ret;
    }

    _line parallel(const pair<T, T>& p) const{
        if(vert) return _line(p, p);
        return from_slope(a, p);
    }

    _line perpendicular(const pair<T, T>& p) const{
        if(vert) return from_slope(0, p);
        if(a == 0) return _line(p, p);
        return from_slope(-a.inv(), p);
    }

    bool is_vertical() const{ return vert; } // O(1)
    const frac& slope() const{ assert(!vert); return a; } // O(1)
    const frac& intercept() const{ assert(!vert); return b; } // O(1)
    T vertical_x() const{ assert(vert); return x; } // O(1)

    _vec<T> direction() const{ // O(1)
        if(vert) return {0, 1};
        return {a.den(), a.num()};
    }

    point project(const point& p) const{
        if(vert) return {x, p.get_y()};
        point base(0, b);
        return base + (p - base).project(point(direction()));
    }

    _vec<ld> project_ld(const _vec<ld>& p) const{ // O(1)
        if(vert) return {(ld)x, p.get_y()};
        _vec<ld> base(0, (ld)b);
        return base + (p - base).project(_vec<ld>(direction()));
    }

    frac dist2(const point& p) const{ return p.dist2(project(p)); }
    ld dist(const point& p) const{ return p.dist(project(p)); }
    point reflect(const point& p) const{ return project(p) * 2 - p; }

    frac f(const frac& x) const{
        assert(!vert);
        return a * x + b;
    }

    // point: 한 점에서 교차, parallel: 서로 다른 평행선, coincident: 같은 직선
    relation_type relation(const _line& ot) const{ // O(1)
        if(vert != ot.vert) return relation_type::point;
        if(vert) return x == ot.x ? relation_type::coincident : relation_type::parallel;
        if(a != ot.a) return relation_type::point;
        return b == ot.b ? relation_type::coincident : relation_type::parallel;
    }

    int side(const pair<frac, frac>& p) const{
        auto cmp = vert ? (frac(x) <=> p.x) : (p.y <=> f(p.x));
        return (cmp > 0) - (cmp < 0);
    }
    
    bool contains(const pair<frac, frac>& p) const{ // O(1)
        if(vert) return p.x == x;
        return f(p.x) == p.y;
    }

    // 유일한 교점의 좌표 반환 (평행하거나 일치하면 nullopt)
    optional<point> intersect(const _line& ot) const{
        if(relation(ot) != relation_type::point) return nullopt;
        if(vert) return point(x, ot.f(x));
        frac px = ot.vert ? frac(ot.x) : (ot.b - b) / (a - ot.a);
        return point(px, f(px));
    }

    bool same(const _line& ot) const{ return relation(ot) == relation_type::coincident; } // O(1)
};

// 점 다각형 내부 판별
// https://github.com/kss418/template/blob/master/docs/Geometry.md#inter
namespace _inter{
    enum class location{ outside, boundary, inside };

    inline location locate(span<const pll> p, pll now){ // O(n)
        ll sz = p.size();
        if(sz < 3) return location::outside;
        bool inside = 0;
        for(ll i = 0;i < sz;i++){
            auto a = p[i], b = p[(i + 1) % sz];
            if(_li::on_segment(a, b, now)) return location::boundary;
            if((a.y > now.y) != (b.y > now.y) && (_li::ccw(a, b, now) > 0) == (b.y > a.y)) inside = !inside;
        }
        return inside ? location::inside : location::outside;
    }

    inline location locate_convex(span<const pll> p, pll now){ // O(log n)
        int sz = p.size();
        if(sz < 3) return location::outside;
        int l = _ccw::ret(p[0], p[1], now), r = _ccw::ret(p[0], p[sz - 1], now);
        if(l == -1 || r == 1) return location::outside;

        if(!l) return _li::on_segment(p[0], p[1], now) ? location::boundary : location::outside;
        if(!r) return _li::on_segment(p[0], p[sz - 1], now) ? location::boundary : location::outside;

        int lo = 1, hi = sz - 2;
        while(lo < hi){
            int mid = midpoint(hi, lo);
            if(_ccw::ret(p[0], p[mid], now) >= 0) lo = mid;
            else hi = mid - 1;
        }

        int side = _ccw::ret(p[lo], p[lo + 1], now);
        if(side == 1) return location::inside;
        return side < 0 ? location::outside : location::boundary;
    }

    inline bool ret(span<const pll> p, pll now){ return locate(p, now) != location::outside; } // O(n)
    inline bool ret_convex(span<const pll> p, pll now){ return locate_convex(p, now) != location::outside; } // O(log n)
}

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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#dot
namespace _dot{
    inline ll ret(pll a, pll b){ // O(1)
        return (ll)((i128)a.x * b.x + (i128)a.y * b.y);
    }

    // ret > 0 -> angle < 90, ret < 0 -> angle > 90, ret == 0 -> angle == 90
    inline ll ret(pll l, pll m, pll r){ // O(1)
        i128 ax = (i128)m.x - l.x, ay = (i128)m.y - l.y;
        i128 bx = (i128)m.x - r.x, by = (i128)m.y - r.y;
        return (ll)(ax * bx + ay * by);
    }

    inline ll ret(ll x1, ll y1, ll x2, ll y2, ll x3, ll y3){ return ret({x1, y1}, {x2, y2}, {x3, y3}); } // O(1)
}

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
template <signed_integral T = i128>
class _segment{
public:
    using frac = _frac<T>; using point = _vec<frac>;
    enum class kind{ none, touch, cross, overlap };
    class result{
    public:
        kind type = kind::none; point l, r;
        bool intersects() const{ return type != kind::none; }
        bool touches() const{ return type == kind::touch; }
        bool proper() const{ return type == kind::cross; }
        bool overlaps() const{ return type == kind::overlap; }
    };
private:
    point a, b;
    static bool less(const point& a, const point& b){
        if(a.get_x() != b.get_x()) return a.get_x() < b.get_x();
        return a.get_y() < b.get_y();
    }
public:
    _segment() = default;
    _segment(const point& a, const point& b) : a(a), b(b){}
    const point& start() const{ return a; }
    const point& end() const{ return b; }

    point direction() const{ return b - a; }
    point midpoint() const{ return (a + b) / 2; }
    frac length2() const{ return a.dist2(b); }
    ld length() const{ return a.dist(b); }

    bool contains(const point& p) const{
        auto w = p - a;
        return direction().cross(w) == 0 && w.dot(p - b) <= 0;
    }

    point project(const point& p) const{
        auto v = direction();
        frac d2 = v.norm2();
        if(d2 == 0) return a;

        frac t = (p - a).dot(v);
        if(t <= 0) return a;
        if(t >= d2) return b;
        return a + v * (t / d2);
    }

    frac dist2(const point& p) const{
        auto v = direction(), w = p - a;
        frac t = w.dot(v);
        if(t <= 0) return w.norm2();
        frac d2 = v.norm2();
        if(t >= d2) return b.dist2(p);

        frac c = v.cross(w);
        return c * c / d2;
    }

    ld dist(const point& p) const{ return sqrtl((ld)dist2(p)); }

    result intersect(const _segment& ot) const{
        auto u = direction(), v = ot.direction();
        auto w = ot.a - a;
        frac d = u.cross(v);

        if(d == 0){
            if(u.cross(w) != 0 || v.cross(w) != 0) return {};

            auto [l1, r1] = minmax(a, b, less);
            auto [l2, r2] = minmax(ot.a, ot.b, less);
            auto l = max(l1, l2, less), r = min(r1, r2, less);
            if(less(r, l)) return {};
            return {l == r ? kind::touch : kind::overlap, l, r};
        }

        frac t = w.cross(v) / d, s = w.cross(u) / d;
        if(t < 0 || t > 1 || s < 0 || s > 1) return {};

        auto p = a + u * t;
        if(t == 0 || t == 1 || s == 0 || s == 1) return {kind::touch, p, p};
        return {kind::cross, p, p};
    }

    frac dist2(const _segment& ot) const{
        if(intersect(ot).intersects()) return 0;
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
    static bool on_segment(const point& a, const point& b, const point& p){
        return cross(a, b, p) == 0 && (p - a).dot(p - b) <= 0;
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

    void reverse(){ std::reverse(all(v)); } // O(n)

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

            if(c == 0 && (p - a).dot(p - b) <= 0){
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

        if(l == 0) return on_segment(v[0], v[1], p) ? location::boundary : location::outside;
        if(r == 0) return on_segment(v[0], v[n - 1], p) ? location::boundary : location::outside;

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
