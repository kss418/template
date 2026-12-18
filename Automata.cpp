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

// https://github.com/kss418/template/blob/master/docs/Automata.md#alphabet
namespace alphabet{
    class lowercase{
    public:
        static constexpr int size = 26;
        static constexpr int encode(unsigned char c){
            return c - 'a';
        }
        static constexpr unsigned char decode(int i){
            return 'a' + i;
        }
    };

    class uppercase{
    public:
        static constexpr int size = 26;
        static constexpr int encode(unsigned char c){
            return c - 'A';
        }
        static constexpr unsigned char decode(int i){
            return 'A' + i;
        }
    };

    class digits{
    public:
        static constexpr int size = 10;
        static constexpr int encode(unsigned char c){
            return c - '0';
        }
        static constexpr unsigned char decode(int i){
            return '0' + i;
        }
    };

    class alnum{
    public:
        static constexpr int size = 62;
        static constexpr int encode(unsigned char c){
            if('0' <= c && c <= '9') return c - '0';
            if('A' <= c && c <= 'Z') return 10 + c - 'A';
            return 36 + c - 'a';
        }
        static constexpr unsigned char decode(int i){
            if(i < 10) return '0' + i;
            if(i < 36) return 'A' + i - 10;
            return 'a' + i - 36;
        }
    };

    class bytes{
    public:
        static constexpr int size = 256;
        static constexpr int encode(unsigned char c){ return c; }
        static constexpr unsigned char decode(int i){
            return static_cast<unsigned char>(i);
        }
    };

    template <class Alphabet, class T = int>
    vector <T> tf(const string& s){ // O(|s|)
        vector <T> ret; ret.reserve(s.size());
        for(unsigned char c : s) ret.push_back(static_cast<T>(Alphabet::encode(c)));
        return ret;
    }
}

// https://github.com/kss418/template/blob/master/docs/Automata.md#trie
template <class Alphabet = alphabet::lowercase>
class _trie{ // 0-based index
private:
    vector <array<int, Alphabet::size>> adj;
    vector <int> cnt, pass;
    vector <pair<int, int>> parent;
    int new_node(){
        adj.push_back(array<int, Alphabet::size>{}); cnt.push_back(0); pass.push_back(0);
        return (int)adj.size() - 1;
    }
public:
    class state{
    private:
        friend class _trie;
        const _trie* owner;
        int idx;
        state(const _trie* owner, int idx) : owner(owner), idx(idx){}
    public:
        int id() const{ return idx; } // O(1)
        int count() const{ return idx == -1 ? 0 : owner->cnt[idx]; } // O(1)
        int prefix_count() const{ return idx == -1 ? 0 : owner->pass[idx]; } // O(1)
        bool end() const{ return count() > 0; } // O(1)
        bool valid() const{ return id() != -1; } // O(1)
        bool has_child() const{ return prefix_count() > count(); } // O(1)

        vector <int> restore() const{ // O(L)
            vector <int> ret;
            for(int i = idx;i > 0;){
                const auto& [pre, c] = owner->parent[i - 1];
                ret.push_back(c); i = pre;
            }
            reverse(all(ret));
            return ret;
        }

        state go(unsigned char c) const{ // O(1)
            if(idx < 0 || idx >= (int)owner->adj.size()) return {owner, -1};
            int nxt = owner->adj[idx][Alphabet::encode(c)];
            return {owner, nxt ? nxt : -1};
        }

        template<class F>
        void it_child(const F& f) const{ // O(Alphabet::size)
            if(idx < 0 || idx >= (int)owner->adj.size()) return;
            for(int c = 0;c < Alphabet::size;c++){
                int nxt = owner->adj[idx][c];
                if(nxt && owner->pass[nxt]) f(c, state(owner, nxt));
            }
        }

        template<class F>
        void it_subtree(const F& f) const{ // O(k * Alphabet::size)
            if(idx < 0 || idx >= (int)owner->adj.size() || !owner->pass[idx]) return;
            f(*this);
            it_child([&](int, state nxt){ nxt.it_subtree(f); });
        }
    };

    _trie(){ clear(); } // O(Alphabet::size)
    void clear(){ adj.clear(); cnt.clear(); pass.clear(); parent.clear(); new_node(); } // O(Alphabet::size)
    state root() const{ return {this, 0}; } // O(1)

    state get_state(const string& s) const{ auto v = alphabet::tf<Alphabet>(s); return get_state(v); } // O(|s|)
    state get_state(span<const int> v) const{ // O(|v|)
        int cur = 0;
        for(auto& c : v){
            if (!adj[cur][c]) return {this, -1};
            cur = adj[cur][c];
        }
        return {this, cur};
    }

    int size() const{ return pass.empty() ? 0 : pass[0]; } // O(1)
    state insert(const string& s){ auto v = alphabet::tf<Alphabet>(s); return insert(v); } // O(|s| * Alphabet::size) amortized
    state insert(span<const int> v){ // O(|v| * Alphabet::size) amortized
        int cur = 0; pass[cur]++;
        for(auto &c : v){
            if(!adj[cur][c]){
                adj[cur][c] = new_node();
                parent.emplace_back(cur, c);
            }
            cur = adj[cur][c]; pass[cur]++;
        }
        cnt[cur]++; return {this, cur};
    }

    bool erase(const string& s){ auto v = alphabet::tf<Alphabet>(s); return erase(v); } // O(|s|)
    bool erase(span<const int> v){ // O(|v|)
        int state = get_state(v).id();
        if(state == -1 || !cnt[state]) return 0; 
        int cur = 0; cnt[state]--; pass[cur]--;
        for(auto &c : v){ cur = adj[cur][c]; pass[cur]--; }
        return 1;
    }

    int rank(const string& s) const{ auto v = alphabet::tf<Alphabet>(s); return rank(v); } // O(|s| * Alphabet::size)
    int rank(span<const int> v) const{ // O(|v| * Alphabet::size)
        int ret = 0, cur = 0;
        for(auto& c : v){
            ret += cnt[cur];
            for(int x = 0;x < c;x++){
                int nxt = adj[cur][x];
                if(nxt) ret += pass[nxt];
            }
            int nxt = adj[cur][c];
            if(!nxt) return ret; cur = nxt;
        }
        return ret;
    }

    vector <int> kth(int k) const{ // O(max_len * Alphabet::size)
        if(k <= 0 || k > pass[0]) return {};
        vector <int> ret; int cur = 0;
        while(1){
            if(k <= cnt[cur]) break;
            k -= cnt[cur];
            for(int c = 0;c < Alphabet::size;c++){
                int nxt = adj[cur][c];
                if(!nxt) continue;
                if(pass[nxt] >= k){
                    ret.push_back(c);
                    cur = nxt; break;
                }
                else k -= pass[nxt];
            }
        }
        return ret;
    }
};

// https://github.com/kss418/template/blob/master/docs/Automata.md#sparse-trie
template <class T = ll>
class _sparse_trie{
private:
    vector <map<T, int>> adj;
    vector <int> cnt, pass;
    vector <pair<int, T>> parent;

    int new_node(){
        adj.emplace_back(); cnt.push_back(0); pass.push_back(0);
        return (int)adj.size() - 1;
    }

    int child(int idx, const T& c) const{ // O(log degree)
        auto it = adj[idx].find(c);
        return it == adj[idx].end() ? 0 : it->second;
    }

    vector <T> tf(const string& s) const{ // O(|s|)
        vector <T> ret; ret.reserve(s.size());
        for(unsigned char c : s) ret.push_back(static_cast<T>(c));
        return ret;
    }
public:
    class state{
    private:
        friend class _sparse_trie;
        const _sparse_trie* owner;
        int idx;
        state(const _sparse_trie* owner, int idx) : owner(owner), idx(idx){}
    public:
        int id() const{ return idx; } // O(1)
        int count() const{ return idx == -1 ? 0 : owner->cnt[idx]; } // O(1)
        int prefix_count() const{ return idx == -1 ? 0 : owner->pass[idx]; } // O(1)
        bool end() const{ return count() > 0; } // O(1)
        bool valid() const{ return id() != -1; } // O(1)
        bool has_child() const{ return prefix_count() > count(); } // O(1)

        vector <T> restore() const{ // O(L)
            vector <T> ret;
            for(int i = idx;i > 0;){
                const auto& [pre, c] = owner->parent[i - 1];
                ret.push_back(c); i = pre;
            }
            reverse(all(ret));
            return ret;
        }

        state go(const T& c) const{ // O(log degree)
            if(idx < 0 || idx >= (int)owner->adj.size()) return {owner, -1};
            int nxt = owner->child(idx, c);
            return {owner, nxt ? nxt : -1};
        }

        template<class F>
        void it_child(const F& f) const{ // O(degree)
            if(idx < 0 || idx >= (int)owner->adj.size()) return;
            for(const auto& [c, nxt] : owner->adj[idx]){
                if(owner->pass[nxt]) f(c, state(owner, nxt));
            }
        }

        template<class F>
        void it_subtree(const F& f) const{ // O(nodes + edges)
            if(idx < 0 || idx >= (int)owner->adj.size() || !owner->pass[idx]) return;
            f(*this);
            it_child([&](const T&, state nxt){ nxt.it_subtree(f); });
        }
    };

    _sparse_trie(){ clear(); } // O(1)
    void clear(){ adj.clear(); cnt.clear(); pass.clear(); parent.clear(); new_node(); } // O(N)
    state root() const{ return {this, 0}; } // O(1)

    state get_state(const string& s) const{ auto v = tf(s); return get_state(v); } // O(|s| * log D)
    state get_state(span<const T> v) const{ // O(|v| * log D)
        int cur = 0;
        for(const auto& c : v){
            int nxt = child(cur, c);
            if(!nxt) return {this, -1};
            cur = nxt;
        }
        return {this, cur};
    }

    int size() const{ return pass[0]; } // O(1)
    state insert(const string& s){ auto v = tf(s); return insert(v); } // O(|s| * log D) amortized
    state insert(span<const T> v){ // O(|v| * log D) amortized
        int cur = 0; pass[cur]++;
        for(const auto& c : v){
            int nxt = child(cur, c);
            if(!nxt){
                nxt = new_node(); adj[cur].emplace(c, nxt);
                parent.emplace_back(cur, c);
            }
            cur = nxt; pass[cur]++;
        }
        cnt[cur]++; return {this, cur};
    }

    bool erase(const string& s){ auto v = tf(s); return erase(v); } // O(|s| * log D)
    bool erase(span<const T> v){ // O(|v| * log D)
        int idx = get_state(v).id();
        if(idx == -1 || !cnt[idx]) return 0;
        int cur = 0; cnt[idx]--; pass[cur]--;
        for(const auto& c : v){ cur = child(cur, c); pass[cur]--; }
        return 1;
    }

    int rank(const string& s) const{ auto v = tf(s); return rank(v); } // O(|s| * D)
    int rank(span<const T> v) const{ // O(|v| * D)
        int ret = 0, cur = 0;
        for(const auto& c : v){
            ret += cnt[cur];
            auto stop = adj[cur].lower_bound(c);
            for(auto it = adj[cur].begin();it != stop;++it) ret += pass[it->second];
            int nxt = child(cur, c);
            if(!nxt) return ret;
            cur = nxt;
        }
        return ret;
    }

    vector <T> kth(int k) const{ // O(max_len * D)
        if(k <= 0 || k > pass[0]) return {};
        vector <T> ret; int cur = 0;
        while(1){
            if(k <= cnt[cur]) break;
            k -= cnt[cur];
            for(const auto& [c, nxt] : adj[cur]){
                if(pass[nxt] >= k){
                    ret.push_back(c); cur = nxt; break;
                }
                k -= pass[nxt];
            }
        }
        return ret;
    }
};

// https://github.com/kss418/template/blob/master/docs/Automata.md#xor-trie
class _xor_trie { // 0-based index
private:
    vector <array<int, 2>> adj;
    vector <int> pass; int m; u64 tag;
    int new_node(){
        adj.push_back({0, 0}); pass.push_back(0);
        return (int)adj.size() - 1;
    }

    u64 arg(u64 x, bool is_max) const{
        if(!size()) return 0; int cur = 0; u64 ret = 0;
        x ^= tag;
        for(int i = m;i >= 0;i--){
            bool bit = (x >> i) & 1ull, need = bit ^ is_max;
            int nxt = adj[cur][need];
            if(nxt && pass[nxt] > 0){
                ret |= (u64)(need) << i; cur = nxt;
            }
            else{
                ret |= (u64)(need ^ 1) << i;
                cur = adj[cur][need ^ 1];
            }
        }
        return ret ^ tag;
    }
public:
    class state{
    private:
        friend class _xor_trie;
        const _xor_trie* owner;
        int idx, bit;
        state(const _xor_trie* owner, int idx, int bit) : owner(owner), idx(idx), bit(bit){}
    public:
        int id() const{ return idx; } // O(1)
        int count() const{ return idx == -1 || bit >= 0 ? 0 : owner->pass[idx]; } // O(1)
        int prefix_count() const{ return idx == -1 ? 0 : owner->pass[idx]; } // O(1)
        bool end() const{ return count() > 0; } // O(1)
        bool valid() const{ return id() != -1; } // O(1)
        bool has_child() const{ return prefix_count() > count(); } // O(1)

        state go(bool c) const{ // O(1)
            if(idx < 0 || idx >= (int)owner->adj.size() || bit < 0) return {owner, -1, -1};
            bool flip = (owner->tag >> bit) & 1ull;
            int nxt = owner->adj[idx][c ^ flip];
            return {owner, nxt ? nxt : -1, bit - 1};
        }

        template<class F>
        void it_child(const F& f) const{ // O(1)
            if(idx < 0 || idx >= (int)owner->adj.size() || bit < 0) return;
            bool flip = (owner->tag >> bit) & 1ull;
            for(int c = 0;c < 2;c++){
                int nxt = owner->adj[idx][c ^ flip];
                if(nxt && owner->pass[nxt]) f(c, state(owner, nxt, bit - 1));
            }
        }

        template<class F>
        void it_subtree(const F& f) const{ // O(k)
            if(idx < 0 || idx >= (int)owner->adj.size() || !owner->pass[idx]) return;
            f(*this);
            it_child([&](int, state nxt){ nxt.it_subtree(f); });
        }
    };

    _xor_trie(int max_bit = 63){ clear(max_bit); } // O(1)
    void clear(int max_bit){ // O(1)
        this->m = max_bit; tag = 0;
        adj.clear(); pass.clear(); new_node();
    }

    void xor_all(u64 mask){ tag ^= mask; } // O(1)

    state root() const{ return {this, 0, m}; } // O(1)
    state get_state(u64 x) const{ // O(B)
        x ^= tag;
        int cur = 0;
        for(int i = m;i >= 0;i--){
            bool bit = (x >> i) & 1ull; int nxt = adj[cur][bit];
            if(!nxt) return {this, -1, -1}; cur = nxt;
        }
        return {this, cur, -1};
    }

    int size() const { return pass.empty() ? 0 : pass[0]; } // O(1)
    state insert(u64 x){ // O(B) amortized
        x ^= tag;
        int cur = 0; pass[cur]++;
        for(int i = m;i >= 0;i--){
            bool bit = (x >> i) & 1ull;
            if(!adj[cur][bit]) adj[cur][bit] = new_node();
            cur = adj[cur][bit]; pass[cur]++;
        }
        return {this, cur, -1};
    }

    bool erase(u64 x){ // O(B)
        int state = get_state(x).id();
        if(state == -1 || !pass[state]) return 0;
        x ^= tag;
        int cur = 0; pass[cur]--;
        for(int i = m;i >= 0;i--){
            bool bit = (x >> i) & 1ull;
            cur = adj[cur][bit]; pass[cur]--;
        }
        return 1;
    }

    u64 max(u64 x) const{ return x ^ argmax(x); } // O(B)
    u64 argmax(u64 x) const{ return arg(x, 1); } // O(B)
    u64 min(u64 x) const{ return x ^ argmin(x); } // O(B)
    u64 argmin(u64 x) const{ return arg(x, 0); } // O(B)

    u64 kth(u64 x, int k) const{ return x ^ argkth(x, k); } // O(B)
    u64 argkth(u64 x, int k) const{ // O(B)
        x ^= tag;
        int cur = 0; u64 ret = 0;
        for(int i = m;i >= 0;i--){
            bool bit = (x >> i) & 1ull;
            int nxt = adj[cur][bit], num = nxt ? pass[nxt] : 0;
            if(k > num){ k -= num; bit = !bit; }
            cur = adj[cur][bit]; ret |= (u64)bit << i;
        }
        return ret ^ tag;
    }

    int greater(u64 x, u64 k) const{ return k == numeric_limits<u64>::max() ? 0 : size() - less(x, k + 1); } // O(B)
    int equal(u64 x, u64 k) const{ // O(B)
        u64 v = x ^ k;
        if(m < 63 && (v >> (m + 1))) return 0;
        return get_state(v).count();
    }

    int less(u64 x, u64 k) const{ // O(B)
        x ^= tag;
        if(m < 63){
            u64 high_x = x >> (m + 1), high_k = k >> (m + 1);
            if(high_x != high_k) return high_x < high_k ? size() : 0;
        }
        int cur = 0, ret = 0;
        for(int i = m;i >= 0;i--){
            bool kb = (k >> i) & 1ull, xb = (x >> i) & 1ull;
            if(kb){   
                if(adj[cur][xb]) ret += pass[adj[cur][xb]];
                if(!adj[cur][xb ^ 1]) return ret;
            }
            else if(!adj[cur][xb]) return ret;
            cur = adj[cur][xb ^ kb];
        }
        return ret;
    }
};

// https://github.com/kss418/template/blob/master/docs/Automata.md#aho-corasick
template <class Alphabet = alphabet::lowercase>
class _ac{
private:
    vector <array<int, Alphabet::size>> adj;
    vector<int> cnt, terminal_count, f, dep, dict, order;
    vector <bool> end;
    int new_node(){
        adj.push_back(array<int, Alphabet::size>{}); f.push_back(0); cnt.push_back(0); terminal_count.push_back(0);
        end.push_back(0); dict.push_back(0); dep.push_back(0);
        return (int)adj.size() - 1;
    }

    template <class S>
    static constexpr bool input = convertible_to<const S&, string_view> || convertible_to<const S&, span<const int>>;

    template <class S>
    static auto labels(const S& v){
        if constexpr(convertible_to<const S&, string_view>){
            return string_view(v) | views::transform([](unsigned char c){ return Alphabet::encode(c); });
        }
        else return span<const int>(v);
    }
public:
    class state{
    private:
        friend class _ac;
        const _ac* owner;
        int idx;
        state(const _ac* owner, int idx) : owner(owner), idx(idx){}
    public:
        int id() const{ return idx; } // O(1)
        int depth() const{ return owner->dep[idx]; } // O(1)
        state fail() const{ return {owner, owner->f[idx]}; } // O(1)
        ll terminal_count() const{ return owner->terminal_count[idx]; } // O(1)
        ll match_count() const{ return owner->cnt[idx]; } // O(1)
        state go(unsigned char c) const{ return {owner, owner->adj[idx][Alphabet::encode(c)]}; } // O(1)
        int max_match_len() const{ // O(1)
            return owner->end[idx] ? owner->dep[idx] : (owner->dict[idx] ? owner->dep[owner->dict[idx]] : 0);
        }

        template<class F>
        void it_match(const F& f) const{ it_match(0x3f3f3f3f, f); } // O(matches)

        template<class F>
        void it_match(int k, const F& f) const{ // O(min(k, matches))
            if(k <= 0) return; int cnt = 0;
            if(owner->end[idx]){
                f(state(owner, idx)); if(++cnt >= k) return;
            }
            for(int cur = owner->dict[idx];cur > 0 && cnt < k;cur = owner->dict[cur]) f(state(owner, cur)), ++cnt;
        }

        template<class F>
        void it_match_lens(const F& f) const{ it_match_lens(0x3f3f3f3f, f); } // O(matches)

        template<class F>
        void it_match_lens(int k, const F& f) const{ // O(min(k, matches))
            it_match(k, [&](const state& matched){ f(owner->dep[matched.id()]); });
        }
    };

    _ac(){ clear(); } // O(Alphabet::size)
    void clear(){ // O(Alphabet::size)
        order.clear(); adj.clear(); end.clear(); dep.clear();
        f.clear(); cnt.clear(); terminal_count.clear(); dict.clear(); new_node();
    }
    
    state root() const{ return {this, 0}; } // O(1)
    const vector<int>& depth() const{ return dep; }
    const vector<bool>& terminal() const{ return end; }
    int size() const{ return (int)adj.size(); } // O(1)

    template <class S> requires input<S>
    state insert(const S& v){ // O(L * Alphabet::size) amortized
        int cur = 0;
        for(const auto& c : labels(v)){
            int nxt = adj[cur][c];
            if(!nxt || dep[nxt] != dep[cur] + 1){
                nxt = new_node();
                adj[cur][c] = nxt;
                dep[nxt] = dep[cur] + 1;
            }
            cur = adj[cur][c];
        }
        end[cur] = 1; terminal_count[cur]++; return {this, cur};
    }

    void build(){ // O(max_node * Alphabet::size)
        cnt = terminal_count; fill(all(f), 0); fill(all(dict), 0);
        for(int cur = 0; cur < (int)adj.size(); ++cur) for(int c = 0; c < Alphabet::size; ++c){
            int nxt = adj[cur][c];
            if(nxt && dep[nxt] != dep[cur] + 1) adj[cur][c] = 0;
        }
        order.assign(1, 0);
        for(int c = 0;c < Alphabet::size;c++){
            int nxt = adj[0][c];
            if(!nxt) continue;
            f[nxt] = 0; dict[nxt] = 0; order.push_back(nxt);
        }
        
        for(int i = 1;i < (int)order.size();i++){
            int cur = order[i];
            cnt[cur] += cnt[f[cur]];
            dict[cur] = end[f[cur]] ? f[cur] : dict[f[cur]];
            for(int c = 0;c < Alphabet::size;c++){
                int nxt = adj[cur][c];
                if(!nxt) adj[cur][c] = adj[f[cur]][c];
                else{
                    f[nxt] = adj[f[cur]][c];
                    order.push_back(nxt);
                }
            }
        }
    }

    template <class F>
    void it_order(const F& f, bool rev = 0) const{ // O(N)
        if(rev){
            for(int i = (int)order.size() - 1;i >= 0;i--) f(state(this, order[i]));
        }
        else for(int i : order) f(state(this, i));
    }

    template <class S, class F> requires input<S>
    void it_state(const S& v, const F& f) const{ // O(L)
        auto cur = root();
        for(const auto& c : labels(v)){
            cur = {this, adj[cur.id()][c]};
            f(cur);
        }
    }

    template <class S> requires input<S>
    state get_state(const S& v) const{ // O(L)
        auto ret = root();
        it_state(v, [&](const state& st){ ret = st; });
        return ret;
    }

    template <class S> requires input<S>
    vector<ll> count_each(const S& v) const{ // O(N + L)
        vector<ll> ret(size(), 0);
        it_state(v, [&](const state& st){ ret[st.id()]++; });
        it_order([&](const state& st){
            if(st.id()) ret[st.fail().id()] += ret[st.id()];
        }, 1);
        return ret;
    }

    template <class S> requires input<S>
    ll count(const S& v) const{ // O(L)
        ll ret = 0;
        it_state(v, [&](const state& st){ ret += st.match_count(); });
        return ret;
    }
};

// https://github.com/kss418/template/blob/master/docs/Automata.md#sparse-aho-corasick
template <class T = ll>
class _sparse_ac{
private:
    vector <ll> cnt, terminal_count;
    vector <int> f, dep, dict, head, to, next, order;
    vector <T> ch; vector <bool> end;
    
    int new_node(){
        f.push_back(0); cnt.push_back(0); terminal_count.push_back(0); head.push_back(0);
        end.push_back(0); dict.push_back(0); dep.push_back(0);
        return (int)head.size() - 1;
    }

    void add_edge(int cur, const T& c, int nxt){
        to.push_back(nxt); ch.push_back(c);
        next.push_back(head[cur]);
        head[cur] = (int)to.size() - 1;
    }

    int child(int state, const T& c) const{
        for(int e = head[state];e > 0;e = next[e]) if(ch[e] == c) return to[e];
        return 0;
    }

    int set_child(int state, const T& c){
        int nxt = child(state, c);
        if(nxt) return nxt;
        int ret = new_node(); add_edge(state, c, ret);
        return ret;
    }

    template <class S>
    static constexpr bool input = convertible_to<const S&, string_view> || convertible_to<const S&, span<const T>>;

    template <class S>
    static auto labels(const S& v){
        if constexpr(convertible_to<const S&, string_view>){
            return string_view(v) | views::transform([](unsigned char c){ return static_cast<T>(c); });
        }
        else return span<const T>(v);
    }
public:
    class state{
    private:
        friend class _sparse_ac;
        const _sparse_ac* owner;
        int idx;
        state(const _sparse_ac* owner, int idx) : owner(owner), idx(idx){}
    public:
        int id() const{ return idx; } // O(1)
        int depth() const{ return owner->dep[idx]; } // O(1)
        state fail() const{ return {owner, owner->f[idx]}; } // O(1)
        ll terminal_count() const{ return owner->terminal_count[idx]; } // O(1)
        ll match_count() const{ return owner->cnt[idx]; } // O(1)
        state go(const T& c) const{ // O(H * D) worst case
            int cur = idx, nxt = owner->child(cur, c);
            while(cur && !nxt) cur = owner->f[cur], nxt = owner->child(cur, c);
            return {owner, nxt};
        }
        int max_match_len() const{ // O(1)
            return owner->end[idx] ? owner->dep[idx] : (owner->dict[idx] ? owner->dep[owner->dict[idx]] : 0);
        }

        template<class F>
        void it_match(const F& f) const{ it_match(0x3f3f3f3f, f); } // O(matches)

        template<class F>
        void it_match(int k, const F& f) const{ // O(min(k, matches))
            if(k <= 0) return; int cnt = 0;
            if(owner->end[idx]){
                f(state(owner, idx)); if(++cnt >= k) return;
            }
            for(int cur = owner->dict[idx];cur > 0 && cnt < k;cur = owner->dict[cur]) f(state(owner, cur)), ++cnt;
        }

        template<class F>
        void it_match_lens(const F& f) const{ it_match_lens(0x3f3f3f3f, f); } // O(matches)

        template<class F>
        void it_match_lens(int k, const F& f) const{ // O(min(k, matches))
            it_match(k, [&](const state& matched){ f(owner->dep[matched.id()]); });
        }
    };

    _sparse_ac(){ clear(); } // O(1)
    void clear(){ // O(N)
        order.clear(); end.clear(); dep.clear();
        f.clear(); dict.clear(); cnt.clear(); terminal_count.clear();
        to.clear(); next.clear(); ch.clear(); head.clear();
        to.push_back(0); next.push_back(0); ch.push_back(T{});
        new_node();
    }

    state root() const{ return {this, 0}; } // O(1)
    const vector<int>& depth() const{ return dep; } // O(1)
    const vector<bool>& terminal() const{ return end; } // O(1)
    int size() const{ return (int)head.size(); } // O(1)

    template <class S> requires input<S>
    state insert(const S& v){ // O(L * D) amortized
        int cur = 0;
        for(const auto& c : labels(v)){
            int nxt = child(cur, c);
            if(!nxt){
                nxt = set_child(cur, c);
                dep[nxt] = dep[cur] + 1;
            }
            cur = nxt;
        }
        end[cur] = 1; terminal_count[cur]++; return {this, cur};
    }

    void build(){ // O(N * H * D)
        cnt = terminal_count; fill(all(f), 0); fill(all(dict), 0);
        order.assign(1, 0);
        for(int e = head[0]; e > 0; e = next[e]){
            int nxt = to[e]; f[nxt] = dict[nxt] = 0;
            order.push_back(nxt);
        }
        
        for(int i = 1;i < (int)order.size();i++){
            int cur = order[i];
            cnt[cur] += cnt[f[cur]];
            dict[cur] = end[f[cur]] ? f[cur] : dict[f[cur]];
            for(int e = head[cur];e > 0;e = next[e]){
                auto c = ch[e]; int p = f[cur], u = child(p, c);
                while(p && !u) p = f[p], u = child(p, c);
                int nxt = to[e]; f[nxt] = u; order.push_back(nxt);
            }
        }
    }

    template <class F>
    void it_order(const F& f, bool rev = 0) const{ // O(N)
        if(rev){
            for(int i = (int)order.size() - 1;i >= 0;i--) f(state(this, order[i]));
        }
        else for(int i : order) f(state(this, i));
    }

    template <class S, class F> requires input<S>
    void it_state(const S& v, const F& f) const{ // O(L * D)
        auto cur = root();
        for(const auto& c : labels(v)){
            cur = cur.go(c);
            f(cur);
        }
    }

    template <class S> requires input<S>
    state get_state(const S& v) const{ // O(L * D)
        auto ret = root();
        it_state(v, [&](const state& st){ ret = st; });
        return ret;
    }

    template <class S> requires input<S>
    vector<ll> count_each(const S& v) const{ // O(N + L * D)
        vector<ll> ret(size(), 0);
        it_state(v, [&](const state& st){ ret[st.id()]++; });
        it_order([&](const state& st){
            if(st.id()) ret[st.fail().id()] += ret[st.id()];
        }, 1);
        return ret;
    }

    template <class S> requires input<S>
    ll count(const S& v) const{ // O(L * D)
        ll ret = 0;
        it_state(v, [&](const state& st){ ret += st.match_count(); });
        return ret;
    }
};
