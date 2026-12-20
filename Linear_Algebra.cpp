#include <bits/stdc++.h>
#define all(x) (x).begin(), (x).end()
#define x first
#define y second
using namespace std; using ll = long long; using u64 = uint64_t;
using ld = long double; using pld = pair<ld, ld>;
using i128 = __int128_t; using f128 = __float128;
using pll = pair<ll, ll>; using tll = tuple<ll, ll, ll>;

// https://github.com/kss418/template/blob/master/docs/Linear_Algebra.md#matrix
template <class T = ll>
class _matrix{
private:
    int n, m;
    vector<T> arr;
public:
    _matrix(int n = 0, int m = 0){ clear(n, m); }
    void clear(int n, int m){ // O(nm)
        this->n = n; this->m = m;
        arr.assign((size_t)n * m, T{});
    }

    int rows() const{ return n; }
    int cols() const{ return m; }
    span<T> operator[](int i){ return span<T>(arr).subspan((size_t)i * m, m); } // O(1)
    span<const T> operator[](int i) const{ return span<const T>(arr).subspan((size_t)i * m, m); } // O(1)
    T& at(int i, int j){ return arr[(size_t)i * m + j]; }
    const T& at(int i, int j) const{ return arr[(size_t)i * m + j]; }
    void set(int i, int j, const T& v){ at(i, j) = v; }
    void add(int i, int j, const T& v){ at(i, j) += v; }

    static _matrix id(int n){ // O(n^2)
        _matrix ret(n, n);
        for(int i = 0;i < n;i++) ret.at(i, i) = 1;
        return ret;
    }

    _matrix& operator+=(const _matrix& ot){ // O(nm)
        for(size_t i = 0;i < arr.size();i++) arr[i] += ot.arr[i];
        return *this;
    }

    _matrix& operator-=(const _matrix& ot){ // O(nm)
        for(size_t i = 0;i < arr.size();i++) arr[i] -= ot.arr[i];
        return *this;
    }

    _matrix& operator*=(const _matrix& ot){ return *this = *this * ot; }
    friend _matrix operator+(_matrix a, const _matrix& b){ a += b; return a; }
    friend _matrix operator-(_matrix a, const _matrix& b){ a -= b; return a; }
    friend bool operator==(const _matrix& a, const _matrix& b) = default;

    friend _matrix operator*(const _matrix& a, const _matrix& b){ // O(nmk)
        _matrix ret(a.n, b.m);
        for(int i = 0;i < a.n;i++){
            for(int k = 0;k < a.m;k++){
                const T& v = a.at(i, k);
                if(v == T{}) continue;
                for(int j = 0;j < b.m;j++) ret.at(i, j) += v * b.at(k, j);
            }
        }
        return ret;
    }

    vector<T> operator*(span<const T> v) const{ // O(nm)
        vector<T> ret(n);
        for(int i = 0;i < n;i++){
            for(int j = 0;j < m;j++) ret[i] += at(i, j) * v[j];
        }
        return ret;
    }

    _matrix pow(u64 k) const{ // O(n^3 log k)
        _matrix base = *this, ret = id(n);
        while(k){
            if(k & 1) ret *= base;
            k >>= 1;
            if(k) base *= base;
        }
        return ret;
    }

    _matrix pow_sum(u64 k) const{ // O(n^3 log k)
        if(!k) return _matrix(n, n);
        if(k == 1) return id(n);
        _matrix base = *this, sum = *this, ret(n, n);
        for(k--;k;k >>= 1){
            if(k & 1) ret = sum + base * ret;
            if(k == 1) break;
            sum += base * sum;
            base *= base;
        }
        for(int i = 0;i < n;i++) ret.at(i, i) += T(1);
        return ret;
    }

    _matrix transpose() const{ // O(nm)
        _matrix ret(m, n);
        for(int i = 0;i < n;i++){
            for(int j = 0;j < m;j++) ret.at(j, i) = at(i, j);
        }
        return ret;
    }

    friend ostream& operator<<(ostream& out, const _matrix& cur){
        for(int i = 0;i < cur.n;i++){
            for(int j = 0;j < cur.m;j++) out << cur.at(i, j) << " ";
            out << "\n";
        }
        return out;
    }
};

// https://github.com/kss418/template/blob/master/docs/Linear_Algebra.md#gauss-jordan-elimination
template <class T = i128>
class _gauss : public _matrix<_frac_t<T>>{
public:
    using F = _frac_t<T>;
    static_assert(!integral<F>);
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
    vector<F> b;
    result ans{};

    static bool zero(const F& v, ld eps){
        if constexpr(floating_point<F>) return abs(v) <= eps;
        else return v == F{};
    }

    template <bool full>
    static int reduce(vector<vector<F>>& a, int cols, ld eps, vector<int>* pos = nullptr, F* det = nullptr){
        int n = a.size(), rk = 0;
        for(int j = 0;j < cols && rk < n;j++){
            int p = rk;
            if constexpr(floating_point<F>){
                for(int i = rk + 1;i < n;i++) if(abs(a[i][j]) > abs(a[p][j])) p = i;
                if(zero(a[p][j], eps)) continue;
            }
            else{
                while(p < n && zero(a[p][j], eps)) p++;
                if(p == n) continue;
            }

            swap(a[p], a[rk]);
            F pivot = a[rk][j];
            if(det) *det *= p == rk ? pivot : -pivot;
            int width = a[rk].size();
            a[rk][j] = 1;
            for(int k = j + 1;k < width;k++) a[rk][k] /= pivot;
            for(int i = full ? 0 : rk + 1;i < n;i++){
                if(i == rk || a[i][j] == F{}) continue;
                F v = a[i][j]; a[i][j] = 0;
                for(int k = j + 1;k < width;k++) a[i][k] -= v * a[rk][k];
            }
            if(pos) (*pos)[j] = rk;
            rk++;
        }
        return rk;
    }

    vector<vector<F>> copy(int extra = 0) const{
        int n = this->rows(), m = this->cols();
        vector<vector<F>> a(n, vector<F>(m + extra));
        for(int i = 0;i < n;i++){
            for(int j = 0;j < m;j++) a[i][j] = this->at(i, j);
        }
        return a;
    }
public:
    _gauss(int n = 0, int m = 0) : _matrix<F>(n, m), b(n){}
    explicit _gauss(const _matrix<T>& mat) : _gauss(mat.rows(), mat.cols()){ // O(nm)
        for(int i = 0;i < mat.rows();i++){
            for(int j = 0;j < mat.cols();j++) this->set(i, j, mat.at(i, j));
        }
    }

    int rank(ld eps = 1e-12L) const{ // O(nm min(n, m))
        auto a = copy();
        return reduce<false>(a, this->cols(), eps);
    }

    F det(ld eps = 1e-12L) const{ // O(n^3)
        auto a = copy();
        F ret = 1;
        if(reduce<false>(a, this->cols(), eps, nullptr, &ret) != this->rows()) return F{};
        return ret;
    }

    optional<_matrix<F>> inverse(ld eps = 1e-12L) const{ // O(n^3)
        int n = this->rows();
        auto a = copy(n);
        for(int i = 0;i < n;i++) a[i][n + i] = 1;
        if(reduce<true>(a, n, eps) != n) return nullopt;
        _matrix<F> ret(n, n);
        for(int i = 0;i < n;i++){
            for(int j = 0;j < n;j++) ret.at(i, j) = a[i][n + j];
        }
        return ret;
    }

    void clear(){ clear(this->rows(), this->cols()); }
    void clear(int n, int m){
        _matrix<F>::clear(n, m);
        b.assign(n, F{}); ans = {};
    }

    void make(span<const span<const F>> v){
        clear(v.size(), v.empty() ? 0 : (int)v.front().size() - 1);
        for(int i = 0;i < this->rows();i++) set_row(i, v[i]);
    }

    vector<F> get_row(int cy) const{ // O(m)
        int m = this->cols();
        vector<F> ret(m + 1);
        for(int i = 0;i < m;i++) ret[i] = this->at(cy, i);
        ret[m] = b[cy];
        return ret;
    }
    void set_row(int cy, span<const F> v){ // O(m)
        int m = this->cols();
        for(int i = 0;i < m;i++) this->set(cy, i, v[i]);
        b[cy] = v[m];
    }
    void set_b(int cy, const F& v){ b[cy] = v; } // O(1)

    void build(bool with_basis = 0, ld eps = 1e-12L){ // O(n * m * min(n, m) + m * free_count) with basis
        int n = this->rows(), m = this->cols();
        auto tmp = copy(1);
        for(int i = 0;i < n;i++) tmp[i][m] = b[i];
        vector <int> pos(m, -1);
        int cy = reduce<true>(tmp, m, eps, &pos);

        ans = {}; ans.rk = cy; ans.value.resize(m);
        ans.status = cy == m ? state::unique : state::multiple;
        for(int i = cy;i < n;i++){
            if(zero(tmp[i][m], eps)) continue;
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

// https://github.com/kss418/template/blob/master/docs/Linear_Algebra.md#gf2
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
    void clear(){ for(auto& i : bs) i.reset(); ans = {}; } // O(nB)
    void clear(int n){ bs.assign(n, {}); ans = {}; } // O(nB)
    void make(span<const bitset<m + 1>> v){ bs.assign(v.begin(), v.end()); ans = {}; } // O(nB)

    int rows() const{ return bs.size(); } // O(1)
    int cols() const{ return m; } // O(1)
    const bitset <m + 1>& get_row(int cy) const{ return bs[cy]; } // O(1)
    void set_row(int cy, const bitset <m + 1>& v){ bs[cy] = v; }
    void set_a(int cy, int cx, bool v){ bs[cy][cx] = v; }
    void set_b(int cy, bool v){ bs[cy][m] = v; }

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
            auto& v = ans.basis.emplace_back(); v[j] = 1;
            for(int i = 0;i < m;i++) if(pos[i] != -1) v[i] = arr[pos[i]][j];
        }
    }

    const result& ret() const{ return ans; } // O(1)
};

// https://github.com/kss418/template/blob/master/docs/Linear_Algebra.md#xor_basis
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
