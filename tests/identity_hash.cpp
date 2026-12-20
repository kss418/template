#include <bits/stdc++.h>
namespace range_templates {
#include "../Segtree.cpp"
}
namespace numeric_templates {
#include "../Number_Theory.cpp"
}
namespace hash_templates {
using numeric_templates::_mint;
#include "../Hash.cpp"
}
using namespace std;
static int checks = 0;
#define CHECK(c) do { ++checks; if (!(c)) throw runtime_error(string("line ") + to_string(__LINE__) + ": " + #c); } while (0)

struct min_policy {
    struct node { long long v; node(long long v) : v(v){} };
    static node id(){ return {1'000'000}; }
    static node leaf(){ return {7}; }
    static node op(const node& a, const node& b){ return {min(a.v,b.v)}; }
};
struct product_policy {
    struct node { long long v; node(long long v) : v(v){} };
    static node id(){ return {1}; }
    static node leaf(){ return {0}; }
    static node op(const node& a, const node& b){ return {a.v*b.v%101}; }
    static node inv(const node& a){
        long long result = 1;
        for(int i = 0; i < 99; ++i) result = result*a.v%101;
        return {result};
    }
};
struct affine_policy {
    struct node { long long v; int sz; node(long long v,int sz):v(v),sz(sz){} };
    struct lazy {
        long long a,b; lazy(long long a,long long b):a(a),b(b){}
        bool operator==(const lazy&) const = default;
    };
    static node id(){ return {0,0}; }
    static node leaf(){ return {2,1}; }
    static lazy lz_id(){ return {1,0}; }
    static node op(const node& a,const node& b){ return {a.v+b.v,a.sz+b.sz}; }
    static void apply(node& value,const lazy& change){ value.v = value.v*change.a+value.sz*change.b; }
    static void compose(lazy& old,const lazy& next){ old = {old.a*next.a,old.b*next.a+next.b}; }
};

struct assign_policy {
    using node = range_templates::action::node;
    struct lazy {
        bool has; long long value;
        lazy(bool has,long long value):has(has),value(value){}
        bool operator==(const lazy& other) const {
            return has == other.has && (!has || value == other.value);
        }
    };
    static node id(){ return {0,0}; }
    static node leaf(){ return {0,1}; }
    static lazy lz_id(){ return {false,0}; }
    static node op(const node& a,const node& b){ return {a.v+b.v,a.sz+b.sz}; }
    static void apply(node& value,const lazy& change){ if(change.has)value.v=change.value*value.sz; }
    static void compose(lazy& old,const lazy& next){ if(next.has)old=next; }
};

void check_lazy_equality(){
    using tag = range_templates::action::lazy;
    CHECK(tag{0} == range_templates::action::lz_id());
    CHECK(!(tag{3} == range_templates::action::lz_id()));
    CHECK((assign_policy::lazy{false,123} == assign_policy::lz_id()));
    CHECK((!(assign_policy::lazy{true,0} == assign_policy::lz_id())));
    for(bool base : {false,true}){
        int n=base+6;
        range_templates::_prop<> add(n,base); add.update(base,n,{7}); add.update(base,n,{-7});
        CHECK(add.query(base,n).v == 0); CHECK(add.query(base,n).sz == 7);
        range_templates::_prop<assign_policy> set(n,base);
        set.update(base,n,{false,123}); CHECK(set.query(base,n).v == 0);
        set.update(base,n,{true,5}); CHECK(set.query(base,n).v == 35);
        set.update(base+1,n-1,{true,0}); CHECK(set.query(base,n).v == 10);
        set.update(base,n,{false,999}); CHECK(set.query(base,n).v == 10);
        set.update(n,{true,3}); CHECK(set.query(base,n).v == 8);
        for(int i=base;i<=n;++i){ CHECK(set.query(i).v == (i==base?5:i==n?3:0)); CHECK(set.query(i).sz == 1); }
        set.clear(n,base);set.update(base,n,{true,0});CHECK(set.query(base,n).v == 0);CHECK(set.query(base,n).sz == 7);
    }
}

static_assert(!is_default_constructible_v<range_templates::monoid::node>);
static_assert(!is_default_constructible_v<range_templates::group::node>);
static_assert(!is_default_constructible_v<range_templates::action::node>);
static_assert(!is_default_constructible_v<range_templates::action::lazy>);

void check_default_lazy(){
    for(bool base : {false,true}) for(int count = 0; count <= 9; ++count){
        int n = count-1+base;
        range_templates::_prop<> tree(n,base);
        CHECK(tree.query(base,n).v == 0); CHECK(tree.query(base,n).sz == count);
        tree.update(base,n,{5});
        CHECK(as_const(tree).query().v==5*count && tree.query().sz==count);
        CHECK(tree.query(base,n).v == 5*count); CHECK(tree.query(base,n).sz == count);
        CHECK(tree.query(n+1,n).sz == 0);
        tree.set(base-1,{99});tree.set(n+1,{99});
        CHECK(tree.query(base,n).v==5*count);
        if(count){
            int mid=base+count/2;
            tree.set(mid,{2});CHECK(tree.query(mid).v==2);
            CHECK(tree.query().v==5*count-3);
            tree.update(base,n,{3});CHECK(tree.query(mid).v==5);
            CHECK(tree.query(base,n).v==8*count-3);
        }
        tree.clear(n,base); CHECK(tree.query(base,n).v == 0); CHECK(tree.query(base,n).sz == count);
        if(!count) continue;
        for(int i = base; i <= n; ++i){ CHECK(tree.query(i).sz == 1); CHECK(tree.query(i).v == 0); }
        vector<range_templates::action::node> input(n+1,{-3,1}); tree.make(input);
        CHECK(tree.query(base,n).v == -3*count); CHECK(tree.query(base,n).sz == count);
        tree.make(vector<range_templates::action::node>{}); CHECK(tree.query(base,n).sz == 0);
        tree.make(input); tree.update(base,n,{4}); CHECK(tree.query(base,n).v == count);
    }
}
void check_factory_construction(){
    for(bool base : {false,true}){
        const int count = 4, n = base+count-1;
        vector<range_templates::action::node> input(n+1,range_templates::action::leaf());
        range_templates::_prop<> tree(n,base); tree.make(input); tree.update(base,n,{5});
        CHECK(tree.query(base,n).v == 20); CHECK(tree.query(base,n).sz == count);
        input.assign(n+1,{2}); tree.make(input); tree.update(base,n,{3});
        CHECK(tree.query(base,n).v == 20); CHECK(tree.query(base,n).sz == count);
        tree.update(base,n,range_templates::action::lz_id()); CHECK(tree.query(base,n).v == 20);
        input[base] = {7,0}; tree.make(input); tree.update(base,n,{3});
        CHECK(tree.query(base,n).v == 22); CHECK(tree.query(base,n).sz == count-1);
        CHECK(tree.query(n+1,n).v == 0); CHECK(tree.query(n+1,n).sz == 0);
        tree.clear(n,base); tree.update(base,n,{2}); CHECK(tree.query(base,n).v == 8); CHECK(tree.query(base,n).sz == count);
        range_templates::_seg<> plain(n,base); plain.make(vector<range_templates::monoid::node>(n+1,range_templates::monoid::leaf()));
        plain.set(n,{5}); CHECK(plain.query(base,n).v == 5);
        range_templates::_fw<> fenwick(n,base); fenwick.make(vector<range_templates::group::node>(n+1,range_templates::group::leaf()));
        fenwick.update(base,{2}); fenwick.update(n,{3}); CHECK(fenwick.query(base,n).v == 5);
    }
}
void check_explicit_id(){
    for(bool base : {false,true}){
        int n = base+4;
        range_templates::_seg<min_policy> tree(n,base);
        CHECK(tree.query(base,n).v == 7); CHECK(tree.query(n+1,n).v == 1'000'000);
        tree.set(base,{3}); CHECK(tree.query(base,n).v == 3); CHECK(tree.query(base+1,n).v == 7);
        CHECK(tree.max_right(base,[](auto value){return value.v >= 5;}) == base-1);
        CHECK(tree.min_left(n,[](auto value){return value.v >= 5;}) == base+1);
        vector<min_policy::node> values(n+1,{12}); tree.make(values);
        CHECK(tree.query(base,n).v == 12); tree.clear(n,base); CHECK(tree.query(base,n).v == 7);
        range_templates::_pst<min_policy> pst(n,base);
        CHECK(pst.query(0,base,n).v == 1'000'000);
        int root = pst.set(0,n,{9}); CHECK(pst.query(root,base,n).v == 9); CHECK(pst.query(root,base,n-1).v == 1'000'000);
        range_templates::_fw<product_policy> fw(n,base);
        CHECK(fw.query(base,n).v == 1); fw.update(base,{2}); fw.update(n,{3});
        CHECK(fw.query(base,n).v == 6); CHECK(fw.query(base+1,n).v == 3);
        range_templates::_fw2d<product_policy> grid(n,n,base);
        CHECK(grid.query(base,base,n,n).v == 1); grid.update(base,base,{2}); grid.update(n,n,{3});
        CHECK(grid.query(base,base,n,n).v == 6); CHECK(grid.query(base+1,base+1,n,n).v == 3);
    }
}
void check_affine(){
    mt19937 rng(415);
    for(bool base : {false,true}){
        int n = base+6; vector<long long> naive(n+1,2);
        range_templates::_prop<affine_policy> tree(n,base);
        CHECK(tree.query(base,n).v == 14); CHECK(tree.query(base,n).sz == 7);
        for(int round = 0; round < 150; ++round){
            int l = base+rng()%7, r = base+rng()%7; if(l>r)swap(l,r);
            if(round%3){
                long long a = rng()%2, b = (int)(rng()%9)-4;
                tree.update(l,r,{a,b}); for(int i=l;i<=r;++i)naive[i]=a*naive[i]+b;
            } else {
                long long want=0;for(int i=l;i<=r;++i)want+=naive[i];
                CHECK(tree.query(l,r).v == want); CHECK(tree.query(l,r).sz == r-l+1);
            }
        }
        range_templates::_hld_path<range_templates::_prop<>> hld(n,0,base);
        for(int i=base;i<n;++i)hld.add(i,i+1);hld.build();hld.update(base,n,{3});
        CHECK(hld.query(base,n).v == 21); CHECK(hld.query(base,n).sz == 7);
        hld.build(); CHECK(hld.query(base,n).v == 21); CHECK(hld.query(base,n).sz == 7);
    }
}

void check_hash_defaults(){
    hash_templates::_hash prefix;
    hash_templates::_deque_hash window(128);
    for(int value : {int('a'),int('b'),int('b'),int('a')}){prefix.push_back(value);window.push_back(value);}
    CHECK(!prefix.same(0,1,2,3)); CHECK(!window.same(0,1,2,3));
    CHECK(prefix.ret(0,1) == window.ret(0,1));
    hash_templates::_hash other;other.push_back('a');other.push_back('b');
    CHECK(prefix.ret(0,1) == other.ret(0,1));
    prefix.clear(); window.clear(128);
    for(int value : {1,0,1}){prefix.push_back(value);window.push_back(value);}
    CHECK(prefix.ret(0,0) == prefix.ret(0,1));
    CHECK(!prefix.same(0,0,0,1)); CHECK(!window.same(0,0,0,1));
    CHECK(prefix.same(0,0,2,2)); CHECK(window.same(0,0,2,2));
    CHECK(prefix.ret(0,-1) == 0); CHECK(window.ret(0,-1) == 0);
    CHECK(prefix.same(0,-1,2,1)); CHECK(window.same(0,-1,2,1));
}
long long naive_hash(const vector<int>& values,int l,int r,int key,int mod){
    long long result = 0, power = 1;
    for(int i=l;i<=r;++i){long long value=(values[i]%(long long)mod+mod)%mod;result=(result+value*power)%mod;power=power*key%mod;}
    return result;
}
template<int M1,int M2>
void check_hash_build_mod(){
    hash_templates::_hash<M1,M2> h({3,5});pair<int,int> key{3,5};
    auto verify=[&](const vector<int>& values){
        CHECK(h.size()==(int)values.size());CHECK(h.ret(0,-1)==0);
        for(int l=0;l<(int)values.size();l++) for(int r=l;r<(int)values.size();r++){
            long long expected=(naive_hash(values,l,r,key.first,M1)<<32)+naive_hash(values,l,r,key.second,M2);
            CHECK(h.ret(l,r)==expected);
        }
    };
    vector<int> values{INT_MIN,0,INT_MAX,-1,7};h.build(values);verify(values);
    h.push_back(-5);values.push_back(-5);verify(values);h.pop_back();values.pop_back();verify(values);
    const array<int,6> padded{111,-9,0,INT_MAX,INT_MIN,222};
    h.build(span<const int>(padded).subspan(1,4));verify({-9,0,INT_MAX,INT_MIN});
    const int arr[]{-3,4,-3};h.build(arr);verify({-3,4,-3});
    h.build(vector<int>{5,0,-7});verify({5,0,-7});
    h.build("ababa");verify({'a','b','a','b','a'});
    const string bytes{'\0',char(0x80),char(0xff),'A','\0'};
    h.build(bytes);verify({0,128,255,65,0});
    const string padded_string="xx"+bytes+"yy";
    h.build(string_view(padded_string).substr(2,bytes.size()));verify({0,128,255,65,0});
    h.build(string_view{});verify({});h.push_back(12);verify({12});
    h.build(span<const int>{});verify({});
    mt19937 rng(946);
    for(int round=0;round<50;round++){
        int n=round%3==0 ? 24 : round%3==1 ? 2 : 0;
        vector<int> v(n);for(int& value:v)value=int(rng()%1001)-500;
        h.build(v);verify(v);
        string text(n,'\0');vector<int> unsigned_values;
        for(char& c:text){unsigned char b=rng()%256;c=char(b);unsigned_values.push_back(b);}
        h.build(text);verify(unsigned_values);
    }
    key={11,17};h.clear(key);h.build(bytes);verify({0,128,255,65,0});
    h.reset();h.build(values);verify(values);
    h.clear();key={911382323,972663749};h.build(values);verify(values);
}
void check_hash_build(){
    check_hash_build_mod<101,103>();check_hash_build_mod<101,101>();check_hash_build_mod<1000,1001>();
    check_hash_build_mod<1000000007,1000000009>();check_hash_build_mod<2147483647,2147483629>();
}

template<int M1,int M2>
void check_deque_hash_build_mod(){
    using H=hash_templates::_deque_hash<M1,M2>;
    for(int capacity:{0,2,64}){
        pair<int,int> key{3,5};H h(capacity,key);vector<int> values;
        auto verify=[&](){
            const auto& read=as_const(h);CHECK(read.size()==(int)values.size());CHECK(read.ret(0,-1)==0);
            for(int l=0;l<(int)values.size();l++) for(int r=l;r<(int)values.size();r++){
                long long want=(naive_hash(values,l,r,key.first,M1)<<32)+naive_hash(values,l,r,key.second,M2);
                CHECK(read.ret(l,r)==want);
            }
        };
        auto rotate=[&](){
            for(int step=0;step<31 && !values.empty();step++){
                if(step<16){h.pop_front();values.erase(values.begin());h.push_back(step-7);values.push_back(step-7);}
                else{h.pop_back();values.pop_back();h.push_front(INT_MIN+step);values.insert(values.begin(),INT_MIN+step);}
                verify();
            }
        };
        values={INT_MIN,0,INT_MAX,-1,7,0};h.build(values);verify();rotate();
        h.push_front(99);values.insert(values.begin(),99);h.push_back(-99);values.push_back(-99);verify();
        h.pop_front();values.erase(values.begin());h.pop_back();values.pop_back();verify();
        const int raw[]{5,-3,0,5};values={5,-3,0,5};h.build(raw);verify();
        const array<int,6> padded{111,INT_MIN,0,INT_MAX,-9,222};
        values={INT_MIN,0,INT_MAX,-9};h.build(span<const int>(padded).subspan(1,4));verify();
        values={-2,3,-2};h.build(vector<int>{-2,3,-2});verify();
        const string bytes{'\0',char(0x80),char(0xff),'A','\0'};
        h.build(bytes);values={0,128,255,65,0};verify();rotate();
        const string padded_string="xx"+bytes+"yy";
        h.build(string_view(padded_string).substr(2,bytes.size()));values={0,128,255,65,0};verify();
        h.build("aba");values={'a','b','a'};verify();
        auto saved=h;auto saved_values=values;
        mt19937 rng(628+capacity);
        for(int round=0;round<30;round++){
            int n=round%3==0 ? 32 : round%3==1 ? 3 : 0;
            values.assign(n,0);for(int& v:values)v=int(rng()%1001)-500;
            h.build(values);verify();
            string text(n,'\0');values.clear();
            for(char& c:text){unsigned char b=rng()%256;c=char(b);values.push_back(b);}
            h.build(text);verify();
            if(round%3==1)rotate();
        }
        CHECK(saved.size()==(int)saved_values.size());
        for(int l=0;l<(int)saved_values.size();l++)for(int r=l;r<(int)saved_values.size();r++)
            CHECK(saved.ret(l,r)==((naive_hash(saved_values,l,r,key.first,M1)<<32)+naive_hash(saved_values,l,r,key.second,M2)));
        h.build(string_view{});values.clear();verify();h.push_front(-8);values={-8};verify();
        h.build(span<const int>{});values.clear();verify();h.push_back(19);values={19};verify();
        key={11,17};h.clear(capacity,key);h.build(bytes);values={0,128,255,65,0};verify();rotate();
    }
    H defaults;defaults.build("abcdefghijklmnop");CHECK(defaults.size()==16);
    hash_templates::_hash<M1,M2> prefix;prefix.build("abcdefghijklmnop");
    for(int l=0;l<16;l++)for(int r=l;r<16;r++)CHECK(defaults.ret(l,r)==prefix.ret(l,r));
}
void check_deque_hash_build(){
    check_deque_hash_build_mod<101,103>();check_deque_hash_build_mod<101,101>();check_deque_hash_build_mod<1000,1001>();
    check_deque_hash_build_mod<1000000007,1000000009>();check_deque_hash_build_mod<2147483647,2147483629>();
}

void check_hash_lcp(){
    hash_templates::_hash<> h;
    auto verify=[&](const vector<int>& a){
        int n=a.size();
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
            int k=0;
            while(i+k<n&&j+k<n&&a[i+k]==a[j+k])++k;
            CHECK(as_const(h).lcp(i,j)==k);
        }
    };
    verify({});
    h.build("banana");CHECK(h.lcp(1,3)==3);
    for(int n=0;n<=8;n++)for(int mask=0;mask<(1<<n);mask++){
        vector<int> a(n);
        for(int i=0;i<n;i++)a[i]=((mask>>i)&1)-1;
        h.build(a);verify(a);
        h.push_back(-1);a.push_back(-1);verify(a);
        h.pop_back();a.pop_back();verify(a);
    }
}

void check_hash_operations(){
    const pair<int,int> key{37,41}, mod{1'000'000'007,1'000'000'009};
    hash_templates::_hash<> prefix(key);hash_templates::_deque_hash<> window(256,key);
    vector<int> values;mt19937 rng(809);
    for(int round=0;round<160;++round){
        int op=rng()%4;
        if(values.empty() || op<2){
            int value=(int)(rng()%301)-150;
            if(op==0){window.push_front(value);values.insert(values.begin(),value);}
            else {window.push_back(value);values.push_back(value);}
        } else if(op==2){window.pop_front();values.erase(values.begin());}
        else {window.pop_back();values.pop_back();}
        prefix.reset();for(int value:values)prefix.push_back(value);
        CHECK(window.size() == (int)values.size()); CHECK(prefix.size() == window.size());
        for(int trial=0;trial<5 && !values.empty();++trial){
            int l=rng()%values.size(),r=rng()%values.size();if(l>r)swap(l,r);
            long long expected=(naive_hash(values,l,r,key.first,mod.first)<<32)+naive_hash(values,l,r,key.second,mod.second);
            CHECK(prefix.ret(l,r)==expected); CHECK(window.ret(l,r)==expected);
            CHECK(window.same(l,r,l,r));
        }
    }
}

template<int mod1,int mod2>
void check_deque_hash_reuse_mod(){
    using deque_type=hash_templates::_deque_hash<mod1,mod2>;
    for(int capacity:{0,1,2,7}){
        int limit=max(1,capacity);pair<int,int> key{3,5};
        deque_type window(capacity,key);vector<int> values;
        auto verify=[&](const deque_type& current,const vector<int>& want){
            int count=want.size();CHECK(current.size()==count);CHECK(current.ret(0,-1)==0);
            CHECK(current.same(0,-1,count,count-1));
            for(int l=0;l<count;l++)for(int r=l;r<count;r++){
                long long expected=(naive_hash(want,l,r,key.first,mod1)<<32)+naive_hash(want,l,r,key.second,mod2);
                CHECK(current.ret(l,r)==expected);
            }
            if(count){
                CHECK(!current.same(0,0,0,-1));
                int len=(count+1)/2;
                bool equal=naive_hash(want,0,len-1,key.first,mod1)==naive_hash(want,count-len,count-1,key.first,mod1)
                    && naive_hash(want,0,len-1,key.second,mod2)==naive_hash(want,count-len,count-1,key.second,mod2);
                CHECK(current.same(0,len-1,count-len,count-1)==equal);
            }
        };
        verify(window,values);
        for(int i=0;i<limit;i++){window.push_back(i%3);values.push_back(i%3);}
        verify(window,values);
        for(int round=0;round<120;round++){
            window.pop_front();values.erase(values.begin());verify(window,values);
            int value=round%2?INT_MIN:round;
            window.push_back(value);values.push_back(value);verify(window,values);
        }
        auto saved=window;auto saved_values=values;
        for(int round=0;round<120;round++){
            window.pop_back();values.pop_back();verify(window,values);
            int value=round%2?INT_MAX:-round;
            window.push_front(value);values.insert(values.begin(),value);verify(window,values);
        }
        verify(saved,saved_values);
        mt19937 rng(901+capacity);
        for(int round=0;round<200;round++){
            bool front=rng()%2;
            if(values.empty() || ((int)values.size()<limit && rng()%2)){
                int value=(int)(rng()%11)-5;
                if(front){window.push_front(value);values.insert(values.begin(),value);}
                else{window.push_back(value);values.push_back(value);}
            }else if(front){window.pop_front();values.erase(values.begin());}
            else{window.pop_back();values.pop_back();}
            verify(window,values);
        }
        key={11,17};window.clear(capacity,key);values.clear();verify(window,values);
        for(int round=0;round<80;round++){
            window.push_front(round);values.insert(values.begin(),round);verify(window,values);
            window.pop_back();values.pop_back();verify(window,values);
            window.push_back(-round);values.push_back(-round);verify(window,values);
            window.pop_front();values.erase(values.begin());verify(window,values);
        }
    }
}

void check_deque_hash_reuse(){
    check_deque_hash_reuse_mod<101,103>();check_deque_hash_reuse_mod<1000,1001>();
    check_deque_hash_reuse_mod<1000000007,1000000009>();
}

template<int mod1,int mod2>
void check_fixed_hash_mod(){
    using prefix_type=hash_templates::_hash<mod1,mod2>;
    using deque_type=hash_templates::_deque_hash<mod1,mod2>;
    static_assert(!is_constructible_v<prefix_type,pair<int,int>,pair<int,int>>);
    static_assert(!is_constructible_v<deque_type,int,pair<int,int>,pair<int,int>>);
    pair<int,int> key{3,5};prefix_type prefix(key);deque_type window(512,key);
    vector<int> values;mt19937 rng(4831);
    auto expected=[&](int l,int r){return (naive_hash(values,l,r,key.first,mod1)<<32)+naive_hash(values,l,r,key.second,mod2);};
    auto verify=[&]{
        CHECK(prefix.size()==(int)values.size() && window.size()==(int)values.size());
        const auto& p=prefix;const auto& d=window;
        CHECK(p.ret(0,-1)==0 && d.ret(0,-1)==0);
        CHECK(p.same(0,-1,4,3) && d.same(0,-1,4,3));
        for(int l=0;l<(int)values.size();++l)for(int r=l;r<(int)values.size();++r){
            CHECK(p.ret(l,r)==expected(l,r));CHECK(d.ret(l,r)==expected(l,r));
            CHECK(p.same(l,r,l,r) && d.same(l,r,l,r));
        }
        if(values.size()>1){CHECK(!p.same(0,0,0,1));CHECK(!d.same(0,0,0,1));}
    };
    auto refresh=[&]{prefix.reset();for(int v:values)prefix.push_back(v);};
    verify();
    for(int v:{INT_MIN,-1,0,INT_MAX,0,INT_MIN}){prefix.push_back(v);window.push_back(v);values.push_back(v);}
    verify();CHECK(prefix.same(0,0,5,5) && window.same(0,0,5,5));
    for(int round=0;round<80;++round){
        int op=rng()%4;
        if(values.empty() || (op<2 && values.size()<20)){
            int v=round%3==0?INT_MAX:round%3==1?INT_MIN:(int)(rng()%401)-200;
            if(op==0){window.push_front(v);values.insert(values.begin(),v);}
            else{window.push_back(v);values.push_back(v);}
        }else if(op%2){window.pop_back();values.pop_back();}
        else{window.pop_front();values.erase(values.begin());}
        refresh();verify();
    }
    auto saved_prefix=prefix;auto saved_window=window;auto saved_values=values;
    window.push_front(17);values.insert(values.begin(),17);refresh();verify();
    CHECK(saved_prefix.size()==(int)saved_values.size() && saved_window.size()==(int)saved_values.size());
    for(int i=0;i<(int)saved_values.size();++i){
        auto want=(naive_hash(saved_values,i,i,key.first,mod1)<<32)+naive_hash(saved_values,i,i,key.second,mod2);
        CHECK(saved_prefix.ret(i,i)==want && saved_window.ret(i,i)==want);
    }
    key={11,17};prefix.clear(key);window.clear(512,key);values.clear();verify();
    for(int v:{7,9,7,9}){values.push_back(v);prefix.push_back(v);window.push_back(v);}
    verify();CHECK(prefix.same(0,1,2,3) && window.same(0,1,2,3));
    CHECK(!prefix.same(0,0,1,1) && !window.same(0,0,1,1));
    while(!values.empty()){prefix.pop_back();window.pop_back();values.pop_back();verify();}
    for(int v:{12,-15,18}){prefix.push_back(v);window.push_back(v);values.push_back(v);}verify();
    key={911382323,972663749};prefix.clear();window.clear(512);values.clear();
    for(int v:{1,-2,3}){prefix.push_back(v);window.push_back(v);values.push_back(v);}verify();
}

void check_fixed_hash(){
    check_fixed_hash_mod<101,103>();check_fixed_hash_mod<101,101>();
    check_fixed_hash_mod<1000,1001>();check_fixed_hash_mod<1000000007,1000000009>();
    check_fixed_hash_mod<2147483647,2147483629>();
}

namespace bidirectional_checks {
using namespace range_templates;
struct text_monoid {
    using node=string;
    static node id(){return "";}
    static node leaf(){return "";}
    static node op(const node&a,const node&b){return a+b;}
};
struct matrix_monoid {
    struct node {
        long long a,b,c,d;
        node(long long a,long long b,long long c,long long d):a(a),b(b),c(c),d(d){}
        bool operator==(const node&)const=default;
    };
    static node id(){return {1,0,0,1};}
    static node leaf(){return id();}
    static node op(const node&l,const node&r){
        return {l.a*r.a+l.b*r.c,l.a*r.b+l.b*r.d,l.c*r.a+l.d*r.c,l.c*r.b+l.d*r.d};
    }
};
struct text_action {
    struct node {
        string text;int sz;
        node(string text,int sz):text(move(text)),sz(sz){}
    };
    struct lazy {
        bool has;char value;
        lazy(bool has,char value):has(has),value(value){}
        bool operator==(const lazy&)const=default;
    };
    static node id(){return {"",0};}
    static node leaf(){return {"x",1};}
    static lazy lz_id(){return {false,0};}
    static node op(const node&l,const node&r){return {l.text+r.text,l.sz+r.sz};}
    static void apply(node&value,const lazy&tag){if(tag.has)value.text=string(value.sz,tag.value);}
    static void compose(lazy&old,const lazy&next){if(next.has)old=next;}
};
struct signed_action : bidirectional_action<action> {
    static void apply(node&value,const lazy&tag){
        action::apply(value.forward,tag);action::apply(value.backward,{-tag.v});
    }
};
static_assert(!is_default_constructible_v<bidirectional<monoid>::node>);

void check_monoids(bool base){
    using P=bidirectional<text_monoid>;
    int n=base+2;vector<P::node> input(n+1,P::id());
    input[base]=P::lift("ab");input[base+1]=P::lift("cd");input[n]=P::lift("E");
    _seg<P> tree(n,base);tree.make(input);
    CHECK(tree.query(base,n).forward=="abcdE");CHECK(tree.query(base,n).backward=="Ecdab");
    CHECK(tree.query(base,base+1).forward=="abcd");CHECK(tree.query(base,base+1).backward=="cdab");
    CHECK(tree.max_right(base,[](const auto&v){return v.forward.size()<=2;})==base);
    CHECK(tree.query(n+1,n).forward.empty());CHECK(tree.query(n+1,n).backward.empty());
    tree.set(base+1,{"F","R"});
    CHECK(tree.query(base,n).forward=="abFE");CHECK(tree.query(base,n).backward=="ERab");
    CHECK(tree.min_left(n,[](const auto&v){return v.forward.size()<=2;})==base+1);
    tree.make(vector<P::node>{});CHECK(tree.query(base,n).forward.empty());
    tree.make(input);CHECK(tree.query(base,n).backward=="Ecdab");
    using M=bidirectional<matrix_monoid>;
    _seg<M> matrix(base+1,base);
    matrix.set(base,M::lift({1,1,0,1}));matrix.set(base+1,M::lift({1,0,1,1}));
    auto result=matrix.query(base,base+1);
    CHECK((result.forward==matrix_monoid::node{2,1,1,1}));
    CHECK((result.backward==matrix_monoid::node{1,1,1,2}));
    CHECK(matrix.query(base+2,base+1).forward==matrix_monoid::id());
    using S=bidirectional<monoid>;
    _seg<S> costs(base+1,base);costs.set(base,{{3},{-3}});costs.set(base+1,{{5},{-5}});
    CHECK(costs.query(base,base+1).forward.v==8);CHECK(costs.query(base,base+1).backward.v==-8);
    _seg<S> empty(base-1,base);CHECK(empty.query(base,base).forward.v==0);
}
void check_actions(bool base){
    using A=bidirectional_action<text_action>;
    int n=base+2;vector<A::node> input(n+1,A::id());
    input[base]=A::lift({"ab",1});input[base+1]=A::lift({"cd",1});input[n]=A::lift({"E",1});
    _prop<A> tree(n,base);tree.make(input);
    CHECK(tree.query(base,n).forward.text=="abcdE");CHECK(tree.query(base,n).backward.text=="Ecdab");
    tree.update(base,base+1,{true,'X'});
    CHECK(tree.query(base,n).forward.text=="XXE");CHECK(tree.query(base,n).backward.text=="EXX");
    tree.update(base+1,n,{true,'Y'});
    CHECK(tree.query(base,n).forward.text=="XYY");CHECK(tree.query(base,n).backward.text=="YYX");
    tree.update(base,n,A::lz_id());CHECK(tree.query(base,n).forward.text=="XYY");
    CHECK(tree.query(base,n).forward.sz==3);CHECK(tree.query(base,n).backward.sz==3);
    CHECK(tree.query(n+1,n).forward.sz==0);CHECK(tree.query(n+1,n).backward.sz==0);
    tree.clear(n,base);CHECK(tree.query(base,n).forward.text=="xxx");
    tree.make(vector<A::node>{});CHECK(tree.query(base,n).backward.text.empty());
    using Add=bidirectional_action<action>;
    vector<Add::node> costs{Add::id(),{{3,1},{-3,1}},{{5,1},{-5,1}}};
    _prop<Add> uniform{span<const Add::node>(costs)};uniform.update(1,2,{2});
    CHECK(uniform.query(1,2).forward.v==12);CHECK(uniform.query(1,2).backward.v==-4);
    _prop<signed_action> directed{span<const signed_action::node>(costs)};directed.update(1,2,{2});
    CHECK(directed.query(1,2).forward.v==12);CHECK(directed.query(1,2).backward.v==-12);
    directed.update(1,2,{-2});CHECK(directed.query(1,2).forward.v==8);CHECK(directed.query(1,2).backward.v==-8);
    _prop<Add> zero(n,base);zero.update(base,n,{3});
    CHECK(zero.query(base,n).forward.v==9);CHECK(zero.query(base,n).backward.v==9);
    CHECK(zero.query(base,n).forward.sz==3);CHECK(zero.query(base,n).backward.sz==3);
}

vector<int> path_vertices(const vector<vector<int>>& adj,int st,int en){
    vector<int> parent(adj.size(),-1);queue<int> q;q.push(st);parent[st]=st;
    while(!q.empty()){
        int cur=q.front();q.pop();
        for(int nxt:adj[cur])if(parent[nxt]==-1){parent[nxt]=cur;q.push(nxt);}
    }
    if(parent[en]==-1)return {};
    vector<int> path;for(int cur=en;;cur=parent[cur]){path.push_back(cur);if(cur==st)break;}
    reverse(path.begin(),path.end());return path;
}
vector<vector<int>> sample_tree(){
    vector<vector<int>> adj(7);
    for(auto [a,b]:vector<pair<int,int>>{{0,1},{0,2},{1,3},{1,4},{2,5},{5,6}}){adj[a].push_back(b);adj[b].push_back(a);}
    return adj;
}
template<class H>
void add_edges(H& h,const vector<vector<int>>& adj,int base){
    for(int a=0;a<(int)adj.size();++a)for(int b:adj[a])if(a<b)h.add(a+base,b+base);
}
template<class H>
vector<int> storage_vertices(const H& h,int count,int base){
    vector<int> at(count,-1);
    for(int v=0;v<count;++v){
        int segments=0;
        h.it_path(v+base,v+base,[&](int l,int r,bool rev){CHECK(l==r);CHECK(!rev);CHECK(l>=0&&l<count);CHECK(at[l]==-1);at[l]=v;++segments;});
        CHECK(segments==1);
    }
    return at;
}
void check_hld_order(bool base){
    using P=bidirectional<text_monoid>;
    const int count=7,n=base+count-1;auto adj=sample_tree();
    _hld_path<_seg<P>> h(n,0,base);add_edges(h,adj,base);h.build();
    vector<string> values{"A","bc","D","ef","G","hi","J"};
    for(int v=0;v<count;++v)h.set(v+base,P::lift(values[v]));
    auto at=storage_vertices(h,count,base);
    auto verify=[&]{
        for(int st=0;st<count;++st)for(int en=0;en<count;++en){
            auto path=path_vertices(adj,st,en);string forward,backward;
            for(int v:path)forward+=values[v];for(auto it=path.rbegin();it!=path.rend();++it)backward+=values[*it];
            auto result=h.query(st+base,en+base);
            CHECK(result.forward==forward);CHECK(result.backward==backward);
            CHECK(h.query(en+base,st+base).forward==backward);
            vector<int> visited;
            h.it_path(st+base,en+base,[&](int l,int r,bool rev){
                CHECK(l<=r);CHECK(l>=0&&r<count);
                if(rev){for(int i=r;i>=l;--i)visited.push_back(at[i]);}
                else{for(int i=l;i<=r;++i)visited.push_back(at[i]);}
            });
            CHECK(visited==path);
        }
    };
    verify();values[3]="XYZ";h.set(base+3,P::lift(values[3]));verify();h.build();at=storage_vertices(h,count,base);verify();
    _hld_path<_seg<>> sum(n,0,base);add_edges(sum,adj,base);sum.build();for(int v=0;v<count;++v)sum.set(v+base,{v+1});
    for(int st=0;st<count;++st)for(int en=0;en<count;++en){long long expected=0;for(int v:path_vertices(adj,st,en))expected+=v+1;CHECK(sum.query(st+base,en+base).v==expected);}
    using M=bidirectional<matrix_monoid>;_hld_path<_seg<M>> matrix(n,0,base);add_edges(matrix,adj,base);matrix.build();
    vector<matrix_monoid::node> matrices(count,matrix_monoid::id());
    for(int v=0;v<count;++v){matrices[v]=v%2?matrix_monoid::node{1,0,1,1}:matrix_monoid::node{1,1,0,1};matrix.set(v+base,M::lift(matrices[v]));}
    for(int st=0;st<count;++st)for(int en=0;en<count;++en){
        auto path=path_vertices(adj,st,en);auto forward=matrix_monoid::id(),backward=matrix_monoid::id();
        for(int v:path)forward=matrix_monoid::op(forward,matrices[v]);
        for(auto it=path.rbegin();it!=path.rend();++it)backward=matrix_monoid::op(backward,matrices[*it]);
        CHECK(matrix.query(st+base,en+base).forward==forward);CHECK(matrix.query(st+base,en+base).backward==backward);
    }
}
void check_hld_edges(bool base){
    using P=bidirectional<text_monoid>;const int count=7,n=base+count-1;auto adj=sample_tree();
    _hld_path<_seg<P>> vertex(n,0,base),edge(n,1,base);add_edges(vertex,adj,base);add_edges(edge,adj,base);vertex.build();edge.build();
    auto at=storage_vertices(vertex,count,base);vector<int> parent(count,-1);
    for(int v=1;v<count;++v){auto path=path_vertices(adj,0,v);parent[v]=path[path.size()-2];edge.set(v+base,{"d"+to_string(v),"u"+to_string(v)});}
    edge.set(base,{"ROOT-F","ROOT-B"});
    for(int st=0;st<count;++st)for(int en=0;en<count;++en){
        auto path=path_vertices(adj,st,en);string forward,backward;vector<pair<int,int>> expected,visited;
        for(int i=1;i<(int)path.size();++i){int a=path[i-1],b=path[i];forward+=parent[b]==a?"d"+to_string(b):"u"+to_string(a);expected.push_back({a,b});}
        for(int i=(int)path.size()-1;i>0;--i){int a=path[i],b=path[i-1];backward+=parent[b]==a?"d"+to_string(b):"u"+to_string(a);}
        auto result=edge.query(st+base,en+base);CHECK(result.forward==forward);CHECK(result.backward==backward);
        CHECK(edge.query(en+base,st+base).forward==backward);
        edge.it_path(st+base,en+base,[&](int l,int r,bool rev){
            CHECK(l<=r);CHECK(l>=0&&r<count);
            if(rev){for(int i=r;i>=l;--i){int v=at[i];CHECK(v!=0);visited.push_back({v,parent[v]});}}
            else{for(int i=l;i<=r;++i){int v=at[i];CHECK(v!=0);visited.push_back({parent[v],v});}}
        });CHECK(visited==expected);
    }
    edge.build();CHECK(edge.query(base+3,base+6).forward=="u3u1d2d5d6");
}
template<class H>
concept has_point_update=requires(H& h){ h.update(1,{3}); };
static_assert(!has_point_update<_hld_path<_seg<>>>);
static_assert(same_as<_prop<>::update_type,action::lazy>);
static_assert(same_as<_fw<>::update_type,group::node>);

void check_hld_lazy(bool base){
    _hld_path<_prop<>> tree(base+2,0,base);
    tree.add(base,base+1);tree.add(base+1,base+2);tree.build();
    tree.update(base,base+2,{4});tree.set(base+1,{7});
    CHECK(tree.query(base,base+2).v==15);
    tree.update(base+1,{3});CHECK(tree.query(base,base+2).v==18);
    tree.build();CHECK(tree.query(base+1).v==10);
    auto twice=[](auto& v){v.v*=2;};
    tree.update(base+1,twice);CHECK(tree.query(base,base+2).v==28);
    _hld_path<_seg<>> plain(base,0,base);
    plain.build();plain.set(base,{3});plain.update(base,twice);
    CHECK(plain.query(base).v==6);
    using P=bidirectional_action<text_action>;const int count=7,n=base+count-1;auto adj=sample_tree();
    _hld_path<_prop<P>> h(n,0,base);add_edges(h,adj,base);h.build();vector<char> values(count,'x');mt19937 rng(927);
    for(int round=0;round<30;++round){
        int st=rng()%count,en=rng()%count;char c='A'+rng()%4;h.update(st+base,en+base,{true,c});
        for(int v:path_vertices(adj,st,en))values[v]=c;
        if(round%7==0)h.build();
        for(int a=0;a<count;++a)for(int b=0;b<count;++b){
            auto path=path_vertices(adj,a,b);string forward,backward;
            for(int v:path)forward+=values[v];for(auto it=path.rbegin();it!=path.rend();++it)backward+=values[*it];
            auto result=h.query(a+base,b+base);CHECK(result.forward.text==forward);CHECK(result.backward.text==backward);
            CHECK(result.forward.sz==(int)path.size());CHECK(result.backward.sz==(int)path.size());
        }
    }
    _hld_path<_prop<signed_action>> edge(n,1,base);add_edges(edge,adj,base);edge.build();vector<long long> weights(count,0);vector<int> parent(count,-1);
    for(int v=1;v<count;++v){auto path=path_vertices(adj,0,v);parent[v]=path[path.size()-2];}
    for(int round=0;round<25;++round){
        int st=rng()%count,en=rng()%count;long long delta=(int)(rng()%9)-4;auto path=path_vertices(adj,st,en);
        if(round%2){
            edge.it_path(st+base,en+base,[&](int l,int r,bool rev){edge.seg.update(l,r,{rev?-delta:delta});});
            for(int i=1;i<(int)path.size();++i){int a=path[i-1],b=path[i];if(parent[b]==a)weights[b]+=delta;else weights[a]-=delta;}
        }else{
            edge.update(st+base,en+base,{delta});
            for(int i=1;i<(int)path.size();++i){int a=path[i-1],b=path[i];weights[parent[b]==a?b:a]+=delta;}
        }
        if(round%6==0)edge.build();
        for(int a=0;a<count;++a)for(int b=0;b<count;++b){
            auto p=path_vertices(adj,a,b);long long expected=0;
            for(int i=1;i<(int)p.size();++i){int u=p[i-1],v=p[i];expected+=parent[v]==u?weights[v]:-weights[u];}
            auto result=edge.query(a+base,b+base);CHECK(result.forward.v==expected);CHECK(result.backward.v==-expected);CHECK(result.forward.sz==(int)p.size()-1);
        }
    }
}
void check_hld_forest(bool base){
    using P=bidirectional<text_monoid>;int count=8,n=base+count-1;vector<vector<int>> adj(count);
    auto add=[&](int a,int b){adj[a].push_back(b);adj[b].push_back(a);};add(0,1);add(1,2);add(3,4);add(4,5);
    _hld_path<_seg<P>> h(n,0,base);add_edges(h,adj,base);h.build();vector<string> values;
    for(int v=0;v<count;++v){values.push_back("["+to_string(v)+"]");h.set(v+base,P::lift(values[v]));}
    auto verify=[&]{for(int a=0;a<count;++a)for(int b=0;b<count;++b){auto path=path_vertices(adj,a,b);if(path.empty())continue;
        string expected;for(int v:path)expected+=values[v];CHECK(h.query(a+base,b+base).forward==expected);}};
    verify();for(auto [a,b]:vector<pair<int,int>>{{2,3},{0,6},{6,7}}){add(a,b);h.add(a+base,b+base);}h.build();verify();h.build();verify();
    _hld_path<_seg<P>> empty(0,0,base);empty.build();
}
template<class H>
concept owns_hld_backend = requires(H& h){ h.seg; };
static_assert(!owns_hld_backend<_hld>);
static_assert(owns_hld_backend<_hld_path<_seg<>>>);
static_assert(is_base_of_v<_hld,_hld_path<_seg<>>>);

static_assert(same_as<_seg<>::policy,monoid>);
static_assert(same_as<_prop<>::policy,action>);
static_assert(same_as<_fw<>::policy,group>);
static_assert(same_as<_fw2d<>::policy,group>);
static_assert(same_as<_hld_path<_fw<>>::policy,group>);

class point_backend {
public:
    using policy = monoid;
    using node = policy::node;
    vector<node> values;
    void clear(int n){ values.assign(n+1,policy::id()); }
    void set(int i,const node& v){ values[i]=v; }
    node query(int l,int r) const{
        node result=policy::id();
        for(int i=l;i<=r;i++) result=policy::op(result,values[i]);
        return result;
    }
};

template<class T>
concept const_range_query = requires(const T& t){ t.query(0,0); };
template<class T>
concept const_hld_query = requires(const T& t){ t.query(0); t.query(0,0); t.query_sub(0); };
static_assert(const_range_query<_seg<>>);
static_assert(const_range_query<_fw<>>);
static_assert(!const_range_query<_prop<>>);
static_assert(const_hld_query<_hld_path<_seg<>>>);
static_assert(const_hld_query<_hld_path<_fw<>>>);
static_assert(!const_hld_query<_hld_path<_prop<>>>);

class mutable_query_backend : public point_backend{
public:
    node query(int l,int r){ return point_backend::query(l,r); }
};
static_assert(!const_hld_query<_hld_path<mutable_query_backend>>);

void check_const_queries(){
    for(bool base:{false,true}){
        int n=base+2;
        _seg<> seg(n,base);_fw<> fw(n,base);_fw2d<> grid(n,n,base);
        const auto& s=seg;const auto& f=fw;const auto& g=grid;
        vector<long long> values{2,3,5};
        for(int i=0;i<3;i++){
            seg.set(base+i,{values[i]});fw.set(base+i,{values[i]});grid.set(base+i,base+i,{values[i]});
        }
        for(int l=base-1;l<=n+1;l++)for(int r=base-1;r<=n+1;r++){
            long long expected=0;for(int i=max(l,int(base));i<=min(r,n);i++)expected+=values[i-base];
            CHECK(s.query(l,r).v==expected);CHECK(f.query(l,r).v==expected);CHECK(g.query(l,l,r,r).v==expected);
        }
        CHECK(s.query().v==10);CHECK(s.query(base+1).v==3);CHECK(f.query(base+1).v==3);CHECK(g.query(base+1,base+1).v==3);
        CHECK(f.pre(n+1).v==10);CHECK(f.pre(base-1).v==0);
        CHECK(g.pre(n+1,n+1).v==10);CHECK(g.pre(base-1,n).v==0);
        auto within=[](const auto& v){return v.v<=5;};
        CHECK(s.max_right(base,within)==base+1);CHECK(s.min_left(n,within)==n);
        CHECK(s.max_right(n+1,within)==n);CHECK(s.min_left(base-1,within)==base);
        seg.set(base,{7});fw.update(base,{5});grid.update(base,base,{5});
        CHECK(s.query(base).v==7);CHECK(s.query(base,n).v==15);CHECK(f.pre(n).v==15);CHECK(g.pre(n,n).v==15);
        seg.clear(0,1);fw.clear(0,1);grid.clear(0,0,1);
        CHECK(s.query().v==0);CHECK(s.query(1,0).v==0);CHECK(f.query(1,0).v==0);CHECK(g.query(1,1,0,0).v==0);
        _hld_path<mutable_query_backend> h(n,0,base);
        h.add(base,base+1);h.add(base+1,n);h.build();h.set(base,{2});h.set(n,{5});
        CHECK(h.query(base,n).v==7);CHECK(h.query_sub(base).v==7);
    }
}

void check_hld_parts(bool base,int mode,unsigned seed){
    mt19937 rng(seed);int count=1+rng()%20,n=base+count-1;
    _hld plain(n,mode,base);_hld_path<_seg<>> wrapped(n,mode,base);
    vector<vector<int>> adj(count);
    auto add=[&](int a,int b){
        if(seed%2){plain.addsol(a+base,b+base);wrapped.addsol(a+base,b+base);}
        else{plain.add(a+base,b+base);wrapped.add(a+base,b+base);}
        adj[a].push_back(b);adj[b].push_back(a);
    };
    for(int v=1;v<count;v++)if(rng()%4)add(rng()%v,v);
    plain.build();wrapped.build();
    for(int v=0;v<count;v++)wrapped.set(v+base,{v+1});
    auto verify=[&]{
        vector<int> parent(count,-1),depth(count,-1),comp(count,-1);
        for(int root=0;root<count;root++)if(depth[root]==-1){
            queue<int> q;q.push(root);depth[root]=0;comp[root]=root;
            while(!q.empty()){
                int cur=q.front();q.pop();
                for(int v:adj[cur])if(depth[v]==-1){parent[v]=cur;depth[v]=depth[cur]+1;comp[v]=root;q.push(v);}
            }
        }
        const auto& view=plain;
        vector<int> seen(count,0);
        for(int v=0;v<count;v++){
            int i=view.index(v+base);CHECK(i>=0&&i<count);CHECK(!seen[i]);seen[i]=1;
            CHECK(view.vertex(i)==v+base);CHECK(wrapped.index(v+base)==i);CHECK(wrapped.vertex(i)==v+base);
            CHECK(view.parent(v+base)==(parent[v]==-1?-1:parent[v]+base));CHECK(view.depth(v+base)==depth[v]);
            CHECK(wrapped.parent(v+base)==view.parent(v+base));CHECK(wrapped.depth(v+base)==depth[v]);
            auto [l,r]=view.subtree(v+base);CHECK(l==i+mode);CHECK(r<count);
            CHECK(wrapped.subtree(v+base)==make_pair(l,r));
            vector<int> expected,actual;
            for(int w=0;w<count;w++){
                int cur=w;while(cur!=-1&&cur!=v)cur=parent[cur];
                if(cur==v&&(!mode||w!=v))expected.push_back(w);
            }
            for(int k=l;k<=r;k++)actual.push_back(view.vertex(k)-base);
            sort(actual.begin(),actual.end());CHECK(actual==expected);
            long long total=0;for(int w:expected)total+=w+1;
            CHECK(wrapped.query_sub(v+base).v==total);
        }
        for(int st=0;st<count;st++)for(int en=0;en<count;en++)if(comp[st]==comp[en]){
            auto path=path_vertices(adj,st,en);vector<int> expected;
            if(!mode)expected=path;
            else for(int i=1;i<(int)path.size();i++)expected.push_back(parent[path[i]]==path[i-1]?path[i]:path[i-1]);
            vector<int> actual;vector<tuple<int,int,bool>> intervals,other;
            view.it_path(st+base,en+base,[&](int l,int r,bool rev){
                CHECK(l>=0&&l<=r&&r<count);intervals.push_back({l,r,rev});
                if(rev)for(int i=r;i>=l;i--)actual.push_back(view.vertex(i)-base);
                else for(int i=l;i<=r;i++)actual.push_back(view.vertex(i)-base);
            });
            wrapped.it_path(st+base,en+base,[&](int l,int r,bool rev){other.push_back({l,r,rev});});
            CHECK(actual==expected);CHECK(intervals==other);
            long long total=0;for(int v:expected)total+=v+1;
            CHECK(wrapped.query(st+base,en+base).v==total);
        }
    };
    verify();plain.build();wrapped.build();verify();
    vector<int> roots;for(int v=1;v<count;v++)if(plain.parent(v+base)==-1)roots.push_back(v);
    for(int root:roots)add(0,root);
    plain.build();wrapped.build();verify();
    plain.clear(0,mode,base);wrapped.clear(0,mode,base);plain.build();wrapped.build();
    if(!base){CHECK(plain.index(0)==0);CHECK(plain.vertex(0)==0);CHECK(wrapped.query(0,0).v==0);}
    plain.clear(1,mode,!base);wrapped.clear(1,mode,!base);plain.build();wrapped.build();
    CHECK(plain.vertex(plain.index(!base))==!base);
}

class point_counter : public _seg<>{
public:
    using _seg<>::query;
    mutable int calls=0;
    node query(int i) const{ ++calls;return _seg<>::query(i); }
};
void check_hld_fallback(bool base){
    _hld_path<point_counter> fast(base+3,0,base);
    fast.build();fast.set(base,{9});
    CHECK(as_const(fast).query(base).v==9 && fast.seg.calls==1);
    fast.build();CHECK(fast.seg.calls==5 && fast.seg.query().v==9);
    _hld_path<_prop<>> lazy(base+3,0,base);
    lazy.build();CHECK(lazy.seg.query().sz==4);
    lazy.build();CHECK(lazy.seg.query().sz==4);
    _hld_path<point_backend> h(base+3,0,base);CHECK(h.seg.values.size()==4);
    h.add(base,base+1);h.add(base+2,base+3);h.build();
    for(int i=0;i<4;i++)h.set(base+i,{i+1});
    h.add(base+1,base+3);h.build();CHECK(h.query(base,base+2).v==10);
    h.build();for(int i=0;i<4;i++)CHECK(h.query(base+i).v==i+1);
    h.clear(base+1,1,base);h.add(base,base+1);h.build();h.set(base+1,{7});
    CHECK(h.query(base,base+1).v==7);CHECK(h.query_sub(base+1).v==0);
}

void check_hld_subtree(bool base,int mode){
    auto adj=sample_tree();_hld_path<_prop<>> h(base+6,mode,base);
    add_edges(h,adj,base);h.build();h.update_sub(base+1,{5});
    vector<long long> values(7,0);
    values[3]=values[4]=5;if(!mode)values[1]=5;
    for(int v=0;v<7;v++)CHECK(h.query(v+base).v==values[v]);
    CHECK(h.query_sub(base+1).v==(!mode?15:10));
    h.build();h.update_sub(base+3,{2});if(!mode)values[3]+=2;
    for(int v=0;v<7;v++)CHECK(h.query(v+base).v==values[v]);
    long long expected=0;for(int v:path_vertices(adj,3,6))expected+=values[v];
    CHECK(h.query(base+3,base+6).v==expected);
}

void check_hld_make(bool base,int mode){
    auto adj=sample_tree();int n=base+6;
    _hld_path<_seg<>> h(n,mode,base);add_edges(h,adj,base);h.build();
    vector<monoid::node> values(n+3,monoid::id());
    for(int i=0;i<(int)values.size();i++)values[i]={100+i};
    h.make(values);
    for(int v=base;v<=n;v++)CHECK(h.query(v).v==values[v].v);
    for(int st=0;st<7;st++)for(int en=0;en<7;en++){
        auto path=path_vertices(adj,st,en);long long expected=0;
        if(!mode)for(int v:path)expected+=values[v+base].v;
        else for(int i=1;i<(int)path.size();i++){
            int a=path[i-1]+base,b=path[i]+base;
            expected+=values[h.parent(b)==a?b:a].v;
        }
        CHECK(h.query(st+base,en+base).v==expected);
    }
    h.build();for(int v=base;v<=n;v++)CHECK(h.query(v).v==values[v].v);
    vector<monoid::node> short_values{{77},{88}};h.make(short_values);
    for(int v=base;v<=n;v++)CHECK(h.query(v).v==(v<2?short_values[v].v:0));
    h.make(vector<monoid::node>{});
    for(int v=base;v<=n;v++)CHECK(h.query(v).v==0);
    h.make(values);h.build();for(int v=base;v<=n;v++)CHECK(h.query(v).v==values[v].v);

    _hld_path<_prop<>> lazy(n,mode,base);add_edges(lazy,adj,base);lazy.build();
    vector<action::node> a(n+1,action::leaf());for(int v=0;v<=n;v++)a[v]={v+10,1};
    lazy.update(base,base+6,{100});lazy.make(a);
    for(int v=base;v<=n;v++){CHECK(lazy.query(v).v==v+10);CHECK(lazy.query(v).sz==1);}
    lazy.update_sub(base,{3});lazy.build();
    for(int v=base;v<=n;v++)CHECK(lazy.query(v).v==v+10+(!mode||v!=base?3:0));
    lazy.make(a);for(int v=base;v<=n;v++)CHECK(lazy.query(v).v==v+10);
    lazy.make(vector<action::node>{});CHECK(lazy.query(base,base+6).v==0);CHECK(lazy.query(base,base+6).sz==0);

    using P=bidirectional<text_monoid>;
    _hld_path<_seg<P>> text(n,mode,base);add_edges(text,adj,base);text.build();
    vector<P::node> words(n+1,P::id());
    for(int v=base;v<=n;v++)words[v]=mode?P::node{"d"+to_string(v),"u"+to_string(v)}:P::lift("v"+to_string(v));
    text.make(words);
    for(int st=0;st<7;st++)for(int en=0;en<7;en++){
        auto path=path_vertices(adj,st,en);string expected;
        if(!mode)for(int v:path)expected+=words[v+base].forward;
        else for(int i=1;i<(int)path.size();i++){
            int a=path[i-1]+base,b=path[i]+base;
            expected+=text.parent(b)==a?words[b].forward:words[a].backward;
        }
        CHECK(text.query(st+base,en+base).forward==expected);
        CHECK(as_const(text).query(st+base,en+base).forward==expected);
    }
    text.build();for(int v=base;v<=n;v++)CHECK(text.query(v).forward==words[v].forward);

    _hld_path<point_backend> fallback(base+3,mode,base);
    fallback.add(base,base+1);fallback.add(base+2,base+3);fallback.build();fallback.make(values);
    fallback.add(base+1,base+3);fallback.build();
    for(int v=base;v<=base+3;v++)CHECK(fallback.query(v).v==values[v].v);
    fallback.make(short_values);for(int v=base;v<=base+3;v++)CHECK(fallback.query(v).v==(v<2?short_values[v].v:0));
    fallback.make(vector<monoid::node>{});CHECK(fallback.query(base,base+2).v==0);

    h.clear(0,mode,base);h.build();h.make(values);h.make(vector<monoid::node>{});h.build();
    if(!base){h.make(vector<monoid::node>{{9}});CHECK(h.query(0).v==9);}
    h.clear(1,mode,!base);h.build();h.make(values);
    CHECK(h.query(!base).v==values[!base].v);
}

void check_hld_fenwick(bool base,int mode){
    auto adj=sample_tree();int n=base+6;
    _hld_path<_fw<>> h(n,mode,base);add_edges(h,adj,base);h.build();
    vector<_fw<>::node> values(n+1,_fw<>::node{0});
    for(int v=base;v<=n;v++)values[v]={v-base+1};
    auto verify=[&]{
        const auto& read=h;
        for(int v=base;v<=n;v++){CHECK(h.query(v).v==values[v].v);CHECK(read.query(v).v==values[v].v);}
        for(int st=0;st<7;st++)for(int en=0;en<7;en++){
            auto path=path_vertices(adj,st,en);long long expected=0;
            if(!mode)for(int v:path)expected+=values[v+base].v;
            else for(int i=1;i<(int)path.size();i++){
                int a=path[i-1]+base,b=path[i]+base;
                expected+=values[h.parent(b)==a?b:a].v;
            }
            CHECK(h.query(st+base,en+base).v==expected);
            CHECK(read.query(st+base,en+base).v==expected);
        }
        for(int root=base;root<=n;root++){
            long long expected=0;
            for(int v=base;v<=n;v++){
                int cur=v;while(cur!=-1&&cur!=root)cur=h.parent(cur);
                if(cur==root&&(!mode||v!=root))expected+=values[v].v;
            }
            CHECK(h.query_sub(root).v==expected);
            CHECK(read.query_sub(root).v==expected);
        }
    };
    h.make(values);verify();h.set(base+4,{20});values[base+4]={20};
    h.update(base+2,{3});values[base+2].v+=3;verify();h.build();verify();
    vector<_fw<>::node> short_values{{9},{8}};h.make(short_values);
    for(int v=base;v<=n;v++)values[v]=v<2?short_values[v]:_fw<>::node{0};verify();
    h.make(vector<_fw<>::node>{});for(auto& value:values)value={0};verify();
    h.clear(0,mode,base);h.build();h.make(vector<_fw<>::node>{});h.build();
    h.clear(base+1,mode,base);h.add(base,base+1);h.build();h.set(base+1,{4});
    CHECK(h.query(base,base+1).v==4);
    if(!mode){
        _fw2d<> grid(base+1,base+1,base);
        using node=_fw2d<>::node;
        grid.set(base,base,node{3});grid.set(base+1,base+1,node{5});
        using ops=decltype(grid)::policy;
        CHECK(ops::op(ops::id(),grid.query(base,base,base+1,base+1)).v==8);
        CHECK(ops::op(grid.query(base,base),grid.query(base+1,base+1)).v==8);
    }
}

void check_hld_direction(){
    check_const_queries();
    for(bool base:{false,true}){
        check_hld_order(base);check_hld_edges(base);check_hld_lazy(base);check_hld_forest(base);check_hld_fallback(base);
        for(int mode=0;mode<2;mode++)check_hld_subtree(base,mode);
        for(int mode=0;mode<2;mode++){check_hld_make(base,mode);check_hld_fenwick(base,mode);}
        for(int mode=0;mode<2;mode++)for(unsigned seed=1;seed<=16;seed++)check_hld_parts(base,mode,seed);
    }
}

void run(){for(bool base:{false,true}){check_monoids(base);check_actions(base);}}
}

int main(){
    int failures = 0;
    for(auto [name,test]:vector<pair<string,void(*)()>>{{"hld_direction",bidirectional_checks::check_hld_direction},{"bidirectional",bidirectional_checks::run},{"lazy_equality",check_lazy_equality},{"factory_construction",check_factory_construction},{"default_lazy",check_default_lazy},{"explicit_id",check_explicit_id},
        {"affine",check_affine},{"hash_defaults",check_hash_defaults},{"hash_lcp",check_hash_lcp},{"hash_operations",check_hash_operations},{"hash_build",check_hash_build},{"deque_hash_build",check_deque_hash_build},{"deque_hash_reuse",check_deque_hash_reuse},{"fixed_hash",check_fixed_hash}}){
        try{test();cout<<"PASS "<<name<<'\n';}catch(const exception& e){++failures;cerr<<"FAIL "<<name<<": "<<e.what()<<'\n';}
    }
    cout<<checks<<" identity/initial-leaf/hash checks, "<<failures<<" failed groups\n";
    return failures != 0;
}
