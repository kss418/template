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

// https://github.com/kss418/template/blob/master/docs/Combinatorics.md#comb
template <u64 mod = 998244353>
class _comb{ // mod == prime
private:
    using mint = _mint<mod>;
    vector <mint> fac, ifac;
public:
    _comb(int n = 0){ build(n); } // O(n + log mod)

    void build(int n){ // O(n + log mod)
        fac.resize(n + 1); ifac.resize(n + 1);
        fac[0] = 1;
        for(int i = 1;i <= n;i++) fac[i] = fac[i - 1] * i;
        ifac[n] = fac[n].pow(mod - 2);
        for(int i = n - 1;i >= 0;i--) ifac[i] = ifac[i + 1] * (i + 1);
    }

    u64 comb(int n, int r) const{ // O(1)
        if(n < 0 || r < 0 || n < r) return 0;
        return (fac[n] * ifac[r] * ifac[n - r]).get_value();
    }

    u64 perm(int n, int r) const{ // O(1)
        if(n < 0 || r < 0 || n < r) return 0;
        return (fac[n] * ifac[n - r]).get_value();
    }

    u64 multicomb(int n, int r) const{ // O(1)
        if(n < 0 || r < 0) return 0;
        if(!n) return !r;
        ll total = (ll)n + r - 1;
        return comb((int)total, r);
    }

    u64 multinomial(span<const int> v) const{ // O(k)
        if(ranges::any_of(v, [](int i){ return i < 0; })) return 0;
        int n = 0; mint ret = 1;
        for(int i : v){ n += i; ret *= ifac[i]; }
        return (fac[n] * ret).get_value();
    }

    u64 catalan(int n) const{ // O(1)
        if(n <= 0) return !n;
        return (fac[2 * n] * ifac[n] * ifac[n + 1]).get_value();
    }

    u64 factorial(int n) const{ return fac[n].get_value(); } // O(1)
    u64 inv_factorial(int n) const{ return ifac[n].get_value(); } // O(1)
};

// https://github.com/kss418/template/blob/master/docs/Combinatorics.md#lucas
class _lucas{ // mod == prime
private:
    int mod = 0; vector <int> fac, ifac;

    template <class U>
    int comb_internal(U n, u64 r) const{ // O(log_mod(min(r, n - r)))
        r = min<U>(r, n - r);
        int ret = 1;
        while(r){
            int a = n % mod, b = r % mod;
            if(a < b) return 0;
            ret = (ll)ret * fac[a] % mod * ifac[b] % mod * ifac[a - b] % mod;
            n /= mod; r /= mod;
        }
        return ret;
    }
public:
    _lucas() = default;
    _lucas(int mod){ build(mod); } // O(mod)

    void build(int mod){ // O(mod)
        this->mod = mod; fac.resize(mod); ifac.resize(mod);
        fac[0] = 1;
        for(int i = 1;i < mod;i++) fac[i] = (ll)fac[i - 1] * i % mod;
        ifac[mod - 1] = mod - 1;
        for(int i = mod - 2;i >= 0;i--) ifac[i] = (ll)ifac[i + 1] * (i + 1) % mod;
    }

    int get_mod() const{ return mod; } // O(1)

    int comb(ll n, ll r) const{ // O(log_mod(min(r, n - r)))
        if(n < r || n < 0 || r < 0) return 0;
        return comb_internal((u64)n, r);
    }

    int perm(ll n, ll r) const{ // O(1)
        if(n < 0 || r < 0 || n < r || r >= mod) return 0;
        int rem = n % mod;
        if(rem < r) return 0;
        return (ll)fac[rem] * ifac[rem - r] % mod;
    }

    int multicomb(ll n, ll r) const{ // O(log_mod(min(r, n - 1)))
        if(n < 0 || r < 0) return 0;
        if(!n) return !r;
        return comb_internal((u64)n + r - 1, r);
    }

    int multinomial(span<const ll> v) const{ // O(k log_mod(n))
        i128 n = 0; int ret = 1;
        for(ll i : v){
            if(i < 0) return 0;
            n += i; ret = (ll)ret * comb_internal(n, i) % mod;
            if(!ret) return 0;
        }
        return ret;
    }

    int catalan(ll n) const{ // O(log_mod(n))
        if(n <= 0) return !n;
        u64 total = (u64)n * 2;
        int ret = comb_internal(total, n) - comb_internal(total, n - 1);
        return ret < 0 ? ret + mod : ret;
    }
};

// comb mod lcm(p1^e1, p2^e2, ...)
// https://github.com/kss418/template/blob/master/docs/Combinatorics.md#comb_crt
class _comb_crt{ // Require dynamic_mint, crt, lucas
public:
    using result = _crt::result;
private:
    class prime_power{
    private:
        vector <int> pre, pw; int p, mod = 1;

        int mul(int a, int b) const{ return (ll)a * b % mod; } // O(1)

        template <class U>
        pair<int, U> factorial(U n) const{ // O(log_p(n))
            int ret = 1; U power = 0;
            while(n){
                ret = mul(ret, pre[n % mod]);
                if((n / mod) & 1) ret = mul(ret, pre[mod]);
                n /= p; power += n;
            }
            return {ret, power};
        }

        int ratio(int a, int b, i128 power) const{ // O(log mod)
            if(power >= (int)pw.size()) return 0;
            int inv = _dynamic_mint(b, mod).inv().get_value();
            return mul(mul(a, inv), pw[power]);
        }

        int factorial_ratio(u64 n, u64 r, u64 s = 0) const{ // O(log_p(n) + log mod)
            auto [a, va] = factorial(n);
            auto [b, vb] = factorial(r);
            auto [c, vc] = factorial(s);
            return ratio(a, mul(b, c), va - vb - vc);
        }
    public:
        prime_power(int p, int e) : pw(e), p(p){ // O(p^e)
            for(int i = 0;i < e;i++){
                pw[i] = mod; mod *= p;
            }
            pre.assign(mod + 1, 1);
            for(int i = 1;i <= mod;i++){
                pre[i] = pre[i - 1];
                if(i % p) pre[i] = mul(pre[i], i);
            }
        }

        int get_mod() const{ return mod; } // O(1)

        int comb(ll n, ll r) const{ // O(log_p(n) + log mod)
            if(n < 0 || r < 0 || r > n) return 0;
            return factorial_ratio(n, r, n - r);
        }

        int perm(ll n, ll r) const{ // O(log_p(n) + log mod)
            if(n < 0 || r < 0 || r > n) return 0;
            return factorial_ratio(n, n - r);
        }

        int multicomb(ll n, ll r) const{ // O(log_p(n + r) + log mod)
            if(n < 0 || r < 0) return 0;
            if(!n) return !r;
            return factorial_ratio((u64)n + r - 1, r, n - 1);
        }

        int multinomial(span<const ll> v) const{ // O(k log_p(n) + log mod)
            i128 n = 0, power = 0; int den = 1;
            for(ll i : v){
                if(i < 0) return 0;
                auto [b, vb] = factorial(i);
                n += i; den = mul(den, b); power += vb;
            }
            auto [a, va] = factorial(n);
            return ratio(a, den, va - power);
        }

        int catalan(ll n) const{ // O(log_p(n) + log mod)
            if(n <= 0) return !n;
            return factorial_ratio((u64)n * 2, n, (u64)n + 1);
        }
    };

    unordered_map<int, int> factors;
    vector<pair<prime_power, ll>> c;
    vector<pair<_lucas, ll>> l;
    ll mod = 1;

    ll weight(int m) const{
        ll v = mod / m;
        return v * (ll)_dynamic_mint(v, m).inv().get_value();
    }

    template<class F>
    result query(const F& f) const{
        i128 ret = 0;
        for(const auto& [table, w] : c) ret += (i128)f(table) * w;
        for(const auto& [table, w] : l) ret += (i128)f(table) * w;
        return {_crt::state::known, (ll)(ret % mod), mod};
    }
public:
    void add(int p, int e){ // O(1) expected amortized
        if(e <= 0) return;
        int& cur = factors[p];
        cur = max(cur, e);
    }

    void build(){ // O(sum(p^e))
        c.clear(); l.clear(); mod = 1;
        for(auto [p, e] : factors){
            if(e == 1){
                l.emplace_back(_lucas(p), 0);
                mod *= p;
            }
            else{
                c.emplace_back(prime_power(p, e), 0);
                mod *= c.back().first.get_mod();
            }
        }
        for(auto& [table, w] : c) w = weight(table.get_mod());
        for(auto& [table, w] : l) w = weight(table.get_mod());
    }

    result comb(ll n, ll r) const{ // O(k log n + log M)
        return query([&](const auto& table){ return table.comb(n, r); });
    }

    result perm(ll n, ll r) const{ // O(k log n + log M)
        return query([&](const auto& table){ return table.perm(n, r); });
    }

    result multicomb(ll n, ll r) const{ // O(k log(n + r) + log M)
        return query([&](const auto& table){ return table.multicomb(n, r); });
    }

    result multinomial(span<const ll> v) const{ // O(k * |v| log n + log M)
        return query([&](const auto& table){ return table.multinomial(v); });
    }

    result catalan(ll n) const{ // O(k log n + log M)
        return query([&](const auto& table){ return table.catalan(n); });
    }

    void clear(){ factors.clear(); c.clear(); l.clear(); mod = 1; } // O(sum(p^e))
};
