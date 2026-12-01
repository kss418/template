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

// https://github.com/kss418/template/blob/master/docs/FFT.md#fft
template <size_t sz, integral T = ll>
class _fft{
private:
    using cpd = complex <ld>;
    static constexpr size_t n = sz ? bit_ceil(sz) : 0;
    static void transform(vector <cpd>& v, bool inv){ // O(n log n)
        if(n < 2) return;
        for(ll i = 1, j = 0;i < n;i++){
            ll bit = n >> 1;
            for(;j & bit;bit >>= 1) j ^= bit;
            j ^= bit;
            if(i < j) swap(v[i], v[j]);
        }
        const ld PI = acos(-1.0L);
        for(ll k = 1;k < n;k <<= 1){
            ld a = PI / k * (inv ? 1 : -1);
            cpd w(cos(a), sin(a));
            for(ll i = 0;i < n;i += 2 * k){
                cpd wp(1, 0);
                for(ll j = 0;j < k;j++){
                    cpd l = v[i + j], r = v[i + j + k] * wp;
                    v[i + j] = l + r;
                    v[i + j + k] = l - r;
                    wp *= w;
                }
            }
        }
        if(inv) for(auto& i : v) i /= (ld)n;
    }

    template <integral R>
    static auto make_internal(span<const R> arr){ // O(n log n)
        node ret((int)arr.size());
        for(int i = 0;i < ret.len;i++) ret.v[i] = (ld)arr[i];
        transform(ret.v, 0);
        return ret;
    }
public:
    class node{
        friend class _fft;
    private:
        vector <cpd> v; int len;
        node(int len) : v(n), len(len){}

        vector <cpd> inverse_transform() const{ // O(n log n)
            if(!len) return {};
            auto ret = v; transform(ret, 1);
            return ret;
        }

        vector <ll> inverse_internal() const{ // O(n log n)
            auto tmp = inverse_transform();
            vector <ll> ret(len);
            for(int i = 0;i < len;i++) ret[i] = (ll)round(tmp[i].real());
            return ret;
        }
    public:
        int size() const{ return len; }
        bool empty() const{ return !len; }

        node& operator+=(const node& a){ // O(n)
            for(ll i = 0;i < n;i++) v[i] += a.v[i];
            len = max(len, a.len);
            return *this;
        }

        node& operator*=(const node& a){ // O(n)
            for(ll i = 0;i < n;i++) v[i] *= a.v[i];
            len = len && a.len ? len + (a.len - 1) : 0;
            return *this;
        }

        friend node operator+(node a, const node& b){ a += b; return a; } // O(n)
        friend node operator*(node a, const node& b){ a *= b; return a; } // O(n)
        friend ostream& operator<<(ostream& out, const node& a){ // O(n log n)
            auto ret = a.inverse_internal();
            if(ret.empty()) return out << 0;
            for(ll i = (ll)ret.size() - 1;i >= 0;i--) out << ret[i];
            return out;
        }
    };

    static constexpr size_t capacity(){ return n; }

    node make(span<const T> arr) const{ // O(n log n)
        return make_internal(arr);
    }

    vector <T> inverse(const node& a) const{ // O(n log n)
        auto tmp = a.inverse_transform();
        vector <T> ret(a.len);
        for(int i = 0;i < a.len;i++) ret[i] = (T)round(tmp[i].real());
        return ret;
    }

    vector <ll> inverse_carry(const node& a, ll radix = 10) const{ // O(n log n)
        auto ret = a.inverse_internal();
        if(ret.empty()) return ret;
        i128 c = 0;
        for(auto& i : ret){
            c += i;
            i = (ll)(c % radix);
            c /= radix;
        }
        while(c){
            ret.push_back((ll)(c % radix));
            c /= radix;
        }
        while(ret.size() > 1 && !ret.back()) ret.pop_back();
        return ret;
    }

    node carry(const node& a, ll radix = 10) const{ // O(n log n)
        return make_internal<ll>(inverse_carry(a, radix));
    }
};
