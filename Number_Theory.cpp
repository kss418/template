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

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#modint
template <u64 mod> requires (mod > 0)
class _mint{
private:
    using mint = _mint;
    using u128 = __uint128_t;
    u64 v;
public:
    constexpr _mint(i128 v = 0) : v(norm(v)){}
    static constexpr u64 get_mod(){ return mod; }
    constexpr u64 get_value() const{ return v; }
    static constexpr u64 norm(i128 x){ x %= mod; return (u64)(x < 0 ? x + mod : x); }
    static constexpr tuple <u64, i128, i128> gcd(u64 a, u64 b){
        if(!b) return {a, 1, 0};
        auto [g, x, y] = gcd(b, a % b);
        return {g, y, x - (a / b) * y};
    }

    constexpr mint inv() const{
        assert(v);
        auto [g, x, y] = gcd(v, mod);
        assert(g == 1);
        return mint(x);
    }

    constexpr mint pow(u64 e) const{
        mint a = *this, ret(1);
        while(e){
            if(e & 1) ret *= a;
            a *= a; e >>= 1;
        }
        return ret;
    }

    constexpr mint& operator+=(const mint& a){
        u64 b = a.v;
        if(v >= mod - b) v -= mod - b;
        else v += b;
        return *this;
    }

    constexpr mint& operator-=(const mint& a){
        u64 b = a.v;
        if(v < b) v += mod - b;
        else v -= b;
        return *this;
    }

    constexpr mint& operator*=(const mint& a){ v = (u64)((u128)v * a.v % mod); return *this; }
    constexpr mint& operator/=(const mint& a){ return *this *= a.inv(); }
    friend constexpr mint operator+(mint a, const mint& b){ return a += b; }
    friend constexpr mint operator-(mint a, const mint& b){ return a -= b; }
    friend constexpr mint operator*(mint a, const mint& b){ return a *= b; }
    friend constexpr mint operator/(mint a, const mint& b){ return a /= b; }
    friend constexpr bool operator==(const mint& a, const mint& b){ return a.v == b.v; }
    constexpr mint operator+() const{ return *this; }
    constexpr mint operator-() const{ auto ret = *this; ret.v = v ? mod - v : 0; return ret; }
    friend ostream& operator<<(ostream& out, const mint& a){ return out << a.v; }
    friend istream& operator>>(istream& in, mint& a){ ll v; if(in >> v) a = v; return in; }
};

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#dynamic-modint
class _dynamic_mint{
private:
    using mint = _dynamic_mint;
    using u128 = __uint128_t;
    u64 mod = 1, v = 0;
    template <class T> static constexpr bool arg = integral<T> || same_as<T, mint>;
    template <class A, class B> static constexpr bool args = arg<A> && arg<B> && (same_as<A, mint> || same_as<B, mint>);
    static constexpr u64 val(i128 a, u64 mod){ return norm(a, mod); }
    static constexpr u64 val(const mint& a, u64 mod){ assert(a.mod == mod); return a.v; }
    template <class A, class B>
    static constexpr mint cast(const A& a, const B& b){
        if constexpr(same_as<A, mint>) return a;
        else return mint((i128)a, b.mod);
    }
public:
    constexpr _dynamic_mint() = default;
    constexpr _dynamic_mint(i128 v, u64 mod) : mod(mod), v(norm(v, mod)){}
    constexpr u64 get_mod() const{ return mod; }
    constexpr u64 get_value() const{ return v; }
    static constexpr u64 norm(i128 x, u64 m){ x %= m; return (u64)(x < 0 ? x + m : x); }
    static constexpr tuple <u64, i128, i128> gcd(u64 a, u64 b){
        if(!b) return {a, 1, 0};
        auto [g, x, y] = gcd(b, a % b);
        return {g, y, x - (a / b) * y};
    }

    constexpr mint inv() const{
        assert(v);
        auto [g, x, y] = gcd(v, mod);
        assert(g == 1);
        return mint(x, mod);
    }

    constexpr mint pow(u64 e) const{
        mint a = *this, ret(1, mod);
        while(e){
            if(e & 1) ret *= a;
            a *= a; e >>= 1;
        }
        return ret;
    }

    template <class T> requires arg<T>
    constexpr mint& operator+=(const T& a){
        u64 b = val(a, mod);
        if(v >= mod - b) v -= mod - b;
        else v += b;
        return *this;
    }

    template <class T> requires arg<T>
    constexpr mint& operator-=(const T& a){
        u64 b = val(a, mod);
        if(v < b) v += mod - b;
        else v -= b;
        return *this;
    }

    template <class T> requires arg<T>
    constexpr mint& operator*=(const T& a){ v = (u64)((u128)v * val(a, mod) % mod); return *this; }
    template <class T> requires arg<T>
    constexpr mint& operator/=(const T& a){ return *this *= mint(val(a, mod), mod).inv(); }

    template <class A, class B> requires args<A, B>
    friend constexpr mint operator+(const A& a, const B& b){ return cast(a, b) += b; }
    template <class A, class B> requires args<A, B>
    friend constexpr mint operator-(const A& a, const B& b){ return cast(a, b) -= b; }
    template <class A, class B> requires args<A, B>
    friend constexpr mint operator*(const A& a, const B& b){ return cast(a, b) *= b; }
    template <class A, class B> requires args<A, B>
    friend constexpr mint operator/(const A& a, const B& b){ return cast(a, b) /= b; }
    template <class A, class B> requires args<A, B>
    friend constexpr bool operator==(const A& a, const B& b){
        auto l = cast(a, b), r = cast(b, a);
        return l.mod == r.mod && l.v == r.v;
    }

    template <integral T>
    constexpr mint& operator=(T a){ v = norm((i128)a, mod); return *this; }
    constexpr mint operator+() const{ return *this; }
    constexpr mint operator-() const{ auto ret = *this; ret.v = v ? mod - v : 0; return ret; }
    friend ostream& operator<<(ostream& out, const mint& a){ return out << a.v; }
    friend istream& operator>>(istream& in, mint& a){ ll v; if(in >> v) a = v; return in; }
};

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#sieve-of-eratosthenes
template <size_t n>
class _es{
public:
    static constexpr size_t sz = (n >> 1) + 1;
private:
    bitset <sz> bs;
    vector <int> prime;
public:
    _es(){ build(); }

    void build(){ // O(n log log n)
        prime.clear(); bs.reset();
        if(n >= 2) prime.push_back(2);
        bs.set(0);
        for(int i = 3;i <= n;i += 2){
            if(bs[i >> 1]) continue;
            prime.push_back(i);
            for(ll j = 1ll * i * i;j <= (ll)n;j += 2ll * i) bs.set(j >> 1);
        }
    }

    const vector<int>& ret() const{ return prime; } // O(1)
    int count() const{ return prime.size(); } // O(1)
    int count(int l, int r) const{ // O(log pi(n))
        if(l > r) return 0;
        return upper_bound(all(prime), r) - lower_bound(all(prime), l);
    }
    template <class F>
    void it_prime(const F& f) const{ for(auto& p : prime) f(p); } // O(pi(n))
    bool is_prime(int x) const{ // O(1)
        if(x == 2) return 1;
        if(x < 2 || x % 2 == 0) return 0;
        return !bs[x >> 1];
    }
};

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#segmented-sieve
template <size_t n>
class _es_segment : public _es<n>{
private:
    ll l = 0, r = -1;
    vector<bool> bs;
    vector<ll> prime;
public:
    _es_segment() = default;
    _es_segment(ll l, ll r){ build(l, r); }

    void build(){ build(l, r); } // O(w log log r + pi(sqrt r))
    void build(ll l, ll r){ // O(w log log r + pi(sqrt r))
        this->l = l; this->r = r; prime.clear();
        if(l > r){ bs.clear(); return; }
        bs.assign(r - l + 1, false);
        ll lo = max(l, 2ll);
        for(int p : _es<n>::ret()){
            ll square = 1ll * p * p;
            if(square > r) break;
            ll first = max(square, ((lo + p - 1) / p) * p);
            for(ll v = first;v <= r;v += p) bs[v - l] = true;
        }
        for(ll v = lo;v <= r;v++) if(!bs[v - l]) prime.push_back(v);
    }

    const vector<ll>& ret() const{ return prime; } // O(1)
    ll count() const{ return prime.size(); } // O(1)
    ll count(ll l, ll r) const{ // O(log k)
        if(l > r) return 0;
        return upper_bound(all(prime), r) - lower_bound(all(prime), l);
    }
    template <class F>
    void it_prime(const F& f) const{ for(auto p : prime) f(p); } // O(k)
    bool is_prime(ll x) const{ return x >= 2 && !bs[x - l]; } // O(1)
};

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#gcd
namespace _gcd{
    constexpr tll build(ll a, ll b){ // O(log max(|a|, |b|))
        i128 g = a, r = b, x = 1, y = 0, nx = 0, ny = 1;
        while(r){
            i128 q = g / r, tmp = g % r;
            g = r; r = tmp;
            tmp = x - q * nx; x = nx; nx = tmp;
            tmp = y - q * ny; y = ny; ny = tmp;
        }
        if(g < 0){ g = -g; x = -x; y = -y; }
        return {(ll)g, (ll)x, (ll)y};
    }

    constexpr ll ret(ll a, ll b){ // O(log max(|a|, |b|))
        i128 x = a, y = b;
        while(y){ i128 tmp = x % y; x = y; y = tmp; }
        return (ll)(x < 0 ? -x : x);
    }

    constexpr ll inv(ll a, ll mod){ // O(log mod)
        auto [g, x, y] = build(a, mod);
        if(g != 1) return -1;
        x %= mod;
        return x < 0 ? x + mod : x;
    }

    constexpr optional<pll> solve(ll a, ll b, ll mod){ // O(log mod)
        auto [g, x, y] = build(a, mod);
        if(b % g) return nullopt;
        ll period = mod / g;
        i128 value = (i128)x * (b / g) % period;
        if(value < 0) value += period;
        return pll{(ll)value, period};
    }
}

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#crt
class _crt{
public:
    enum class state{ known, inconsistent };
    class result{
    private:
        state status;
        ll value, mod;
    public:
        result(state status = state::known, ll value = 0, ll mod = 1) : status(status), value(value), mod(mod){}
        bool inconsistent() const{ return status == state::inconsistent; } // O(1)
        ll get_value() const{ return value; } // O(1)
        ll get_mod() const{ return mod; } // O(1)

        optional<ll> min_ge(ll l) const{ // O(1)
            if(inconsistent()) return nullopt;
            i128 v = (i128)l + _dynamic_mint::norm((i128)value - l, mod);
            if(v > LLONG_MAX) return nullopt;
            return (ll)v;
        }

        optional<ll> max_le(ll r) const{ // O(1)
            if(inconsistent()) return nullopt;
            i128 v = (i128)r - _dynamic_mint::norm((i128)r - value, mod);
            if(v < LLONG_MIN) return nullopt;
            return (ll)v;
        }

        i128 count(ll l, ll r) const{ // O(1)
            auto start = min_ge(l);
            if(!start || *start > r) return 0;
            return ((i128)r - *start) / mod + 1;
        }
    };

private:
    vector <_dynamic_mint> arr;
    result ans;
    static tll gcd(ll a, ll b){
        if(!b) return {a, 1, 0};
        auto [g, x, y] = gcd(b, a % b);
        return {g, y, x - (a / b) * y};
    }

    static result merge(const result& a, const _dynamic_mint& b){
        ll b_mod = b.get_mod();
        auto [g, cx, cy] = gcd(a.get_mod(), b_mod);
        ll diff = (ll)b.get_value() - a.get_value();
        if(diff % g) return {state::inconsistent, 0, 0};
        i128 mod = (i128)a.get_mod() / g * b_mod;
        ll m = b_mod / g, k = (ll)((i128)(diff / g) * cx % m);
        if(k < 0) k += m;
        ll v = (ll)((i128)a.get_value() + (i128)a.get_mod() * k);
        return {state::known, v, (ll)mod};
    }
public:
    void add(ll a, ll m){ arr.emplace_back(a, m); } // O(1) amortized
    void add(pll a){ arr.emplace_back(a.x, a.y); } // O(1) amortized
    void add(const _dynamic_mint& a){ arr.push_back(a); } // O(1) amortized
    void clear(){ arr.clear(); ans = {}; } // O(n)

    void build(){ // O(n log M)
        ans = {};
        for(const auto& i : arr){
            ans = merge(ans, i);
            if(ans.inconsistent()) break;
        }
    }

    const result& ret() const{ return ans; } // O(1)
};

//Pollard Rho
// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#pollard-rho
class _pr{
private:
    using u128 = __uint128_t;
    mt19937_64 rnd;
    static constexpr u64 small_primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

    static constexpr u64 mul_mod(u64 a, u64 b, u64 mod){ return (u128)a * b % mod; }
    static constexpr u64 pow_mod(u64 a, u64 b, u64 mod){
        u64 ret = 1; a %= mod;
        while(b){
            if(b & 1) ret = mul_mod(a, ret, mod);
            a = mul_mod(a, a, mod);
            b >>= 1ll;
        }
        return ret;
    }

    static constexpr u64 f(u64 x, u64 c, u64 mod){ return ((u128)x * x + c) % mod; }

    u64 pollard(u64 n){
        for(u64 p : small_primes) if(n % p == 0) return p;
        uniform_int_distribution<u64> rx(2, n - 2), rc(1, n - 1);
        auto diff = [](u64 a, u64 b){ return a > b ? a - b : b - a; };

        while(1){
            u64 b = rx(rnd), c = rc(rnd), g = 1;
            for(u64 len = 1;g == 1;len *= 2){
                u64 a = b;
                for(u64 i = 0;i < len && g == 1;){
                    u64 start = b, product = 1, cnt = min<u64>(128, len - i);
                    for(u64 j = 0;j < cnt;j++){
                        b = f(b, c, n);
                        product = mul_mod(product, diff(a, b), n);
                    }
                    g = gcd(product, n);
                    if(g == n){
                        do{
                            start = f(start, c, n);
                            g = gcd(diff(a, start), n);
                        }while(g == 1);
                    }
                    i += cnt;
                }
            }
            if(g != n) return g;
        }
    }

    void dnc(u64 n, vector<u64>& ret){
        if(n == 1) return;
        if(is_prime(n)){
            ret.push_back(n);
            return;
        }

        u64 p = pollard(n);
        dnc(p, ret); dnc(n / p, ret);
    }
public:
    _pr() : rnd((u64)chrono::steady_clock::now().time_since_epoch().count()){}

    static constexpr bool is_prime(u64 n){
        if(n < 2) return 0;
        for(u64 i : small_primes){
            if(n == i) return 1;
            if(n % i == 0) return 0;
        }

        u64 d = n - 1, s = 0;
        while((d & 1) == 0) d >>= 1ll, ++s;

        auto chk = [&](u64 a) -> bool{
            if(a % n == 0) return 0;
            u64 x = pow_mod(a, d, n);
            if(x == 1 || x == n - 1) return 0;
            for(u64 r = 1;r < s;r++){
                x = mul_mod(x, x, n);
                if(x == n - 1) return 0;
            }
            return 1;
        };

        for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
            if (chk(a)) return 0;
        }
        return 1;
    }

    vector <u64> factorize(u64 n){ // Expected O(n^(1/4))
        if(n <= 1) return {};
        vector<u64> ret;
        dnc(n, ret);
        sort(all(ret));
        return ret;
    }

    vector <pair<u64, int>> factorize_cnt(u64 n){ // Expected O(n^(1/4))
        auto f = factorize(n);
        vector<pair<u64, int>> ret;
        for(u64& p : f){
            if(ret.empty() || ret.back().x != p) ret.push_back({p, 1});
            else ret.back().y++;
        }
        return ret;
    }

    template <class F>
    void it_factor(u64 n, const F& f){ // Expected O(n^(1/4))
        for(auto [p, e] : factorize_cnt(n)) f(p, e);
    }

    u64 order(u64 a, u64 m){ // Expected O(m^(1/4))
        vector<pair<u64, int>> factors;
        return order(a, m, factors);
    }

    u64 order(u64 a, u64 m, vector<pair<u64, int>>& factors){ // Expected O(m^(1/4))
        factors.clear();
        if(!m || gcd(a, m) != 1) return 0;
        u64 ret = phi(m);
        factors = factorize_cnt(ret);
        for(auto& [p, e] : factors){
            while(e && pow_mod(a, ret / p, m) == 1){
                ret /= p; e--;
            }
        }
        erase_if(factors, [](const auto& v){ return !v.y; });
        return ret;
    }

    template <class F>
    void it_divisor(u64 n, const F& f){ // Expected O(n^(1/4) + d)
        if(n) it_divisor(factorize_cnt(n), f);
    }

    template <class F>
    static void it_divisor(span<const pair<u64, int>> fc, const F& f){ // O(d)
        auto dfs = [&](auto&& self, int idx, u64 v){
            if(idx == (int)fc.size()){ f(v); return; }
            auto [p, e] = fc[idx];
            self(self, idx + 1, v);
            for(int i = 0;i < e;i++) self(self, idx + 1, v *= p);
        };
        dfs(dfs, 0, 1);
    }

    vector<u64> divisor(u64 n){ // Expected O(n^(1/4) + d log d)
        if(!n) return {};
        return divisor(factorize_cnt(n));
    }

    static vector<u64> divisor(span<const pair<u64, int>> fc){ // O(d log d)
        vector<u64> ret;
        ret.reserve(divisor_num(fc));
        it_divisor(fc, [&](u64 v){ ret.push_back(v); });
        sort(all(ret));
        return ret;
    }

    u64 phi(u64 n){ return n ? phi(factorize_cnt(n)) : 0; }
    static constexpr u64 phi(span<const pair<u64, int>> fc){ // O(sum of exponents)
        u64 ret = 1;
        for(auto [p, c] : fc){
            ret *= p - 1;
            for(int i = 1;i < c;i++) ret *= p;
        }
        return ret;
    }

    int mobius(u64 n){ return n <= 1 ? (int)n : mobius(factorize_cnt(n)); }
    static constexpr int mobius(span<const pair<u64, int>> fc){ // O(fc.size())
        for(auto [p, c] : fc) if(c >= 2) return 0;
        return fc.size() % 2 ? -1 : 1;
    }

    int divisor_num(u64 n){ return n ? divisor_num(factorize_cnt(n)) : 0; }
    static constexpr int divisor_num(span<const pair<u64, int>> fc){ // O(fc.size())
        int ret = 1;
        for(auto [p, c] : fc) ret *= c + 1;
        return ret;
    }

    u128 divisor_sum(u64 n){ return n ? divisor_sum(factorize_cnt(n)) : 0; }
    static constexpr u128 divisor_sum(span<const pair<u64, int>> fc){ // O(sum of exponents)
        u128 ret = 1;
        for(auto [p, c] : fc){
            u128 now = 1, cur = 1;
            for(int i = 0;i < c;i++){
                cur *= p;
                now += cur;
            }
            ret *= now;
        }
        return ret;
    }
};

//이산 로그
// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#discrete-logarithm
class _dlog{
private:
    struct table{
        ll p, pk, weight;
        int mx;
        map <u64, int> num;
        _dynamic_mint step;
    };

    vector <table> tables;
    _dynamic_mint a_mod, inv_a;
    ll m = 0, order = 0;

    ll bsgs(_dynamic_mint cur, const table& t) const{ // O(sqrt(p) log p)
        for(int i = 0;i < t.mx;i++){
            auto it = t.num.find(cur.get_value());
            if(it != t.num.end()) return 1LL * i * t.mx + it->y;
            cur *= t.step;
        }
        return -1;
    }

    void build_table(ll p, int e){ // O(log m + sqrt(p) log p)
        ll root = (ll)sqrtl((ld)p);
        if((i128)root * root < p) root++;
        int mx = (int)root;
        ll pk = 1;
        for(int i = 0;i < e;i++) pk *= p;

        auto base = a_mod.pow(order / p);
        ll q = order / pk;
        ll weight = q * _dynamic_mint(q, pk).inv().get_value();
        auto& t = tables.emplace_back(table{p, pk, weight, mx, {}, base.pow(mx).inv()});
        _dynamic_mint cur(1, m);
        for(int i = 0;i < mx;i++){
            t.num.try_emplace(cur.get_value(), i);
            cur *= base;
        }
    }

    ll lift(const _dynamic_mint& b_mod, const table& t) const{
        ll p = t.p, sum = 0;
        for(ll mul = 1;mul < t.pk;mul *= p){
            auto shifted = b_mod * inv_a.pow(sum);
            auto target = shifted.pow(order / (mul * p));
            ll now = bsgs(target, t);
            if(now == -1) return -1;
            sum += now * mul;
        }
        return sum;
    }
public:
    _dlog() = default;
    _dlog(ll a, ll m){ build(a, m); }
    void build(ll a, ll m){ // Expected O(m^(1/4) + sum sqrt(p) log p)
        this->m = m;
        order = 0; tables.clear();
        if(m <= 1) return;

        a_mod = _dynamic_mint(a, m);
        _pr pr;
        vector<pair<u64, int>> factors;
        order = pr.order(a_mod.get_value(), m, factors);
        if(!order) return;
        inv_a = a_mod.inv();
        for(auto [p, e] : factors) build_table(p, e);
    }

    ll ret(ll b) const{
        if(m == 1) return 0;
        if(!order) return -1;

        _dynamic_mint b_mod(b, m);
        if(gcd(b_mod.get_value(), b_mod.get_mod()) != 1) return -1;

        ll result = 0;
        for(const auto& t : tables){
            ll sum = lift(b_mod, t);
            if(sum == -1) return -1;
            result = (result + (i128)sum * t.weight) % order;
        }
        return a_mod.pow(result) == b_mod ? result : -1;
    }
};

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#linear-sieve
class _ls{
private:
    vector <int> lp, prime, vphi, vmu;
public:
    static constexpr int with_phi = 1, with_mobius = 2;

    _ls() = default;
    _ls(int n, int flag = 0){ build(n, flag); }

    void build(int n, int flag = 0){ // O(n)
        bool do_phi = flag & with_phi, do_mu = flag & with_mobius;
        prime.clear(); vphi.clear(); vmu.clear();
        lp.assign(n + 1, 0);
        if(n >= 3) prime.reserve((int)(n / log((ld)n)) + 10);
        if(do_phi){ vphi.assign(n + 1, 0); if(n >= 1) vphi[1] = 1; }
        if(do_mu){ vmu.assign(n + 1, 0); if(n >= 1) vmu[1] = 1; }

        for(int i = 2;i <= n;i++){
            if(!lp[i]){
                lp[i] = i;
                prime.push_back(i);
                if(do_phi) vphi[i] = i - 1;
                if(do_mu) vmu[i] = -1;
            }

            int least = lp[i];
            for(int p : prime){
                ll x = 1ll * p * i;
                if(x > n) break;
                lp[x] = p;

                if(p == least){
                    if(do_phi) vphi[x] = vphi[i] * p;
                    if(do_mu) vmu[x] = 0;
                    break;
                }
                if(do_phi) vphi[x] = vphi[i] * (p - 1);
                if(do_mu) vmu[x] = -vmu[i];
            }
        }
    }

    const vector<int>& ret() const{ return prime; } // O(1)
    int count() const{ return prime.size(); } // O(1)
    int count(int l, int r) const{ // O(log pi(n))
        if(l > r) return 0;
        return upper_bound(all(prime), r) - lower_bound(all(prime), l);
    }
    template <class F>
    void it_prime(const F& f) const{ for(int p : prime) f(p); } // O(pi(n))
    bool is_prime(int x) const{ x = abs(x); return x >= 2 && lp[x] == x; } // O(1)

    template <class F>
    void it_factor(int x, const F& f) const{ // O(log |x|)
        if(!x) return;
        x = abs(x);
        while(x != 1){
            int p = lp[x], c = 0;
            do{ x /= p; c++; }while(lp[x] == p);
            f(p, c);
        }
    }

    vector <int> factorize(int x) const{ // 소인수분해
        if(!x) return {};
        x = abs(x);
        vector <int> ret;
        while(x != 1){
            ret.push_back(lp[x]);
            x /= lp[x];
        }
        return ret;
    }

    vector <pair<int, int>> factorize_cnt(int x) const{ // p^c 꼴로 소인수분해
        vector <pair<int, int>> ret;
        it_factor(x, [&](int p, int c){ ret.emplace_back(p, c); });
        return ret;
    }

    int divisor_num(int x) const{ // 약수의 개수
        if(!x) return 0;
        int ret = 1;
        it_factor(x, [&](int, int c){ ret *= c + 1; });
        return ret;
    }

    ll divisor_sum(int x) const{ // 약수의 합
        if(!x) return 0;
        ll ret = 1;
        it_factor(x, [&](int p, int c){
            ll sum = 1, cur = 1;
            for(int i = 0;i < c;i++){
                cur *= p;
                sum += cur;
            }
            ret *= sum;
        });
        return ret;
    }

    template <class F>
    void it_divisor(int x, const F& f) const{ // O(log |x| + d)
        if(!x) return;
        auto fc = factorize_cnt(x);
        auto dfs = [&](auto&& self, int idx, int v){
            if(idx == (int)fc.size()){ f(v); return; }
            auto [p, e] = fc[idx];
            self(self, idx + 1, v);
            for(int i = 0;i < e;i++) self(self, idx + 1, v *= p);
        };
        dfs(dfs, 0, 1);
    }

    vector <int> divisor(int x) const{ // O(log |x| + d log d)
        vector <int> ret;
        it_divisor(x, [&](int v){ ret.push_back(v); });
        sort(all(ret));
        return ret;
    }

    int phi(int x) const{ return x ? vphi[abs(x)] : 0; } // O(1)
    int mobius(int x) const{ return x ? vmu[abs(x)] : 0; } // O(1)
};

// Prime Tower
// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#prime-tower
class _pt{
private:
    using result = _crt::result;
    vector <ll> arr, mods; _crt crt;
    _pr pr;

    ll capped(int cur, ll cap) const{
        if(cur + 1 == arr.size()) return min(arr[cur], cap);
        if(cap == 1) return 1;
        ll e = capped(cur + 1, bit_width((u64)cap - 1));
        ll ret = 1;
        while(e-- && ret < cap) ret *= min(arr[cur], cap);
        return min(ret, cap);
    }

    ll cal(int cur, ll mod){
        if(mod == 1) return 0;
        if(cur + 1 == arr.size()) return arr[cur] % mod;
        ll cap = bit_width((u64)mod - 1);
        u64 e = capped(cur + 1, cap);
        if(e == cap){
            u64 phi = pr.phi(mod);
            e = phi + cal(cur + 1, phi);
        }
        return _dynamic_mint(arr[cur], mod).pow(e).get_value();
    }
public:
    void add(ll v){ // O(1)
        if(!arr.empty() && arr.back() <= 1) return;
        arr.push_back(v);
    }

    void add_mod(ll p, ll e){ // O(e)
        ll mod = 1;
        for(int i = 1;i <= e;i++) mod *= p;
        mods.push_back(mod);
    }

    void add_mod(ll m){ // Expected O(m^(1/4))
        pr.it_factor(m, [&](u64 p, int e){ add_mod(p, e); });
    }

    void clear(){ arr.clear(); mods.clear(); crt.clear(); } // O(n)
    void build(){
        crt.clear();
        for(ll mod : mods) crt.add(cal(0, mod), mod);
        crt.build();
    }

    const result& ret() const{ return crt.ret(); } // O(1)
};

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#floor-sum
namespace floor_sum{
    constexpr i128 ret(ll n, ll m, ll a, ll b){ // O(log m)
        using u128 = __uint128_t;
        u128 ret = 0;
        while(n){
            ll qa = a / m, qb = b / m;
            a %= m; b %= m;
            if(a < 0){ a += m; qa--; }
            if(b < 0){ b += m; qb--; }
            ret += (u128)n * (n - 1) / 2 * qa + (u128)n * qb;
            i128 cur = (i128)a * n + b;
            if(cur < m) break;
            n = cur / m; b = cur % m;
            swap(a, m);
        }
        return (i128)ret;
    }
}

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#quotient
namespace _quotient{
    template <class F>
    void it(ll n, const F& f){ // O(sqrt(n))
        for(ll l = 1;l <= n;){
            ll v = n / l, r = n / v;
            f(l, r, v);
            if(r == n) break;
            l = r + 1;
        }
    }

    template <class F>
    void it(ll n, ll m, const F& f){ // O(sqrt(n) + sqrt(m))
        ll limit = min(n, m);
        for(ll l = 1;l <= limit;){
            ll a = n / l, b = m / l, r = min(n / a, m / b);
            f(l, r, a, b);
            if(r == limit) break;
            l = r + 1;
        }
    }
}

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#frac
template <signed_integral T = i128>
class _frac{
    T p, q;
    template <bool Add, class F>
    _frac& calc(const _frac& a, const F& f){
        T r = a.p, s = a.q; f(r, s);
        if constexpr(Add){
            T g = gcd(q, s);
            T num = p * (s / g) + r * (q / g);
            T h = gcd(num, g);
            q = (q / g) * (s / h);
            p = num / h;
        }
        else{
            T g = gcd(p, s);
            T h = gcd(r, q);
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
        T g = gcd(p, q);
        this->p = p / g; this->q = q / g;
    }

    T num() const{ return p; }
    T den() const{ return q; }
    ld to_ld() const{ return (ld)p / (ld)q; }
    explicit operator ld() const{ return to_ld(); }
    _frac abs() const{ return p < 0 ? -*this : *this; }
    int sign() const{ return (p > 0) - (p < 0); }
    bool is_integer() const{ return q == 1; }
    T trunc() const{ return p / q; }
    T round() const{
        T r = p % q;
        if(r < 0) r = -r;
        return trunc() + (r >= q - r ? sign() : 0);
    }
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

template <class T>
using _frac_t = decltype([]{
    if constexpr(signed_integral<T>) return _frac<T>();
    else return T();
}());
