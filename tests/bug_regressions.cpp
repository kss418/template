#include <bits/stdc++.h>
namespace fft_templates {
#include "../FFT.cpp"
}
namespace numeric_templates {
#include "../Number_Theory.cpp"
}
namespace combinatorics {
using numeric_templates::_mint;
using numeric_templates::_dynamic_mint;
using numeric_templates::_crt;
#include "../Combinatorics.cpp"
}
namespace geometry {
using numeric_templates::_frac_t;
#include "../Geometry.cpp"
}
namespace automata {
#include "../Automata.cpp"
}
namespace strings {
#include "../String.cpp"
}
namespace algebra {
using numeric_templates::_frac_t;
#include "../Linear_Algebra.cpp"
}
namespace offline {
#include "../Others.cpp"
}
namespace graph_sets {
#include "../DSU.cpp"
}
namespace graphs {
using graph_sets::_uf;
#include "../Graph.cpp"
}
using namespace std;
static int checks = 0;
#define CHECK(c) do { ++checks; if (!(c)) throw runtime_error(string("line ") + to_string(__LINE__) + ": " + #c); } while (0)

static_assert(same_as<decltype(numeric_templates::_gcd::build(0,0)),tuple<long long,long long,long long>>);
static_assert(same_as<decltype(numeric_templates::_gcd::solve(0,0,1)),optional<pair<long long,long long>>>);
static_assert(numeric_templates::_gcd::ret(-6,4)==2);
static_assert(numeric_templates::_gcd::ret(LLONG_MIN,-1)==1);
static_assert(numeric_templates::_gcd::inv(-1,7)==6);
static_assert(numeric_templates::_gcd::inv(-4,7)==5);
static_assert(numeric_templates::_gcd::inv(6,9)==-1);
static_assert(numeric_templates::_gcd::solve(6,8,14)==make_optional(pair{6ll,7ll}));
static_assert(!numeric_templates::_gcd::solve(6,5,14));
static_assert([]{auto[g,a,b]=numeric_templates::_gcd::build(LLONG_MIN,-1);return g==1 && (__int128_t)LLONG_MIN*a-b==1;}());

void check_gcd(){
    namespace calc=numeric_templates::_gcd;
    auto magnitude=[](long long v){return v<0?0ull-(unsigned long long)v:(unsigned long long)v;};
    auto verify_gcd=[&](long long a,long long b){
        auto expected=std::gcd(magnitude(a),magnitude(b));
        if(expected>(unsigned long long)LLONG_MAX)return;
        auto[g,cx,cy]=calc::build(a,b);
        CHECK(g==(long long)expected);CHECK(calc::ret(a,b)==g);
        CHECK((__int128_t)a*cx+(__int128_t)b*cy==g);
    };
    for(long long a=-35;a<=35;++a)for(long long b=-35;b<=35;++b)verify_gcd(a,b);
    vector<long long> limits{LLONG_MIN,LLONG_MIN+1,-LLONG_MAX,-2,-1,0,1,2,LLONG_MAX-1,LLONG_MAX};
    for(auto a:limits)for(auto b:limits)verify_gcd(a,b);
    for(long long mod=1;mod<=64;++mod)for(long long a=-80;a<=80;++a){
        long long expected=-1;
        for(long long v=0;v<mod;++v)if(((__int128_t)a*v-1)%mod==0){expected=v;break;}
        CHECK(calc::inv(a,mod)==expected);
    }
    for(long long mod=1;mod<=25;++mod)for(long long a=-20;a<=20;++a)for(long long b=-20;b<=20;++b){
        vector<long long> expected;
        for(long long v=0;v<mod;++v)if((a*v-b)%mod==0)expected.push_back(v);
        auto result=calc::solve(a,b,mod);CHECK(result.has_value()==!expected.empty());
        if(!result)continue;
        auto[value,period]=*result;CHECK(value==expected.front());CHECK(period>0);
        vector<long long> actual;for(long long v=value;v<mod;v+=period)actual.push_back(v);
        CHECK(actual==expected);
    }
    auto verify_mod=[&](long long a,long long b,long long mod){
        auto g=std::gcd(magnitude(a),(unsigned long long)mod);
        auto inverse=calc::inv(a,mod);
        if(g==1){CHECK(inverse>=0 && inverse<mod);CHECK(((__int128_t)a*inverse-1)%mod==0);}
        else CHECK(inverse==-1);
        auto result=calc::solve(a,b,mod);CHECK(result.has_value()==(b%(long long)g==0));
        if(!result)return;
        auto[value,period]=*result;CHECK(value>=0 && value<period);CHECK(period==mod/(long long)g);
        CHECK(((__int128_t)a*value-b)%mod==0);
        CHECK(((__int128_t)a*((__int128_t)value+period)-b)%mod==0);
    };
    for(auto a:limits)for(auto b:limits)for(long long mod:{1ll,2ll,7ll,LLONG_MAX-1,LLONG_MAX})verify_mod(a,b,mod);
    mt19937_64 rng(9119);uniform_int_distribution<long long> input(LLONG_MIN,LLONG_MAX),modulus(1,LLONG_MAX);
    for(int trial=0;trial<4000;++trial){
        auto a=input(rng),b=input(rng);verify_gcd(a,b);verify_mod(a,b,modulus(rng));
    }
}

template<class T>
concept string_build_input = requires(T& value,const string& s,span<const long long> v){value.build(s);value.build(v);};
template<class T>
concept string_make_input = requires(T& value,const string& s){value.make(s);} || requires(T& value,span<const long long> v){value.make(v);};
static_assert(string_build_input<strings::_kmp<>> && !string_make_input<strings::_kmp<>>);
static_assert(string_build_input<strings::_sa<>> && !string_make_input<strings::_sa<>>);
static_assert(string_build_input<strings::_mnc<>> && !string_make_input<strings::_mnc<>>);
static_assert(string_build_input<strings::_z<>> && !string_make_input<strings::_z<>>);
template<class T>
concept noarg_build = requires(T& value){value.build();};
static_assert(!noarg_build<offline::_lcs>);

template<class T>
concept fft_coefficient = requires{typename fft_templates::_fft<8,T>;};
template<class F, class Range>
concept fft_make_input = requires(const F& f,const Range& values){f.make(values);};
template<class F, class R>
concept fft_inverse_output = requires(const F& f,const typename F::node& value){{f.inverse(value)}->same_as<vector<R>>;};
static_assert(fft_coefficient<int> && fft_coefficient<long long> && fft_coefficient<unsigned>);
static_assert(fft_coefficient<bool> && fft_coefficient<__int128_t>);
static_assert(!fft_coefficient<float> && !fft_coefficient<double> && !fft_coefficient<complex<double>>);
static_assert(fft_make_input<fft_templates::_fft<8>,vector<long long>>);
static_assert(!fft_make_input<fft_templates::_fft<8>,vector<int>>);
static_assert(fft_make_input<fft_templates::_fft<8,int>,vector<int>>);
static_assert(fft_make_input<fft_templates::_fft<8,int>,span<const int,3>>);
static_assert(fft_make_input<fft_templates::_fft<8,bool>,span<const bool>>);
static_assert(fft_inverse_output<fft_templates::_fft<8,int>,int>);
static_assert(fft_inverse_output<fft_templates::_fft<8>,long long>);
template<class A, class B>
concept fft_addable = requires(A a,const B& b){a+b;a+=b;};
template<class A, class B>
concept fft_multipliable = requires(A a,const B& b){a*b;a*=b;};
template<class F, class N>
concept fft_invertible = requires(const F& f,const N& n){f.inverse(n);};
using fft_node8=fft_templates::_fft<8>::node;
using fft_node16=fft_templates::_fft<16>::node;
static_assert(fft_addable<fft_node8,fft_node8> && fft_multipliable<fft_node8,fft_node8>);
static_assert(!fft_addable<fft_node8,fft_node16> && !fft_multipliable<fft_node8,fft_node16>);
static_assert(fft_invertible<fft_templates::_fft<8>,fft_node8>);
static_assert(!fft_invertible<fft_templates::_fft<8>,fft_node16>);
static_assert(is_default_constructible_v<fft_templates::_fft<8>>);
static_assert(!is_constructible_v<fft_templates::_fft<8>,size_t>);

void check_fft_arrays(){
    using value=long long;
    auto add=[](vector<value> a,const vector<value>& b){
        a.resize(max(a.size(),b.size()),0);for(size_t i=0;i<b.size();++i)a[i]+=b[i];return a;
    };
    auto mul=[](const vector<value>& a,const vector<value>& b){
        if(a.empty()||b.empty())return vector<value>{};
        vector<value> result(a.size()+b.size()-1,0);
        for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)result[i+j]+=a[i]*b[j];
        return result;
    };
    fft_templates::_fft<0,int> empty;auto zero=empty.make(vector<int>{});CHECK(empty.inverse(zero).empty());
    CHECK(empty.inverse(zero+zero).empty());CHECK(empty.inverse(zero*zero).empty());
    fft_templates::_fft<1,int> single;auto constant=single.make(vector<int>{7});CHECK(single.inverse(constant*constant)==vector<int>{49});
    fft_templates::_fft<3,int> small;const vector<int> input{1,2};auto original=small.make(input);
    CHECK(small.inverse(original*original)==vector<int>({1,4,4}));CHECK(input==vector<int>({1,2}));
    auto square=original;square*=square;CHECK(small.inverse(square)==vector<int>({1,4,4}));
    fft_templates::_fft<3,int> same_size;auto other=same_size.make(vector<int>{3,4});
    CHECK(small.inverse(original*other+original)==vector<int>({4,12,8}));
    fft_templates::_fft<4,unsigned> unsigned_plan;auto ua=unsigned_plan.make(vector<unsigned>{1,2});auto ub=unsigned_plan.make(vector<unsigned>{1,0,1});
    CHECK(unsigned_plan.inverse(ua*ub)==vector<unsigned>({1,2,1,2}));
    fft_templates::_fft<4,bool> bool_plan;const bool flags[]{true,false,true};
    CHECK(bool_plan.inverse(bool_plan.make(flags))==vector<bool>({true,false,true}));
    fft_templates::_fft<4,__int128_t> wide_plan;
    CHECK(wide_plan.inverse(wide_plan.make(vector<__int128_t>{-2,3}))==vector<__int128_t>({-2,3}));
    mt19937 rng(921);
    for(int la=0;la<=9;++la)for(int lb=0;lb<=9;++lb)for(int trial=0;trial<3;++trial){
        vector<value> a(la),b(lb);
        for(auto& v:a)v=(int)(rng()%21)-10;
        for(auto& v:b)v=(int)(rng()%21)-10;
        const auto saved_a=a;const auto saved_b=b;
        auto product=mul(a,b),squared=mul(a,a),triple=mul(product,a);
        fft_templates::_fft<32> plan;const auto& read=plan;auto fa=read.make(a),fb=read.make(b);
        CHECK(read.inverse(fa)==a);CHECK(read.inverse(fb)==b);
        CHECK(read.inverse(fa+fb)==add(a,b));CHECK(read.inverse(fa*fb)==product);
        CHECK(read.inverse(fa*fb+fa)==add(product,a));CHECK(read.inverse((fa*fb)*fa)==triple);
        auto inplace=fa;inplace*=inplace;CHECK(read.inverse(inplace)==squared);
        inplace=fa;inplace+=inplace;CHECK(read.inverse(inplace)==add(a,a));
        CHECK(read.inverse(fa)==a);CHECK(read.inverse(fb)==b);CHECK(a==saved_a);CHECK(b==saved_b);
    }
    for(int length:{16,17,31,32,33,64,65}){
        vector<value> a(length),b(length-1);
        for(auto& v:a)v=(int)(rng()%2001)-1000;
        for(auto& v:b)v=(int)(rng()%2001)-1000;
        fft_templates::_fft<129> plan;auto fa=plan.make(a),fb=plan.make(b);
        CHECK(plan.inverse(fa*fb)==mul(a,b));CHECK(plan.inverse(fa+fb)==add(a,b));
    }
    auto detached=[](){fft_templates::_fft<8,int> plan;return plan.make(vector<int>{2,3});}();
    fft_templates::_fft<8,int> reader;CHECK(reader.inverse(detached*detached)==vector<int>({4,12,9}));
}

void check_fft_span(){
    const fft_templates::_fft<7,int> plan;
    static_assert(fft_templates::_fft<7>::capacity()==8);
    static_assert(fft_templates::_fft<0>::capacity()==0);
    int a[]={9,1,2,3,8};
    const array<int,3> b={4,5,6};
    auto fa=plan.make(span{a}.subspan(1,3));
    auto fb=plan.make(span{b});
    CHECK(plan.inverse(fa*fb)==vector<int>({4,13,28,27,18}));
    CHECK((fa*fb).size()==5 && !(fa*fb).empty());
    CHECK(plan.inverse(plan.make(span{a}))==vector<int>({9,1,2,3,8}));
    vector<int> v={7,2,3,9};
    auto fv=plan.make(span{v}.subspan(1,2));
    v[1]=100;
    CHECK(plan.inverse(fv)==vector<int>({2,3}));
    CHECK(plan.inverse(fa)==vector<int>({1,2,3}));
    span<const int> blank;
    auto zero=plan.make(blank);
    CHECK(zero.empty() && zero.size()==0);
    CHECK((zero*fa).empty() && (zero*fa).size()==0);
    CHECK((zero+fa).size()==3 && !(zero+fa).empty());
    CHECK(plan.inverse(zero+fa)==vector<int>({1,2,3}));
    CHECK(a[0]==9 && a[1]==1 && a[2]==2 && a[3]==3 && a[4]==8);
    fft_templates::_fft<0,int> no_capacity;
    CHECK(no_capacity.make(span<const int>{}).empty());
    vector<int> full(plan.capacity(),1);
    CHECK(plan.inverse(plan.make(span{full}))==vector<int>(8,1));
}

void check_fft_precision(){
    fft_templates::_fft<1> single;
    const vector<long long> input={9007199254740993LL};
    CHECK(single.inverse(single.make(input))==input);
    const int length=32768;
    fft_templates::_fft<65536> plan;
    auto a=plan.make(vector<long long>(length,100000));
    auto product=plan.inverse(a*a);
    CHECK(product.size()==2*length-1);
    for(int i=0;i<(int)product.size();++i){
        long long count=i<length?i+1:2*length-1-i;
        CHECK(product[i]==count*10000000000LL);
    }
}

void check_fft_output(){
    fft_templates::_fft<8,int> plan;
    const auto a=plan.make(vector<int>{3,2,1});
    ostringstream out;out<<a<<':'<<a;CHECK(out.str()=="123:123");
    CHECK(plan.inverse(a)==vector<int>({3,2,1}));
    ostringstream zeros;zeros<<plan.make(vector<int>{0,0,1});CHECK(zeros.str()=="100");
    ostringstream coefficients;coefficients<<plan.make(vector<int>{12,34});CHECK(coefficients.str()=="3412");
    ostringstream zero;zero<<plan.make(vector<int>{0});CHECK(zero.str()=="0");
    fft_templates::_fft<0,int> empty;ostringstream blank;blank<<empty.make(vector<int>{});CHECK(blank.str()=="0");
    const auto nine=plan.make(vector<int>{9,9});
    ostringstream product;product<<(nine*nine);CHECK(product.str()=="8116281");
    CHECK(plan.inverse(nine)==vector<int>({9,9}));
    const auto big=plan.make(vector<int>{100000});
    ostringstream wide;wide<<(big*big);CHECK(wide.str()=="10000000000");
}

void check_fft_carry(){
    using value=long long;fft_templates::_fft<8,int> plan;
    const auto a=plan.make(vector<int>{9,9});const auto square=a*a;
    auto decimal=plan.carry(square);
    static_assert(same_as<decltype(decimal),fft_templates::_fft<8,int>::node>);
    CHECK(plan.inverse(decimal)==vector<int>({1,0,8,9}));
    CHECK(plan.inverse_carry(square)==vector<value>({1,0,8,9}));
    ostringstream out;out<<decimal;CHECK(out.str()=="9801");
    CHECK(plan.inverse(plan.carry(decimal))==vector<int>({1,0,8,9}));
    CHECK(plan.inverse(square)==vector<int>({81,162,81}));
    CHECK(plan.inverse(plan.carry(decimal*plan.make(vector<int>{2})))==vector<int>({2,0,6,9,1}));
    CHECK(plan.inverse(plan.carry(plan.make(vector<int>{3,2,1}),2))==vector<int>({1,1,0,1}));
    CHECK(plan.inverse(plan.carry(plan.make(vector<int>{31,31}),16))==vector<int>({15,0,2}));
    CHECK(plan.inverse_carry(plan.make(vector<int>{31,31}),16)==vector<value>({15,0,2}));
    CHECK(plan.inverse_carry(plan.make(vector<int>{0,0,0}))==vector<value>{0});
    CHECK(plan.inverse_carry(plan.make(vector<int>{})).empty());
    CHECK(plan.inverse(plan.carry(plan.make(vector<int>{0,0,0})))==vector<int>{0});
    CHECK(plan.inverse(plan.carry(plan.make(vector<int>{9,0,0})))==vector<int>{9});
    CHECK(plan.inverse(plan.carry(plan.make(vector<int>{81})))==vector<int>({1,8}));
    auto big_digit=plan.make(vector<int>{1'000'000});
    const value radix=1'000'000'000'001LL;
    CHECK(plan.inverse_carry(plan.carry(big_digit*big_digit,radix),radix)==vector<value>{1'000'000'000'000LL});
    fft_templates::_fft<1,int> single;
    CHECK(single.inverse_carry(single.make(vector<int>{81}))==vector<value>({1,8}));
    auto empty=plan.carry(plan.make(vector<int>{}));CHECK(plan.inverse(empty).empty());
    ostringstream empty_out;empty_out<<empty;CHECK(empty_out.str()=="0");
    fft_templates::_fft<0,int> no_capacity;CHECK(no_capacity.inverse(no_capacity.carry(no_capacity.make(vector<int>{}))).empty());
    auto decode=[](const vector<value>& digits,value radix){
        __int128_t result=0;for(size_t i=digits.size();i--;)result=result*radix+digits[i];return result;
    };
    mt19937 rng(461);fft_templates::_fft<64> random_plan;
    for(value radix:{2,3,10,16,1000})for(int length=0;length<=8;++length)for(int trial=0;trial<5;++trial){
        vector<value> input(length);for(auto& coefficient:input)coefficient=rng()%1000;
        auto source=random_plan.make(input);auto normalized=random_plan.carry(source,radix);
        auto digits=random_plan.inverse_carry(source,radix);
        CHECK(random_plan.inverse(normalized)==digits);
        CHECK(decode(digits,radix)==decode(input,radix));
        for(auto digit:digits)CHECK(0<=digit && digit<radix);
        CHECK(digits.empty() || digits.size()==1 || digits.back()!=0);
        CHECK(random_plan.inverse(source)==input);
        CHECK(random_plan.inverse(random_plan.carry(normalized,radix))==digits);
    }
    fft_templates::_fft<128> wide;value big=(1LL<<62)+(1LL<<61);
    auto source=wide.make(vector<value>{big,big});auto coefficients=wide.inverse(source);
    auto digits=wide.inverse(wide.carry(source,2));
    CHECK(decode(digits,2)==decode(coefficients,2));for(auto digit:digits)CHECK(digit==0 || digit==1);
}

template<class G>
concept can_normalize=requires(G& g){g.normalize();};

void check_rc_split(){
    using hull_type=geometry::_ch<>;using diameter_type=geometry::_rc<>;
    using point=hull_type::point;using ids=pair<int,int>;
    static_assert(derived_from<diameter_type,hull_type>);
    static_assert(derived_from<hull_type,geometry::_polygon<>>);
    static_assert(!can_normalize<hull_type> && !can_normalize<diameter_type>);
    static_assert(same_as<ranges::range_reference_t<hull_type>,const point&>);
    static_assert(same_as<ranges::range_reference_t<diameter_type>,const point&>);
    static_assert(same_as<decltype(declval<const diameter_type&>().ret()),pair<point,point>>);
    static_assert(same_as<decltype(declval<const diameter_type&>().idx()),ids>);
    static_assert(same_as<decltype(declval<const diameter_type&>().hull()),const vector<point>&>);
    static_assert(same_as<decltype(declval<const diameter_type&>().hull_idx()),const vector<int>&>);
    auto verify=[](const diameter_type& d,const vector<point>& input){
        __int128_t mx=0;ids expected{-1,-1};
        for(int i=0;i<(int)input.size();i++)for(int j=i;j<(int)input.size();j++){
            auto dx=input[i].get_x()-input[j].get_x(),dy=input[i].get_y()-input[j].get_y();
            auto now=dx*dx+dy*dy;
            if(expected.first==-1 || now>mx){mx=now;expected={i,j};}
        }
        CHECK(d.idx()==expected && d.dist2()==mx && d.dist()==sqrtl((long double)mx));
        if(input.empty())CHECK(d.ret()==make_pair(point{},point{}));
        else CHECK(d.ret()==make_pair(input[expected.first],input[expected.second]));
        hull_type h(input);h.build();
        CHECK(d.hull()==h.ret() && d.hull_idx()==h.idx());
        const auto& v=d.hull();
        int n=v.size(),calls=0;
        set<ids> found,want;
        vector<ids> full,strict;
        if(n==1)full=strict={{0,0}};
        if(n==2)full=strict={{0,1}};
        for(int l=0;n>=3 && l<n;l++){
            int r=(l+1)%n,first=r,last=r;
            auto area=[&](int i){return v[l].cross(v[r],v[i]);};
            for(int i=(r+1)%n;i!=l;i=(i+1)%n){
                if(area(i)>area(first))first=i;
                if(area(i)==area(first))last=i;
            }
            full.emplace_back(l,first);
            if(first!=last){
                full.emplace_back(r,first);
                full.emplace_back(l,last);
            }
            full.emplace_back(r,last);
            strict.emplace_back(l,first);
            strict.emplace_back(r,last);
        }
        d.it_pair([&](int a,int b){
            CHECK(calls<(int)full.size() && full[calls]==ids(a,b));
            calls++;
        });
        CHECK(calls==(int)full.size());
        calls=0;
        d.it_pair([&](int a,int b){
            CHECK(calls<(int)strict.size() && strict[calls]==ids(a,b));
            if(v[a].dist2(v[b])==mx)found.insert(minmax(a,b));
            calls++;
        },true);
        CHECK(calls==(int)strict.size());
        for(int i=0;i<n;i++)for(int j=i;j<n;j++)if(v[i].dist2(v[j])==mx)want.emplace(i,j);
        CHECK(found==want && d.idx()==expected);
        for(int i=0;i<(int)v.size();i++){
            CHECK(d.hull_idx()[i]==find(all(input),v[i])-input.begin());
            if(v.size()<3)continue;
            auto edge=v[(i+1)%v.size()]-v[i];
            CHECK(edge.cross(v[(i+2)%v.size()]-v[i])>0);
            for(auto q:input)CHECK(edge.cross(q-v[i])>=0);
        }
    };
    auto run=[&](vector<point> input){
        diameter_type d(input);d.build();verify(d,input);
        d.build();verify(d,input);
        CHECK(d.add(90,95)==(int)input.size());input.emplace_back(90,95);
        d.build();verify(d,input);
        d.clear();d.build();verify(d,{});
        d.build(input);verify(d,input);
        CHECK(ranges::equal(d,d.hull()) && d.size()==(int)d.hull_idx().size());
        const geometry::_polygon<>& poly=d;
        for(point q:vector<point>{{0,0},{2,1},{90,95}}){
            CHECK(d.locate(q)==poly.locate(q));
            CHECK(d.contains(q)==poly.contains(q));
        }
    };
    for(const auto& input:vector<vector<point>>{
        {},{{2,3}},{{0,0},{4,3}},{{1,1},{1,1},{1,1}},
        {{2,0},{0,0},{3,0},{1,0},{0,0}},{{0,0},{2,0},{2,2},{0,2},{1,1},{0,0}},
        {{-5,-5},{5,5},{-5,5},{5,-5},{0,0}},
        {{1000000000,1000000000},{-1000000000,-1000000000},{1000000000,-1000000000}},
        {{1000000000000LL,1000000000000LL},{1000000000001LL,1000000000002LL},{1000000000003LL,1000000000000LL}}
    })run(input);
    mt19937 rng(7727);
    for(unsigned mask=0;mask<(1u<<9);++mask){
        vector<point> input;for(int i=0;i<9;++i)if((mask>>i)&1)input.push_back({i%3,i/3});run(input);
    }
    for(int round=0;round<300;++round){
        vector<point> input;int n=rng()%28;for(int i=0;i<n;++i)input.push_back({(int)(rng()%31)-15,(int)(rng()%31)-15});run(input);
    }
    vector<point> boundary{{0,0},{1,0},{2,0},{3,0},{3,1},{3,2},{3,3},{2,3},{1,3},{0,3},{0,2},{0,1}};
    for(int direction=0;direction<2;++direction){
        for(size_t shift=0;shift<boundary.size();++shift){
            rotate(boundary.begin(),boundary.begin()+1,boundary.end());run(boundary);
            auto closed=boundary;closed.push_back(boundary.front());closed.insert(closed.begin(),closed.front());
            run(closed);
        }
        reverse(all(boundary));
    }
    for(const auto& line:vector<vector<point>>{{{1,0},{3,0},{2,0},{0,0}},{{2,2},{3,3},{-1,-1},{0,0}}}){
        run(line);
    }
}

void check_rc_precision_and_ties(){
    using point=geometry::_vec<>;using wide=__int128_t;
    geometry::_rc<> d;
    static_assert(same_as<decltype(d.dist2()),wide>);
    for(auto input:vector<vector<point>>{
        {},{{0,0}},{{0,0},{4000000000LL,0}},{{LLONG_MIN,0},{1,0}},
        {{-2000000000LL,-2000000000LL},{2000000000LL,-2000000000LL},{2000000000LL,2000000000LL},{-2000000000LL,2000000000LL}},
        {{LLONG_MIN,0},{1,0},{1,1},{LLONG_MIN,1}},
        {{LLONG_MAX-3,LLONG_MAX-3},{LLONG_MAX,LLONG_MAX-3},{LLONG_MAX,LLONG_MAX},{LLONG_MAX-3,LLONG_MAX}}
    }){
        wide mx=-1;pair<int,int> ids{-1,-1};
        for(int i=0;i<(int)input.size();i++)for(int j=i;j<(int)input.size();j++){
            wide value=input[i].dist2(input[j]);
            if(value>mx){mx=value;ids={i,j};}
        }
        d.make(input);d.build();
        CHECK(d.idx()==ids && d.dist2()==max(wide(0),mx));
    }
    using F=numeric_templates::_frac<>;
    vector<geometry::_vec<F>> v{{0,0},{F(1,2),0},{0,F(1,3)},{F(1,2),F(1,3)},{0,0}};
    geometry::_rc<F> fractional(v);fractional.build();
    CHECK(fractional.idx()==make_pair(0,3));
    CHECK(fractional.dist2()==F(13,36));
    CHECK(fractional.area<F>()==F(1,6) && fractional.contains({F(1,4),F(1,6)}));
    fractional.build(fractional.hull());
    CHECK(fractional.dist2()==F(13,36) && fractional.idx()==make_pair(0,2));
    fractional.build(v);
    CHECK(fractional.ret()==make_pair(v[0],v[3]));
}

template<class T>
concept ch_public_storage=requires(T& v){v.arr;} || requires(T& v){v.st;} || requires(T& v){v.p;} || requires(T& v){v.cnt;} || requires(T& v){v.num;};

void check_ch_api(){
    using hull_type=geometry::_ch<>;using point=hull_type::point;using wide=__int128_t;
    static_assert(!ch_public_storage<hull_type>);
    static_assert(same_as<decltype(&hull_type::build),void(hull_type::*)(bool)>);
    static_assert(same_as<decltype(declval<hull_type&>().add(point{})),int>);
    static_assert(same_as<decltype(declval<hull_type&>().add(0LL,0LL)),int>);
    static_assert(same_as<decltype(point{}.dist2(point{})),wide>);
    hull_type hull;hull.build();CHECK(hull.ret().empty() && hull.idx().empty());
    const auto& h=as_const(hull);
    CHECK(point(0,0).dist2({4000000000LL,4000000000LL})==(wide)32*1000000000000000000LL);
    wide delta=(wide)LLONG_MIN-1;CHECK(point(LLONG_MIN,0).dist2({1,0})==delta*delta);
    CHECK(point(1,0).dist2({LLONG_MIN,0})==delta*delta && point(3,4).dist2({3,4})==0);
    auto verify=[&](const vector<point>& input){
        CHECK(h.ret().size()==h.idx().size());
        for(size_t i=0;i<h.idx().size();++i){
            auto id=h.idx()[i];CHECK(0<=id && id<(long long)input.size());
            CHECK(h.ret()[i]==input[id]);CHECK(id==find(all(input),h.ret()[i])-input.begin());
        }
    };
    vector<point> input{{1,1},{3,1},{1,3},{1,1},{2,2}};
    hull.make(input);hull.build();verify(input);CHECK(h.ret()==vector<point>({{1,1},{3,1},{1,3}}));
    CHECK(h.size()==3 && h[0]==input[0] && h.area()==2 && h.area<numeric_templates::_frac<>>()==2);
    CHECK(h.boundary_count()==6 && h.interior_count()==0);
    CHECK(h.locate({2,2})==hull_type::location::boundary);
    auto saved=h.ret();hull.build();verify(input);CHECK(h.ret()==saved);
    CHECK(hull.add(4,4)==5);input.push_back({4,4});hull.build();verify(input);
    CHECK(any_of(all(h.idx()),[&](const auto& v){return v==5;}));
    saved=h.ret();hull.make(h.ret());hull.build();verify(saved);CHECK(h.ret()==saved);
    vector<point> subset(h.ret().begin()+1,h.ret().begin()+3);
    hull.make(span<const point>(h.ret()).subspan(1,2));hull.build();verify(subset);CHECK(h.ret().size()==2);
    hull.clear();hull.build();CHECK(h.ret().empty() && h.idx().empty());
    hull.clear();CHECK(hull.add(-2,7)==0);hull.build();CHECK(h.ret()==vector<point>({{-2,7}}) && h.idx()[0]==0);
    hull.make(span<const point>{});hull.build();CHECK(h.ret().empty() && h.idx().empty());
    CHECK(hull.add(point{9,8})==0);hull.build();CHECK(h.ret()==vector<point>({{9,8}}) && h.idx()[0]==0);
    vector<point> box{{0,0},{0,2},{2,0},{4,0},{4,4},{0,4},{4,2},{2,4},{1,1},{2,0}};
    hull.make(box);hull.build(true);verify(box);
    CHECK(h.idx()==vector<int>({0,2,3,6,4,7,5,1}));
    CHECK(h.area()==16 && h.perimeter()==16);
    hull_type corners(box);corners.build();
    for(int i=-1;i<=5;i++)for(int j=-1;j<=5;j++){
        CHECK(h.locate({i,j})==corners.locate({i,j}));
        CHECK(h.contains_convex({i,j})==corners.contains({i,j}));
    }
    hull.build();CHECK(h.idx()==corners.idx());
    hull.build(true);CHECK(h.size()==8);
    point line[]={{2,2},{0,0},{1,1},{1,1},{3,3}};
    hull.make(line);hull.build();CHECK(h.idx()==vector<int>({1,4}));
    hull.build(true);CHECK(h.idx()==vector<int>({1,2,0,4}));
    CHECK(!h.contains({1,1}) && h.area()==0);
    hull.clear();hull.build(true);CHECK(h.ret().empty() && !h.contains({0,0}));
    hull.add(0,0);hull.build(true);CHECK(h.size()==1);
    hull.add(0,1);hull.build(true);CHECK(h.size()==2);
    using F=numeric_templates::_frac<>;
    using G=geometry::_ch<F>;
    vector<G::point> points{{0,0},{F(1,2),0},{1,0},{0,F(1,3)},{0,0}};
    G fractional(points);fractional.build(true);
    CHECK(fractional.idx()==vector<int>({0,1,2,3}));
    CHECK(fractional.contains({F(3,4),0}));
    fractional.make(span<const G::point>{});fractional.build();CHECK(fractional.ret().empty() && fractional.idx().empty());
    fractional.make(points);fractional.build();
    CHECK(fractional.idx()==vector<int>({0,2,3}));
    CHECK(fractional.ret()==vector<G::point>({points[0],points[2],points[3]}));
}


template<class T>
concept public_solver_result=requires(T t){t.status;} || requires(T t){t.value;} ||
    requires(T t){t.rk;} || requires(T t){t.fr;} || requires(T t){t.basis;};

template<class T>
concept gf2_public_input=requires(T& v){v.bs;};

template<size_t m>
vector<bitset<m+1>> gf2_input(const algebra::_gf2<m>& system){
    vector<bitset<m+1>> input;
    for(int row=0;row<system.rows();++row)input.push_back(system.get_row(row));
    return input;
}

template<size_t m>
void verify_gf2(algebra::_gf2<m>& system,bool with_basis=false){
    using solver=algebra::_gf2<m>;
    size_t n=system.rows();
    static_assert(!gf2_public_input<solver>);
    static_assert(!public_solver_result<typename solver::result>);
    static_assert(same_as<decltype(as_const(system).rows()),int>);
    static_assert(same_as<decltype(system.ret().rank()),int>);
    static_assert(same_as<decltype(system.ret().free_count()),int>);
    static_assert(same_as<decltype(as_const(system).get_row(0)),const bitset<m+1>&>);
    static_assert(same_as<decltype(as_const(system).ret()),const typename solver::result&>);
    static_assert(same_as<decltype(as_const(system).ret().get_value()),const bitset<m>&>);
    static_assert(same_as<decltype(as_const(system).ret().get_basis()),const vector<bitset<m>>&>);
    auto input=gf2_input(system);set<unsigned> image,kernel;vector<unsigned> solutions;
    unsigned rhs=0;for(size_t row=0;row<n;++row)rhs|=(unsigned)input[row][m]<<row;
    for(unsigned value=0;value<(1u<<m);++value){
        unsigned mapped=0;
        for(size_t row=0;row<n;++row){
            bool parity=false;for(size_t col=0;col<m;++col)parity^=input[row][col] && ((value>>col)&1);
            mapped|=(unsigned)parity<<row;
        }
        image.insert(mapped);if(!mapped)kernel.insert(value);if(mapped==rhs)solutions.push_back(value);
    }
    int rank=0;while((1u<<rank)<image.size())++rank;
    system.build(with_basis);CHECK(gf2_input(system)==input);
    const auto& answer=as_const(system).ret();CHECK(&answer==&as_const(system).ret());
    CHECK(answer.rank()==rank && answer.free_count()==(long long)m-rank);
    CHECK(answer.inconsistent()==solutions.empty());CHECK(answer.unique()==(solutions.size()==1));
    CHECK(answer.multiple()==(solutions.size()>1));
    if(!solutions.empty()){
        auto value=(unsigned)answer.get_value().to_ullong();
        CHECK(find(all(solutions),value)!=solutions.end());
        CHECK(solutions.size()==(1u<<answer.free_count()));
    }
    const auto& basis=answer.get_basis();
    if(!with_basis){CHECK(basis.empty());return;}
    CHECK(basis.size()==(size_t)answer.free_count());
    set<unsigned> span{0};
    for(const auto& vector:basis){
        unsigned value=(unsigned)vector.to_ullong();CHECK(kernel.count(value)==1);
        auto original=span;for(unsigned v:original)span.insert(v^value);
        CHECK(span.size()==2*original.size());
    }
    CHECK(span==kernel);
    if(!solutions.empty()){
        set<unsigned> generated;for(unsigned v:span)generated.insert(v^(unsigned)answer.get_value().to_ullong());
        CHECK(generated==set<unsigned>(solutions.begin(),solutions.end()));
    }
}

template<size_t m>
void check_gf2_dimensions(){
    for(size_t n=0;n<=3;++n){
        algebra::_gf2<m> system(n);
        for(unsigned encoded=0;encoded<(1u<<(n*(m+1)));++encoded){
            unsigned bits=encoded;
            for(size_t row=0;row<n;++row){system.set_row(row,bitset<m+1>(bits));bits>>=m+1;}
            verify_gf2(system);verify_gf2(system,true);
            if(encoded%31==0){
                auto before=system.ret();system.build();const auto& after=system.ret();
                CHECK(after.inconsistent()==before.inconsistent() && after.unique()==before.unique());
                CHECK(after.get_value()==before.get_value());
                CHECK(after.rank()==before.rank() && after.free_count()==before.free_count());
                CHECK(after.get_basis().empty());
            }
        }
    }
}

void check_gf2(){
    check_gf2_dimensions<0>();check_gf2_dimensions<1>();check_gf2_dimensions<2>();check_gf2_dimensions<3>();
    algebra::_gf2<2> empty;verify_gf2(empty);CHECK(empty.ret().multiple() && empty.ret().free_count()==2);
    for(long long n:vector<long long>{5,0,2,1,7}){
        algebra::_gf2<2> input(n);
        if(n){input.set_a(n-1,1,1);input.set_b(n-1,1);}
        verify_gf2(input);CHECK(input.rows()==n);
        if(n)CHECK(input.ret().get_value().to_ulong()==2);
        input.clear();verify_gf2(input);CHECK(input.rows()==n);
    }
    algebra::_gf2<2> system(2);
    system.set_a(0,0,1);system.set_a(0,1,1);system.set_b(0,0);
    system.set_a(1,0,1);system.set_b(1,1);verify_gf2(system);
    CHECK(system.ret().unique() && system.ret().get_value().to_ulong()==3);
    system.set_b(0,1);verify_gf2(system);CHECK(system.ret().get_value().to_ulong()==1);
    system.set_a(0,1,0);system.set_b(0,0);verify_gf2(system);CHECK(system.ret().inconsistent());
    system.set_b(1,0);verify_gf2(system);
    CHECK(system.ret().multiple() && system.ret().rank()==1 && system.ret().free_count()==1);
    CHECK(system.ret().get_value().none());
    system.set_a(1,1,1);system.set_b(1,1);verify_gf2(system);
    CHECK(system.ret().unique() && system.ret().get_value().to_ulong()==2);
    system.clear();verify_gf2(system);CHECK(system.ret().multiple() && system.ret().free_count()==2);
    algebra::_gf2<129> wide(130);
    for(int i=0;i<129;++i){
        wide.set_a(i,i,1);if(i+1<129)wide.set_a(i,i+1,1);
        wide.set_b(i,(i%2) ^ (i+1<129?(i+1)%2:0));wide.set_a(129,i,1);
    }
    auto input=gf2_input(wide);wide.build();CHECK(gf2_input(wide)==input);
    CHECK(wide.ret().unique() && wide.ret().rank()==129 && wide.ret().free_count()==0);
    for(int i=0;i<129;++i)CHECK(wide.ret().get_value()[i]==(bool)(i%2));
    wide.set_b(129,1);input=gf2_input(wide);wide.build();CHECK(gf2_input(wide)==input);
    CHECK(wide.ret().inconsistent() && wide.ret().rank()==129 && wide.ret().free_count()==0);
    wide.clear();wide.build();CHECK(wide.ret().multiple() && wide.ret().free_count()==129);
    CHECK(wide.ret().rank()==0 && wide.ret().get_value().none());
}

void check_gf2_row_api(){
    using M=numeric_templates::_mint<2>;
    algebra::_gauss<M> g(2,3);
    algebra::_gf2<3> bits;
    vector<bitset<4>> rows{15,0};
    bits.make(rows);
    rows[0].reset();
    CHECK(bits.cols()==g.cols() && bits.rows()==g.rows() && bits.get_row(0)==bitset<4>(15));
    for(int mask=0;mask<16;mask++){
        bits.set_row(1,bitset<4>(mask));
        for(int i=0;i<2;i++){
            array<M,4> row;
            for(int j=0;j<4;j++)row[j]=bits.get_row(i)[j];
            g.set_row(i,row);
            CHECK(ranges::equal(g.get_row(i),row));
        }
        g.build(true);bits.build(true);
        const auto& a=g.ret();const auto& b=bits.ret();
        CHECK(a.inconsistent()==b.inconsistent() && a.rank()==b.rank());
        CHECK(a.get_basis().size()==b.get_basis().size());
        for(int j=0;j<3;j++){
            CHECK(a.get_value()[j].get_value()==b.get_value()[j]);
            for(int k=0;k<a.free_count();k++)CHECK(a.get_basis()[k][j].get_value()==b.get_basis()[k][j]);
        }
    }
    g.clear();g.build();
    CHECK(g.rows()==2 && g.cols()==3 && g.ret().rank()==0 && g.ret().multiple());
    bits.make({});bits.build(true);
    CHECK(bits.rows()==0 && bits.cols()==3 && bits.ret().get_basis().size()==3);
    algebra::_gf2<2> system;
    for(long long n:vector<long long>{5,5,0,2,1,7,2}){
        system.clear(n);CHECK(system.rows()==n);
        for(long long row=0;row<n;++row)CHECK(system.get_row(row).none());
        verify_gf2(system);CHECK(system.ret().multiple() && system.ret().rank()==0);
        if(n){
            system.set_row(n-1,bitset<3>(6));CHECK(system.get_row(n-1)==bitset<3>(6));
            verify_gf2(system);CHECK(system.ret().get_value().to_ulong()==2);
            system.set_row(n-1,system.get_row(n-1));CHECK(system.get_row(n-1)==bitset<3>(6));
        }
        system.clear();CHECK(system.rows()==n);
        for(long long row=0;row<n;++row)CHECK(system.get_row(row).none());
        verify_gf2(system);
        if(n)system.set_b(0,1);
    }
    algebra::_gf2<0> no_variables;
    for(long long n:vector<long long>{2,0,1,1}){
        no_variables.clear(n);verify_gf2(no_variables);CHECK(no_variables.ret().unique());
        if(n){no_variables.set_row(0,bitset<1>(1));verify_gf2(no_variables);CHECK(no_variables.ret().inconsistent());}
    }
    algebra::_gf2<129> wide(2);bitset<130> row;
    for(int col:{0,64,128,129})row[col]=1;
    wide.set_row(0,row);wide.set_row(1,wide.get_row(0));wide.build();
    CHECK(wide.get_row(0)==row && wide.get_row(1)==row);
    CHECK(wide.ret().multiple() && wide.ret().rank()==1 && wide.ret().free_count()==128);
    CHECK(wide.ret().get_value().count()==1 && wide.ret().get_value()[0]);
    wide.set_b(1,0);wide.build();CHECK(wide.ret().inconsistent());
    wide.clear(2);wide.build();CHECK(wide.get_row(0).none() && wide.get_row(1).none());
    CHECK(wide.ret().multiple() && wide.ret().rank()==0 && wide.ret().free_count()==129);
}

void check_gf2_basis(){
    algebra::_gf2<3> system(2);system.set_row(0,bitset<4>(15));
    verify_gf2(system,true);
    vector<bitset<3>> expected{bitset<3>(3),bitset<3>(5)};
    CHECK(system.ret().get_value().to_ulong()==1 && system.ret().get_basis()==expected);
    auto snapshot=system.ret();system.build(true);CHECK(system.ret().get_basis()==snapshot.get_basis());
    system.set_b(0,0);verify_gf2(system,true);CHECK(system.ret().get_value().none() && system.ret().get_basis()==expected);
    system.set_row(1,bitset<4>(15));verify_gf2(system,true);CHECK(system.ret().inconsistent() && system.ret().get_basis()==expected);
    system.build();CHECK(system.ret().inconsistent() && system.ret().get_basis().empty());
    CHECK(snapshot.get_value().to_ulong()==1 && snapshot.get_basis()==expected);
    system.clear();verify_gf2(system,true);CHECK(system.ret().get_basis().size()==3);
    system.clear(3);for(int i=0;i<3;++i){system.set_a(i,i,1);system.set_b(i,i%2);}
    verify_gf2(system,true);CHECK(system.ret().unique() && system.ret().get_basis().empty());
    algebra::_gf2<129> wide(2);bitset<130> row;for(int i:{0,64,128,129})row[i]=1;
    wide.set_row(0,row);wide.build(true);
    auto input=gf2_input(wide);const auto& basis=wide.ret().get_basis();
    CHECK(basis.size()==128 && wide.ret().multiple() && wide.ret().rank()==1);
    for(size_t i=0;i<basis.size();++i){
        bitset<129> v;v[i+1]=1;if(i+1==64 || i+1==128)v[0]=1;
        CHECK(basis[i]==v);CHECK(!(basis[i][0]^basis[i][64]^basis[i][128]));
    }
    wide.build(true);CHECK(gf2_input(wide)==input);
    wide.set_row(1,row);wide.set_b(1,0);wide.build(true);
    CHECK(wide.ret().inconsistent() && wide.ret().get_basis().size()==128);
    wide.build();CHECK(wide.ret().get_basis().empty());
    wide.clear(0);wide.build(true);CHECK(wide.ret().free_count()==129 && wide.ret().get_basis().size()==129);
    for(int i=0;i<129;++i)CHECK(wide.ret().get_basis()[i].count()==1 && wide.ret().get_basis()[i][i]);
    wide.clear(130);for(int i=0;i<129;++i)wide.set_a(i,i,1);
    wide.build(true);CHECK(wide.ret().unique() && wide.ret().get_basis().empty());
    wide.set_b(129,1);wide.build(true);CHECK(wide.ret().inconsistent() && wide.ret().get_basis().empty());
}

template<size_t N>
concept xor_basis_bits=requires{typename algebra::_xor_basis<N>;};
template<class T>
concept xor_basis_public_state=requires(T& v){v.basis;} || requires(T& v){v.rk;};

template<size_t N>
void check_xor_basis_small(){
    using basis_type=algebra::_xor_basis<N>;constexpr unsigned values=1u<<N;
    static_assert(!xor_basis_public_state<basis_type>);
    static_assert(same_as<decltype(declval<const basis_type&>().get_basis()),const array<uint64_t,N>&>);
    for(unsigned mask=0;mask<(1u<<values);++mask){
        basis_type basis;set<uint64_t> span{0};
        for(unsigned v=0;v<values;++v)if((mask>>v)&1){
            CHECK(basis.insert(v)==!span.count(v));CHECK(!basis.insert(v));
            auto old=span;for(auto value:old)span.insert(value^v);
        }
        int rank=0;while((1u<<rank)<span.size())++rank;CHECK(basis.rank()==rank);
        set<uint64_t> exported{0};
        for(auto v:as_const(basis).get_basis())if(v){auto old=exported;for(auto value:old)exported.insert(value^v);}
        CHECK(exported==span);
        auto stored=basis.get_basis();uint64_t index=0;
        for(auto value:span){auto got=basis.kth(index++);CHECK(got && *got==value);}
        CHECK(!basis.kth(index) && !basis.kth(UINT64_MAX));CHECK(basis.get_basis()==stored);
        for(unsigned v=0;v<2*values;++v){
            uint64_t pos=distance(span.begin(),span.lower_bound(v));
            CHECK(basis.can_make(v)==span.count(v));
            CHECK(basis.less(v)==pos);
            CHECK(basis.index(v)==(span.count(v)?optional<uint64_t>(pos):nullopt));
        }
        CHECK(!basis.can_make(uint64_t(1)<<63));CHECK(!basis.can_make(UINT64_MAX));
        for(unsigned seed=0;seed<2*values;++seed){
            uint64_t lo=UINT64_MAX,hi=0;for(auto v:span){lo=min(lo,v^seed);hi=max(hi,v^seed);}
            CHECK(basis.min_xor(seed)==lo && basis.max_xor(seed)==hi);
        }
        basis.clear();CHECK(basis.rank()==0 && basis.can_make(0));CHECK(!basis.can_make(1));
        for(auto v:basis.get_basis())CHECK(v==0);
        CHECK(basis.kth(0)==optional<uint64_t>(0) && !basis.kth(1));
        CHECK(basis.min_xor(UINT64_MAX)==UINT64_MAX && basis.max_xor(UINT64_MAX)==UINT64_MAX);
    }
}

void check_xor_basis(){
    static_assert(xor_basis_bits<0> && xor_basis_bits<1> && xor_basis_bits<63> && xor_basis_bits<64>);
    static_assert(!xor_basis_bits<65> && !xor_basis_bits<numeric_limits<size_t>::max()>);
    static_assert(same_as<algebra::_xor_basis<>,algebra::_xor_basis<64>>);
    check_xor_basis_small<0>();check_xor_basis_small<1>();check_xor_basis_small<2>();check_xor_basis_small<3>();
    algebra::_xor_basis<> basis;uint64_t high=uint64_t(1)<<63;
    CHECK(!basis.can_make(high));CHECK(basis.insert(high));CHECK(basis.get_basis()[63]==high);
    CHECK(basis.rank()==1 && basis.can_make(high) && !basis.can_make(1));
    CHECK(basis.insert(high|1));CHECK(basis.rank()==2 && basis.can_make(1));
    CHECK(basis.max_xor()==(high|1) && basis.min_xor(high|1)==0);
    basis.clear();CHECK(basis.rank()==0 && !basis.can_make(high));
    for(int i=0;i<64;++i){CHECK(basis.insert(uint64_t(1)<<i));CHECK(basis.rank()==i+1);}
    mt19937_64 rng(6777);
    for(int i=0;i<1000;++i){uint64_t seed=rng();CHECK(basis.can_make(seed));CHECK(basis.max_xor(seed)==UINT64_MAX && basis.min_xor(seed)==0);CHECK(basis.kth(seed)==optional<uint64_t>(seed));}
    CHECK(!basis.insert(UINT64_MAX) && basis.rank()==64);
    algebra::_xor_basis<63> narrow;
    for(int i=0;i<63;++i)CHECK(narrow.insert(uint64_t(1)<<i));
    CHECK(narrow.can_make(high-1) && !narrow.can_make(high) && !narrow.can_make(UINT64_MAX));
    CHECK(narrow.min_xor(UINT64_MAX)==high && narrow.max_xor(high)==UINT64_MAX);
    CHECK(narrow.kth(high-1)==optional<uint64_t>(high-1) && !narrow.kth(high) && !narrow.kth(UINT64_MAX));
    CHECK(basis.kth(UINT64_MAX)==optional<uint64_t>(UINT64_MAX));
    CHECK(!narrow.index(high) && narrow.less(UINT64_MAX)==high);
    CHECK(basis.index(UINT64_MAX)==UINT64_MAX && basis.less(UINT64_MAX)==UINT64_MAX);
    algebra::_xor_basis<> low;
    for(int i=0;i<63;++i)low.insert(uint64_t(1)<<i);
    CHECK(low.less(high)==high && !low.index(high));
}

void check_xor_basis_merge_kth(){
    using basis_type=algebra::_xor_basis<>;
    static_assert(same_as<decltype(declval<const basis_type&>().kth(uint64_t{})),optional<uint64_t>>);
    static_assert(same_as<decltype(declval<basis_type&>().merge(declval<const basis_type&>())),void>);
    for(unsigned left=0;left<16;++left)for(unsigned right=0;right<16;++right){
        algebra::_xor_basis<2> a,b;set<uint64_t> expected{0};
        for(unsigned v=0;v<4;++v){
            if((left>>v)&1)a.insert(v);if((right>>v)&1)b.insert(v);
            if(((left|right)>>v)&1){auto old=expected;for(auto value:old)expected.insert(value^v);}
        }
        auto original=b.get_basis();auto reverse=b;reverse.merge(a);a.merge(as_const(b));CHECK(b.get_basis()==original);
        uint64_t index=0;for(auto value:expected){CHECK(a.kth(index)==optional<uint64_t>(value));CHECK(reverse.kth(index)==a.kth(index));++index;}
        CHECK(!a.kth(index));for(unsigned v=0;v<8;++v)CHECK(a.can_make(v)==expected.count(v));
        auto saved=a.get_basis();int rank=a.rank();a.merge(a);CHECK(a.get_basis()==saved && a.rank()==rank);
        a.merge(b);CHECK(a.get_basis()==saved && a.rank()==rank);
        CHECK(a.max_xor()==*expected.rbegin() && a.min_xor()==0);
    }
    algebra::_xor_basis<0> empty;empty.merge(empty);CHECK(empty.rank()==0 && empty.kth(0)==optional<uint64_t>(0) && !empty.kth(1));
    uint64_t high=uint64_t(1)<<63;
    for(auto values:vector<vector<uint64_t>>{{},{1,3},{3,1},{6,5,3},{high|1,high|2},{UINT64_MAX,high,1},{high,uint64_t(1)<<42,3}}){
        for(int direction=0;direction<2;++direction){
            basis_type a,b;set<uint64_t> expected{0};
            for(size_t i=0;i<values.size();++i){
                (i%2?a:b).insert(values[i]);auto old=expected;for(auto value:old)expected.insert(value^values[i]);
            }
            auto input=b.get_basis();a.merge(b);CHECK(b.get_basis()==input);
            uint64_t index=0;for(auto value:expected){CHECK(a.kth(index)==optional<uint64_t>(value));CHECK(a.index(value)==index && a.less(value)==index);++index;}
            CHECK(!a.kth(index));reverse(values.begin(),values.end());
        }
    }
    basis_type even,odd;for(int i=0;i<64;++i)(i%2?odd:even).insert(uint64_t(1)<<i);
    CHECK(even.rank()==32 && odd.rank()==32);auto saved=odd.get_basis();even.merge(odd);
    CHECK(even.rank()==64 && odd.rank()==32 && odd.get_basis()==saved);
    for(uint64_t k:array<uint64_t,5>{0,1,high-1,high,UINT64_MAX})CHECK(even.kth(k)==optional<uint64_t>(k));
    even.merge(even);CHECK(even.rank()==64 && even.kth(UINT64_MAX)==optional<uint64_t>(UINT64_MAX));
    even.clear();CHECK(even.kth(0)==optional<uint64_t>(0) && !even.kth(1));
}

template<uint64_t mod>
void check_fixed_comb_mod(){
    int limit=min<uint64_t>(mod-1,70);
    combinatorics::_comb<mod> table(limit);const auto& read=table;
    vector<vector<uint64_t>> pascal(limit+1,vector<uint64_t>(limit+1));
    uint64_t fact=1;
    for(int n=0;n<=limit;++n){
        pascal[n][0]=pascal[n][n]=1;
        for(int r=1;r<n;++r)pascal[n][r]=((__uint128_t)pascal[n-1][r-1]+pascal[n-1][r])%mod;
        if(n)fact=(__uint128_t)fact*n%mod;
        CHECK(read.factorial(n)==fact);CHECK((__uint128_t)read.inv_factorial(n)*fact%mod==1);
        uint64_t perm=1;
        for(int r=0;r<=n;++r){
            if(r)perm=(__uint128_t)perm*(n-r+1)%mod;
            CHECK(read.comb(n,r)==pascal[n][r]);CHECK(read.perm(n,r)==perm);
        }
        CHECK(read.comb(n,-1)==0 && read.comb(n,n+1)==0);
        CHECK(read.perm(n,-1)==0 && read.perm(n,n+1)==0);
    }
    CHECK(read.comb(-1,0)==0);CHECK(read.perm(-1,0)==0);
    CHECK(read.multicomb(-1,0)==0);CHECK(read.multicomb(0,-1)==0);
    for(int n=0;n<=limit+1;n++)for(int r=0;r<=limit;r++){
        if(!n)CHECK(read.multicomb(n,r)==(r==0));
        else if(n+r-1<=limit)CHECK(read.multicomb(n,r)==pascal[n+r-1][r]);
    }
}

template<class C>
concept has_public_comb_mint = requires{ typename C::mint; };

void check_fixed_comb(){
    check_fixed_comb_mod<2>();check_fixed_comb_mod<7>();check_fixed_comb_mod<61>();
    check_fixed_comb_mod<998244353>();check_fixed_comb_mod<1000000007>();
    check_fixed_comb_mod<18446744073709551557ull>();
    combinatorics::_comb table(5);CHECK(table.comb(5,2)==10);
    combinatorics::_comb<> zero(0);CHECK(zero.comb(0,0)==1 && zero.comb(0,1)==0);
    static_assert(!has_public_comb_mint<decltype(table)>);
    static_assert(same_as<decltype(as_const(table).comb(0,0)),uint64_t>);
    static_assert(!is_constructible_v<combinatorics::_comb<7>,int,int>);
    combinatorics::_comb<> reusable;const auto& read=reusable;
    CHECK(read.comb(0,0)==1);CHECK(read.factorial(0)==1);CHECK(read.inv_factorial(0)==1);
    reusable.build(8);CHECK(read.comb(8,4)==70);CHECK(read.perm(8,3)==336);CHECK(read.multicomb(4,5)==56);
    reusable.build(2);CHECK(read.comb(2,1)==2);CHECK(read.factorial(2)==2);CHECK(read.multicomb(2,1)==2);
    reusable.build(0);CHECK(read.comb(0,0)==1);CHECK(read.multicomb(0,0)==1);CHECK(read.multicomb(0,7)==0);
    CHECK(read.multicomb(1,0)==1);reusable.build(8);CHECK(read.comb(8,4)==70);CHECK(read.inv_factorial(8)==421456191);
    combinatorics::_comb<18446744073709551557ull> wide(67);const auto& wide_read=wide;
    CHECK(wide_read.comb(67,33)==14226520737620288370ull);
}

void check_multinomial(){
    using namespace combinatorics;
    const _comb<101> fixed(18);
    const _lucas lucas(5);
    _comb_crt crt;
    CHECK(crt.multinomial({}).get_value()==0);
    crt.add(2,3);crt.add(3,2);crt.add(5,1);crt.build();
    auto verify=[&](const vector<int>& v,long long expected){
        vector<ll> w(all(v));
        CHECK(fixed.multinomial(v)==expected%101);
        CHECK(lucas.multinomial(w)==expected%5);
        auto ans=as_const(crt).multinomial(w);
        CHECK(ans.get_mod()==360 && ans.get_value()==expected%360);
    };
    verify({},1);verify({0,0},1);verify({1,3,2},60);verify({2,-1,3},0);verify({25,-1},0);
    array<ll,19> fact{1};
    for(int i=1;i<=18;i++)fact[i]=fact[i-1]*i;
    for(int a=0;a<=6;a++)for(int b=0;b<=6;b++)for(int c=0;c<=6;c++){
        verify({a,b,c},fact[a+b+c]/fact[a]/fact[b]/fact[c]);
    }
    constexpr ll big=7450580596923828125LL;
    array<ll,3> v{big,big,big};
    CHECK(lucas.multinomial(v)==1);
    crt.clear();crt.add(5,2);crt.build();
    CHECK(crt.multinomial(v).get_value()==6);
    array<ll,2> wide{LLONG_MAX,1};
    CHECK(crt.multinomial(wide).get_value()==(1ULL<<63)%25);
}

void check_catalan(){
    using namespace combinatorics;
    constexpr int limit=100;
    auto verify=[](uint64_t mod,const auto& get){
        vector<uint64_t> dp(limit+1);
        dp[0]=1%mod;
        CHECK(get(-1)==0 && get(0)==dp[0]);
        for(int n=1;n<=limit;++n){
            for(int i=0;i<n;++i)dp[n]=(dp[n]+(__uint128_t)dp[i]*dp[n-1-i])%mod;
            CHECK(get(n)==dp[n]);
        }
    };
    CHECK(_comb<2>(0).catalan(0)==1);
    const _comb<> small(2*limit);
    const _comb<18446744073709551557ull> wide(2*limit);
    verify(998244353,[&](int n){return small.catalan(n);});
    verify(18446744073709551557ull,[&](int n){return wide.catalan(n);});
    for(int mod:{2,3,5,7,97}){
        const _lucas table(mod);
        verify(mod,[&](int n){return table.catalan(n);});
        CHECK(table.catalan(LLONG_MIN)==0);
    }
    CHECK(_lucas(2).catalan(LLONG_MAX)==1);
    CHECK(_lucas(2).catalan(LLONG_MAX-1)==0);
    _comb_crt crt;
    auto check=[&](long long mod){
        crt.build();
        verify(mod,[&](int n){
            auto ans=as_const(crt).catalan(n);
            CHECK(!ans.inconsistent() && ans.get_mod()==mod);
            return ans.get_value();
        });
    };
    check(1);crt.add(2,3);check(8);
    CHECK(crt.catalan(LLONG_MAX).get_value()%2==1);
    CHECK(crt.catalan(LLONG_MIN).get_value()==0);
    crt.add(3,2);check(72);crt.add(5,1);check(360);
}

void check_quotient(){
    namespace q=numeric_templates::_quotient;
    for(int n=0;n<=100;++n){
        long long next=1;
        q::it(n,[&](long long l,long long r,long long v){
            CHECK(l==next && l<=r && r<=n);
            for(int i=l;i<=r;++i)CHECK(n/i==v);
            CHECK(r==n || n/(r+1)!=v);
            next=r+1;
        });
        CHECK(next==n+1);
        for(int m=0;m<=100;++m){
            next=1;
            q::it(n,m,[&](long long l,long long r,long long a,long long b){
                CHECK(l==next && l<=r && r<=min(n,m));
                for(int i=l;i<=r;++i)CHECK(n/i==a && m/i==b);
                CHECK(r==min(n,m) || n/(r+1)!=a || m/(r+1)!=b);
                next=r+1;
            });
            CHECK(next==min(n,m)+1);
        }
    }
    int calls=0;
    q::it(LLONG_MAX,4,[&](long long l,long long r,long long a,long long b){
        CHECK(l==r && a==LLONG_MAX/l && b==4/l);++calls;
    });
    CHECK(calls==4);
}

void check_lucas(){
    for(int mod:{2,3,5,7,11,97,257}){
        combinatorics::_lucas table(mod);const auto& read=table;CHECK(read.get_mod()==mod);
        vector<vector<int>> pascal(161,vector<int>(161));
        for(int n=0;n<=160;n++){
            pascal[n][0]=pascal[n][n]=1;
            for(int r=1;r<n;r++)pascal[n][r]=(pascal[n-1][r-1]+pascal[n-1][r])%mod;
            int perm=1;
            for(int r=0;r<=n;r++){
                if(r)perm=(long long)perm*(n-r+1)%mod;
                CHECK(read.comb(n,r)==pascal[n][r]);CHECK(read.perm(n,r)==perm);
            }
            CHECK(read.comb(n,-1)==0);CHECK(read.comb(n,n+1)==0);
            CHECK(read.perm(n,-1)==0);CHECK(read.perm(n,n+1)==0);
        }
        for(int n=0;n<=80;n++)for(int r=0;r<=80;r++){
            if(!n)CHECK(read.multicomb(n,r)==(r==0));
            else CHECK(read.multicomb(n,r)==pascal[n+r-1][r]);
        }
        CHECK(read.comb(LLONG_MIN,0)==0);CHECK(read.perm(LLONG_MIN,0)==0);
        CHECK(read.multicomb(LLONG_MIN,0)==0);CHECK(read.multicomb(0,LLONG_MIN)==0);
        CHECK(read.multicomb(LLONG_MAX,1)==LLONG_MAX%mod);CHECK(read.multicomb(1,LLONG_MAX)==1);
        CHECK(read.multicomb(LLONG_MAX,2)==(__int128_t)LLONG_MAX*(1ULL<<62)%mod);
        CHECK(read.multicomb(2,LLONG_MAX)==(1ULL<<63)%mod);
        CHECK(read.multicomb(LLONG_MAX,0)==1);CHECK(read.perm(LLONG_MAX,LLONG_MAX)==0);
        for(long long n:{1000000000000000000ll,LLONG_MAX-1,LLONG_MAX}){
            int wanted=1;
            for(int r=0;r<=mod+2;r++){
                if(r)wanted=(long long)wanted*((n-r+1)%mod)%mod;
                CHECK(read.perm(n,r)==wanted);
            }
        }
    }
    const vector<pair<int,vector<int>>> large_cases{{2,{1,1,1,1,1,1,1}},{3,{1,1,0,2,2,0,1}},
        {7,{1,0,0,0,0,0,0}},{97,{1,78,93,28,40,10,57}}};
    for(const auto& [mod,wanted]:large_cases){
        combinatorics::_lucas table(mod);const auto& read=table;
        for(int r=0;r<(int)wanted.size();r++){
            CHECK(read.comb(LLONG_MAX,r)==wanted[r]);CHECK(read.comb(LLONG_MAX,LLONG_MAX-r)==wanted[r]);
        }
    }
    combinatorics::_lucas reusable;const auto& read=reusable;
    for(int mod:{7,2,97,5,7}){
        reusable.build(mod);CHECK(read.get_mod()==mod);CHECK(read.comb(10,3)==120%mod);
        CHECK(read.perm(10,3)==720%mod);CHECK(read.multicomb(4,3)==20%mod);
    }
    auto copy=reusable;reusable.build(2);CHECK(copy.get_mod()==7);CHECK(copy.comb(10,3)==1);CHECK(read.comb(10,3)==0);
}

template<class A,class B>
concept matrix_arithmetic=requires(const A& a,const B& b){a+b;a-b;a*b;a==b;};
template<class T>
concept matrix_public_storage=requires(T& v){v.n;} || requires(T& v){v.m;} || requires(T& v){v.arr;};

template<uint64_t mod>
void check_fixed_matrix_mod(){
    using mint=numeric_templates::_mint<mod>;using matrix=algebra::_matrix<mint>;
    static_assert(!matrix_public_storage<matrix>);
    static_assert(same_as<decltype(&matrix::set),void(matrix::*)(int,int,const mint&)>);
    static_assert(same_as<decltype(&matrix::add),void(matrix::*)(int,int,const mint&)>);
    static_assert(same_as<decltype(&matrix::pow),matrix(matrix::*)(uint64_t)const>);
    static_assert(same_as<decltype(declval<const matrix&>().rows()),int> && same_as<decltype(declval<const matrix&>().cols()),int>);
    static_assert(same_as<decltype(declval<matrix&>()+=declval<const matrix&>()),matrix&>);
    static_assert(same_as<decltype(declval<matrix&>()-=declval<const matrix&>()),matrix&>);
    static_assert(same_as<decltype(declval<matrix&>()*=declval<const matrix&>()),matrix&>);
    auto norm=[](long long v){__int128_t x=v;x%=mod;if(x<0)x+=mod;return (uint64_t)x;};
    auto product=[](const vector<vector<long long>>& a,const vector<vector<long long>>& b){
        vector<vector<long long>> ret(a.size(),vector<long long>(b[0].size()));
        for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b[0].size();++j)
            for(size_t k=0;k<b.size();++k)ret[i][j]+=a[i][k]*b[k][j];
        return ret;
    };
    auto make=[](const vector<vector<long long>>& a){
        matrix ret((int)a.size(),(int)a[0].size());
        for(int i=0;i<ret.rows();++i)for(int j=0;j<ret.cols();++j)ret.at(i,j)=a[i][j];return ret;
    };
    auto equal=[&](const matrix& got,const vector<vector<long long>>& want){
        CHECK(got.rows()==(int)want.size() && got.cols()==(int)want[0].size());
        for(int i=0;i<got.rows();++i)for(int j=0;j<got.cols();++j)CHECK(got.at(i,j).get_value()==norm(want[i][j]));
    };
    matrix a(2,3);for(int i=0;i<a.rows();++i)for(int j=0;j<a.cols();++j)CHECK(a.at(i,j)==0);
    a.set(0,0,1);a.add(0,0,3);CHECK(a.at(0,0)==4);a.at(1,2)=-3;CHECK(a.at(1,2).get_value()==norm(-3));
    for(uint64_t v:array<uint64_t,6>{0,1,LLONG_MAX,uint64_t(1)<<63,UINT64_MAX-1,UINT64_MAX}){
        a.set(0,0,v);CHECK(a.at(0,0).get_value()==v%mod);
        a.set(0,0,mod-1);a.add(0,0,v);
        CHECK(a.at(0,0).get_value()==(uint64_t)(((__uint128_t)(mod-1)+v)%mod));
    }
    for(__int128_t v:array<__int128_t,4>{-4,LLONG_MIN,-(__int128_t(1)<<100),__int128_t(1)<<100}){
        a.set(0,0,v);CHECK(a.at(0,0)==mint(v));
        a.add(0,0,-v);CHECK(a.at(0,0)==0);
    }
    matrix reset;
    for(auto [n,m]:vector<pair<int,int>>{{2,3},{3,2},{3,2},{1,1},{0,4},{5,0},{0,0},{4,3}}){
        reset.clear(n,m);CHECK(reset.rows()==n && reset.cols()==m);
        for(int i=0;i<n;++i)for(int j=0;j<m;++j){CHECK(reset.at(i,j)==0);reset.at(i,j)=5;}
    }
    reset.clear(2,3);reset.set(1,2,UINT64_MAX);
    CHECK(reset*matrix::id(3)==reset && reset.transpose().transpose()==reset);
    reset.clear(2,3);CHECK(reset==matrix(2,3));
    static_assert(same_as<decltype(a.at(0,0)),mint&>);
    static_assert(same_as<decltype(as_const(a).at(0,0)),const mint&>);
    const vector<vector<long long>> av{{1,2,3},{-4,5,6}},bv{{7,-8},{9,10},{11,12}};
    auto left=make(av),right=make(bv);equal(left*right,{{58,48},{83,154}});
    equal(left+left,{{2,4,6},{-8,10,12}});equal(left.transpose(),{{1,-4},{2,5},{3,6}});
    equal(left*matrix::id(3),av);equal(matrix::id(2)*left,av);
    auto fib=make({{1,1},{1,0}});equal(fib.pow(0),{{1,0},{0,1}});equal(fib.pow(10),{{89,55},{55,34}});
    auto value=left;CHECK(&(value+=left)==&value);equal(value,{{2,4,6},{-8,10,12}});
    CHECK(&(value-=left)==&value);CHECK(value==left && !(value!=left));
    equal(left-value,{{0,0,0},{0,0,0}});
    value=left;value+=value;equal(value,{{2,4,6},{-8,10,12}});value-=value;equal(value,{{0,0,0},{0,0,0}});
    value=left;CHECK(&(value*=right)==&value);equal(value,{{58,48},{83,154}});
    auto square=make({{1,2},{3,4}});CHECK(&(square*=square)==&square);equal(square,{{7,10},{15,22}});
    matrix cycle(3,3);for(int i=0;i<3;++i)cycle.set(i,(i+1)%3,1);
    for(uint64_t k:array<uint64_t,7>{0,1,2,3,uint64_t(1)<<63,UINT64_MAX-1,UINT64_MAX}){
        auto sum=cycle.pow_sum(k);
        for(int i=0;i<3;++i)for(int j=0;j<3;++j){
            CHECK(sum.at(i,j)==mint(k/3+((j-i+3)%3<k%3)));
        }
        auto power=cycle.pow(k);
        for(int i=0;i<3;++i)for(int j=0;j<3;++j)CHECK(power.at(i,j)==mint(j==(i+k%3)%3));
    }
    equal(left,av);equal(right,bv);
    matrix empty;CHECK(empty.rows()==0 && empty.cols()==0);
    CHECK(empty.pow_sum(0)==empty && empty.pow_sum(17)==empty);
    auto empty_pow=empty.pow(0);CHECK(empty_pow.rows()==0 && empty_pow.cols()==0);
    matrix rows(0,3),cols(3,0);auto empty_product=rows*cols;
    CHECK(empty==matrix::id(0) && empty!=rows && rows!=cols);
    auto empty_sum=rows;empty_sum+=rows;CHECK(empty_sum==rows);empty_sum-=empty_sum;CHECK(empty_sum==rows);
    auto empty_mul=cols;empty_mul*=rows;CHECK(empty_mul==matrix(3,3));
    empty_mul=rows;empty_mul*=cols;CHECK(empty_mul==empty);
    CHECK(empty_product.rows()==0 && empty_product.cols()==0);
    auto transposed=rows.transpose();CHECK(transposed.rows()==3 && transposed.cols()==0);
    auto zeros=cols*rows;CHECK(zeros.rows()==3 && zeros.cols()==3);for(int i=0;i<zeros.rows();++i)for(int j=0;j<zeros.cols();++j)CHECK(zeros.at(i,j)==0);
    mt19937 rng(393);
    for(int n=1;n<=4;++n)for(int k=1;k<=4;++k)for(int m=1;m<=4;++m){
        vector<vector<long long>> av(n,vector<long long>(k)),bv(k,vector<long long>(m));
        for(auto& row:av)for(auto& v:row)v=(int)(rng()%21)-10;
        for(auto& row:bv)for(auto& v:row)v=(int)(rng()%21)-10;
        auto lhs=make(av),rhs=make(bv);
        if(n==k){
            matrix sum(n,n),term=matrix::id(n);
            for(int e=0;e<=17;++e){
                CHECK(as_const(lhs).pow_sum(e)==sum);
                sum+=term;term*=lhs;
            }
        }
        auto actual=lhs;actual*=rhs;equal(actual,product(av,bv));
        equal(lhs*rhs,product(av,bv));equal(lhs,av);equal(rhs,bv);
        vector<vector<long long>> cv=av,sum=av,difference=av;
        for(int i=0;i<n;++i)for(int j=0;j<k;++j){cv[i][j]=(int)(rng()%21)-10;sum[i][j]+=cv[i][j];difference[i][j]-=cv[i][j];}
        auto other=make(cv);actual=lhs;actual+=other;equal(actual,sum);equal(lhs+other,sum);
        actual=lhs;actual-=other;equal(actual,difference);equal(lhs-other,difference);
        CHECK(actual==make(difference));
    }
}

void check_floor_sum(){
    namespace floor_sum = numeric_templates::floor_sum;
    using wide=__int128_t;
    static_assert(same_as<decltype(floor_sum::ret(0,1,0,0)),wide>);
    static_assert(floor_sum::ret(4,3,-2,1)==-4);
    for(int m=1;m<=15;++m)for(int a=-18;a<=18;++a)for(int b=-18;b<=18;++b){
        wide sum=0;
        for(int n=0;n<=20;++n){
            CHECK(floor_sum::ret(n,m,a,b)==sum);
            int v=a*n+b;
            sum+=v/m-(v%m<0);
        }
    }
    constexpr wide n=LLONG_MAX;
    CHECK(floor_sum::ret(LLONG_MAX,LLONG_MAX,LLONG_MIN,LLONG_MAX)==1-n*(n-1)/2);
    CHECK(floor_sum::ret(LLONG_MAX,1,-1,LLONG_MIN)==n*LLONG_MIN-n*(n-1)/2);
    CHECK(floor_sum::ret(LLONG_MAX,1,5,LLONG_MIN)==n*(5*((n-1)/2)+LLONG_MIN));
    CHECK(floor_sum::ret(0,1,LLONG_MIN,LLONG_MIN)==0);
    CHECK(floor_sum::ret(LLONG_MAX,LLONG_MAX,LLONG_MAX-1,LLONG_MAX-1)==n*(n-1)/2);
}

void check_fixed_matrix(){
    algebra::_matrix<numeric_templates::_mint<1000>> step(2,2),init(2,1);
    step.set(0,0,6);step.set(0,1,-4);step.set(1,0,1);
    init.set(0,0,6);init.set(1,0,2);
    CHECK(step.at(0,1).get_value()==996);
    CHECK((step.pow(2)*init).at(1,0).get_value()==28);
    step.add(0,1,-2);CHECK(step.at(0,1).get_value()==994);
    step.set(0,1,UINT64_MAX);CHECK(step.at(0,1).get_value()==615);
    check_fixed_matrix_mod<1>();check_fixed_matrix_mod<7>();check_fixed_matrix_mod<12>();
    check_fixed_matrix_mod<998244353>();check_fixed_matrix_mod<18446744073709551557ULL>();
    algebra::_matrix<numeric_templates::_mint<998244353>> a(1,1);a.set(0,0,998244354);CHECK(a.at(0,0)==1);
    static_assert(!matrix_arithmetic<algebra::_matrix<numeric_templates::_mint<7>>,algebra::_matrix<numeric_templates::_mint<11>>>);
    static_assert(!is_constructible_v<algebra::_matrix<numeric_templates::_mint<7>>,int,int,int>);
    ostringstream out;algebra::_matrix<numeric_templates::_mint<7>> b(1,2);b.set(0,0,6);b.set(0,1,9);out<<b;
    CHECK(out.str()=="6 2 \n");
}

template<class A,class B>
concept dynamic_arithmetic = requires(A a,B b){a+b;a-b;a*b;a/b;};
template<class A,class B>
concept dynamic_compound = requires(A a,B b){a+=b;a-=b;a*=b;a/=b;};

template<uint64_t mod>
concept fixed_modulus = requires{typename numeric_templates::_mint<mod>;};
template<class A,class B>
concept fixed_arithmetic = requires(A a,B b){a+b;a-b;a*b;a/b;a==b;a!=b;};

template<uint64_t mod>
void check_fixed_mint_mod(){
    using mint=numeric_templates::_mint<mod>;using dynamic=numeric_templates::_dynamic_mint;
    using u64=uint64_t;using signed_wide=__int128_t;using wide=__uint128_t;
    static_assert(mint::get_mod()==mod);static_assert(same_as<decltype(declval<const mint&>().get_value()),u64>);
    static_assert(same_as<decltype(&mint::pow),mint(mint::*)(u64) const>);
    auto norm=[](signed_wide a){a%=mod;if(a<0)a+=mod;return (u64)a;};
    auto equal=[](const mint& a,u64 value){CHECK(a.get_value()==value);};
    mint zero;equal(zero,0);vector<mint> dp(4);for(const auto& v:dp)equal(v,0);
    array<mint,3> arr{};for(const auto& v:arr)equal(v,0);
    fill(all(dp),2);for(const auto& v:dp)equal(v,2%mod);
    equal(accumulate(all(dp),mint(0)),(u64)(wide(8)%mod));
    auto verify=[&](signed_wide ra,signed_wide rb){
        u64 av=norm(ra),bv=norm(rb);mint a=ra,b=rb;dynamic da(ra,mod),db(rb,mod);
        equal(a,av);equal(b,bv);
        equal(a+b,(u64)((wide(av)+bv)%mod));equal(a-b,(u64)((wide(av)+mod-bv)%mod));equal(a*b,(u64)(wide(av)*bv%mod));
        equal(a+rb,(u64)((wide(av)+bv)%mod));equal(a-rb,(u64)((wide(av)+mod-bv)%mod));equal(a*rb,(u64)(wide(av)*bv%mod));
        equal(ra+b,(u64)((wide(av)+bv)%mod));equal(ra-b,(u64)((wide(av)+mod-bv)%mod));equal(ra*b,(u64)(wide(av)*bv%mod));
        CHECK((a+b).get_value()==(da+db).get_value() && (a-b).get_value()==(da-db).get_value() && (a*b).get_value()==(da*db).get_value());
        auto t=a;t+=b;equal(t,(u64)((wide(av)+bv)%mod));t=a;t-=b;equal(t,(u64)((wide(av)+mod-bv)%mod));t=a;t*=b;equal(t,(u64)(wide(av)*bv%mod));
        t=a;t+=rb;equal(t,(u64)((wide(av)+bv)%mod));t=a;t-=rb;equal(t,(u64)((wide(av)+mod-bv)%mod));t=a;t*=rb;equal(t,(u64)(wide(av)*bv%mod));
        t=a;t+=t;equal(t,(u64)(wide(av)*2%mod));t=a;t-=t;equal(t,0);t=a;t*=t;equal(t,(u64)(wide(av)*av%mod));
        t=rb;equal(t,bv);equal(+a,av);equal(-a,av?mod-av:0);
        CHECK((a==b)==(av==bv));CHECK((a!=b)==(av!=bv));CHECK((a==rb)==(av==bv));CHECK((ra==b)==(av==bv));
        if(mod>1 && gcd(bv,mod)==1){auto inv=b.inv();equal(b*inv,1);u64 want=(u64)(wide(av)*inv.get_value()%mod);equal(a/b,want);equal(a/rb,want);equal(ra/b,want);t=a;t/=rb;equal(t,want);t=b;t/=t;equal(t,1);}
        u64 want=1%mod;for(int e=0;e<=7;++e){equal(a.pow(e),want);want=(u64)(wide(want)*av%mod);}
    };
    vector<signed_wide> input{numeric_limits<long long>::min(),-1,0,1,numeric_limits<long long>::max(),(signed_wide)numeric_limits<u64>::max()};
    for(auto a:input)for(auto b:input)verify(a,b);
    mt19937_64 rng(mod^919);for(int trial=0;trial<100;++trial)verify((signed_wide)rng(),-(signed_wide)rng());
}

void check_fixed_mint(){
    using m7=numeric_templates::_mint<7>;using m11=numeric_templates::_mint<11>;
    using u64=uint64_t;constexpr u64 mx=numeric_limits<u64>::max(),high=u64(1)<<63;
    static_assert(fixed_modulus<1> && !fixed_modulus<0>);
    static_assert(is_default_constructible_v<m7> && is_convertible_v<int,m7> && is_convertible_v<u64,m7>);
    static_assert(!is_convertible_v<m11,m7>);
    static_assert(fixed_arithmetic<m7,int> && fixed_arithmetic<int,m7> && fixed_arithmetic<m7,m7>);
    static_assert(!fixed_arithmetic<m7,m11> && !fixed_arithmetic<numeric_templates::_dynamic_mint,m7>);
    m7 a=3;a=5;CHECK(a==5 && 5==a && a!=4 && 4!=a);CHECK(2-a==4 && 2/a==6 && -a==2);
    istringstream in("-9 invalid");in>>a;CHECK(a==5);in>>a;CHECK(in.fail() && a==5);
    ostringstream out;out<<a<<' '<<-a;CHECK(out.str()=="5 2");
    using large=numeric_templates::_mint<mx>;large b=-1;CHECK((b+b).get_value()==mx-2 && (b*b)==1);CHECK(large(2).inv().get_value()==high);
    ostringstream full;full<<b;CHECK(full.str()=="18446744073709551614");
    CHECK(numeric_templates::_mint<8>(3).inv()==3 && numeric_templates::_mint<12>(5).inv()==5);
    CHECK(numeric_templates::_mint<17>(3).pow(mx)==6 && numeric_templates::_mint<17>(3).pow(high)==1);
    check_fixed_mint_mod<1>();check_fixed_mint_mod<7>();check_fixed_mint_mod<12>();check_fixed_mint_mod<998244353>();
    check_fixed_mint_mod<high>();check_fixed_mint_mod<mx-58>();check_fixed_mint_mod<mx>();
}

template<class Mint>
concept mint_public_storage = requires(Mint& a){a.v;} || requires(Mint& a){a.mod;};
using const_mint7=numeric_templates::_mint<7>;
static_assert(!mint_public_storage<const_mint7>);
static_assert(const_mint7(10).get_value()==3);
static_assert((const_mint7(3)+6).get_value()==2 && (6+const_mint7(3)).get_value()==2);
static_assert((const_mint7(3)-6).get_value()==4 && (6-const_mint7(3)).get_value()==3);
static_assert((const_mint7(3)*5).get_value()==1 && (5*const_mint7(3)).get_value()==1);
static_assert((const_mint7(2)/3).get_value()==3 && (2/const_mint7(3)).get_value()==3);
static_assert((+const_mint7(3)).get_value()==3 && (-const_mint7(3)).get_value()==4);
static_assert(const_mint7(3).pow(0)==1 && const_mint7(3).pow(4)==4 && const_mint7(3).inv()==5);
static_assert(numeric_templates::_mint<12>(5).inv()==5);
static_assert(numeric_templates::_mint<1>(123).pow(0)==0);
static_assert(const_mint7(numeric_limits<__int128_t>::min())==5);
using const_mint_full=numeric_templates::_mint<numeric_limits<uint64_t>::max()>;
static_assert(const_mint_full(-1).get_value()==numeric_limits<uint64_t>::max()-1);
static_assert((const_mint_full(-1)+const_mint_full(-1)).get_value()==numeric_limits<uint64_t>::max()-2);
static_assert((const_mint_full(-1)*const_mint_full(-1)).get_value()==1);
static_assert(const_mint_full(2).inv().get_value()==(uint64_t(1)<<63));
constexpr bool mint_constexpr_compound(){
    const_mint7 a=3; a+=5; if(a!=1) return false;
    a*=6; if(a!=6) return false;
    a-=2; if(a!=4) return false;
    a/=3; if(a!=6) return false;
    a+=a; if(a!=5) return false;
    a*=a; if(a!=4) return false;
    a-=a; if(a!=0) return false;
    a=5; return a==5;
}
static_assert(mint_constexpr_compound());

using const_dynamic_mint=numeric_templates::_dynamic_mint;
static_assert(!mint_public_storage<const_dynamic_mint>);
static_assert(!is_assignable_v<const_dynamic_mint&,float> && !is_assignable_v<const_dynamic_mint&,double>);
static_assert(!is_assignable_v<const_dynamic_mint&,long double>);
static_assert(is_constructible_v<const_dynamic_mint,int,uint64_t> && is_assignable_v<const_dynamic_mint&,int>);
static_assert(is_constructible_v<const_dynamic_mint,__int128_t,uint64_t> && is_assignable_v<const_dynamic_mint&,__int128_t>);
static_assert(is_constructible_v<const_dynamic_mint,__uint128_t,uint64_t> && is_assignable_v<const_dynamic_mint&,__uint128_t>);
static_assert(is_same_v<decltype(declval<const const_dynamic_mint&>().get_mod()),uint64_t>);
template<class Mint>
constexpr uint64_t mint_modulus(const Mint& a){return a.get_mod();}
static_assert(mint_modulus(numeric_templates::_mint<7>(3))==7);
static_assert(mint_modulus(const_dynamic_mint(3,7))==7);
static_assert(const_dynamic_mint{}.get_mod()==1);
static_assert(const_dynamic_mint(10,7).get_value()==3);
static_assert((const_dynamic_mint(3,7)+6).get_value()==2 && (6+const_dynamic_mint(3,7)).get_value()==2);
static_assert((const_dynamic_mint(3,7)-6).get_value()==4 && (6-const_dynamic_mint(3,7)).get_value()==3);
static_assert((const_dynamic_mint(3,7)*5).get_value()==1 && (5*const_dynamic_mint(3,7)).get_value()==1);
static_assert((const_dynamic_mint(2,7)/3).get_value()==3 && (2/const_dynamic_mint(3,7)).get_value()==3);
static_assert((+const_dynamic_mint(3,7)).get_value()==3 && (-const_dynamic_mint(3,7)).get_value()==4);
static_assert(const_dynamic_mint(3,7)==10 && 10==const_dynamic_mint(3,7));
static_assert(const_dynamic_mint(3,7)!=const_dynamic_mint(3,11));
static_assert(const_dynamic_mint(3,7).pow(4).get_value()==4 && const_dynamic_mint(3,7).inv().get_value()==5);
static_assert(const_dynamic_mint(5,12).inv()==const_dynamic_mint(5,12));
static_assert(const_dynamic_mint(0,1).pow(numeric_limits<uint64_t>::max()).get_value()==0);
static_assert(const_dynamic_mint(numeric_limits<__int128_t>::min(),7).get_value()==5);
constexpr const_dynamic_mint dynamic_large(-1,numeric_limits<uint64_t>::max());
static_assert((dynamic_large+dynamic_large).get_value()==numeric_limits<uint64_t>::max()-2);
static_assert((dynamic_large*dynamic_large).get_value()==1);
static_assert(const_dynamic_mint(2,numeric_limits<uint64_t>::max()).inv().get_value()==(uint64_t(1)<<63));
constexpr bool dynamic_mint_constexpr_compound(){
    const_dynamic_mint a(3,7);a+=5;if(a.get_value()!=1) return false;
    a*=6;if(a.get_value()!=6) return false;
    a-=2;if(a.get_value()!=4) return false;
    a/=3;if(a.get_value()!=6) return false;
    a+=a;if(a.get_value()!=5) return false;
    a*=a;if(a.get_value()!=4) return false;
    a-=a;if(a.get_value()!=0) return false;
    a=5;if(a.get_value()!=5 || a.get_mod()!=7) return false;
    a=const_dynamic_mint(6,11);if(a.get_value()!=6 || a.get_mod()!=11) return false;
    a=-9;a=a;return a.get_value()==2 && a.get_mod()==11;
}
static_assert(dynamic_mint_constexpr_compound());

template<class S>
concept sieve_public_storage=requires(S& s){s.bs;} || requires(S& s){s.prime;};
static_assert(!sieve_public_storage<numeric_templates::_es<100>>);
static_assert(is_same_v<decltype(declval<const numeric_templates::_es<100>&>().ret()),const vector<int>&>);
static_assert(is_same_v<decltype(declval<const numeric_templates::_es_segment<100>&>().ret()),const vector<long long>&>);
static_assert(is_base_of_v<numeric_templates::_es<100>,numeric_templates::_es_segment<100>>);

bool es_trial_prime(int value){
    if(value<2) return false;
    for(int d=2;d<=value/d;d++) if(value%d==0) return false;
    return true;
}
template<size_t N>
void check_es_api(){
    numeric_templates::_es<N> sieve;const auto& read=as_const(sieve);vector<int> expected;
    for(int v=0;v<=(int)N;v++) if(es_trial_prime(v)) expected.push_back(v);
    const auto* stored=&read.ret();
    for(int repeat=0;repeat<3;repeat++){
        if(repeat) sieve.build();
        CHECK(read.ret()==expected);CHECK(&read.ret()==stored);CHECK(read.count()==(int)expected.size());
        vector<int> visited;read.it_prime([&](int p){visited.push_back(p);});CHECK(visited==expected);
        for(int v=0;v<=(int)N;v++) CHECK(read.is_prime(v)==es_trial_prime(v));
        mt19937 rng(643);
        for(int query=0;query<150;query++){
            int l=rng()%(N+1),r=rng()%(N+1),count=0;
            for(int p:expected) count+=l<=p && p<=r;
            CHECK(read.count(l,r)==count);
        }
    }
}
uint64_t es_mr_power(uint64_t a,uint64_t e,uint64_t mod){
    uint64_t value=1;
    for(;e;e>>=1,a=(__uint128_t)a*a%mod) if(e&1) value=(__uint128_t)value*a%mod;
    return value;
}
bool es_mr_prime(long long raw){
    if(raw<2) return false;uint64_t n=raw,d=n-1;int shift=0;
    for(int p:{2,3,5,7,11,13,17,19,23,29,31,37}) if(n%p==0) return n==(uint64_t)p;
    while(!(d&1)){d>>=1;shift++;}
    for(uint64_t a:{2ULL,325ULL,9375ULL,28178ULL,450775ULL,9780504ULL,1795265022ULL}){
        if(a%n==0) continue;
        uint64_t value=es_mr_power(a%n,d,n);if(value==1 || value==n-1) continue;
        bool passed=false;
        for(int i=1;i<shift;i++){value=(__uint128_t)value*value%n;if(value==n-1){passed=true;break;}}
        if(!passed) return false;
    }
    return true;
}
template<size_t N>
void verify_es_segment(numeric_templates::_es_segment<N>& sieve,long long lo,long long hi){
    vector<long long> expected;
    for(long long v=lo;v<=hi;v++) if(es_mr_prime(v)) expected.push_back(v);
    const auto& read=as_const(sieve);
    for(int repeat=0;repeat<2;repeat++){
        if(repeat) sieve.build();
        CHECK(read.ret()==expected);CHECK(read.count()==(long long)expected.size());
        vector<long long> visited;read.it_prime([&](long long p){visited.push_back(p);});CHECK(visited==expected);
        for(long long v=lo;v<=hi;v++) CHECK(read.is_prime(v)==es_mr_prime(v));
        if(lo<=hi){
            CHECK(read.count(lo,hi)==(long long)expected.size());CHECK(read.count(hi,lo-1)==0);
            mt19937 rng(854);
            for(int query=0;query<80;query++){
                long long l=lo+rng()%(hi-lo+1),r=lo+rng()%(hi-lo+1),count=0;
                for(long long p:expected) count+=l<=p && p<=r;
                CHECK(read.count(l,r)==count);
            }
        }
    }
}
void check_es(){
    check_es_api<0>();check_es_api<1>();check_es_api<2>();check_es_api<3>();check_es_api<4>();
    check_es_api<8>();check_es_api<9>();check_es_api<10>();check_es_api<25>();check_es_api<49>();
    check_es_api<1000>();check_es_api<100000>();
    numeric_templates::_es_segment<100000> sieve;
    CHECK(sieve.ret().empty());CHECK(sieve.count()==0);
    for(auto [l,r]:vector<pair<long long,long long>>{{0,-1},{-20,1},{0,0},{1,1},{2,2},{3,3},{4,4},{0,1000},
        {48,51},{9998200050LL,9998200120LL},{9999999900LL,10000000000LL},{15,7}}){
        sieve.build(l,r);verify_es_segment(sieve,l,r);
    }
    mt19937 rng(429);
    for(int trial=0;trial<100;trial++){
        long long lo=trial%2 ? 9000000000LL+rng()%100000 : rng()%100000;
        long long hi=lo+rng()%120;sieve.build(lo,hi);verify_es_segment(sieve,lo,hi);
    }
    numeric_templates::_es_segment<0> zero(0,0);verify_es_segment(zero,0,0);
    numeric_templates::_es_segment<1> tiny(-4,3);verify_es_segment(tiny,-4,3);
    numeric_templates::_es_segment<101> square(10190,10201);verify_es_segment(square,10190,10201);
    auto saved=sieve;auto expected=saved.ret();sieve.build(0,-1);CHECK(sieve.ret().empty());CHECK(saved.ret()==expected);
}

template<class S>
concept ls_public_storage=requires(S& s){s.lp;} || requires(S& s){s.prime;}
    || requires(S& s){s.vphi;} || requires(S& s){s.vmu;}
    || requires(S& s){s.n;} || requires(S& s){s.flag;};

void check_ls(){
    using ls=numeric_templates::_ls;
    using read_ls=const ls&;
    static_assert(!ls_public_storage<ls>);
    static_assert(same_as<decltype(declval<read_ls>().ret()),const vector<int>&>);
    static_assert(same_as<decltype(declval<read_ls>().factorize(1)),vector<int>>);
    static_assert(same_as<decltype(declval<read_ls>().factorize_cnt(1)),vector<pair<int,int>>>);
    static_assert(same_as<decltype(declval<read_ls>().divisor(1)),vector<int>>);
    static_assert(same_as<decltype(declval<read_ls>().divisor_num(1)),int>);
    static_assert(same_as<decltype(declval<read_ls>().divisor_sum(1)),long long>);
    static_assert(same_as<decltype(declval<read_ls>().phi(1)),int> && same_as<decltype(declval<read_ls>().mobius(1)),int>);
    static_assert(ls::with_phi==1 && ls::with_mobius==2);

    constexpr int limit=512;
    vector<int> phi(limit+1),mu(limit+1);
    vector<vector<int>> divisors(limit+1),factors(limit+1);
    vector<vector<pair<int,int>>> factor_counts(limit+1);
    vector<int> primes;
    mu[1]=1;
    for(int i=1;i<=limit;i++){
        for(int d=1;d<=i;d++){
            phi[i]+=gcd(i,d)==1;
            if(i%d==0){divisors[i].push_back(d);if(d<i)mu[i]-=mu[d];}
        }
        if(es_trial_prime(i))primes.push_back(i);
        for(int d=2,value=i;d<=value;d++){
            if(value%d)continue;
            int c=0;
            do{value/=d;++c;factors[i].push_back(d);}while(value%d==0);
            factor_counts[i].emplace_back(d,c);
        }
    }
    ls sieve;const auto& read=as_const(sieve);
    for(int n:{0,1,2,limit,17,0,limit})for(int flags:{0,ls::with_phi,ls::with_mobius,ls::with_phi|ls::with_mobius}){
        const vector<int> expected(primes.begin(),upper_bound(all(primes),n));
        for(int repeat=0;repeat<2;repeat++){
            sieve.build(n,flags);
            CHECK(read.ret()==expected);CHECK(read.count()==(int)expected.size());
            vector<int> visited;read.it_prime([&](int p){visited.push_back(p);});CHECK(visited==expected);
            for(auto [l,r]:array{pair{-5,1},pair{2,n},pair{5,5},pair{5,17},pair{9,4},pair{0,n+5}}){
                int count=0;for(int p:expected)count+=l<=p && p<=r;
                CHECK(read.count(l,r)==count);
            }
            for(int value=-n;value<=n;value++){
                int i=abs(value);
                CHECK(read.is_prime(value)==es_trial_prime(i));
                if(!value || (flags&ls::with_phi))CHECK(read.phi(value)==phi[i]);
                if(!value || (flags&ls::with_mobius))CHECK(read.mobius(value)==mu[i]);
                vector<int> ds;
                read.it_divisor(value,[&](int d){ds.push_back(d);});
                sort(all(ds));CHECK(ds==divisors[i]);
                CHECK(read.divisor(value)==divisors[i]);CHECK(read.divisor_num(value)==(int)divisors[i].size());
                CHECK(read.divisor_sum(value)==accumulate(all(divisors[i]),0ll));
                vector<pair<int,int>> seen;
                read.it_factor(value,[&](int p,int c){seen.emplace_back(p,c);});
                CHECK(seen==factor_counts[i]);CHECK(read.factorize_cnt(value)==factor_counts[i]);
                CHECK(read.factorize(value)==factors[i]);
            }
        }
    }
    sieve.build(30);CHECK(read.count()==10 && read.is_prime(29));
}

void check_dynamic_mint(){
    using mint=numeric_templates::_dynamic_mint;using value=long long;using wide=__int128_t;
    static_assert(is_default_constructible_v<mint> && is_constructible_v<mint,value,value>);
    static_assert(!is_constructible_v<mint,value> && !is_convertible_v<value,mint>);
    static_assert(dynamic_arithmetic<mint,mint> && dynamic_arithmetic<mint,int> && dynamic_arithmetic<int,mint>);
    static_assert(dynamic_compound<mint,mint> && dynamic_compound<mint,value>);
    static_assert(!dynamic_arithmetic<mint,double> && !dynamic_arithmetic<string,mint>);
    static_assert(!dynamic_compound<mint,double> && !dynamic_compound<mint,string>);
    auto norm=[](wide a,value m){a%=m;if(a<0)a+=m;return (value)a;};
    auto equal=[](const mint& a,value v,value m){CHECK(a.get_value()==v && a.get_mod()==m);};
    mint a(3,7);a=5;equal(a,5,7);a=-9;equal(a,5,7);
    mint b(6,11);a=b;equal(a,6,11);a=a;equal(a,6,11);
    vector<mint> dp(4,mint(3,7));fill(all(dp),0);for(const auto& v:dp)equal(v,0,7);
    a=mint(3,7);equal(2+a,5,7);equal(2-a,6,7);equal(2*a,6,7);equal(2/a,3,7);
    CHECK(a==mint(3,7));CHECK(a!=mint(3,11));CHECK(a!=mint(4,7));
    CHECK(a==3 && 3==a && a==10 && 10==a);CHECK(a!=2 && 2!=a);
    equal(+a,3,7);equal(-a,4,7);equal(-mint(0,7),0,7);equal(-mint(0,1),0,1);
    istringstream in("10 -9 invalid");in>>a;equal(a,3,7);in>>a;equal(a,5,7);in>>a;CHECK(in.fail());equal(a,5,7);
    ostringstream out;out<<a<<' '<<-a;CHECK(out.str()=="5 2");
    const value mx=numeric_limits<value>::max();
    vector<value> mods{1,2,7,12,1000000007,mx};
    vector<value> raws{numeric_limits<value>::min(),-1,0,1,mx};
    auto verify=[&](value ra,value rb,value m){
        value av=norm(ra,m),bv=norm(rb,m);mint x(ra,m),y(rb,m);
        equal(x,av,m);equal(y,bv,m);
        equal(x+y,norm((wide)av+bv,m),m);equal(x-y,norm((wide)av-bv,m),m);equal(x*y,norm((wide)av*bv,m),m);
        equal(x+rb,norm((wide)av+rb,m),m);equal(x-rb,norm((wide)av-rb,m),m);equal(x*rb,norm((wide)av*rb,m),m);
        equal(ra+y,norm((wide)ra+bv,m),m);equal(ra-y,norm((wide)ra-bv,m),m);equal(ra*y,norm((wide)ra*bv,m),m);
        auto t=x;t+=y;equal(t,norm((wide)av+bv,m),m);t=x;t-=y;equal(t,norm((wide)av-bv,m),m);t=x;t*=y;equal(t,norm((wide)av*bv,m),m);
        t=x;t+=rb;equal(t,norm((wide)av+rb,m),m);t=x;t-=rb;equal(t,norm((wide)av-rb,m),m);t=x;t*=rb;equal(t,norm((wide)av*rb,m),m);
        t=x;t+=t;equal(t,norm((wide)av*2,m),m);t=x;t-=t;equal(t,0,m);t=x;t*=t;equal(t,norm((wide)av*av,m),m);
        equal(-x,av?m-av:0,m);CHECK((x==rb)==(av==bv));CHECK((ra==y)==(av==bv));CHECK((x!=y)==(av!=bv));
        t=x;t=rb;equal(t,bv,m);equal(x,av,m);equal(y,bv,m);
        if(m>1 && gcd(bv,m)==1){
            auto inv=y.inv();equal(y*inv,1,m);value want=norm((wide)av*inv.get_value(),m);
            equal(x/y,want,m);equal(x/rb,want,m);equal(ra/y,want,m);
            t=x;t/=y;equal(t,want,m);t=x;t/=rb;equal(t,want,m);t=y;t/=t;equal(t,1,m);
        }
        value want=1%m;for(int e=0;e<=8;++e){equal(x.pow(e),want,m);want=norm((wide)want*av,m);}
    };
    for(value m:mods)for(value ra:raws)for(value rb:raws)verify(ra,rb,m);
    mt19937_64 rng(918);
    for(int trial=0;trial<700;++trial){value m=trial%3?2+rng()%1000000008:mx-(value)(rng()%1000);verify((value)rng(),(value)rng(),m);}
    a=mint(mx-1,mx);a+=a;equal(a,mx-2,mx);
    equal(mint(3,8).inv(),3,8);equal(mint(5,12).inv(),5,12);
}

void check_dynamic_mint_unsigned(){
    using mint=numeric_templates::_dynamic_mint;using u64=uint64_t;using signed_wide=__int128_t;using wide=__uint128_t;
    static_assert(same_as<decltype(declval<const mint&>().get_value()),u64>);
    static_assert(same_as<decltype(&mint::pow),mint(mint::*)(u64) const>);
    static_assert(same_as<decltype(mint::norm(signed_wide(0),u64(7))),u64>);
    static_assert(same_as<tuple_element_t<0,decltype(mint::gcd(u64(2),u64(7)))>,u64>);
    static_assert(same_as<tuple_element_t<1,decltype(mint::gcd(u64(2),u64(7)))>,signed_wide>);
    const u64 mx=numeric_limits<u64>::max(),high=u64(1)<<63;
    auto equal=[](const mint& a,u64 v,u64 mod){CHECK(a.get_value()==v && a.get_mod()==mod);};
    mint a(-1,mx);equal(a,mx-1,mx);equal(a+a,mx-2,mx);equal(a*a,1,mx);equal(mint(0,mx)-a,1,mx);
    ostringstream out;out<<a;CHECK(out.str()=="18446744073709551614");
    istringstream in("-1");in>>a;equal(a,mx-1,mx);
    equal(a.inv(),mx-1,mx);equal(mint(2,mx).inv(),high,mx);
    equal(mint(numeric_limits<long long>::min(),mx),high-1,mx);
    a=mint(3,7);equal(a+mx,4,7);equal(mx-a,5,7);equal(mx/a,5,7);a=mx;equal(a,1,7);CHECK(a==mx && mx==a);
    auto [g,cx,cy]=mint::gcd(2,mx);CHECK(g==1 && cx<0);CHECK(signed_wide(2)*cx+signed_wide(mx)*cy==1);
    equal(mint(3,17).pow(mx),6,17);equal(mint(3,17).pow(high),1,17);equal(mint(3,17).pow(high+3),10,17);
    equal(mint(0,1).pow(mx),0,1);equal(mint(0,7).pow(mx),0,7);
    mt19937_64 rng(583);
    auto verify=[&](u64 av,u64 bv,u64 mod){
        av%=mod;bv%=mod;mint x(av,mod),y(bv,mod);
        equal(x,av,mod);equal(y,bv,mod);
        equal(x+y,(u64)((wide(av)+bv)%mod),mod);
        equal(x-y,(u64)((wide(av)+mod-bv)%mod),mod);
        equal(x*y,(u64)(wide(av)*bv%mod),mod);
        equal(x+bv,(u64)((wide(av)+bv)%mod),mod);equal(av-y,(u64)((wide(av)+mod-bv)%mod),mod);
        equal(av*y,(u64)(wide(av)*bv%mod),mod);
        auto t=x;t+=t;equal(t,(u64)(wide(av)*2%mod),mod);t=x;t-=t;equal(t,0,mod);t=x;t*=t;equal(t,(u64)(wide(av)*av%mod),mod);
        if(mod>1 && gcd(bv,mod)==1){auto inv=y.inv();equal(y*inv,1,mod);equal((x/y)*y,av,mod);t=y;t/=t;equal(t,1,mod);}
        signed_wide raw=-(signed_wide)rng();signed_wide rem=raw%mod;if(rem<0)rem+=mod;
        equal(mint(raw,mod),(u64)rem,mod);t=raw;equal(t,(u64)rem,mod);
    };
    for(u64 mod:{u64(1),u64(2),high,high+1,mx-58,mx})for(u64 av:{u64(0),u64(1),high,mx-1,mx})for(u64 bv:{u64(0),u64(1),high,mx-1,mx})verify(av,bv,mod);
    for(int trial=0;trial<500;++trial){verify(rng(),rng(),rng()|high);u64 e=rng(),want=1;for(u64 i=0;i<e%16;++i)want=want*3%17;equal(mint(3,17).pow(e),want,17);}
}

template<class T>
concept crt_public_storage = requires(T t){t.arr;} || requires(T t){t.status;} ||
    requires(T t){t.value;} || requires(T t){t.mod;};
static_assert(!crt_public_storage<numeric_templates::_crt>);
static_assert(!crt_public_storage<numeric_templates::_crt::result>);

void check_crt(){
    using crt=numeric_templates::_crt;using mint=numeric_templates::_dynamic_mint;
    static_assert(same_as<decltype(declval<const crt&>().ret()),const crt::result&>);
    crt g;g.add(2,3);g.add(pair<long long,long long>{3,5});g.add(mint(8,15));g.build();
    const auto& read=g;CHECK(!read.ret().inconsistent());
    CHECK(read.ret().get_value()==8 && read.ret().get_mod()==15);
    CHECK(read.ret().min_ge(10)==23 && read.ret().max_le(40)==38);
    CHECK(read.ret().count(1,40)==3 && read.ret().count(-7,-7)==1);
    CHECK(read.ret().count(9,22)==0 && read.ret().count(8,-7)==0);
    const auto* stored=&read.ret();for(int i=0;i<5;++i)CHECK(&read.ret()==stored);
    g.build();CHECK(read.ret().get_value()==8 && read.ret().get_mod()==15);
    g.add(0,3);g.build();CHECK(read.ret().inconsistent());
    g.clear();g.add(2,3);g.add(3,5);g.build();CHECK(!read.ret().inconsistent() && read.ret().get_value()==8);
    g.clear();g.build();CHECK(read.ret().get_value()==0 && read.ret().get_mod()==1);
    static_assert(same_as<decltype(read.ret().count(0,0)),__int128_t>);
    CHECK(read.ret().count(LLONG_MIN,LLONG_MAX)==(__int128_t(1)<<64));
    CHECK(read.ret().min_ge(LLONG_MIN)==LLONG_MIN && read.ret().max_le(LLONG_MAX)==LLONG_MAX);
    g.clear();g.add(0,LLONG_MAX);g.build();
    CHECK(!read.ret().max_le(LLONG_MIN) && read.ret().min_ge(LLONG_MIN)==-LLONG_MAX);
    CHECK(read.ret().count(LLONG_MIN,LLONG_MAX)==3);
    g.clear();g.add(-1,LLONG_MAX);g.build();
    CHECK(!read.ret().min_ge(LLONG_MAX) && read.ret().max_le(LLONG_MAX)==LLONG_MAX-1);
    CHECK(read.ret().count(LLONG_MAX,LLONG_MAX)==0);
    for(long long m=1;m<=9;++m)for(long long n=1;n<=9;++n)for(long long a=0;a<m;++a)for(long long b=0;b<n;++b){
        long long mod=lcm(m,n),want=-1;
        for(long long x=0;x<mod;++x)if(x%m==a && x%n==b){want=x;break;}
        g.clear();g.add(a-m,m);g.add(b+n,n);g.build();const auto& r=read.ret();
        CHECK(r.inconsistent()==(want==-1));
        if(want!=-1){CHECK(!r.inconsistent());CHECK(r.get_value()==want);CHECK(r.get_mod()==mod);}
        if(want==-1)CHECK(r.get_value()==0 && r.get_mod()==0);
        for(int l=-20;l<=20;++l){
            optional<long long> lo,hi;
            int cnt=0;
            for(int j=0;j<mod;++j){
                if((l+j-a)%m==0 && (l+j-b)%n==0)lo=l+j;
                if((l-j-a)%m==0 && (l-j-b)%n==0)hi=l-j;
            }
            for(int j=l;j<=20;++j)cnt+=(j-a)%m==0 && (j-b)%n==0;
            CHECK(r.min_ge(l)==lo && r.max_le(l)==hi);
            CHECK(r.count(l,20)==cnt);
        }
        g.build();CHECK(read.ret().inconsistent()==(want==-1));
        if(want!=-1)CHECK(read.ret().get_value()==want && read.ret().get_mod()==mod);
    }
    mt19937 rng(731);
    for(int trial=0;trial<120;++trial){
        g.clear();vector<pair<long long,long long>> input;long long mod=1;
        for(int j=0,sz=rng()%7;j<sz;++j){long long m=1+rng()%12,a=(int)(rng()%61)-30;input.push_back({a,m});g.add(a,m);mod=lcm(mod,m);}
        long long want=-1;for(long long x=0;x<mod;++x){bool ok=1;for(auto[a,m]:input)ok&=x%m==(a%m+m)%m;if(ok){want=x;break;}}
        g.build();CHECK(read.ret().inconsistent()==(want==-1));
        if(want!=-1)CHECK(read.ret().get_value()==want && read.ret().get_mod()==mod);
    }
    long long mx=numeric_limits<long long>::max();
    g.clear();g.add(numeric_limits<long long>::min(),mx);g.add(-1,mx);g.add(0,1);g.build();
    CHECK(!read.ret().inconsistent() && read.ret().get_value()==mx-1 && read.ret().get_mod()==mx);
    long long m=3037000499LL,n=3037000493LL,mod=(long long)((__int128_t)m*n),want=mod-1234567;
    g.clear();g.add(want%m,m);g.add(want%n,n);g.build();CHECK(read.ret().get_value()==want && read.ret().get_mod()==mod);
    g.clear();g.add(want%n,n);g.add(want%m,m);g.build();CHECK(read.ret().get_value()==want && read.ret().get_mod()==mod);
    g.clear();g.add(1,1LL<<62);g.add(1,2);g.build();CHECK(read.ret().get_value()==1 && read.ret().get_mod()==(1LL<<62));
    g.clear();g.add(0,1LL<<62);g.add(1,6);g.build();CHECK(read.ret().inconsistent());
}

void check_comb_crt(){
    using crt_comb=combinatorics::_comb_crt;
    static_assert(same_as<decltype(&crt_comb::add),void(crt_comb::*)(int,int)>);
    using factor=pair<int,int>;
    vector<vector<factor>> cases{{{2,1}},{{2,2}},{{2,3}},{{2,5}},{{2,8}},{{3,1}},{{3,2}},{{3,3}},{{3,5}},
        {{5,2}},{{5,3}},{{7,2}},{{11,2}},{{2,3},{3,2}},{{2,4},{3,3},{5,1}},{{2,1},{2,2},{2,3}}, {}};
    auto verify=[](const combinatorics::_comb_crt::result& result,long long wanted,long long mod){
        CHECK(!result.inconsistent());CHECK(result.get_mod()==mod);CHECK(result.get_value()==wanted);
    };
    for(const auto& factors:cases){
        combinatorics::_comb_crt table;long long mod=1;
        for(auto [p,e]:factors){
            table.add(p,e);long long power=1;while(e--)power*=p;mod=lcm(mod,power);
        }
        table.add(0,0);table.add(1,-1);table.build();const auto& read=table;
        vector<vector<long long>> pascal(121,vector<long long>(121));
        for(int n=0;n<=120;n++){
            pascal[n][0]=pascal[n][n]=1%mod;
            for(int r=1;r<n;r++)pascal[n][r]=(pascal[n-1][r-1]+pascal[n-1][r])%mod;
            long long perm=1%mod;
            for(int r=0;r<=n;r++){
                if(r)perm=(__int128_t)perm*(n-r+1)%mod;
                verify(read.comb(n,r),pascal[n][r],mod);verify(read.perm(n,r),perm,mod);
            }
            verify(read.comb(n,-1),0,mod);verify(read.comb(n,n+1),0,mod);
            verify(read.perm(n,-1),0,mod);verify(read.perm(n,n+1),0,mod);
        }
        for(int n=0;n<=60;n++)for(int r=0;r<=60;r++){
            long long wanted=!n?(r==0)%mod:pascal[n+r-1][r];
            verify(read.multicomb(n,r),wanted,mod);
        }
        verify(read.comb(LLONG_MIN,0),0,mod);verify(read.perm(LLONG_MIN,0),0,mod);
        verify(read.multicomb(LLONG_MIN,0),0,mod);verify(read.multicomb(0,LLONG_MIN),0,mod);
        for(long long n:{1000000000000000000ll,LLONG_MAX-1,LLONG_MAX}){
            long long wanted=1%mod;
            long long choose2=(__int128_t)n*(n-1)/2%mod;
            verify(read.comb(n,2),choose2,mod);verify(read.comb(n,n-2),choose2,mod);
            verify(read.multicomb(n-1,2),choose2,mod);
            for(int r=0;r<=12;r++){
                if(r)wanted=(__int128_t)wanted*((n-r+1)%mod)%mod;
                verify(read.perm(n,r),wanted,mod);
            }
        }
        verify(read.multicomb(LLONG_MAX,2),(__int128_t)LLONG_MAX*(1ULL<<62)%mod,mod);
        verify(read.multicomb(2,LLONG_MAX),(1ULL<<63)%mod,mod);
        verify(read.multicomb(1,LLONG_MAX),1%mod,mod);verify(read.multicomb(LLONG_MAX,1),LLONG_MAX%mod,mod);
        verify(read.perm(LLONG_MAX,LLONG_MAX),0,mod);verify(read.comb(LLONG_MAX,LLONG_MAX),1%mod,mod);
        for(int n=0;n<=60;n++){
            long long prev=n?pascal[2*n][n-1]:0;
            verify(read.catalan(n),(pascal[2*n][n]-prev+mod)%mod,mod);
        }
        table.build();verify(read.comb(120,60),pascal[120][60],mod);
        auto saved=read.comb(10,4);auto copy=table;table.clear();table.build();
        verify(table.comb(10,4),0,1);verify(copy.comb(10,4),pascal[10][4],mod);verify(saved,pascal[10][4],mod);
        table.add(7,1);table.build();verify(read.comb(10,4),0,7);verify(read.perm(10,3),6,7);
    }
    combinatorics::_comb_crt reused;reused.add(2,3);reused.add(3,2);reused.build();
    const auto& read=reused;auto snapshot=read.comb(10,4);verify(snapshot,66,72);
    reused.add(5,1);reused.build();verify(read.comb(10,4),210,360);verify(snapshot,66,72);

    crt_comb full;
    for(int p:{649657,7,73,127,337,92737})full.add(p,1);
    full.build();full.add(7,2);full.add(7,1);full.add(7,2);full.build();
    verify(full.comb(LLONG_MAX-1,1),LLONG_MAX-1,LLONG_MAX);
    verify(full.comb(LLONG_MAX,1),0,LLONG_MAX);
    verify(full.perm(LLONG_MAX-1,2),2,LLONG_MAX);
    verify(full.multicomb(LLONG_MAX-1,2),0,LLONG_MAX);

    crt_comb binary;binary.add(2,3);binary.build();
    verify(binary.multicomb((1LL<<62)+1,1LL<<62),6,8);
    verify(binary.multicomb(LLONG_MAX,LLONG_MAX),0,8);

    crt_comb wide;
    wide.add(2,17);wide.add(3,11);wide.add(5,7);wide.build();
    constexpr long long wide_mod=(1ll<<17)*177147*78125;
    for(long long n:{987654321012345678ll,LLONG_MAX-1,LLONG_MAX}){
        __int128_t product=(__int128_t)n*(n-1);
        verify(wide.comb(n,2),product/2%wide_mod,wide_mod);
        verify(wide.perm(n,2),product%wide_mod,wide_mod);
        verify(wide.multicomb(n-1,2),product/2%wide_mod,wide_mod);
    }
}

void check_crt_dependents(){
    using crt=numeric_templates::_crt;
    combinatorics::_comb_crt comb;comb.add(2,3);comb.add(3,2);comb.build();
    vector<vector<long long>> pascal(21,vector<long long>(21));pascal[0][0]=1;
    for(int n=1;n<=20;++n){pascal[n][0]=1;for(int r=1;r<=n;++r)pascal[n][r]=pascal[n-1][r-1]+pascal[n-1][r];}
    for(int n=0;n<=20;++n)for(int r=-1;r<=n+1;++r){
        auto result=comb.comb(n,r);static_assert(same_as<decltype(result),crt::result>);
        long long want=r<0 || r>n ? 0 : pascal[n][r]%72;
        CHECK(!result.inconsistent() && result.get_value()==want && result.get_mod()==72);
    }
    auto saved=comb.comb(10,4);comb.add(5,1);comb.build();auto changed=comb.comb(10,4);
    CHECK(saved.get_mod()==72 && changed.get_mod()==360 && changed.get_value()==210);
    comb.clear();comb.add(2,1);comb.add(2,2);comb.build();auto repeated=comb.comb(10,4);
    CHECK(!repeated.inconsistent() && repeated.get_mod()==4 && repeated.get_value()==2);
    comb.clear();comb.add(7,1);comb.build();CHECK(comb.comb(4,2).get_value()==6);
    combinatorics::_comb_crt mixed;mixed.add(2,3);mixed.add(3,1);mixed.add(5,1);mixed.build();
    for(int n=0;n<=20;n++)for(int r=0;r<=n;r++){
        auto result=mixed.comb(n,r);CHECK(result.get_mod()==120);CHECK(result.get_value()==pascal[n][r]%120);
    }
    numeric_templates::_pt tower;tower.add(2);tower.add(3);tower.add(2);tower.add_mod(72);tower.build();
    const auto& read=tower;static_assert(same_as<decltype(read.ret()),const crt::result&>);
    CHECK(!read.ret().inconsistent() && read.ret().get_value()==8 && read.ret().get_mod()==72);
    tower.clear();tower.add(3);tower.add(3);tower.add(2);tower.add_mod(72);
    tower.build();CHECK(read.ret().get_value()==27);tower.build();CHECK(read.ret().get_value()==27);
    tower.add_mod(5);tower.build();CHECK(read.ret().get_value()==243 && read.ret().get_mod()==360);
    tower.clear();tower.add(2);tower.add_mod(8);tower.add(3);tower.build();CHECK(read.ret().get_value()==0 && read.ret().get_mod()==8);
    tower.clear();tower.add(3);tower.add_mod(3,3);tower.build();CHECK(read.ret().get_value()==3 && read.ret().get_mod()==27);
    tower.clear();
    for(int v : {2, 2, 2, 2, 2, 0}) tower.add(v);
    tower.add_mod(2, 17);tower.build();
    CHECK(read.ret().get_value()==65536 && read.ret().get_mod()==131072);
    tower.clear();
    for(int v : {2, 2, 2, 2, 1}) tower.add(v);
    tower.add_mod(2, 17);tower.build();
    CHECK(read.ret().get_value()==65536 && read.ret().get_mod()==131072);
    using mint=numeric_templates::_dynamic_mint;
    for(int m=2;m<=60;++m)for(int a=2;a<=6;++a)for(int b=2;b<=5;++b)for(int c=0;c<=4;++c){
        tower.clear();tower.add(a);tower.add(b);tower.add(c);tower.add_mod(m);tower.build();
        int e=1;for(int i=0;i<c;++i)e*=b;
        CHECK(tower.ret().get_value()==mint(a,m).pow(e).get_value());
    }
    for(long long m:{1LL<<62,2305843009213693951LL,4294967291LL*2147483647LL,LLONG_MAX}){
        for(long long a:{2LL,3LL,LLONG_MAX}){
            tower.clear();tower.add(a);tower.add(2);tower.add(63);tower.add_mod(m);tower.build();
            CHECK(tower.ret().get_mod()==m);
            CHECK(tower.ret().get_value()==mint(a,m).pow(1ULL<<63).get_value());
        }
    }
    tower.clear();tower.add(2);tower.add(61);tower.add_mod(2,62);tower.build();
    CHECK(tower.ret().get_value()==(1LL<<61));
    tower.clear();tower.add(2);tower.add(62);tower.add_mod(2,62);tower.build();
    CHECK(tower.ret().get_value()==0);
    tower.clear();tower.add(7);tower.add(0);tower.add_mod(2);tower.build();
    CHECK(tower.ret().get_value()==1);
}

class predecessor_kmp_policy{
public:
    static void build(span<const int>){}
    static bool check(int expected,int distance,int state){return expected?expected==distance:distance==0 || distance>state;}
    static bool build_chk(span<const int> pat,int cur,int state){return check(pat[state],pat[cur],state);}
    static bool match_chk(span<const int> pat,span<const int> text,int idx,int state){return check(pat[state],text[idx],state);}
};

class order_kmp_policy{
private:
    vector<int> lower,upper,equal;
    bool check(span<const int> text,int idx,int state)const{
        int first=idx-state;
        if(equal[state]!=-1)return text[idx]==text[first+equal[state]];
        return (lower[state]==-1 || text[first+lower[state]]<text[idx]) && (upper[state]==-1 || text[idx]<text[first+upper[state]]);
    }
public:
    void build(span<const int> pat){
        int n=pat.size();lower.assign(n,-1);upper.assign(n,-1);equal.assign(n,-1);
        for(int i=0;i<n;++i)for(int j=0;j<i;++j){
            if(pat[j]==pat[i])equal[i]=j;
            else if(pat[j]<pat[i] && (lower[i]==-1 || pat[j]>pat[lower[i]]))lower[i]=j;
            else if(pat[j]>pat[i] && (upper[i]==-1 || pat[j]<pat[upper[i]]))upper[i]=j;
        }
    }
    bool build_chk(span<const int> pat,int cur,int state)const{return check(pat,cur,state);}
    bool match_chk(span<const int>,span<const int> text,int idx,int state)const{return check(text,idx,state);}
};

class modular_kmp_policy{
private:
    int mod = 3;
    int norm(int x)const{return (x%mod+mod)%mod;}
public:
    void build(span<const int>){}
    bool build_chk(span<const int> pat,int cur,int state)const{return norm(pat[cur])==norm(pat[state]);}
    bool match_chk(span<const int> pat,span<const int> text,int idx,int state)const{return norm(text[idx])==norm(pat[state]);}
};

class owned_kmp_policy{
private:
    vector<int> saved;
public:
    void build(span<const int> pat){saved.assign(all(pat));}
    bool build_chk(span<const int> pat,int cur,int state)const{return pat[cur]==saved[state];}
    bool match_chk(span<const int> pat,span<const int> text,int idx,int state)const{return text[idx]==saved[state];}
};

class move_only_kmp_policy{
private:
    unique_ptr<int> mod=make_unique<int>(3);
public:
    void build(span<const int>){}
    bool build_chk(span<const int> pat,int cur,int state)const{return pat[cur]%*mod==pat[state]%*mod;}
    bool match_chk(span<const int> pat,span<const int> text,int idx,int state)const{return text[idx]%*mod==pat[state]%*mod;}
};

class prepared_kmp_policy{
private:
    int phase=0;
    int norm(int x)const{return x%(phase?3:2);}
public:
    void build(span<const int>){phase^=1;}
    bool build_chk(span<const int> pat,int cur,int state)const{return norm(pat[cur])==norm(pat[state]);}
    bool match_chk(span<const int> pat,span<const int> text,int idx,int state)const{return norm(text[idx])==norm(pat[state]);}
};

template<class K>
concept scalar_kmp_go=requires(const K& k){k.go(0,1);};

template<class T,class Policy>
int kmp_value_step(const strings::_kmp<T,Policy>& k,int state,type_identity_t<T> value){
    return k.go(state,span<const T>(&value,1),0);
}

void check_kmp_policy(){
    vector<int> prepared_pattern{1,2},prepared_text{4,5};
    using prepared_type=strings::_kmp<int,prepared_kmp_policy>;
    prepared_type prepared{span<const int>(prepared_pattern)};
    auto prepared_copy=prepared;prepared_type prepared_assigned;prepared_assigned=prepared;
    for(const auto* candidate:{&prepared,&prepared_copy,&prepared_assigned}){
        vector<int> matches;candidate->it_match(span<const int>(prepared_text),[&](int i){matches.push_back(i);});CHECK(matches==vector<int>{0});
    }
    prepared.build(span<const int>(prepared_pattern));
    for(const auto* candidate:{&prepared_copy,&prepared_assigned}){
        vector<int> matches;candidate->it_match(span<const int>(prepared_text),[&](int i){matches.push_back(i);});CHECK(matches==vector<int>{0});
    }
    using order_type=strings::_kmp<int,order_kmp_policy>;
    using prev_type=strings::_kmp<int,predecessor_kmp_policy>;
    static_assert(!scalar_kmp_go<strings::_kmp<int>> && !scalar_kmp_go<prev_type>);
    static_assert(!scalar_kmp_go<order_type>);
    using move_type=strings::_kmp<int,move_only_kmp_policy>;
    static_assert(!is_copy_constructible_v<move_type> && !is_copy_assignable_v<move_type>);
    static_assert(is_move_constructible_v<move_type> && is_move_assignable_v<move_type>);
    auto words=[](int n){
        int count=1;for(int i=0;i<n;++i)count*=3;vector<vector<int>> result;
        for(int mask=0;mask<count;++mask){vector<int> word(n);int code=mask;for(auto& v:word){v=code%3;code/=3;}result.push_back(word);}return result;
    };
    auto order_equal=[](span<const int> a,span<const int> b){
        if(a.size()!=b.size())return false;
        for(size_t i=0;i<a.size();++i)for(size_t j=0;j<a.size();++j)
            if((a[i]<a[j])!=(b[i]<b[j]) || (a[i]==a[j])!=(b[i]==b[j]))return false;
        return true;
    };
    auto renamed_equal=[](span<const int> a,span<const int> b){
        if(a.size()!=b.size())return false;
        for(size_t i=0;i<a.size();++i)for(size_t j=0;j<a.size();++j)
            if((a[i]==a[j])!=(b[i]==b[j]))return false;
        return true;
    };
    auto previous=[](const vector<int>& input){
        vector<int> encoded;map<int,int> seen;
        for(int i=0;i<(int)input.size();++i){auto it=seen.find(input[i]);encoded.push_back(it==seen.end()?0:i-it->second);seen[input[i]]=i;}return encoded;
    };
    auto expected_matches=[](const vector<int>& pat,const vector<int>& text,const auto& equal){
        vector<int> result;if(pat.empty())return result;
        for(size_t i=0;i+pat.size()<=text.size();++i)if(equal(span<const int>(pat),span<const int>(text).subspan(i,pat.size())))result.push_back(i);return result;
    };
    for(int m=0;m<=3;++m)for(const auto& pat:words(m)){
        order_type order{span<const int>(pat)};auto encoded_pat=previous(pat);prev_type renamed{span<const int>(encoded_pat)};
        vector<int> fail_order(m),fail_renamed(m);
        for(int i=0;i<m;++i)for(int len=1;len<=i;++len){
            if(order_equal(span<const int>(pat).first(len),span<const int>(pat).subspan(i-len+1,len)))fail_order[i]=len;
            if(renamed_equal(span<const int>(pat).first(len),span<const int>(pat).subspan(i-len+1,len)))fail_renamed[i]=len;
        }
        CHECK(order.fail()==fail_order && renamed.fail()==fail_renamed);
        vector<int> borders;order.it_border([&](int n){borders.push_back(n);});
        vector<int> want_borders;for(int len=m-1;len>0;--len)if(order_equal(span<const int>(pat).first(len),span<const int>(pat).last(len)))want_borders.push_back(len);
        CHECK(borders==want_borders);
        for(int n=0;n<=4;++n)for(const auto& text:words(n)){
            auto encoded_text=previous(text);vector<int> order_matches,renamed_matches;
            const auto& read_order=order;const auto& read_renamed=renamed;
            read_order.it_match(span<const int>(text),[&](int i){order_matches.push_back(i);});
            read_renamed.it_match(span<const int>(encoded_text),[&](int i){renamed_matches.push_back(i);});
            CHECK(order_matches==expected_matches(pat,text,order_equal));CHECK(renamed_matches==expected_matches(pat,text,renamed_equal));
            int a=0,b=0;
            for(int i=0;i<n;++i){
                a=read_order.go(a,span<const int>(text),i);b=read_renamed.go(b,span<const int>(encoded_text),i);
                int want_a=0,want_b=0;
                for(int len=1;len<=m && len<=i+1;++len){
                    auto part=span<const int>(text).subspan(i-len+1,len);
                    if(order_equal(span<const int>(pat).first(len),part))want_a=len;
                    if(renamed_equal(span<const int>(pat).first(len),part))want_b=len;
                }
                CHECK(a==want_a && b==want_b);
            }
        }
    }
    vector<int> pat{2,5,3},other{1,1,2},text{10,30,20,20,30,10};order_type a{span<const int>(pat)},b{span<const int>(other)};
    auto copy=a;a.build(span<const int>(other));vector<int> matches;copy.it_match(span<const int>(text),[&](int i){matches.push_back(i);});CHECK(matches==expected_matches(pat,text,order_equal));
    a.clear();CHECK(a.go(0,span<const int>(text),0)==0);a.build(span<const int>(pat));matches.clear();a.it_match(span<const int>(text),[&](int i){matches.push_back(i);});CHECK(matches==expected_matches(pat,text,order_equal));
    matches.clear();b.it_match(span<const int>(text),[&](int i){matches.push_back(i);});CHECK(matches==expected_matches(other,text,order_equal));
    for(int split=0;split<=(int)text.size();++split){
        int state=0;matches.clear();for(auto [l,r]:vector<pair<int,int>>{{0,split},{split,(int)text.size()}})for(int i=l;i<r;++i){state=a.go(state,span<const int>(text),i);if(state==3)matches.push_back(i-2);}
        CHECK(matches==expected_matches(pat,text,order_equal));
    }
    strings::_kmp<int,modular_kmp_policy> mod{span<const int>(pat)};vector<int> values{5,8,6};int state=0;
    for(int value:values)state=kmp_value_step(mod,state,value);CHECK(state==3);mod.clear();mod.build(span<const int>(pat));state=0;for(int value:values)state=kmp_value_step(mod,state,value);CHECK(state==3);
    strings::_kmp<int> plain{span<const int>(pat)};state=0;for(int i=0;i<(int)pat.size();++i)state=plain.go(state,span<const int>(pat),i);CHECK(state==3);
    order_type letters(string("bec"));matches.clear();letters.it_match(string("aymmyb"),[&](int i){matches.push_back(i);});CHECK(matches==vector<int>{0});
    vector<int> original{1,2,1};strings::_kmp<int,owned_kmp_policy> source{span<const int>(original)};
    auto copied=source;matches.clear();copied.it_match(span<const int>(original),[&](int i){matches.push_back(i);});CHECK(matches==vector<int>{0});
    strings::_kmp<int,owned_kmp_policy> assigned;assigned=source;
    vector<int> changed{3,4,3};source.build(span<const int>(changed));
    for(const auto* candidate:{&copied,&assigned}){
        matches.clear();candidate->it_match(span<const int>(original),[&](int i){matches.push_back(i);});CHECK(matches==vector<int>{0});
    }
    copied=copied;matches.clear();copied.it_match(span<const int>(original),[&](int i){matches.push_back(i);});CHECK(matches==vector<int>{0});
    auto moved=move(copied);matches.clear();moved.it_match(span<const int>(original),[&](int i){matches.push_back(i);});CHECK(matches==vector<int>{0});
    assigned=move(moved);matches.clear();assigned.it_match(span<const int>(original),[&](int i){matches.push_back(i);});CHECK(matches==vector<int>{0});
    auto detached=[&](){strings::_kmp<int,owned_kmp_policy> local{span<const int>(original)};return strings::_kmp<int,owned_kmp_policy>(local);}();
    matches.clear();detached.it_match(span<const int>(original),[&](int i){matches.push_back(i);});CHECK(matches==vector<int>{0});
    move_type moving{span<const int>(pat)};auto moved_policy=move(moving);state=0;for(int value:values)state=kmp_value_step(moved_policy,state,value);CHECK(state==3);
    move_type move_assigned;move_assigned=move(moved_policy);state=0;for(int value:values)state=kmp_value_step(move_assigned,state,value);CHECK(state==3);
}

void check_kmp_go(){
    strings::_kmp<> prefix;
    for(int n=0;n<=9;n++)for(int mask=0;mask<(1<<n);mask++){
        string s(n,'a');
        for(int i=0;i<n;i++)s[i]+=(mask>>i)&1;
        prefix.build(s);
        int period=n;
        vector<int> counts(n+1);
        for(int len=1;len<=n;len++){
            if(s.compare(len,n-len,s,0,n-len)==0)period=min(period,len);
            for(int i=0;i+len<=n;i++)counts[len]+=s.compare(i,len,s,0,len)==0;
        }
        CHECK(prefix.period()==period);CHECK(prefix.repeat()==(!n?0:n%period?1:n/period));
        CHECK(prefix.count_each()==counts);
    }
    prefix.clear();CHECK(prefix.period()==0&&prefix.repeat()==0&&prefix.count_each()==vector<int>{0});
    auto naive_state=[](const vector<int>& pattern,const vector<int>& text){
        int answer=0;
        for(int len=1;len<=(int)pattern.size() && len<=(int)text.size();++len){
            bool equal=true;for(int i=0;i<len;++i)if(pattern[i]!=text[text.size()-len+i]){equal=false;break;}
            if(equal)answer=len;
        }
        return answer;
    };
    auto naive_matches=[](const vector<int>& pattern,const vector<int>& text){
        vector<int> matches;if(pattern.empty())return matches;
        for(int i=0;i+(int)pattern.size()<=(int)text.size();++i){
            bool equal=true;for(int j=0;j<(int)pattern.size();++j)if(pattern[j]!=text[i+j]){equal=false;break;}
            if(equal)matches.push_back(i);
        }
        return matches;
    };
    for(int m=0;m<=4;++m)for(int mask=0;mask<(1<<m);++mask){
        vector<int> pattern(m);for(int i=0;i<m;++i)pattern[i]=(mask>>i)&1;
        strings::_kmp<int> kmp{span<const int>(pattern)};const auto& view=kmp;
        for(int state=0;state<=m;++state)for(int value:{-1,0,1,2}){
            vector<int> history(pattern.begin(),pattern.begin()+state);history.push_back(value);
            CHECK(kmp_value_step(view,state,value)==naive_state(pattern,history));
        }
        for(int n=0;n<=6;++n)for(int bits=0;bits<(1<<n);++bits){
            vector<int> input(n);for(int i=0;i<n;++i)input[i]=(bits>>i)&1;
            vector<int> history,matches;int state=0;
            for(int i=0;i<n;++i){
                history.push_back(input[i]);state=view.go(state,span<const int>(input),i);CHECK(state==naive_state(pattern,history));
                if(m && state==m)matches.push_back(i-m+1);
            }
            CHECK(matches==naive_matches(pattern,input));
            vector<int> batch;view.it_match(span<const int>(input),[&](int index){batch.push_back(index);});CHECK(batch==matches);
        }
    }
    strings::_kmp<> text_pattern("aba");string text="ababa";vector<int> states;int state=0;
    for(unsigned char c:text){state=kmp_value_step(text_pattern,state,c);states.push_back(state);}
    CHECK(states==vector<int>({1,2,3,2,3}));
    for(size_t split=0;split<=text.size();++split){
        int current=0,index=0;vector<int> matches;
        for(const auto& part:vector<string>{text.substr(0,split),text.substr(split)})for(unsigned char c:part){
            current=kmp_value_step(text_pattern,current,c);if(current==3)matches.push_back(index-2);++index;
        }
        CHECK(matches==vector<int>({0,2}));
    }
    string pattern;pattern.push_back(char(255));pattern.push_back(0);pattern.push_back(char(255));
    string bytes=pattern+pattern.substr(1);strings::_kmp<> byte_kmp(pattern);vector<int> streamed,batch;state=0;
    for(int i=0;i<(int)bytes.size();++i){state=kmp_value_step(byte_kmp,state,(unsigned char)bytes[i]);if(state==3)streamed.push_back(i-2);}
    byte_kmp.it_match(bytes,[&](int index){batch.push_back(index);});CHECK(streamed==vector<int>({0,2}) && batch==streamed);
    text_pattern.build(string("aa"));state=0;states.clear();for(unsigned char c:string("aaaa")){state=kmp_value_step(text_pattern,state,c);states.push_back(state);}
    CHECK(states==vector<int>({1,2,2,2}));text_pattern.clear();CHECK(kmp_value_step(text_pattern,0,'a')==0);
    strings::_kmp<int> numeric;vector<int> numbers{-3,INT_MAX,-3};numeric.build(span<const int>(numbers));state=0;
    for(int value:numbers)state=kmp_value_step(numeric,state,value);CHECK(state==3);
}

template<class T>
void verify_manacher_values(const vector<T>& input){
    strings::_mnc<T> m{span<const T>(input)};
    int n=(int)input.size(),maximum=0,start=0;long long odd=0,even=0;
    vector<int> expected(2*n+1,0);
    for(int l=0;l<n;++l)for(int r=l;r<n;++r){
        bool palindrome=true;for(int a=l,b=r;a<b;++a,--b)if(!(input[a]==input[b])){palindrome=false;break;}
        CHECK(m.is_pal(l,r)==palindrome);
        if(!palindrome)continue;
        int len=r-l+1;if(len>maximum)maximum=len,start=l;if(len%2)++odd;else ++even;
        expected[l+r+1]=max(expected[l+r+1],len);
    }
    CHECK(m.cnt_odd()==odd);CHECK(m.cnt_even()==even);CHECK(m.cnt()==odd+even);CHECK(m.max_len()==maximum);
    CHECK(m.longest()==make_pair(start,start+maximum-1));
    CHECK(m.get_rad()==expected);
    for(int i=0;i<n;++i){int r=expected[2*i+1]/2;CHECK(m.range_odd(i)==make_pair(i-r,i+r));}
    for(int i=0;i<=n;++i){int r=expected[2*i]/2;CHECK(m.range_even(i)==make_pair(i-r,i+r-1));}
    auto saved=m.get_rad();m.build(span<const T>(input));CHECK(m.get_rad()==saved && m.cnt()==odd+even);
    m.build(span<const T>{});CHECK(m.get_rad()==vector<int>{0} && m.cnt()==0 && m.max_len()==0);
    CHECK(m.longest()==make_pair(0,-1));
    m.build(span<const T>(input));CHECK(m.get_rad()==saved && m.cnt_odd()==odd && m.cnt_even()==even);
}

void check_manacher_values(){
    verify_manacher_values(vector<int>{0x3f3f3f3f});
    verify_manacher_values(vector<char>{char(255)});
    for(const auto& input:vector<vector<int>>{
        {},{INT_MIN},{INT_MAX},{0x3f3f3f3f,0x3f3f3f3f},
        {0x3f3f3f3f,7,0x3f3f3f3f},{7,0x3f3f3f3f,7},
        {0x3f3f3f3f,7,7,0x3f3f3f3f},{INT_MIN,0,INT_MAX,0,INT_MIN}
    })verify_manacher_values(input);
    verify_manacher_values(vector<long long>{strings::INF,strings::INF,0,strings::INF,strings::INF});
    verify_manacher_values(vector<uint64_t>{0,UINT64_MAX,0,UINT64_MAX,0});
    verify_manacher_values(vector<char>{0,char(255),0,char(255)});
    const array<int,3> alphabet{0x3f3f3f3f,INT_MIN,INT_MAX};
    for(int n=0,power=1;n<=6;++n,power*=3)for(int mask=0;mask<power;++mask){
        vector<int> input(n);int value=mask;for(auto& v:input){v=alphabet[value%3];value/=3;}verify_manacher_values(input);
    }
    for(int value=0;value<256;++value){
        string text(3,char(value));strings::_mnc<char> bytes(text);strings::_mnc<> normal(text);
        CHECK(bytes.cnt()==6 && bytes.cnt_odd()==4 && bytes.cnt_even()==2 && bytes.max_len()==3);
        CHECK(bytes.get_rad()==normal.get_rad());CHECK(bytes.is_pal(0,2));
    }
    string mixed;for(unsigned c:{0u,255u,128u,255u,0u})mixed.push_back(char(c));
    strings::_mnc<char> byte_string(mixed);vector<char> byte_values(all(mixed));verify_manacher_values(byte_values);
    CHECK(byte_string.cnt()==7 && byte_string.max_len()==5);
    string changed="aba";strings::_mnc<> reusable(changed);reusable.build(mixed);
    CHECK(reusable.get_rad()==byte_string.get_rad());reusable.build(string(""));CHECK(reusable.get_rad()==vector<int>{0});
    reusable.build(changed);CHECK(reusable.cnt()==4 && reusable.max_len()==3);
    vector<int> large(100000,0x3f3f3f3f);strings::_mnc<int> repeated{span<const int>(large)};
    CHECK(repeated.cnt()==5000050000LL && repeated.cnt_odd()==2500050000LL && repeated.cnt_even()==2500000000LL);
    CHECK(repeated.max_len()==100000 && repeated.is_pal(0,99999));
}

void check_manacher(){
    strings::_mnc<> ab(string("ab")), aba(string("aba"));
    CHECK(!ab.is_pal(0, 1)); CHECK(aba.is_pal(0, 2));
    for(int len = 0; len <= 8; ++len) for(int mask = 0; mask < (1 << len); ++mask){
        string text(len, 'a');
        for(int i = 0; i < len; ++i) text[i] += (mask >> i) & 1;
        strings::_mnc<> m(text);
        for(int l = 0; l < len; ++l) for(int r = l; r < len; ++r){
            string part = text.substr(l, r - l + 1), reverse_part = part;
            reverse(reverse_part.begin(), reverse_part.end());
            CHECK(m.is_pal(l, r) == (part == reverse_part));
        }
    }
}

template<class T>
concept cht_public_internal=requires(T& t){t.v;} || requires(T& t){t.is_min;} || requires(T& t){t.idx;}
    || requires(const T& t){t.id_line();}
    || requires(const T& t,typename T::line l){t.chk(l,l,l);}
    || requires(const T& t,typename T::line l){t.better(l,l,0);}
    || requires(const T& t,typename T::line l){t.better_same(l,l);};

void check_cht(){
    using line=offline::_cht::line;
    static_assert(!cht_public_internal<offline::_cht>);
    const offline::pll coeff{-3,7};
    CHECK(line(coeff).f(2)==1);
    offline::_cht from_pair;from_pair.add(coeff);CHECK(from_pair.value(-2)==13);
    using F=numeric_templates::_frac<>;
    static_assert(same_as<decltype(line{}.f(1)),long long>);
    static_assert(same_as<decltype(line{}.f(1.0)),long double>);
    static_assert(same_as<decltype(line{}.f(F{})),F>);
    using Small=numeric_templates::_frac<long long>;
    static_assert(same_as<decltype(line{}.f(Small{})),F>);
    offline::_cht wide;wide.add({LLONG_MAX-1,0});
    CHECK(wide.value(Small(2,3))==F((LLONG_MAX-1)/3*2));
    CHECK(wide.value_monotone(Small(2))==F(__int128_t(LLONG_MAX-1)*2));
    for(bool is_min:{true,false}){
        offline::_cht cht(is_min);
        CHECK(cht.value(F(1,2))==F(is_min?offline::INF:offline::MINF));
        line a(3,1),b(1,4);
        if(!is_min)swap(a,b);
        cht.add(a);cht.add(b);
        CHECK(cht.query(1.25).a==a.a && cht.query(1.75L).a==b.a);
        CHECK(cht.value(F(-1,2))==(is_min?F(-1,2):F(7,2)));
        CHECK(cht.value_monotone(1)==a.f(1));
        CHECK(cht.query_monotone(1.25).a==a.a);
        __int128_t d=__int128_t(1)<<80;
        CHECK(cht.query_monotone(F(3*d-1,2*d)).a==a.a);
        CHECK(cht.query(F(3*d+1,2*d)).a==b.a);
        CHECK(cht.query_monotone(F(3,2)).a==b.a);
        CHECK(cht.value_monotone(F(7,4))==(is_min?F(23,4):F(25,4)));
        CHECK(cht.value_monotone(1.75L)==(is_min?5.75L:6.25L));
    }
    auto best=[](const vector<line>& lines,long long x,bool is_min){
        line answer=lines.front();
        __int128_t value=(__int128_t)answer.a*x+answer.b;
        for(const auto& cur:lines){
            __int128_t next=(__int128_t)cur.a*x+cur.b;
            if(is_min?next<=value:next>=value){answer=cur;value=next;}
        }
        return answer;
    };
    auto compare=[&](const line& actual,const line& expected,long long x){
        CHECK(actual.a==expected.a);CHECK(actual.b==expected.b);
        CHECK(actual.f(x)==(long long)((__int128_t)expected.a*x+expected.b));
    };
    auto batch=[&](bool is_min,const vector<line>& lines,const vector<long long>& queries){
        offline::_cht tree(is_min);for(const auto& cur:lines)tree.add(cur);
        for(long long x:queries){
            auto expected=best(lines,x,is_min);
            compare(tree.query_monotone(x),expected,x);compare(as_const(tree).query(x),expected,x);
        }
    };
    batch(true,{{1,0},{0,5}},{1,5,10});
    batch(true,{{2,0},{1,-3},{0,-4}},{-4,-3,-2,-1,0});
    batch(false,{{0,0},{1,3},{2,4}},{-4,-3,-2,-1,0});
    batch(true,{{3,5},{3,7},{3,-2},{3,-2}},{-10,0,10});
    batch(false,{{3,5},{3,7},{3,-2},{3,7}},{-10,0,10});
    batch(true,{{2,LLONG_MIN+10},{1,LLONG_MAX-10},{0,LLONG_MIN+20}},{0,1,10});
    batch(true,{{LLONG_MAX,0},{0,1},{LLONG_MIN+1,2}},{-1,0,1});
    CHECK(line(LLONG_MAX,-LLONG_MAX).f(2)==LLONG_MAX);
    offline::_cht changed(0);changed.add({0,5});changed.add({1,0});
    CHECK(changed.query_monotone(10).f(10)==10);
    changed.clear();changed.add({1,0});changed.add({0,5});
    CHECK(changed.query_monotone(1).f(1)==1);CHECK(changed.query_monotone(10).f(10)==5);
    changed.clear(0);changed.add({0,5});changed.add({1,0});
    CHECK(changed.query_monotone(1).f(1)==5);CHECK(changed.query_monotone(10).f(10)==10);
    changed.clear(1);changed.add({1,0});changed.add({0,5});
    CHECK(changed.query_monotone(1).f(1)==1);CHECK(as_const(changed).query(10).f(10)==5);

    for(bool is_min:{false,true})for(unsigned seed=1;seed<=16;++seed){
        mt19937 rng(633+seed);offline::_cht tree(is_min);vector<line> lines;
        for(int round=0;round<2;++round){
            tree.clear(is_min);lines.clear();
            CHECK(tree.query(7).f(7)==(is_min?offline::INF:offline::MINF));
            CHECK(tree.query_monotone(-1000).f(-1000)==(is_min?offline::INF:offline::MINF));
            CHECK(as_const(tree).value(7)==(is_min?offline::INF:offline::MINF));
            CHECK(tree.value_monotone(-1000)==(is_min?offline::INF:offline::MINF));
            long long slope=is_min?100:-100,x=-60;
            for(int step=0;step<65;++step){
                slope+=(is_min?-1:1)*(long long)(rng()%4);
                line cur{slope,(int)(rng()%4001)-2000};tree.add(cur);lines.push_back(cur);
                long long arbitrary=(int)(rng()%301)-150;
                compare(as_const(tree).query(arbitrary),best(lines,arbitrary,is_min),arbitrary);
                CHECK(as_const(tree).value(arbitrary)==best(lines,arbitrary,is_min).f(arbitrary));
                x+=rng()%4;auto expected=best(lines,x,is_min);
                CHECK(tree.value_monotone(x)==expected.f(x));
                compare(tree.query_monotone(x),expected,x);
            }
            for(int step=0;step<40;++step){
                x+=rng()%4;compare(tree.query_monotone(x),best(lines,x,is_min),x);
                long long arbitrary=(int)(rng()%301)-150;
                compare(as_const(tree).query(arbitrary),best(lines,arbitrary,is_min),arbitrary);
            }
            offline::_cht built(is_min);for(const auto& cur:lines)built.add(cur);
            for(long long q=-150;q<=150;q+=3){
                compare(built.query_monotone(q),best(lines,q,is_min),q);
                compare(as_const(built).query(-q),best(lines,-q,is_min),-q);
            }
        }
    }
}

void check_pollard_one(){
    using pr=numeric_templates::_pr;
    constexpr array<pair<uint64_t,int>,3> factors{{{2,3},{3,2},{5,1}}};
    static_assert(pr::phi(factors)==96 && pr::mobius(factors)==0);
    static_assert(pr::divisor_num(factors)==24 && pr::divisor_sum(factors)==1170);
    static_assert(same_as<decltype(pr::divisor_num(factors)),int>);
    static_assert(same_as<decltype(declval<pr&>().divisor_num(1)),int>);
    static_assert(same_as<decltype(pr::divisor_sum(factors)),__uint128_t>);
    static_assert(same_as<decltype(declval<pr&>().divisor_sum(1)),__uint128_t>);
    constexpr span<const pair<uint64_t,int>> empty;
    static_assert(pr::phi(empty)==1 && pr::mobius(empty)==1);
    static_assert(pr::divisor_num(empty)==1 && pr::divisor_sum(empty)==1);

    pr p;
    CHECK(p.factorize_cnt(1).empty());
    CHECK(p.divisor(0).empty() && p.divisor(1)==vector<uint64_t>{1});
    CHECK(pr::divisor(empty)==vector<uint64_t>{1});
    for(uint64_t n=0;n<=80;++n){
        vector<uint64_t> ds;
        for(uint64_t d=1;d<=n;++d)if(n%d==0)ds.push_back(d);
        vector<uint64_t> seen;
        p.it_divisor(n,[&](uint64_t d){seen.push_back(d);});
        sort(all(seen));CHECK(seen==ds);
        CHECK(p.divisor(n)==ds);
        vector<pair<uint64_t,int>> fc;
        p.it_factor(n,[&](uint64_t prime,int e){fc.emplace_back(prime,e);});
        CHECK(fc==p.factorize_cnt(n));
        if(n)CHECK(pr::divisor(fc)==ds);
    }
    vector<pair<uint64_t,int>> powers;
    CHECK(p.order(0,1)==1 && p.order(1,0)==0);
    CHECK(p.order(UINT64_MAX-1,UINT64_MAX)==2);
    for(int m=2;m<=80;++m)for(int a=0;a<m;++a){
        int expected=0;
        if(gcd(a,m)==1){
            int v=1;
            do{v=v*a%m;++expected;}while(v!=1);
        }
        CHECK(p.order(a,m,powers)==expected);
        CHECK(powers==p.factorize_cnt(expected));
        CHECK(p.order(a,m)==expected);
    }
    CHECK(p.phi(1) == 1); CHECK(p.divisor_num(1) == 1); CHECK(p.divisor_sum(1) == 1);
    array<int,81> mu{}; mu[1]=1;
    for(uint64_t n = 1; n <= 80; ++n){
        uint64_t phi = 0, sum = 0;
        int count = 0;
        for(uint64_t d = 1; d <= n; ++d){
            phi += gcd(n, d) == 1;
            if(n % d == 0){ ++count; sum += d; if(d<n)mu[n]-=mu[d]; }
        }
        auto fc=p.factorize_cnt(n);
        CHECK(p.phi(n) == phi); CHECK(p.divisor_num(n) == count); CHECK(p.divisor_sum(n) == sum);
        CHECK(p.phi(fc)==phi); CHECK(p.divisor_num(fc)==count); CHECK(p.divisor_sum(fc)==sum);
        CHECK(p.mobius(n)==mu[n]); CHECK(p.mobius(fc)==mu[n]);
    }

    auto fc=p.factorize_cnt(UINT64_MAX);
    auto ds=pr::divisor(fc);
    CHECK(ds.size()==128 && ds.front()==1 && ds.back()==UINT64_MAX && is_sorted(all(ds)));
    for(auto d:ds)CHECK(UINT64_MAX%d==0);
    CHECK(p.phi(fc)==9208981628670443520ull);
    CHECK(p.mobius(fc)==-1); CHECK(p.divisor_num(fc)==128);
    CHECK(p.divisor_sum(fc)==(__uint128_t(1) << 64) + 12975236915480337152ull);

    constexpr array<pair<uint64_t,int>,2> large_sum_factors{{{2,62},{3,1}}};
    constexpr __uint128_t large_sum = (__uint128_t(1) << 65) - 4;
    static_assert(pr::divisor_sum(large_sum_factors)==large_sum);
    CHECK(p.divisor_sum(3ull << 62)==large_sum);
}

template<class T>
concept pollard_public_internal = requires(T& p,vector<uint64_t>& v){p.dnc(2,v);}
    || requires(T& p){p.rnd;} || requires(T& p){p.pollard(4);}
    || requires(T& p){p.f(1,1,2);} || requires(T& p){p.mul_mod(1,1,2);} || requires(T& p){p.pow_mod(1,1,2);};

void check_pollard_brent(){
    using pr=numeric_templates::_pr;
    static_assert(!pollard_public_internal<pr>);
    static_assert(default_initializable<pr> && !constructible_from<pr,uint64_t>);
    static_assert(!pr::is_prime(0) && !pr::is_prime(1) && pr::is_prime(2));
    static_assert(pr::is_prime(18446744073709551557ull) && !pr::is_prime(3825123056546413051ull));

    const vector<pair<uint64_t,vector<uint64_t>>> cases{
        {82861,{41,43,47}}, {41*41*41,{41,41,41}}, {10403,{101,103}},
        {4294967291ull*4294967291ull,{4294967291ull,4294967291ull}},
        {4294967279ull*4294967291ull,{4294967279ull,4294967291ull}},
        {UINT64_MAX,{3,5,17,257,641,65537,6700417}},
        {18446744073709551557ull,{18446744073709551557ull}}
    };
    pr p;
    for(int i = 0;i < 4;i++){
        for(const auto& [n,expected]:cases)CHECK(p.factorize(n)==expected);
    }
    CHECK((p.factorize_cnt(41*41*43)==vector<pair<uint64_t,int>>{{41,2},{43,1}}));
    CHECK(p.factorize(0).empty() && p.factorize_cnt(0).empty());
    CHECK(p.factorize(1).empty());
    CHECK(p.phi(0)==0 && p.mobius(0)==0 && p.divisor_num(0)==0 && p.divisor_sum(0)==0);
}

template<class T>
concept line_public_storage=requires(T& v){v.a;} || requires(T& v){v.b;} || requires(T& v){v.x;} || requires(T& v){v.vert;};

void check_line_same(){
    using P = pair<__int128_t,__int128_t>;
    geometry::_line<> v(P{0,0}, P{0,1}), h(P{0,0}, P{1,0});
    CHECK(!v.same(h)); CHECK(!h.same(v));
    using frac=numeric_templates::_frac<>;using wide=__int128_t;
    static_assert(!line_public_storage<geometry::_line<>>);
    static_assert(same_as<decltype(as_const(h).slope()),const frac&> && same_as<decltype(as_const(h).intercept()),const frac&>);
    static_assert(same_as<decltype(as_const(v).vertical_x()),const wide&> && same_as<decltype(as_const(h).is_vertical()),bool>);
    static_assert(same_as<decltype(h.f(frac())),frac>);
    CHECK(v.is_vertical() && v.vertical_x()==0);CHECK(!h.is_vertical() && h.slope()==0 && h.intercept()==0);
    geometry::_line<> default_line;CHECK(!default_line.is_vertical() && default_line.slope()==0 && default_line.intercept()==0);
    for(auto [p,q]:vector<pair<P,P>>{
        {{LLONG_MIN,0},{LLONG_MAX,1}},{{LLONG_MAX,1},{LLONG_MIN,0}},
        {{0,LLONG_MIN},{1,LLONG_MAX}},{{1,LLONG_MAX},{0,LLONG_MIN}},
        {{LLONG_MIN,LLONG_MIN},{LLONG_MAX,LLONG_MAX}},{{LLONG_MAX,LLONG_MAX},{LLONG_MIN,LLONG_MIN}}
    }){
        geometry::_line<> line(p,q),reverse(q,p);CHECK(!line.is_vertical() && line.same(reverse));
        CHECK(line.f(frac(p.first))==p.second && line.f(frac(q.first))==q.second);
        CHECK(line.slope()==reverse.slope() && line.intercept()==reverse.intercept());
    }
    for(long long x:{LLONG_MIN,LLONG_MAX}){
        geometry::_line<> vertical(P{x,LLONG_MIN},P{x,LLONG_MAX});CHECK(vertical.is_vertical() && vertical.vertical_x()==x);
    }
    geometry::_line<> diagonal(P{0,0},P{2,1}),vertical(P{3,0},P{3,1});
    auto intersection=diagonal.intersect(vertical);CHECK(intersection.has_value());CHECK(*intersection==make_pair(frac(3),frac(3,2)));
    intersection=vertical.intersect(diagonal);CHECK(intersection.has_value());CHECK(*intersection==make_pair(frac(3),frac(3,2)));
    wide big=wide(1)<<70;auto steep=geometry::_line<>::from_slope(frac(big+1,2),P{0,1});
    CHECK(steep.f(frac(2))==big+2);CHECK(steep.slope()==frac(big+1,2) && steep.intercept()==1);
    geometry::_line<> large(P{0,4000000000LL},P{4000000000LL,0});
    CHECK(large.f(frac(1))==3999999999LL);CHECK(large.slope()==-1 && large.intercept()==4000000000LL);
    vector<pair<P,P>> ends = {
        {{0,0},{0,1}}, {{0,3},{0,-2}}, {{1,0},{1,1}},
        {{0,0},{1,0}}, {{3,0},{-2,0}}, {{0,1},{1,1}},
        {{0,0},{1,1}}, {{2,2},{-1,-1}}, {{0,1},{1,2}}, {{0,0},{1,-1}}
    };
    auto cross = [](P a, P b, P c){
        return (b.first-a.first)*(c.second-a.second) - (b.second-a.second)*(c.first-a.first);
    };
    for(auto [a,b] : ends) for(auto [c,d] : ends){
        geometry::_line<> first(a,b), second(c,d);
        CHECK(first.same(second) == (cross(a,b,c) == 0 && cross(a,b,d) == 0));
    }
}

template<signed_integral T>
void check_line_extended_type(){
    using line=geometry::_line<T>;using frac=numeric_templates::_frac<T>;using point=pair<T,T>;using wide=__int128_t;
    using kind=typename line::relation_type;
    static_assert(same_as<decltype(&line::intersect),optional<geometry::_vec<frac>>(line::*)(const line&)const>);
    static_assert(!line_public_storage<line>);
    static_assert(same_as<decltype(declval<const line&>().slope()),const frac&>);
    static_assert(same_as<decltype(declval<const line&>().vertical_x()),const T&>);
    static_assert(same_as<decltype(declval<const line&>().f(frac())),frac>);
    using vec=geometry::_vec<T>;using real=geometry::_vec<long double>;
    static_assert(same_as<decltype(declval<const line&>().direction()),vec>);
    static_assert(same_as<decltype(declval<const line&>().project_ld(real())),real>);
    const auto slope=line::from_slope(frac(-2,3),point{1,2});
    CHECK(slope.direction()==vec(3,-2));
    CHECK(slope.project({3,5})==geometry::_vec<frac>(1,2));
    using exact=geometry::_vec<frac>;
    static_assert(same_as<typename line::point,vec> && same_as<typename line::exact,exact> && same_as<typename line::frac,frac>);
    static_assert(!is_invocable_v<decltype(&line::project),const line&,real>);
    static_assert(same_as<decltype(slope.project({1,0})),exact>);
    static_assert(same_as<decltype(slope.dist2({1,0})),frac>);
    const line diagonal_test({0,0},{2,1});
    CHECK(diagonal_test.project({1,0})==exact(frac(4,5),frac(2,5)));
    CHECK(diagonal_test.dist2({1,0})==frac(1,5));
    CHECK(diagonal_test.reflect({1,0})==exact(frac(3,5),frac(4,5)));
    CHECK(diagonal_test.side({1,0})==-1 && diagonal_test.side({1,1})==1);
    CHECK(line({0,0},{0,-1}).side({-1,0})==1);
    line zero;CHECK(zero.contains({0,0}) && !zero.contains({0,1}));
    CHECK(zero.relation(zero)==kind::coincident);
    vector<point> points;for(int px=-1;px<=1;++px)for(int py=-1;py<=1;++py)points.push_back({px,py});
    vector<pair<point,point>> ends;for(auto p:points)for(auto q:points)if(p!=q)ends.push_back({p,q});
    auto coefficients=[](point p,point q){wide a=(wide)q.second-p.second,b=(wide)p.first-q.first;return array<wide,3>{a,b,-a*p.first-b*p.second};};
    for(auto [p,q]:ends){
        const line first(p,q);auto [a,b,c]=coefficients(p,q);
        CHECK(first.contains(exact(p)) && first.contains(exact(q)));
        auto dir=first.direction();
        CHECK(dir==line(q,p).direction());
        CHECK(first.is_vertical()?dir==vec(0,1):dir.get_x()>0);
        CHECK(dir==dir.reduce() && a*dir.get_x()+b*dir.get_y()==0);
        const point at{2,3};
        auto along=first.parallel(at),normal=first.perpendicular(at);
        CHECK(along.contains(exact(at)) && normal.contains(exact(at)));
        CHECK(along.direction()==dir && normal.direction().orthogonal(dir));
        CHECK(first.intersect(normal)==first.project(exact(vec(at))));
        exact v(frac(1,2),frac(-2,3)),foot=first.project(v);
        CHECK(first.contains(foot) && first.side(foot)==0);
        CHECK(first.reflect(first.reflect(v))==v && first.reflect(v)+v==foot*2);
        CHECK(first.dist2(v)==v.dist2(foot));
        CHECK(first.project_ld(real(v)).dist(real(foot))<1e-12L);
        CHECK(fabsl(first.dist(v)-real(v).dist(real(foot)))<1e-12L);
        for(real u:{real(1.25L,-2.5L),real(p),real(0,0)}){
            auto foot=first.project_ld(u);
            CHECK(fabsl(a*foot.get_x()+b*foot.get_y()+c)<1e-12L);
            CHECK(fabsl((u-foot).dot(real(dir)))<1e-12L);
            CHECK(first.project_ld(foot).dist(foot)<1e-12L);
        }
        for(int px=-2;px<=2;++px)for(int py=-2;py<=2;++py)CHECK(first.contains(exact{T(px),T(py)})==(a*px+b*py+c==0));
        for(int px=-3;px<=3;++px)for(int py=-3;py<=3;++py){
            exact v{frac(px,2),frac(py,2)};CHECK(first.contains(v)==(a*px+b*py+2*c==0));
        }
        for(auto [r,t]:ends){
            const line second(r,t);auto [d,e,f]=coefficients(r,t);
            wide det=a*e-b*d;
            kind expected=det?kind::point:(a*f==c*d && b*f==c*e?kind::coincident:kind::parallel);
            CHECK(first.relation(second)==expected && second.relation(first)==expected);
            CHECK(first.same(second)==(expected==kind::coincident));
            auto result=first.intersect(second),reverse=second.intersect(first);
            CHECK(result.has_value()==(expected==kind::point));
            CHECK(reverse.has_value()==(expected==kind::point));
            if(expected==kind::point){
                CHECK(result==reverse && first.contains(*result) && second.contains(*result));
                wide nx=result->get_x().num(),dx=result->get_x().den(),ny=result->get_y().num(),dy=result->get_y().den();
                CHECK(a*nx*dy+b*ny*dx+c*dx*dy==0 && d*nx*dy+e*ny*dx+f*dx*dy==0);
            }
        }
    }
    T big=T(1)<<(numeric_limits<T>::digits/2);line wide_line(point{big,0},point{T(big+1),1});
    CHECK(wide_line.contains(exact{T(big+2),2}) && wide_line.intercept()==-big);
    T maximum=numeric_limits<T>::max();line vertical(point{maximum,0},point{maximum,1});
    CHECK(vertical.vertical_x()==maximum && vertical.contains(exact{maximum,1}) && !vertical.contains(exact{T(maximum-1),1}));
    line horizontal(point{0,maximum},point{1,maximum});
    CHECK(horizontal.contains(exact{1,maximum}) && !horizontal.contains(exact{1,T(maximum-1)}));
    line diagonal(point{0,0},point{2,1});pair<long long,long long> integer_point{4,2};
    CHECK(diagonal.contains(exact(integer_point)) && diagonal.contains({frac(1),frac(1,2)}));
}

void check_line_extended(){
    static_assert(same_as<geometry::_line<>,geometry::_line<__int128_t>>);
    using F=numeric_templates::_frac<>;using L=geometry::_line<F>;using P=L::point;
    static_assert(same_as<L::exact,P> && same_as<L::frac,F>);
    const L a({F(1,2),0},{1,F(3,2)}),b=L::vertical(F(3,4));
    CHECK(a.slope()==3 && a.intercept()==F(-3,2) && a.direction()==P(1,3));
    CHECK(b.vertical_x()==F(3,4) && b.same(L({F(3,4),0},{F(3,4),1})));
    CHECK(a.intersect(b)==P(F(3,4),F(3,4)) && b.intersect(a)==a.intersect(b));
    const P p(F(1,3),F(2,7));
    CHECK(a.parallel(p).contains(p) && b.parallel(p).vertical_x()==F(1,3));
    CHECK(a.intersect(a.perpendicular(p))==a.project(p));
    CHECK(a.reflect(a.reflect(p))==p && a.side(p)==1);
    CHECK(b.perpendicular(p).f(0)==F(2,7) && b.project(p)==P(F(3,4),F(2,7)));
    CHECK(a.project_ld(geometry::_vec<long double>(p)).dist(geometry::_vec<long double>(a.project(p)))<1e-12L);
    CHECK(geometry::_circle<>(0,0,1).intersect(b).size()==2);
    check_line_extended_type<int>();check_line_extended_type<long long>();check_line_extended_type<__int128_t>();
}

void check_xor_state_api(){
    const uint64_t full=numeric_limits<uint64_t>::max();
    for(int bit:{0,1,2,5,63}){
        uint64_t mask=bit==63?full:(1ull<<(bit+1))-1;
        automata::_xor_trie tree(bit);const auto& view=tree;vector<uint64_t> values;
        auto missing=view.get_state(0);
        CHECK(!missing.valid());CHECK(!missing.end());CHECK(!missing.has_child());
        CHECK(missing.count()==0);CHECK(missing.prefix_count()==0);CHECK(!missing.go(0).valid());
        missing.it_child([&](int,auto){CHECK(false);});missing.it_subtree([&](auto){CHECK(false);});
        auto verify=[&]{
            auto root=view.root();CHECK(root.id()==0);CHECK(root.valid());CHECK(root.count()==0);
            CHECK(!root.end());CHECK(root.prefix_count()==(int)values.size());CHECK(root.has_child()==!values.empty());
            vector<uint64_t> listed;vector<int> preorder,subtree;
            auto visit=[&](auto&& self,auto node,uint64_t prefix,int depth)->void{
                int expected=0;
                for(auto value:values)if(!depth || (value>>(bit+1-depth))==prefix)expected++;
                CHECK(node.valid());CHECK(node.prefix_count()==expected);
                CHECK(node.count()==(depth==bit+1?expected:0));CHECK(node.end()==(depth==bit+1&&expected>0));
                CHECK(node.has_child()==(depth<bit+1&&expected>0));preorder.push_back(node.id());
                if(depth==bit+1){
                    for(int i=0;i<expected;i++)listed.push_back(prefix);
                    CHECK(!node.go(0).valid());CHECK(!node.go(1).valid());
                }else node.it_child([&](int label,auto child){
                    CHECK(label==0||label==1);CHECK(node.go(label).id()==child.id());
                    self(self,child,(prefix<<1)|uint64_t(label),depth+1);
                });
            };
            if(!values.empty())visit(visit,root,0,0);
            root.it_subtree([&](auto node){CHECK(node.prefix_count()>0);subtree.push_back(node.id());});
            CHECK(subtree==preorder);auto sorted=values;sort(sorted.begin(),sorted.end());CHECK(listed==sorted);
            for(auto value:values){
                auto leaf=view.get_state(value),walk=root;
                for(int i=bit;i>=0;i--)walk=walk.go((value>>i)&1ull);
                CHECK(walk.id()==leaf.id());CHECK(leaf.count()==count(values.begin(),values.end(),value));
                CHECK(leaf.prefix_count()==leaf.count());CHECK(leaf.end());CHECK(!leaf.has_child());
            }
        };
        verify();
        for(auto value:vector<uint64_t>{0,1,mask,mask,mask/2}){auto leaf=tree.insert(value);values.push_back(value);CHECK(leaf.id()==view.get_state(value).id());}
        verify();auto saved=view.get_state(mask);int before=saved.count();auto copy=tree;auto copied=copy.get_state(mask);
        CHECK(tree.insert(mask).id()==saved.id());values.push_back(mask);
        CHECK(saved.count()==before+1);CHECK(copied.count()==before);verify();
        auto pending=values;
        for(auto value:pending){
            auto leaf=view.get_state(value);CHECK(tree.erase(value));values.erase(find(values.begin(),values.end(),value));
            CHECK(leaf.valid());CHECK(leaf.count()==count(values.begin(),values.end(),value));verify();
        }
        CHECK(!tree.erase(mask));CHECK(saved.valid());CHECK(!saved.end());CHECK(!saved.has_child());
        CHECK(saved.count()==0);CHECK(saved.prefix_count()==0);CHECK(tree.insert(mask).id()==saved.id());
        CHECK(saved.count()==1);tree.clear(bit);values.clear();verify();CHECK(!view.get_state(mask).valid());
    }
}

void check_xor_kth(){
    const uint64_t full=numeric_limits<uint64_t>::max();
    for(int bit:{0,1,2,5,31,63}){
        uint64_t mask=bit==63?full:(1ull<<(bit+1))-1;
        automata::_xor_trie tree(bit);const auto& view=tree;vector<uint64_t> values;
        auto verify=[&]{
            for(uint64_t input:vector<uint64_t>{0,1,7,mask,1ull<<32,1ull<<63,full}){
                vector<pair<uint64_t,uint64_t>> ordered;
                for(auto value:values)ordered.emplace_back(input^value,value);
                sort(ordered.begin(),ordered.end());
                for(int k=1;k<=(int)ordered.size();k++){
                    CHECK(view.kth(input,k)==ordered[k-1].first);
                    CHECK(view.argkth(input,k)==ordered[k-1].second);
                }
                if(!values.empty()){
                    CHECK(view.kth(input,1)==view.min(input));CHECK(view.kth(input,values.size())==view.max(input));
                    CHECK(view.argkth(input,1)==view.argmin(input));CHECK(view.argkth(input,values.size())==view.argmax(input));
                }
            }
        };
        for(auto value:vector<uint64_t>{0,mask,mask/2,mask,1,1ull<<bit}){
            tree.insert(value);values.push_back(value);verify();
        }
        for(int round=0;round<2;round++){
            auto pending=values;
            for(auto value:pending){CHECK(tree.erase(value));values.erase(find(values.begin(),values.end(),value));verify();}
            for(auto value:vector<uint64_t>{mask,0,mask,mask/2}){tree.insert(value);values.push_back(value);verify();}
        }
        mt19937_64 rng(713+bit);
        for(int round=0;round<150;round++){
            if(values.empty() || (values.size()<30 && rng()%3)){
                uint64_t value=rng()&mask;tree.insert(value);values.push_back(value);
            }else{
                int i=rng()%values.size();CHECK(tree.erase(values[i]));values.erase(values.begin()+i);
            }
            if(round%4==0)verify();
        }
        tree.clear(bit);values.clear();tree.insert(mask);values.push_back(mask);verify();
    }
}

void check_xor_all(){
    const uint64_t full=numeric_limits<uint64_t>::max();
    for(int bit:{0,1,2,5,31,63}){
        uint64_t mask=bit==63?full:(1ull<<(bit+1))-1;
        automata::_xor_trie tree(bit);vector<uint64_t> values;
        auto apply=[&](uint64_t change){tree.xor_all(change);for(auto& value:values)value^=change;};
        auto verify=[&](const automata::_xor_trie& current,const vector<uint64_t>& expected){
            CHECK(current.size()==(int)expected.size());auto root=current.root();
            CHECK(root.valid());CHECK(root.count()==0);CHECK(root.prefix_count()==(int)expected.size());
            vector<uint64_t> listed;vector<int> preorder,subtree;
            auto visit=[&](auto&& self,auto node,uint64_t prefix,int depth)->void{
                int total=0;for(auto value:expected)if(!depth || (value>>(bit+1-depth))==prefix)total++;
                CHECK(node.prefix_count()==total);CHECK(node.count()==(depth==bit+1?total:0));
                CHECK(node.end()==(depth==bit+1&&total>0));CHECK(node.has_child()==(depth<bit+1&&total>0));
                preorder.push_back(node.id());
                if(depth==bit+1){
                    for(int i=0;i<total;i++)listed.push_back(prefix);
                    CHECK(!node.go(0).valid());CHECK(!node.go(1).valid());
                    node.it_child([&](int,auto){CHECK(false);});
                }else node.it_child([&](int label,auto child){
                    auto stepped=node.go(label);CHECK(stepped.id()==child.id());CHECK(stepped.count()==child.count());
                    self(self,child,(prefix<<1)|uint64_t(label),depth+1);
                });
            };
            if(!expected.empty())visit(visit,root,0,0);
            root.it_subtree([&](auto node){CHECK(node.prefix_count()>0);subtree.push_back(node.id());});
            auto sorted=expected;sort(sorted.begin(),sorted.end());CHECK(listed==sorted);CHECK(subtree==preorder);
            for(auto value:expected){
                auto leaf=current.get_state(value),walk=root;
                for(int i=bit;i>=0;i--)walk=walk.go((value>>i)&1ull);
                CHECK(leaf.id()==walk.id());CHECK(leaf.count()==count(expected.begin(),expected.end(),value));
                CHECK(walk.count()==leaf.count());CHECK(leaf.prefix_count()==leaf.count());
            }
            for(auto probe:vector<uint64_t>{0,mask})CHECK(current.get_state(probe).count()==count(expected.begin(),expected.end(),probe));
            vector<uint64_t> limits{0,1,mask,full-1,full};if(bit<63)limits.push_back(mask+1);
            for(uint64_t input:vector<uint64_t>{0,1,mask,1ull<<63,full}){
                vector<pair<uint64_t,uint64_t>> ordered;
                for(auto value:expected)ordered.emplace_back(input^value,value);
                sort(ordered.begin(),ordered.end());
                for(int k=1;k<=(int)ordered.size();k++){
                    CHECK(current.kth(input,k)==ordered[k-1].first);CHECK(current.argkth(input,k)==ordered[k-1].second);
                }
                if(!ordered.empty()){
                    CHECK(current.min(input)==ordered.front().first);CHECK(current.max(input)==ordered.back().first);
                    CHECK(current.argmin(input)==ordered.front().second);CHECK(current.argmax(input)==ordered.back().second);
                }
                for(auto limit:limits){
                    int less=0,equal=0,greater=0;
                    for(auto value:expected){auto result=input^value;less+=result<limit;equal+=result==limit;greater+=result>limit;}
                    CHECK(current.less(input,limit)==less);CHECK(current.equal(input,limit)==equal);CHECK(current.greater(input,limit)==greater);
                }
            }
        };
        apply(mask);verify(tree,values);
        for(auto value:vector<uint64_t>{0,mask,mask/2,mask,1,1ull<<bit}){tree.insert(value);values.push_back(value);}
        auto saved=tree.get_state(values.front());auto prefix=tree.root().go((values.front()>>bit)&1ull);
        uint64_t retained=values.front();int saved_count=saved.count(),prefix_count=prefix.prefix_count();
        for(auto change:vector<uint64_t>{0,1,mask,mask/2,1ull<<bit,mask}){
            apply(change);retained^=change;
            CHECK(tree.get_state(retained).id()==saved.id());CHECK(saved.count()==saved_count);
            CHECK(tree.root().go((retained>>bit)&1ull).id()==prefix.id());CHECK(prefix.prefix_count()==prefix_count);
            verify(tree,values);
        }
        tree.insert(1);values.push_back(1);verify(tree,values);
        CHECK(tree.erase(values[1]));values.erase(values.begin()+1);verify(tree,values);
        auto copy=tree;auto snapshot=values;apply(mask);verify(tree,values);verify(copy,snapshot);
        mt19937_64 rng(1709+bit);
        for(int round=0;round<80;round++){
            int op=rng()%3;
            if(op==0)apply(rng()&mask);
            else if(values.empty() || (op==1&&values.size()<12)){
                uint64_t value=rng()&mask;tree.insert(value);values.push_back(value);
            }else{
                int i=rng()%values.size();CHECK(tree.erase(values[i]));values.erase(values.begin()+i);
            }
            if(round%4==0)verify(tree,values);
        }
        auto pending=values;
        for(auto value:pending){CHECK(tree.erase(value));values.erase(find(values.begin(),values.end(),value));}
        CHECK(!tree.erase(0));apply(mask);verify(tree,values);
        tree.insert(0);values.push_back(0);verify(tree,values);
        tree.clear(bit);values.clear();verify(tree,values);
    }
    automata::_xor_trie reset;reset.insert(0);reset.xor_all(full);reset.clear(0);reset.insert(1);
    CHECK(reset.min(0)==1);CHECK(reset.max(0)==1);CHECK(reset.root().go(1).count()==1);
}

void check_xor_thresholds(){
    check_xor_state_api();check_xor_kth();check_xor_all();
    automata::_xor_trie defaults;
    defaults.insert(2);CHECK(defaults.get_state(0).count()==0);CHECK(defaults.get_state(2).count()==1);
    const uint64_t full=numeric_limits<uint64_t>::max(),high=1ull<<63;
    vector<uint64_t> default_values={2,0,1,high,high|5,full,full};
    for(size_t i=1;i<default_values.size();++i)defaults.insert(default_values[i]);
    CHECK(defaults.get_state(full).count()==2);CHECK(defaults.get_state(high).count()==1);CHECK(defaults.get_state(0).count()==1);
    const auto& default_view=defaults;
    for(uint64_t input:{0ull,1ull,2ull,1ull<<63,~0ull}){
        uint64_t best_min=full,best_max=0;
        for(auto value:default_values){best_min=min(best_min,input^value);best_max=max(best_max,input^value);}
        CHECK(default_view.min(input)==best_min);CHECK(default_view.max(input)==best_max);
        CHECK((input^default_view.argmin(input))==best_min);CHECK((input^default_view.argmax(input))==best_max);
    }
    for(auto value:default_values)CHECK(defaults.erase(value));
    CHECK(defaults.size()==0);
    automata::_xor_trie small(2); small.insert(7);
    CHECK(small.equal(8,7)==0 && small.equal(8,15)==1);
    CHECK(small.less(0,8) == 1); CHECK(small.greater(0,7) == 0); CHECK(small.equal(0,7) == 1);
    const uint64_t top = numeric_limits<uint64_t>::max();
    for(int bit : {0,1,2,5,63}){
        uint64_t mask = bit == 63 ? top : ((1ull << (bit + 1)) - 1);
        automata::_xor_trie trie(bit);
        vector<uint64_t> values = {0,1,mask,mask,mask/2};
        for(auto value : values) trie.insert(value);
        const auto& view=trie;
        vector<uint64_t> limits = {0,1,2,7,8,mask,top-1,top};
        if(bit < 63) limits.push_back(mask+1);
        for(uint64_t input : {0ull,1ull,7ull,8ull,1ull<<32,1ull<<63,~0ull}){
            for(uint64_t limit : limits){
                int less = 0, equal = 0, greater = 0;
                for(auto value : values){
                    auto actual = input ^ value;
                    less += actual < limit; equal += actual == limit; greater += actual > limit;
                }
                CHECK(view.less(input,limit) == less);
                CHECK(view.equal(input,limit) == equal);
                CHECK(view.greater(input,limit) == greater);
            }
        }
        for(auto value : values) CHECK(trie.erase(value));
        CHECK(view.less(top,top) == 0); CHECK(view.equal(top,top) == 0); CHECK(view.greater(top,0) == 0);
    }
}

using Edge = pair<int,int>;
int components(int count, const vector<Edge>& edges, int omit_edge = -1, int omit_vertex = -1){
    vector<vector<int>> adj(count);
    for(int i = 0; i < (int)edges.size(); ++i){
        auto [a,b] = edges[i];
        if(i == omit_edge || a == omit_vertex || b == omit_vertex) continue;
        adj[a].push_back(b); adj[b].push_back(a);
    }
    vector<bool> seen(count); int result = 0;
    for(int root = 0; root < count; ++root){
        if(root == omit_vertex || seen[root]) continue;
        ++result; vector<int> stack{root}; seen[root] = true;
        while(!stack.empty()){
            int cur = stack.back(); stack.pop_back();
            for(int next : adj[cur]) if(!seen[next]){ seen[next] = true; stack.push_back(next); }
        }
    }
    return result;
}
Edge canonical(int a, int b){ return {min(a,b), max(a,b)}; }

void check_bcc_parallel(){
    for(bool base : {false,true}){
        graphs::_bcc parallel(base+1, base); parallel.add(base,base+1); parallel.add(base,base+1); parallel.build();
        auto block_size = [&](int cid){
            int count = 0;
            parallel.it_block_edge(cid,[&](int){++count;});
            return count;
        };
        parallel.it_bridge_id([](int){CHECK(false);}); parallel.it_point([](int){CHECK(false);});
        CHECK(parallel.block_count() == 1); CHECK(block_size(0) == 2);
        parallel.add(base+1,base); parallel.build(); parallel.it_bridge_id([](int){CHECK(false);});
        CHECK(parallel.block_count() == 1); CHECK(block_size(0) == 3);
        graphs::_bcc joined(base+4, base);
        vector<Edge> fixture = {{0,1},{0,1},{1,2},{2,3},{3,1},{3,4}};
        for(auto [a,b] : fixture) joined.add(a+base,b+base);
        joined.build();
        vector<vector<Edge>> actual;
        for(int cid = 0; cid < joined.block_count(); ++cid){
            vector<Edge> normalized;
            joined.it_block_edge(cid,[&](int id){
                auto [a,b] = joined.get_edge(id);
                normalized.push_back(canonical(a-base,b-base));
            });
            sort(normalized.begin(),normalized.end()); actual.push_back(normalized);
        }
        vector<vector<Edge>> expected = {{{0,1},{0,1}},{{1,2},{1,3},{2,3}},{{3,4}}};
        sort(actual.begin(),actual.end()); sort(expected.begin(),expected.end()); CHECK(actual == expected);
        mt19937 rng(643);
        for(int round = 0; round < 140; ++round){
            int count = 2 + rng()%6; vector<Edge> edges;
            graphs::_bcc graph(count-1+base, base);
            for(int i = 0, len = rng()%16; i < len; ++i){
                int a = rng()%count, b = rng()%count; if(a == b) continue;
                edges.push_back({a,b}); graph.add(a+base,b+base);
            }
            graph.build();
            int before = components(count,edges);
            vector<Edge> want_bridges, got_bridges;
            for(int i = 0; i < (int)edges.size(); ++i) if(components(count,edges,i) > before)
                want_bridges.push_back(canonical(edges[i].first,edges[i].second));
            graph.it_bridge_id([&](int id){
                auto [a,b] = graph.get_edge(id);
                got_bridges.push_back(canonical(a-base,b-base));
            });
            sort(want_bridges.begin(),want_bridges.end()); sort(got_bridges.begin(),got_bridges.end());
            CHECK(got_bridges == want_bridges);
            vector<int> want_points, got_points;
            for(int v = 0; v < count; ++v) if(components(count,edges,-1,v) > before) want_points.push_back(v);
            graph.it_point([&](int v){got_points.push_back(v-base);});
            sort(got_points.begin(),got_points.end()); CHECK(got_points == want_points);
            vector<Edge> all_edges, normalized_edges;
            for(auto [a,b] : edges) normalized_edges.push_back(canonical(a,b));
            for(int cid = 0; cid < graph.block_count(); ++cid) graph.it_block_edge(cid,[&](int id){
                auto [a,b] = graph.get_edge(id);
                all_edges.push_back(canonical(a-base,b-base));
            });
            sort(all_edges.begin(),all_edges.end()); sort(normalized_edges.begin(),normalized_edges.end());
            CHECK(all_edges == normalized_edges);
        }
    }
}

class reverse_alphabet {
public:
    static constexpr int size=26;
    static int encode(unsigned char c){return 25-(c-'a');}
    static unsigned char decode(int i){return 'z'-i;}
};
class folded_alphabet : public automata::alphabet::lowercase {
public:
    static int encode(unsigned char c){
        if('A'<=c&&c<='Z')c=c-'A'+'a';
        return automata::alphabet::lowercase::encode(c);
    }
};
class span_only_alphabet {
public:
    static constexpr int size=3;
    static int encode(unsigned char)=delete;
};
template<class A>
vector<int> encoded(const string& s){
    vector<int> result;for(unsigned char c:s)result.push_back(A::encode(c));return result;
}
template<class A,class Trie=automata::_trie<A>>
void check_alphabet_trie(){
    vector<int> seen(256,0);
    for(int i=0;i<A::size;i++){
        unsigned char c=A::decode(i);CHECK(!seen[c]);seen[c]=1;CHECK(A::encode(c)==i);
    }
    Trie tree;
    CHECK(!tree.root().parent().valid() && !tree.root().parent().parent().valid());
    if constexpr(A::size==256){
        auto sample=string_view("a\0b",3);
        auto leaf=tree.insert(sample);
        CHECK(leaf.parent().id()==tree.get_state(sample.substr(0,2)).id());
        CHECK(tree.rank(sample)==0 && tree.erase(sample) && !tree.erase(sample));
        CHECK(!tree.size() && leaf.valid() && !leaf.end() && !leaf.parent().prefix_count());
        tree.clear();
    }
    vector<string> words{"",""};
    for(int i=0;i<A::size;i++)words.push_back(string(1,char(A::decode(i))));
    mt19937 rng(431+A::size);
    for(int i=0;i<35;i++){
        string s;for(int j=0,len=rng()%5;j<len;j++)s+=char(A::decode(rng()%A::size));words.push_back(s);
    }
    multiset<vector<int>> expected;
    for(const string& s:words){
        auto word=encoded<A>(s);int state=tree.insert(s).id();
        CHECK(tree.get_state(s).id()==state);CHECK(tree.get_state(span<const int>(word)).id()==state);
        expected.insert(word);
    }
    auto verify=[&]{
        const auto& view=tree;
        auto root=view.root();
        CHECK(root.id()==0 && root.prefix_count()==(int)expected.size());
        CHECK(root.id()==view.get_state(span<const int>{}).id());
        CHECK(tree.size()==(int)expected.size());int k=1;
        for(const auto& word:expected){CHECK(tree.kth(k)==word);k++;}
        vector<vector<int>> listed;vector<int> path;
        auto visit=[&](auto&& self,auto state)->void{
            CHECK(state.restore()==path);
            for(int i=0;i<state.count();i++)listed.push_back(path);
            state.it_child([&](int label,auto child){
                CHECK(child.parent().id()==state.id());
                path.push_back(label);self(self,child);path.pop_back();
            });
        };
        visit(visit,root);CHECK(listed==vector<vector<int>>(expected.begin(),expected.end()));
        set<vector<int>> prefixes;
        for(const auto& word:expected)for(int len=0;len<=(int)word.size();len++)prefixes.emplace(word.begin(),word.begin()+len);
        vector<int> wanted,visited;int total=0;
        for(const auto& prefix:prefixes)wanted.push_back(view.get_state(span<const int>(prefix)).id());
        view.get_state("").it_subtree([&](auto state){
            CHECK(state.prefix_count()>0);visited.push_back(state.id());total+=state.count();
        });
        CHECK(visited==wanted);CHECK(total==(int)expected.size());
        for(const string& s:words){
            auto word=encoded<A>(s);
            CHECK(tree.get_state(s).count()==(int)expected.count(word));CHECK(tree.get_state(span<const int>(word)).count()==tree.get_state(s).count());
            CHECK(tree.rank(s)==distance(expected.begin(),expected.lower_bound(word)));
            CHECK(tree.rank(span<const int>(word))==tree.rank(s));
            int prefixes=0;for(const auto& candidate:expected)if(candidate.size()>=word.size()&&equal(word.begin(),word.end(),candidate.begin()))prefixes++;
            CHECK(tree.get_state(s).prefix_count()==prefixes);CHECK(tree.get_state(span<const int>(word)).prefix_count()==prefixes);
            auto state=view.get_state(span<const int>());for(unsigned char c:s)state=state.go(c);
            CHECK(view.get_state(s).id()==state.id());CHECK(view.get_state(span<const int>(word)).id()==state.id());
            CHECK(state.count()==tree.get_state(s).count());CHECK(state.prefix_count()==prefixes);
        }
    };
    verify();
    for(int i=0;i<(int)words.size();i+=3){
        auto word=encoded<A>(words[i]);auto it=expected.find(word);CHECK(it!=expected.end());
        CHECK(tree.erase(words[i]));expected.erase(it);
    }
    verify();
    string missing(8,char(A::decode(0)));CHECK(!tree.erase(missing));
    CHECK(tree.get_state(missing).restore().empty());
    auto raw=encoded<A>(missing);
    CHECK(tree.get_state(missing).id()==-1);CHECK(tree.get_state(span<const int>(raw)).id()==-1);
    auto state=tree.insert(span<const int>(raw));CHECK(state.count()==1);
    CHECK(tree.get_state(missing).id()==state.id());CHECK(tree.get_state(span<const int>(raw)).id()==state.id());
    string prefix=missing.substr(0,7);auto prefix_state=tree.get_state(prefix);
    CHECK(prefix_state.id()==tree.get_state(prefix.substr(0,6)).go(A::decode(0)).id());
    CHECK(prefix_state.count()==0);CHECK(prefix_state.prefix_count()==1);
    CHECK(tree.erase(span<const int>(raw)));CHECK(tree.get_state(missing).count()==0);
    CHECK(tree.get_state(missing).id()==state.id());CHECK(state.count()==0);CHECK(state.prefix_count()==0);
    CHECK(state.restore()==raw);
    CHECK(tree.insert(missing).id()==state.id());CHECK(tree.erase(missing));
    tree.insert(string(2048,char(A::decode(0))));
    CHECK(tree.get_state(missing).id()==state.id());CHECK(tree.get_state(prefix).id()==prefix_state.id());
    CHECK(state.count()==0);CHECK(state.prefix_count()==1);
    tree.clear();CHECK(tree.size()==0);CHECK(tree.root().valid() && tree.root().prefix_count()==0);
    CHECK(tree.get_state(missing).id()==-1);CHECK(tree.get_state(string()).id()==0);
    CHECK(tree.get_state(span<const int>()).id()==0);CHECK(tree.insert(string()).id()==0);
    CHECK(tree.insert(span<const int>()).id()==0);CHECK(tree.get_state("").count()==2);
}

void check_trie_state_handles(){
    automata::_trie<> tree;const auto& view=tree;
    auto root=view.root();CHECK(root.id()==0);CHECK(root.count()==0);CHECK(root.prefix_count()==0);
    CHECK(root.valid());CHECK(!root.end());CHECK(!root.has_child());
    auto ab=tree.insert("ab");auto a=root.go('a');
    CHECK(a.go('b').id()==ab.id());CHECK(ab.count()==1);CHECK(ab.prefix_count()==1);
    CHECK(a.valid());CHECK(!a.end());CHECK(a.has_child());
    CHECK(ab.valid());CHECK(ab.end());CHECK(!ab.has_child());
    CHECK(tree.insert("ab").id()==ab.id());CHECK(ab.end());CHECK(!ab.has_child());
    auto abc=tree.insert("abc");tree.insert("ad");
    CHECK(ab.count()==2);CHECK(ab.prefix_count()==3);CHECK(a.prefix_count()==4);
    CHECK(ab.end());CHECK(ab.has_child());
    vector<pair<int,int>> children;
    ab.it_child([&](int label,auto child){CHECK(child.count()==1);children.emplace_back(label,child.id());});
    CHECK((children==vector<pair<int,int>>{{2,abc.id()}}));
    vector<int> visited;
    ab.it_subtree([&](auto node){CHECK(node.prefix_count()>0);visited.push_back(node.id());});
    CHECK((visited==vector<int>{ab.id(),abc.id()}));
    CHECK(tree.rank("ab")==0);CHECK(tree.rank("ac")==3);
    CHECK(tree.erase("ab"));CHECK(tree.erase("ab"));CHECK(ab.count()==0);CHECK(ab.prefix_count()==1);
    CHECK(ab.valid());CHECK(!ab.end());CHECK(ab.has_child());
    CHECK(tree.erase("abc"));CHECK(ab.prefix_count()==0);children.clear();visited.clear();
    CHECK(ab.valid());CHECK(!ab.end());CHECK(!ab.has_child());
    ab.it_child([&](int label,auto child){children.emplace_back(label,child.id());});
    ab.it_subtree([&](auto node){visited.push_back(node.id());});CHECK(children.empty());CHECK(visited.empty());
    CHECK(tree.insert("ab").id()==ab.id());tree.insert(string(4096,'z'));CHECK(ab.count()==1);
    auto saved=ab;auto other=tree;auto copied=other.get_state("ab");tree.insert("ab");
    CHECK(saved.count()==2);CHECK(copied.count()==1);CHECK(copied.id()==ab.id());
    auto missing=view.get_state("missing");CHECK(missing.id()==-1);CHECK(missing.count()==0);CHECK(missing.prefix_count()==0);
    CHECK(!missing.valid());CHECK(!missing.end());CHECK(!missing.has_child());CHECK(!missing.go('a').valid());
    CHECK(missing.go('a').id()==-1);missing.it_child([&](int,auto){CHECK(false);});
    missing.it_subtree([&](auto){CHECK(false);});
    tree.clear();auto fresh=view.get_state("");CHECK(fresh.id()==0);CHECK(fresh.prefix_count()==0);
    CHECK(fresh.valid());CHECK(!fresh.end());CHECK(!fresh.has_child());
    fresh.it_subtree([&](auto){CHECK(false);});CHECK(tree.insert("").id()==0);CHECK(fresh.count()==1);
    CHECK(fresh.valid());CHECK(fresh.end());CHECK(!fresh.has_child());
}

void check_trie_children(){
    automata::_trie<> tree;
    auto ab=tree.insert("ab"),ac=tree.insert("ac"),b=tree.insert("b");tree.insert("");
    const auto& view=tree;vector<pair<int,int>> children;
    auto collect=[&](int label,auto child){children.emplace_back(label,child.id());};
    view.get_state("").it_child(collect);
    CHECK((children==vector<pair<int,int>>{{0,view.get_state("a").id()},{1,b.id()}}));
    CHECK(tree.erase("ab"));children.clear();view.get_state("a").it_child(collect);
    CHECK((children==vector<pair<int,int>>{{2,ac.id()}}));
    vector<int> live;
    view.get_state("a").it_child([&](int label,auto){live.push_back(label);});
    CHECK(live==vector<int>{2});
    children.clear();ab.it_child(collect);view.get_state("missing").it_child(collect);
    CHECK(children.empty());
    tree.clear();view.get_state("").it_child(collect);CHECK(children.empty());
    auto fresh=tree.insert("z");view.get_state("").it_child(collect);
    CHECK((children==vector<pair<int,int>>{{25,fresh.id()}}));
}

void check_trie_subtree(){
    automata::_trie<> tree;const auto& view=tree;vector<int> visited;
    auto collect=[&](auto state){visited.push_back(state.id());};
    view.get_state("").it_subtree(collect);CHECK(visited.empty());
    auto abc=tree.insert("abc"),ab=tree.insert("ab"),a=tree.get_state("a");
    CHECK(tree.insert("ab").id()==ab.id());
    auto ac=tree.insert("ac"),z=tree.insert("z");tree.insert("");
    view.get_state("").it_subtree(collect);CHECK((visited==vector<int>{0,a.id(),ab.id(),abc.id(),ac.id(),z.id()}));
    CHECK(tree.erase("ac"));visited.clear();view.get_state("").it_subtree(collect);
    CHECK((visited==vector<int>{0,a.id(),ab.id(),abc.id(),z.id()}));
    visited.clear();a.it_subtree(collect);CHECK((visited==vector<int>{a.id(),ab.id(),abc.id()}));
    visited.clear();abc.it_subtree(collect);CHECK(visited==vector<int>{abc.id()});
    visited.clear();ac.it_subtree(collect);view.get_state("missing").it_subtree(collect);
    CHECK(visited.empty());
    CHECK(tree.erase("abc"));a.it_subtree(collect);CHECK((visited==vector<int>{a.id(),ab.id()}));
    CHECK(tree.erase("ab"));visited.clear();a.it_subtree(collect);
    CHECK((visited==vector<int>{a.id(),ab.id()}));CHECK(ab.count()==1);
    CHECK(tree.erase("ab"));visited.clear();a.it_subtree(collect);CHECK(visited.empty());
    CHECK(tree.insert("abc").id()==abc.id());a.it_subtree(collect);CHECK((visited==vector<int>{a.id(),ab.id(),abc.id()}));
    tree.clear();visited.clear();view.get_state("").it_subtree(collect);CHECK(visited.empty());
    tree.insert("");tree.insert("");view.get_state("").it_subtree(collect);CHECK(visited==vector<int>{0});
    CHECK(view.get_state("").count()==2);
    tree.clear();auto fresh=tree.insert("b");visited.clear();view.get_state("").it_subtree(collect);
    CHECK((visited==vector<int>{0,fresh.id()}));
}

template<class AC>
void check_ac_state_api(){
    AC ac;ac.build();const auto& view=ac;
    auto scan=[&](const auto& current,const string& text){
        auto state=current.root();for(unsigned char c:text)state=state.go(c);return state;
    };
    auto empty=view.root();CHECK(empty.id()==0);CHECK(empty.terminal_count()==0);CHECK(empty.match_count()==0);
    CHECK(view.get_state("").id()==empty.id());
    CHECK(empty.go('x').id()==0);CHECK(empty.max_match_len()==0);
    empty.it_match_lens([&](int){CHECK(false);});
    vector<typename AC::state> terminals;
    for(const string& pattern:vector<string>{"he","he","she","e","hers"})terminals.push_back(ac.insert(pattern));
    ac.build();auto he=scan(view,"he"),she=scan(view,"she");
    CHECK(view.get_state("xxhe").id()==he.id());
    CHECK(empty.fail().id()==0 && empty.depth()==0);
    CHECK(she.depth()==3 && she.fail().id()==he.id() && he.fail().id()==terminals[3].id());
    vector<int> order,back;vector<bool> seen(ac.size());
    view.it_order([&](auto st){
        CHECK(!seen[st.id()]);CHECK(!st.id()||seen[st.fail().id()]);
        CHECK(st.depth()==view.depth()[st.id()]);
        if(!order.empty())CHECK(view.depth()[order.back()]<=st.depth());
        seen[st.id()]=true;order.push_back(st.id());
    });
    view.it_order([&](auto st){back.push_back(st.id());},true);
    reverse(all(back));CHECK(order==back && (int)order.size()==ac.size());
    string_view part=string_view("xshe!").substr(1,3);
    CHECK(view.count(part)==4 && view.get_state(part).id()==she.id());
    CHECK(view.count_each(part)[he.id()]==1);
    CHECK(view.get_state("xx").id()==empty.id());
    CHECK(terminals[0].id()==terminals[1].id());CHECK(terminals[0].id()==he.id());CHECK(terminals[2].id()==she.id());
    CHECK(he.terminal_count()==2);CHECK(he.match_count()==3);
    CHECK(she.terminal_count()==1);CHECK(she.match_count()==4);CHECK(she.max_match_len()==3);
    vector<int> lengths;she.it_match_lens([&](int len){lengths.push_back(len);});CHECK((lengths==vector<int>{3,2,1}));
    vector<int> matched;vector<long long> multiplicities;
    she.it_match([&](auto hit){matched.push_back(hit.id());multiplicities.push_back(hit.terminal_count());});
    CHECK((matched==vector<int>{terminals[2].id(),terminals[0].id(),terminals[3].id()}));
    CHECK((multiplicities==vector<long long>{1,2,1}));
    vector<vector<int>> pattern_ids(ac.size());for(int i=0;i<(int)terminals.size();i++)pattern_ids[terminals[i].id()].push_back(i);
    vector<int> ids;she.it_match([&](auto hit){for(int id:pattern_ids[hit.id()])ids.push_back(id);});
    CHECK((ids==vector<int>{2,0,1,3}));
    for(int k:{-1,0,1,2,5}){
        lengths.clear();she.it_match_lens(k,[&](int len){lengths.push_back(len);});
        vector<int> expected{3,2,1};expected.resize(min(3,max(0,k)));CHECK(lengths==expected);
        matched.clear();she.it_match(k,[&](auto hit){matched.push_back(hit.id());});
        vector<int> wanted{terminals[2].id(),terminals[0].id(),terminals[3].id()};wanted.resize(min(3,max(0,k)));CHECK(matched==wanted);
    }
    auto her=she.go('r');CHECK(her.terminal_count()==0);CHECK(her.match_count()==0);
    her.it_match([&](auto){CHECK(false);});
    CHECK(her.go('s').id()==scan(view,"hers").id());
    CHECK(she.go('x').id()==0);
    auto chunk=view.root();long long total=0;
    for(const string& part:vector<string>{"us","h","ershe"})for(unsigned char c:part){chunk=chunk.go(c);total+=chunk.match_count();}
    CHECK(total==view.count("ushershe"));CHECK(chunk.id()==scan(view,"ushershe").id());
    CHECK(view.get_state("ushershe").id()==chunk.id());
    long long bulk_total=0;view.it_state("ushershe",[&](auto state){bulk_total+=state.match_count();});CHECK(bulk_total==total);
    int saved_id=he.id();auto copy=ac;auto copied=scan(copy,"he");
    CHECK(ac.insert("he").id()==terminals[0].id());auto long_pattern=ac.insert(string(1024,'x'));ac.build();
    CHECK(long_pattern.terminal_count()==1);CHECK(terminals[0].terminal_count()==3);
    CHECK(he.id()==saved_id);CHECK(he.terminal_count()==3);CHECK(he.match_count()==4);
    CHECK(copied.terminal_count()==2);CHECK(copied.match_count()==3);
    multiplicities.clear();scan(copy,"she").it_match([&](auto hit){multiplicities.push_back(hit.terminal_count());});
    CHECK((multiplicities==vector<long long>{1,2,1}));
    ac.build();CHECK(he.match_count()==4);CHECK(she.match_count()==5);
    ac.clear();CHECK(ac.insert("").id()==0);CHECK(ac.insert("").id()==0);ac.build();
    auto root=view.root();CHECK(root.id()==0);CHECK(root.terminal_count()==2);CHECK(root.match_count()==2);
    lengths.clear();root.it_match_lens([&](int len){lengths.push_back(len);});CHECK(lengths==vector<int>{0});
    matched.clear();root.it_match([&](auto hit){CHECK(hit.terminal_count()==2);matched.push_back(hit.id());});CHECK(matched==vector<int>{0});
    total=0;auto state=root;for(unsigned char c:string("xyz")){state=state.go(c);total+=state.match_count();}
    CHECK(total==view.count("xyz"));CHECK(view.count("")==0);
}

template<class AC>
void check_ac_count_each(){
    AC ac;const auto& view=ac;
    vector<string> patterns{"ababa","baba","aba","ba","a","aba","x"};
    vector<typename AC::state> terminals;
    for(const auto& pattern:patterns)terminals.push_back(ac.insert(pattern));
    ac.build();string text="abababaxababa";
    vector<long long> wanted{3,3,5,5,7,5,1};
    auto verify=[&]{
        auto counts=view.count_each(text);CHECK(counts.size()==size_t(view.size()));CHECK(counts[0]==(long long)text.size());
        long long total=0;
        for(int i=0;i<(int)terminals.size();i++){CHECK(counts[terminals[i].id()]==wanted[i]);total+=counts[terminals[i].id()];}
        CHECK(total==view.count(text));CHECK(view.count_each(text)==counts);
        auto empty=view.count_each(string());CHECK(empty==vector<long long>(view.size(),0));
        auto missing=view.count_each(string("zzzz"));CHECK(missing[0]==4);
        for(auto terminal:terminals)CHECK(missing[terminal.id()]==0);
        CHECK(view.count_each(text)==counts);
    };
    verify();ac.build();verify();CHECK(terminals[2].id()==terminals[5].id());
    auto copy=ac;CHECK(copy.count_each(text)==view.count_each(text));
    auto extra=ac.insert("bab");auto long_pattern=ac.insert(string(1024,'z'));
    terminals.push_back(extra);wanted.push_back(3);terminals.push_back(long_pattern);wanted.push_back(0);ac.build();verify();
    auto counts=view.count_each(text);CHECK(counts[extra.id()]==3);CHECK(counts[long_pattern.id()]==0);
    ac.build();CHECK(view.count_each(text)==counts);
    ac.clear();auto first=ac.insert(""),second=ac.insert(""),letter=ac.insert("a");ac.build();
    counts=view.count_each(string("aba"));CHECK(first.id()==second.id());CHECK(counts[first.id()]==3);CHECK(counts[letter.id()]==2);
    CHECK(counts[first.id()]+counts[second.id()]+counts[letter.id()]==view.count("aba"));
    CHECK(view.count_each(string())==vector<long long>(view.size(),0));
    ac.clear();ac.build();counts=view.count_each(string("abc"));CHECK(counts==vector<long long>{3});CHECK(view.count("abc")==0);
}

template<class A>
void check_alphabet_ac(){
    automata::_ac<A> dense,dense_span;
    automata::_sparse_ac<int> sparse,sparse_span;
    vector<string> patterns;string text;
    for(int i=0;i<A::size;i++){
        string s(1,char(A::decode(i)));patterns.push_back(s);text+=s;
    }
    mt19937 rng(704+A::size);
    for(int i=0;i<20;i++){
        string s;for(int j=0,len=1+rng()%4;j<len;j++)s+=char(A::decode(rng()%A::size));patterns.push_back(s);
    }
    patterns.push_back(patterns[0]);
    for(int i=0;i<100;i++)text+=char(A::decode(rng()%A::size));
    auto insert=[&](const string& s){
        auto codes=encoded<A>(s);auto d=dense.insert(s);auto p=sparse.insert(s);
        auto raw_codes=encoded<automata::alphabet::bytes>(s);
        CHECK(dense_span.insert(span<const int>(codes)).id()==d.id());CHECK(sparse_span.insert(span<const int>(raw_codes)).id()==p.id());
    };
    for(const string& s:patterns)insert(s);
    auto verify=[&]{
        dense.build();sparse.build();dense_span.build();sparse_span.build();
        long long expected=0;for(const string& s:patterns)for(size_t i=0;i+s.size()<=text.size();i++)expected+=text.compare(i,s.size(),s)==0;
        auto codes=encoded<A>(text);
        CHECK(dense.count(text)==expected);CHECK(sparse.count(text)==expected);
        auto raw_codes=encoded<automata::alphabet::bytes>(text);
        CHECK(dense.count(span<const int>(codes))==expected);CHECK(sparse.count(span<const int>(raw_codes))==expected);
        CHECK(dense_span.count(text)==expected);CHECK(sparse_span.count(text)==expected);
        vector<int> states,other;
        dense.it_state(text,[&](auto s){states.push_back(s.id());});dense.it_state(span<const int>(codes),[&](auto s){other.push_back(s.id());});CHECK(states==other);
        CHECK(dense.get_state(span<const int>(codes)).id()==states.back());
        CHECK(dense.get_state(span<const int>{}).id()==dense.root().id());
        int sparse_last=sparse.root().id();
        sparse.it_state(text,[&](auto s){sparse_last=s.id();});
        CHECK(sparse.get_state(span<const int>(raw_codes)).id()==sparse_last);
        CHECK(sparse.get_state(span<const int>{}).id()==sparse.root().id());
        auto cur=dense.root();
        for(int i=0;i<(int)text.size();i++){
            cur=cur.go(text[i]);CHECK(cur.id()==states[i]);
            set<int,greater<int>> lengths;
            for(const string& s:patterns)if(s.size()<=size_t(i+1)&&text.compare(i+1-s.size(),s.size(),s)==0)lengths.insert(s.size());
            vector<int> actual;cur.it_match_lens([&](int len){actual.push_back(len);});
            CHECK(actual==vector<int>(lengths.begin(),lengths.end()));CHECK(cur.max_match_len()==*lengths.begin());
        }
        auto verify_states=[&](const auto& current,const auto& encode){
            auto codes=encode(text);
            auto counts=current.count_each(text);CHECK(counts==current.count_each(span<const int>(codes)));
            CHECK(counts.size()==size_t(current.size()));CHECK(counts[0]==(long long)text.size());
            long long sum=0;
            for(const auto& pattern:patterns){
                long long wanted=0;for(size_t i=0;i+pattern.size()<=text.size();i++)wanted+=text.compare(i,pattern.size(),pattern)==0;
                auto terminal=current.root();for(unsigned char c:pattern)terminal=terminal.go(c);
                CHECK(counts[terminal.id()]==wanted);sum+=counts[terminal.id()];
            }
            CHECK(sum==current.count(text));
            auto state=current.root();long long total=0;
            for(int i=0;i<(int)codes.size();i++){
                state=state.go((unsigned char)text[i]);int matched=0,terminal=0;set<int,greater<int>> lengths;map<int,int,greater<int>> ending;
                for(const auto& pattern:patterns)if(pattern.size()<=size_t(i+1)&&text.compare(i+1-pattern.size(),pattern.size(),pattern)==0){
                    matched++;lengths.insert(pattern.size());if((int)pattern.size()==current.depth()[state.id()])terminal++;
                    auto end=current.root();for(unsigned char c:pattern)end=end.go(c);ending[pattern.size()]=end.id();
                }
                CHECK(state.match_count()==matched);CHECK(state.terminal_count()==terminal);total+=state.match_count();
                vector<int> actual;state.it_match_lens([&](int len){actual.push_back(len);});
                CHECK(actual==vector<int>(lengths.begin(),lengths.end()));CHECK(state.max_match_len()==*lengths.begin());
                vector<int> expected_ids,matched_ids;long long multiplicity=0;
                for(auto [length,id]:ending)expected_ids.push_back(id);
                state.it_match([&](auto hit){CHECK(hit.terminal_count()>0);matched_ids.push_back(hit.id());multiplicity+=hit.terminal_count();});
                CHECK(matched_ids==expected_ids);CHECK(multiplicity==matched);
            }
            CHECK(total==current.count(text));
        };
        verify_states(dense,encoded<A>);verify_states(sparse,encoded<automata::alphabet::bytes>);
        verify_states(dense_span,encoded<A>);verify_states(sparse_span,encoded<automata::alphabet::bytes>);
    };
    verify();verify();patterns.push_back(text.substr(0,3));insert(patterns.back());verify();
    dense.clear();sparse.clear();dense.build();sparse.build();CHECK(dense.count(text)==0);CHECK(sparse.count(text)==0);
}

void check_sparse_trie(){
    check_alphabet_trie<automata::alphabet::bytes,automata::_sparse_trie<int>>();
    using word=vector<long long>;
    const long long low=LLONG_MIN,high=LLONG_MAX;
    automata::_sparse_trie<> tree;
    multiset<word> model;
    set<word> probes{{},{42},{low},{high},{low,high},{high,low},{-1,0},{1ll<<40}};
    auto insert=[&](const word& value){
        int previous=tree.get_state(span<const long long>(value)).id();
        auto terminal=tree.insert(span<const long long>(value));
        if(previous!=-1)CHECK(terminal.id()==previous);
        CHECK(terminal.end());model.insert(value);probes.insert(value);
    };
    auto verify=[&](const auto& current,const multiset<word>& values){
        CHECK(current.size()==(int)values.size());
        CHECK(current.kth(0).empty());CHECK(current.kth(values.size()+1).empty());
        int k=1;for(const auto& value:values)CHECK(current.kth(k++)==value);
        set<word> live_prefixes;
        for(const auto& value:values)for(size_t len=0;len<=value.size();len++)live_prefixes.emplace(value.begin(),value.begin()+len);
        set<word> queries=probes;queries.insert(live_prefixes.begin(),live_prefixes.end());
        for(const auto& value:queries){
            auto state=current.get_state(span<const long long>(value));
            CHECK(state.restore()==(state.valid()?value:word{}));
            int prefix_count=0;set<long long> children;
            for(const auto& candidate:values)if(candidate.size()>=value.size()&&equal(value.begin(),value.end(),candidate.begin())){
                prefix_count++;if(candidate.size()>value.size())children.insert(candidate[value.size()]);
            }
            CHECK(state.count()==(int)values.count(value));CHECK(state.prefix_count()==prefix_count);
            CHECK(state.end()==(values.count(value)>0));CHECK(state.has_child()==!children.empty());
            CHECK(current.rank(span<const long long>(value))==distance(values.begin(),values.lower_bound(value)));
            vector<long long> labels;
            state.it_child([&](long long label,auto child){
                labels.push_back(label);CHECK(child.valid());CHECK(child.prefix_count()>0);
                CHECK(child.id()==state.go(label).id());
            });
            CHECK(labels==vector<long long>(children.begin(),children.end()));
        }
        vector<int> wanted,visited;
        for(const auto& prefix:live_prefixes)wanted.push_back(current.get_state(span<const long long>(prefix)).id());
        auto root=current.get_state(span<const long long>());CHECK(root.valid());CHECK(root.id()==0);
        root.it_subtree([&](auto state){visited.push_back(state.id());});CHECK(visited==wanted);
        auto missing=root.go(42);CHECK(!missing.valid());CHECK(missing.id()==-1);
        CHECK(missing.count()==0);CHECK(missing.prefix_count()==0);CHECK(!missing.go(low).valid());
        missing.it_child([&](long long,auto){CHECK(false);});missing.it_subtree([&](auto){CHECK(false);});
    };
    verify(tree,model);
    for(const auto& value:vector<word>{{},{},{low},{high},{-1},{0},{low,high},{low,high},{high,low},{1ll<<40,0},{1ll<<40}})insert(value);
    verify(tree,model);
    mt19937 rng(41823);array<long long,6> labels{low,-1,0,1,1ll<<40,high};
    for(int round=0;round<160;round++){
        if(model.empty()||(model.size()<45&&rng()%3)){
            word value;for(int len=rng()%5;len--; )value.push_back(labels[rng()%labels.size()]);insert(value);
        }else{
            auto it=next(model.begin(),rng()%model.size());word value=*it;
            CHECK(tree.erase(span<const long long>(value)));model.erase(it);
        }
        if(round%8==0)verify(tree,model);
    }
    CHECK(!tree.erase(span<const long long>(word{42})));verify(tree,model);
    insert({low,high});auto saved=tree.get_state(span<const long long>(word{low,high}));
    auto copy=tree;auto copied=copy.get_state(span<const long long>(word{low,high}));int before=saved.count();
    insert({low,high});CHECK(saved.count()==before+1);CHECK(copied.count()==before);
    auto snapshot=model;snapshot.erase(snapshot.find(word{low,high}));verify(copy,snapshot);verify(tree,model);
    auto pending=model;for(const auto& value:pending)CHECK(tree.erase(span<const long long>(value)));
    model.clear();verify(tree,model);CHECK(saved.valid());CHECK(!saved.end());CHECK(saved.prefix_count()==0);
    int saved_id=saved.id();insert({low,high});CHECK(tree.get_state(span<const long long>(word{low,high})).id()==saved_id);CHECK(saved.count()==1);
    for(int label=100;label<2200;label++)tree.insert(span<const long long>(word{label}));
    CHECK(saved.count()==1);CHECK(tree.get_state(span<const long long>(word{low,high})).id()==saved_id);
    tree.clear();model.clear();verify(tree,model);CHECK(!tree.get_state(span<const long long>(word{low,high})).valid());
    insert({});verify(tree,model);CHECK(tree.get_state("").count()==1);
    automata::_sparse_trie<pair<long long,long long>> pairs;
    vector<pair<long long,long long>> first{{low,high},{0,-1}},second{{high,low}};
    auto terminal=pairs.insert(span<const pair<long long,long long>>(first));pairs.insert(span<const pair<long long,long long>>(second));
    CHECK(terminal.restore()==first);
    CHECK(terminal.count()==1);CHECK(pairs.kth(1)==first);CHECK(pairs.kth(2)==second);
    CHECK(pairs.rank(span<const pair<long long,long long>>(second))==1);
    CHECK(pairs.erase(span<const pair<long long,long long>>(first)));CHECK(terminal.valid());CHECK(!terminal.end());
}

void check_alphabets(){
    check_trie_state_handles();check_trie_children();check_trie_subtree();
    check_ac_state_api<automata::_ac<>>();
    check_ac_state_api<automata::_sparse_ac<>>();
    check_ac_count_each<automata::_ac<>>();check_ac_count_each<automata::_sparse_ac<>>();
    using namespace automata;
    CHECK((alphabet::tf<alphabet::lowercase>("azba")==vector<int>{0,25,1,0}));
    CHECK((alphabet::tf<alphabet::alnum,long long>("0AZaz9")==vector<long long>{0,10,35,36,61,9}));
    CHECK((alphabet::tf<folded_alphabet>("aBZ")==vector<int>{0,1,25}));
    CHECK((alphabet::tf<alphabet::bytes,long long>(string("\0\x80\xff",3))==vector<long long>{0,128,255}));
    CHECK(alphabet::tf<alphabet::bytes>("").empty());
    static_assert(alphabet::lowercase::encode('a')==0&&alphabet::lowercase::encode('z')==25);
    static_assert(alphabet::uppercase::encode('A')==0&&alphabet::uppercase::encode('Z')==25);
    static_assert(alphabet::digits::encode('0')==0&&alphabet::digits::encode('9')==9);
    static_assert(alphabet::alnum::encode('A')==10&&alphabet::alnum::encode('a')==36);
    static_assert(alphabet::bytes::encode(0)==0&&alphabet::bytes::encode(255)==255);
    check_alphabet_trie<alphabet::lowercase>();check_alphabet_trie<alphabet::uppercase>();check_alphabet_trie<alphabet::digits>();
    check_alphabet_trie<alphabet::alnum>();check_alphabet_trie<alphabet::bytes>();check_alphabet_trie<reverse_alphabet>();
    check_alphabet_ac<alphabet::lowercase>();check_alphabet_ac<alphabet::uppercase>();check_alphabet_ac<alphabet::digits>();
    check_alphabet_ac<alphabet::alnum>();check_alphabet_ac<alphabet::bytes>();check_alphabet_ac<reverse_alphabet>();
    _trie<alphabet::alnum> mixed;mixed.insert("a");CHECK(mixed.get_state("A").count()==0);CHECK(mixed.get_state("0").count()==0);
    _trie<folded_alphabet> folded;int folded_state=folded.insert("Ab").id();CHECK(folded.get_state("aB").count()==1);
    CHECK(folded.get_state("aB").id()==folded_state);
    CHECK(folded.root().go(int('a')).go('B').id()==folded_state);
    _trie<span_only_alphabet> numeric;vector<int> word{2,0,1};numeric.insert(span<const int>(word));
    int numeric_state=numeric.insert(span<const int>(word)).id();CHECK(numeric.get_state(span<const int>(word)).id()==numeric_state);
    CHECK(numeric.erase(span<const int>(word)));
    CHECK(numeric.get_state(span<const int>(word)).count()==1);CHECK(numeric.kth(1)==word);
    int states=0;
    auto numeric_root=numeric.get_state(span<const int>());
    numeric_root.it_subtree([&](auto node){CHECK(node.prefix_count()==1);states++;});CHECK(states==4);
    _ac<span_only_alphabet> d;_sparse_ac<int> s;
    d.insert(span<const int>(word));s.insert(span<const int>(word));d.build();s.build();
    CHECK(d.count(span<const int>(word))==1);CHECK(s.count(span<const int>(word))==1);
    auto dense_state=d.get_state(span<const int>(word));auto sparse_state=s.root();
    for(int label:word)sparse_state=sparse_state.go(label);
    CHECK(dense_state.terminal_count()==1);CHECK(dense_state.match_count()==1);
    CHECK(sparse_state.terminal_count()==1);CHECK(sparse_state.match_count()==1);
    CHECK(d.count_each(span<const int>(word))[dense_state.id()]==1);CHECK(s.count_each(span<const int>(word))[sparse_state.id()]==1);
    vector<int> arbitrary{-200,1000,-7};_sparse_ac<int> arbitrary_sparse;
    arbitrary_sparse.insert(span<const int>(arbitrary));arbitrary_sparse.build();CHECK(arbitrary_sparse.count(span<const int>(arbitrary))==1);
    _sparse_ac<char> chars;string pattern="ab";chars.insert(pattern);chars.build();
    CHECK(chars.count("abab")==2 && chars.count(string_view(pattern))==1);
    _sparse_ac<> raw;raw.insert("a");raw.build();CHECK(raw.count("aA0")==1);
    _trie<> legacy;legacy.insert("ab");CHECK(legacy.get_state("ab").count()==1);
    _ac<> legacy_ac;legacy_ac.insert("ab");legacy_ac.build();CHECK(legacy_ac.count("abab")==2);
    CHECK(legacy_ac.root().go(int('a')).go('b').match_count()==1);
}

void check_lift_large_cost(){
    for(bool base:{false,true}){
        graphs::_st lift(base,4,base);
        lift.set(base,base,2000000000LL);lift.build();
        CHECK((lift.ret(base,1)==pair<int,long long>{base,0}));
        CHECK((lift.ret(base,6000000000LL)==pair<int,long long>{base,6000000000LL}));
        lift.build();CHECK((lift.ret(base,1)==pair<int,long long>{base,0}));
        lift.set(base,base,5000000000000000000LL);lift.build();
        CHECK((lift.ret(base,LLONG_MAX)==pair<int,long long>{base,5000000000000000000LL}));
        lift.set(base,base,LLONG_MAX);lift.build();
        CHECK((lift.ret(base,LLONG_MAX)==pair<int,long long>{base,LLONG_MAX}));
    }
}

static_assert(offline::_fbs::max_right(0,1,[](long double v){return v<=0.5L;},3)==0.5L);
static_assert(offline::_fbs::min_left(0,1,[](long double v){return v>=0.5L;},3)==0.375L);

void check_binary_search_large_bounds(){
    static_assert(offline::_bs::max_right(LLONG_MIN,LLONG_MAX,[](long long v){return v<=-3;})==-3);
    static_assert(offline::_bs::min_left(LLONG_MIN,LLONG_MAX,[](long long v){return v>=4;})==4);
    for(auto [l,r,target]:vector<tuple<long long,long long,long long>>{
        {LLONG_MAX-10,LLONG_MAX-1,LLONG_MAX-5},
        {LLONG_MIN,LLONG_MIN+10,LLONG_MIN+4},
        {LLONG_MIN,LLONG_MAX,0},{-10,10,-3},{7,7,7},
        {LLONG_MIN,LLONG_MAX,LLONG_MIN},{LLONG_MIN,LLONG_MAX,LLONG_MAX}}){
        int calls=0;
        CHECK(offline::_bs::max_right(l,r,[&](long long v){CHECK(++calls<=65);CHECK(l<=v&&v<=r);return v<=target;})==target);
        calls=0;
        CHECK(offline::_bs::min_left(l,r,[&](long long v){CHECK(++calls<=65);CHECK(l<=v&&v<=r);return v>=target;})==target);
    }
}

void check_ternary_search_large_bounds(){
    using TS=offline::_ts;using F=numeric_templates::_frac<>;
    constexpr auto loss=[](long long v){return (v-1.25L)*(v-1.25L);};
    static_assert(TS::min(-5,5,loss)==0.0625L && TS::argmin(-5,5,loss)==1);
    auto score=[](long long v){return F(1-(v-2)*(v-2),4);};
    static_assert(same_as<decltype(TS::max(-5,5,score)),F>);
    CHECK(TS::max(-5,5,score)==F(1,4) && TS::argmax(-5,5,score)==2);
    static_assert(offline::_ts::min(0,0,[](long long){return LLONG_MAX;})==LLONG_MAX);
    static_assert(offline::_ts::max(0,0,[](long long){return LLONG_MIN;})==LLONG_MIN);
    for(int a=-10;a<=10;++a)for(int b=a;b<=10;++b){
        auto loss=[&](long long v){return max({a-v,0LL,v-b});};
        CHECK(offline::_ts::argmin(-10,10,loss)==a);
        CHECK(offline::_ts::argmax(-10,10,[&](long long v){return -loss(v);})==a);
    }
    constexpr auto f=[](long long v){return v<1?1-v:v-1;};
    static_assert(offline::_ts::min(-2,2,f)==0);
    static_assert(offline::_ts::max(-2,2,[&](long long v){return -f(v);})==0);
    for(auto [l,r,peak]:vector<tuple<long long,long long,long long>>{
        {4000000000000000000LL,4000000000000000010LL,4000000000000000007LL},
        {LLONG_MIN,LLONG_MIN+10,LLONG_MIN+4},{LLONG_MAX-10,LLONG_MAX,LLONG_MAX},
        {LLONG_MIN,LLONG_MIN,LLONG_MIN},{LLONG_MAX,LLONG_MAX,LLONG_MAX},{-10,10,-3},
        {-2,2,1},{-2,2,2},{-2,2,-1}}){
        int calls=0;
        auto distance=[&](long long v){CHECK(++calls<=100);CHECK(l<=v&&v<=r);return (long long)abs((__int128)v-peak);};
        CHECK(offline::_ts::min(l,r,distance)==0);
        calls=0;
        CHECK(offline::_ts::max(l,r,[&](long long v){return -distance(v);})==0);
    }
    auto distance=[](long long v){return (long long)(abs((__int128)v)/4);};
    CHECK(offline::_ts::min(LLONG_MIN,LLONG_MAX,distance)==0);
    CHECK(offline::_ts::max(LLONG_MIN,LLONG_MAX,[&](long long v){return -distance(v);})==0);
}

void check_real_ternary_search_large_bounds(){
    static_assert(offline::_fts::argmax(-1,1,[](long double v){return v;},0)==1);
    static_assert(offline::_fts::argmin(-1,1,[](long double v){return v*v;},0)==-1);
    static_assert(offline::_fts::min(1,1,[](long double v){return v;},1)==1);
    static_assert(offline::_fts::max(-1,-1,[](long double v){return v;},1)==-1);

    constexpr long double bound=numeric_limits<long double>::max();
    for(auto [l,r,peak]:array{tuple{bound/2,bound,0.75L},tuple{-bound,-bound/2,-0.75L},
        tuple{-bound,bound,0.25L},tuple{bound,bound,1.L},tuple{-bound,-bound,-1.L}}){
        auto distance=[&](long double v){CHECK(isfinite(v) && l<=v && v<=r);return abs(v/bound-peak);};
        CHECK(distance(offline::_fts::argmin(l,r,distance))<1e-15L);
        CHECK(distance(offline::_fts::argmax(l,r,[&](long double v){return -distance(v);}))<1e-15L);
        CHECK(offline::_fts::min(l,r,distance)<1e-15L);
        CHECK(offline::_fts::max(l,r,[&](long double v){return -distance(v);})>-1e-15L);
    }
}

template<class T>
concept frac_public_parts=requires(T& value){value.p;value.q;};

void check_matrix(){
    using algebra::_matrix;
    using algebra::_gauss;
    using M=numeric_templates::_mint<7>;
    using F=numeric_templates::_frac<>;
    static_assert(same_as<_gauss<long long>::F,numeric_templates::_frac<long long>>);
    static_assert(same_as<_gauss<F>::F,F> && same_as<_gauss<M>::F,M>);
    _matrix<> scalar(1,1);scalar.set(0,0,LLONG_MAX-1);
    CHECK(scalar.pow_sum(2).at(0,0)==LLONG_MAX);
    _matrix<F> fraction(1,1);fraction.set(0,0,F(1,2));
    CHECK(fraction.pow_sum(4).at(0,0)==F(15,8));
    _matrix<> a(2,3),b(3,2);
    CHECK(&a.at(0,0)+3==&a.at(1,0));
    static_assert(same_as<decltype(a[0]),span<long long>>);
    static_assert(same_as<decltype(as_const(a)[0]),span<const long long>>);
    CHECK(a[1].size()==3 && as_const(a)[1].data()==&a.at(1,0));
    _matrix<> no_cols(2,0),no_rows(0,3);
    CHECK(no_cols[1].empty() && no_cols*span<const long long>{}==vector<long long>(2));
    CHECK((no_rows*array{1LL,2LL,3LL}).empty());
    ostringstream output;output<<a;CHECK(output.str()=="0 0 0 \n0 0 0 \n");
    a.set(0,1,2);a.add(0,1,3);a.at(1,0)=-1;
    b.set(1,0,2);b.set(0,1,4);
    vector<long long> input{2,-3,4};
    CHECK(as_const(a)*input==vector<long long>({-15,-2}));
    a[1][2]=7;CHECK(a.at(1,2)==7);
    ranges::reverse(a[1]);CHECK(a[1][0]==7 && a[1][2]==-1);
    ranges::reverse(a[1]);a[1][2]=0;
    CHECK(_gauss(a).rank()==2 && a.transpose().transpose()==a);
    CHECK((a*b).at(0,0)==10 && (a*b).at(1,1)==-4);
    CHECK(a+a-a==a);a*=b;CHECK(a.rows()==2 && a.cols()==2 && _gauss(a).det()==-40);
    _gauss<long long> copied(a);
    static_assert(same_as<decltype(copied.det()),numeric_templates::_frac<long long>>);
    CHECK(copied.inverse()->at(0,0)==numeric_templates::_frac<long long>(1,10));
    copied.build();
    CHECK(copied.ret().unique() && copied.ret().get_value()==vector<decltype(copied.det())>(2));
    a.clear(2,2);a.set(0,0,1);a.set(0,1,1);a.set(1,0,1);
    CHECK(copied.det()==-40 && copied.at(0,0)==10);
    CHECK(a.pow(0)==_matrix<>::id(2) && a.pow(10).at(0,1)==55);
    a*=a;CHECK(a.at(0,0)==2 && _gauss(a).det()==1);
    _matrix<> empty;
    const _gauss zero(empty);
    CHECK(zero.rank()==0 && zero.det()==1 && zero.inverse().has_value());
    CHECK(_matrix<>(0,3).transpose().rows()==3 && _gauss(_matrix<>(3,0)).rank()==0);
    _matrix<M> mod(2,2);
    mod.set(0,1,2);mod.set(1,0,3);mod.set(1,1,1);
    CHECK(mod*vector<M>({2,3})==vector<M>({6,2}));
    const _gauss field(mod);
    CHECK(field.det()==1 && field.rank()==2 && mod*field.inverse().value()==_matrix<M>::id(2));
    _matrix<long double> real(2,2);
    real.set(0,0,1e-18L);real.set(0,1,1);real.set(1,0,1);real.set(1,1,1);
    const _gauss fp(real);
    CHECK(fabsl(fp.det()+1)<1e-15L && fp.rank()==2);
    auto product=real*fp.inverse().value();
    CHECK(fabsl(product.at(0,0)-1)<1e-15L && fabsl(product.at(1,0))<1e-15L);
    real.clear(1,1);real.set(0,0,1e-14L);
    const _gauss tiny(real);
    CHECK(!tiny.inverse() && tiny.rank(0)==1 && tiny.inverse(0).has_value());
    _gauss<long double> g(2,2);
    g.set(0,0,1e-14L);CHECK(g.rank()==0 && g.rank(0)==1);
    g.set(0,0,1e-18L);g.set(0,1,1);g.set_b(0,3);
    g.set(1,0,1);g.set(1,1,1);g.set_b(1,5);g.build();
    CHECK(g.ret().unique() && fabsl(g.ret().get_value()[0]-2)<1e-14L);
    g.clear(1,1);g.set_b(0,1e-14L);g.build();CHECK(g.ret().multiple());
    g.build(false,0);CHECK(g.ret().inconsistent());
    _gauss<M> h(2,2);
    h.set(0,0,2);h.set(0,1,1);h.set_b(0,1);
    h.set(1,0,4);h.set(1,1,2);h.set_b(1,2);h.build(true);
    CHECK(h.rank()==1 && h.det()==0 && !h.inverse());
    CHECK(h.ret().multiple() && h.ret().get_value()[0]==4);
    CHECK(h.ret().get_basis()==vector<vector<M>>({{3,1}}));
    h.set_b(1,3);h.build();CHECK(h.ret().inconsistent());
    mt19937 rng(9321);
    for(int trial=0;trial<300;trial++){
        _matrix<F> mat(3,3);
        _gauss<F> solver(3,3);
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                mat.set(i,j,F(int(rng()%7)-3,1+rng()%3));
                solver.set(i,j,mat.at(i,j));
            }
            solver.set_b(i,i==0);
        }
        F det=0;
        const _gauss converted(mat);
        for(int j=0;j<3;j++){
            int k=(j+1)%3,l=(j+2)%3;
            det+=mat.at(0,j)*(mat.at(1,k)*mat.at(2,l)-mat.at(1,l)*mat.at(2,k));
        }
        auto inv=converted.inverse();solver.build(true);
        CHECK(solver.inverse()==inv && solver.det()==det && solver.rank()==solver.ret().rank());
        CHECK(converted.det()==det && inv.has_value()==(det!=0));
        CHECK(converted.rank()==solver.ret().rank() && solver.ret().unique()==inv.has_value());
        if(inv){
            CHECK(mat * (*inv)==_matrix<F>::id(3));
            for(int i=0;i<3;i++)CHECK(inv->at(i,0)==solver.ret().get_value()[i]);
        }
    }
}

void check_gauss(){
    using solver = algebra::_gauss<>;
    static_assert(!public_solver_result<solver::result>);
    using F = solver::F;
    array<F, 2> equation{2, 4};
    array<span<const F>, 1> rows{equation};
    solver g;
    static_assert(derived_from<solver,algebra::_matrix<F>>);
    g.make(rows);
    CHECK(g.rows()==1 && g.cols()==1 && g.rank()==1 && g.det()==2);
    CHECK((g[0].size()==1 && g[0][0]==2 && g*array<F,1>{F(1,2)}==vector<F>{1}));
    CHECK(g.inverse()->at(0,0)==F(1,2) && g.pow(2).at(0,0)==4);
    CHECK(g.get_row(0)==vector<F>({2,4}));
    g.build();
    CHECK(g.ret().unique() && g.ret().rank()==1 && !g.ret().free_count());
    CHECK(g.ret().get_value() == vector<F>({2}));
    g.build();
    CHECK(g.ret().get_value() == vector<F>({2}));
    g.set_b(0, 6);
    g.build();
    CHECK(g.ret().get_value() == vector<F>({3}));
    g.set(0, 0, 4);
    g.build();
    CHECK(g.ret().get_value() == vector<F>({F(3, 2)}));

    g.clear(2, 2);
    g.set(0, 1, 2);
    g.set_b(0, 1);
    g.set(1, 1, 4);
    g.set_b(1, 2);
    g.build();
    CHECK(g.ret().multiple());
    CHECK(g.ret().get_value() == vector<F>({0, F(1, 2)}));
    g.set_b(1, 3);
    g.build(true);
    CHECK(g.ret().inconsistent() && g.ret().rank()==1 && g.ret().free_count()==1);
    CHECK(g.ret().get_basis()==vector<vector<F>>({{1,0}}));

    g.clear(2,4);
    g.set(0,0,2);g.set(0,1,1);g.set(0,2,1);g.set_b(0,5);
    g.set(1,2,1);g.set(1,3,-3);g.set_b(1,1);
    g.build(true);
    CHECK(g.ret().multiple() && g.ret().rank()==2 && g.ret().free_count()==2);
    CHECK(g.ret().get_value()==vector<F>({2,0,1,0}));
    CHECK(g.ret().get_basis()==vector<vector<F>>({{F(-1,2),1,0,0},{F(-3,2),0,3,1}}));
    g.build();
    CHECK(g.ret().get_basis().empty() && g.ret().free_count()==2);

    g.clear(1,1);
    g.add(0,0,F(1,2));g.set_b(0,3);
    CHECK(g.det()==F(1,2) && g.inverse()->at(0,0)==2);
    g.build();CHECK(g.ret().get_value()[0]==6);
    g.clear(2,0);g.set_b(1,1);g.build();CHECK(g.ret().inconsistent());
    g.clear();g.build();CHECK(g.ret().unique());
    g.clear(0, 2);
    g.build(true);
    CHECK(g.ret().get_basis()==vector<vector<F>>({{1,0},{0,1}}));
    CHECK(g.ret().multiple());
    CHECK(g.ret().get_value() == vector<F>({0, 0}));
    g.make({});
    g.build();
    CHECK(g.ret().unique());
    CHECK(g.ret().get_value().empty());
}

template<class V>
concept vec_projectable=requires(const V& a){ { a.project(a) } -> same_as<V>; };

template<class V>
concept vec_reducible=requires(const V& a){ { a.reduce() } -> same_as<V>; };

void check_vec(){
    using V=geometry::_vec<>;
    using R=geometry::_vec<long double>;
    using F=numeric_templates::_frac<>;
    using Q=geometry::_vec<F>;
    {
        V v;geometry::_vec<int> w;R t;
        istringstream in("+12 -34 5 6 1.5 -2");
        CHECK(in >> v >> w >> t);
        ostringstream out;
        out << as_const(v) << ' ' << w << ' ' << fixed << setprecision(1) << t;
        CHECK(out.str()=="12 -34 5 6 1.5 -2.0");
        const V limits(LLONG_MIN,LLONG_MAX);
        stringstream io;
        io << limits;
        CHECK((io >> v) && v==limits);
        istringstream bad("1 abc");
        CHECK(!(bad >> v));
    }
    static_assert(three_way_comparable<V,strong_ordering> && three_way_comparable<Q,strong_ordering>);
    auto check_order=[]<class Point>(Point a,Point b,Point c){
        map<Point,int> mp;
        for(auto p:{c,b,a,b})mp[p]++;
        CHECK(mp.size()==3 && mp.begin()->first==a && mp.at(b)==2);
        set<Point> st{c,b,a,b};
        CHECK(st.size()==3 && *st.rbegin()==c);
        vector<Point> v{c,a,b};
        sort(v.begin(),v.end());
        CHECK(v[0]==a && v[1]==b && v[2]==c);
    };
    check_order(V(-1,9),V(1,-2),V(1,3));
    check_order(Q(0,9),Q(F(1,2),F(-1,3)),Q(F(2,4),F(1,4)));
    static_assert(!constructible_from<V,int> && !constructible_from<R,long double> && !constructible_from<Q,F>);
    CHECK(V()==V(0,0) && R()==R(0,0) && Q()==Q(0,0));
    static_assert(!is_invocable_v<multiplies<>,Q,long double> && !is_invocable_v<multiplies<>,double,Q>);
    static_assert(!is_invocable_v<divides<>,Q,float>);
    CHECK(Q(3,4)*F(1,2)==Q(F(3,2),2));
    CHECK(2*Q(1,2)==Q(2,4) && Q(3,4)/2==Q(F(3,2),2));
    CHECK(R(Q(3,4))*0.5L==R(1.5L,2));
    static_assert(!vec_projectable<V> && !vec_projectable<geometry::_vec<int>>);
    static_assert(vec_projectable<R> && vec_projectable<Q>);
    static_assert(vec_reducible<V> && !vec_reducible<R> && !vec_reducible<Q>);
    static_assert(!is_convertible_v<V,R> && same_as<decltype(Q().unit()),R>);
    using P=pair<__int128_t,__int128_t>;
    const V a(P{1,2},P{4,6}),b(1,0);
    CHECK(a==V(3,4) && a.get_x()==3 && a.get_y()==4);
    CHECK(V(P(a))==a && 2*a-a==a && (a+a)/2==a && -a==V(-3,-4));
    CHECK(a.norm2()==25 && a.norm()==5 && a.dist2(b)==20);
    CHECK(a.dot(b)==3 && a.cross(b)==-4 && a.perp()==V(-4,3));
    CHECK(a.orthogonal(a.perp()) && a.parallel(-a));
    CHECK((-2*a).reduce()==-a && V().reduce()==V() && V().unit()==R());
    const long double half=acosl(-1)/2;
    CHECK(b.rotate(half).dist(R(0,1))<1e-12L && b.angle()==0);
    CHECK(fabsl(b.signed_angle(V(0,-1))+half)<1e-12L);
    CHECK(fabsl(b.angle(V(0,-1))-half)<1e-12L);
    CHECK(a.unit().dist(R(0.6L,0.8L))<1e-12L);
    CHECK(Q(b).project(Q(2,3))==Q(F(4,13),F(6,13)));
    CHECK(Q(b).project(Q())==Q() && R(b).project(R())==R());
    for(int i=-3;i<=3;i++)for(int j=-3;j<=3;j++){
        const Q u(F(i,2),F(j,3));
        for(int k=-3;k<=3;k++)for(int l=-3;l<=3;l++){
            if(!k && !l)continue;
            const Q v(k,l),p=u.project(v);
            CHECK(p.parallel(v) && (u-p).orthogonal(v));
            CHECK(p.project(v)==p && u.project(-v)==p);
            CHECK(R(u).project(R(v)).dist(R(p))<1e-12L);
        }
    }
}

template<class T>
void check_circle_type(){
    using C=geometry::_circle<T>;using R=typename C::relation_type;
    using L=typename C::location;using V=typename C::real;
    const long double pi=numbers::pi_v<long double>;
    const C a({0,0},5),b(6,0,5),zero;
    CHECK(zero.radius()==0 && zero.center()==a.center());
    CHECK(a.locate({0,0})==L::inside && a.locate({3,4})==L::boundary);
    CHECK(a.contains({3,4}) && !a.contains({4,4}));
    CHECK(fabsl(a.area()-25*pi)<1e-12L && fabsl(a.perimeter()-10*pi)<1e-12L);
    CHECK(a.relation(a)==R::coincident && a.intersect(a).empty());
    CHECK(a.relation(zero)==R::contain && a.intersect(zero).empty());
    CHECK(a.relation(C(11,0,5))==R::separate && a.intersect(C(11,0,5)).empty());
    CHECK(a.relation(C(10,0,5))==R::external_touch && a.intersect(C(10,0,5))==vector<V>{V(5,0)});
    CHECK(a.relation(C(3,0,2))==R::internal_touch && C(3,0,2).intersect(a)==vector<V>{V(5,0)});
    auto pts=a.intersect(b);
    CHECK(a.relation(b)==R::intersect && pts.size()==2 && pts[0]==V(3,4) && pts[1]==V(3,-4));
    CHECK(fabsl(a.overlap_area(b)-(50*acosl(0.6L)-24))<1e-12L);
    CHECK(a.overlap_area(C(10,0,5))==0 && a.overlap_area(C(3,0,2))==4*pi);
    const C small(0,0,3),large(3,0,5);
    CHECK(fabsl(small.overlap_area(large)-large.overlap_area(small))<1e-12L);
    using Line=geometry::_line<>;
    CHECK(a.intersect(Line({5,0},{5,1}))==vector<V>{V(5,0)});
    CHECK(a.intersect(Line({0,6},{1,6})).empty());
    pts=a.intersect(Line({0,0},{3,4}));
    CHECK(pts.size()==2 && pts[0].dist(V(3,4))<1e-12L && pts[1].dist(V(-3,-4))<1e-12L);
    CHECK(a.tangent({0,0}).empty() && a.tangent({3,4})==vector<V>{V(3,4)});
    CHECK(zero.tangent({1,0})==vector<V>{V()});
    pts=a.tangent({10,0});CHECK(pts.size()==2 && pts[0]!=pts[1]);
    for(auto p:pts)CHECK(fabsl(p.norm()-5)<1e-12L && fabsl(p.dot(V(10,0)-p))<1e-12L);
}

template<class L>
concept circle_intersectable=requires(geometry::_circle<> c,const L& l){c.intersect(l);};

void check_circle(){
    using V=geometry::_vec<long double>;
    class Axis{
    public:
        V project_ld(const V& p) const{ return {p.get_x(),0}; }
        V direction() const{ return {1,0}; }
    };
    static_assert(circle_intersectable<Axis> && !circle_intersectable<V>);
    auto pts=geometry::_circle<>(0,0,5).intersect(Axis{});
    CHECK(pts.size()==2 && pts[0]==V(5,0) && pts[1]==V(-5,0));
    check_circle_type<__int128_t>();
    check_circle_type<long double>();
    using F=numeric_templates::_frac<>;
    check_circle_type<F>();
    const geometry::_circle<F> c(F(1,2),0,F(1,2));
    CHECK(c.contains({1,0}) && !c.contains({F(11,10),0}));
}

template<class T>
void check_segment_type(){
    using S=geometry::_segment<T>;using P=typename S::point;
    using E=typename S::exact;using F=typename S::frac;
    using Pair=geometry::pll;
    static_assert(same_as<P,geometry::_vec<T>> && same_as<E,geometry::_vec<F>>);
    static_assert(same_as<decltype(S().length2()),T> && same_as<decltype(S().midpoint()),E>);
    static_assert(same_as<decltype(S().project(P())),E> && same_as<decltype(S().dist2(P())),F>);
    const S zero,diag({0,0},{2,1}),vertical({1,-2},{1,3});
    CHECK(zero.start()==P() && zero.end()==P() && zero.project({4,3})==E());
    CHECK(zero.dist2({3,4})==25 && zero.dist({3,4})==5);
    CHECK(diag.direction()==P(2,1) && diag.midpoint()==E(1,F(1,2)));
    CHECK(diag.length2()==5 && fabsl(diag.length()-sqrtl(5))<1e-15L);
    CHECK(diag.project({1,0})==E(F(4,5),F(2,5)) && diag.dist2({1,0})==F(1,5));
    auto cross=diag.intersect(vertical);
    CHECK(cross.proper() && cross.l==diag.midpoint() && cross.l==cross.r);
    vector<Pair> points;
    for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)points.emplace_back(i,j);
    auto pt=[](Pair p){return P(T(p.first),T(p.second));};
    for(auto a:points)for(auto b:points){
        S s(pt(a),pt(b));
        for(auto c:points){
            P p=pt(c);E q=s.project(p);
            CHECK(s.contains(p)==geometry::_li::on_segment(a,b,c));
            CHECK(s.contains(q) && s.dist2(p)==E(p).dist2(q));
            CHECK((E(p)-q).dot(E(s.start())-q)<=0 && (E(p)-q).dot(E(s.end())-q)<=0);
            for(auto d:points){
                S t(pt(c),pt(d));
                auto hit=s.intersect(t),rev=t.intersect(s);
                auto ref=geometry::_li::intersect(a,b,c,d);
                CHECK(s.relation(t)==hit.type && s.intersects(t)==ref.intersects());
                CHECK(hit.intersects()==ref.intersects() && hit.touches()==ref.touches());
                CHECK(hit.proper()==ref.proper() && hit.overlaps()==ref.overlaps());
                CHECK(hit.type==rev.type && hit.l==rev.l && hit.r==rev.r);
                if(hit.intersects()){
                    CHECK(s.contains(hit.l) && t.contains(hit.l) && s.contains(hit.r) && t.contains(hit.r));
                    CHECK((hit.l!=hit.r)==hit.overlaps());
                }
                F d2=s.dist2(t);
                CHECK((d2==0)==ref.intersects() && d2==t.dist2(s));
            }
        }
    }
}

void check_segment(){
    using S=geometry::_segment<>;using F=S::frac;using Q=geometry::_segment<F>;using P=Q::point;
    static_assert(same_as<S::frac,numeric_templates::_frac<>> && same_as<Q::frac,F>);
    static_assert(same_as<numeric_templates::_frac_t<__int128_t>,F> && same_as<numeric_templates::_frac_t<F>,F>);
    const S diag({2,2},{0,0});
    const P mid(F(1,2),F(1,2));
    CHECK(mid.in_box(diag.start(),diag.end()) && diag.contains(mid));
    CHECK(!diag.contains(P(F(1,2),1)) && !diag.contains(P(F(-1,2),F(-1,2))));
    CHECK(mid.cross(P(1,0),P(1,1))==F(1,2));
    check_segment_type<__int128_t>();
    check_segment_type<F>();
    const Q half({F(1,2),1},{F(3,2),1}),above({1,3},{1,4}),vertical({1,-2},{1,3});
    CHECK(half.dist2(above)==4 && above.dist(half)==2);
    auto overlap=vertical.intersect(Q({1,F(5,2)},{1,F(-1,2)}));
    CHECK(overlap.overlaps() && overlap.l==P(1,F(-1,2)) && overlap.r==P(1,F(5,2)));
    const Q a({0,0},{F(1,2),F(1,3)}),b({0,F(1,3)},{F(1,2),0});
    CHECK(a.relation(b)==Q::kind::cross && a.intersect(b).l==P(F(1,4),F(1,6)));
    CHECK(a.project({F(1,2),0})==P(F(9,26),F(3,13)) && a.dist2({F(1,2),0})==F(1,13));
    const S wide({LLONG_MIN,0},{LLONG_MAX,0}),tall({0,LLONG_MIN},{0,LLONG_MAX});
    CHECK(wide.intersects(tall) && wide.relation(tall)==S::kind::cross && wide.dist2(tall)==0);
    CHECK(!S({LLONG_MIN,0},{LLONG_MIN+1,0}).contains({LLONG_MAX,0}));
    const geometry::_segment<long long> small({0,0},{2,1});
    CHECK(small.dist2({1,0})==numeric_templates::_frac<long long>(1,5));
    const S axis({0,0},{2,0}),parallel({0,3},{2,3});
    CHECK(axis.dist({1,3})==3 && axis.dist2({1,3})==9);
    CHECK(axis.dist(parallel)==3 && axis.dist2(parallel)==9);
}

template<class G>
concept polygon_boundary=requires(const G& g){g.boundary_count();};

template<class G>
concept polygon_interior=requires(const G& g){g.interior_count();};

geometry::_polygon<>::location polygon_location_oracle(const vector<geometry::pll>& p,geometry::pll q){
    using location=geometry::_polygon<>::location;using wide=__int128_t;
    if(p.size()<3)return location::outside;
    int winding=0;
    for(size_t i=0;i<p.size();++i){
        auto a=p[i],b=p[(i+1)%p.size()];
        wide cross=((wide)b.first-a.first)*((wide)q.second-a.second)-((wide)b.second-a.second)*((wide)q.first-a.first);
        if(!cross && min(a.first,b.first)<=q.first && q.first<=max(a.first,b.first) && min(a.second,b.second)<=q.second && q.second<=max(a.second,b.second))return location::boundary;
        if(a.second<=q.second && q.second<b.second && cross>0)++winding;
        if(b.second<=q.second && q.second<a.second && cross<0)--winding;
    }
    return winding?location::inside:location::outside;
}

template<class T>
void check_polygon_normalize(){
    using G=geometry::_polygon<T>;using P=typename G::point;
    static_assert(same_as<ranges::range_reference_t<G>,P&>);
    static_assert(same_as<ranges::range_reference_t<const G>,const P&>);
    G g;
    CHECK(g.begin()==g.end());
    g.normalize();CHECK(g.size()==0);
    g.add(1,1);g.add(1,1);g.add(1,1);
    g.normalize();CHECK(g.size()==1 && g[0]==P(1,1));
    vector<P> line{{0,0},{1,1},{2,2},{3,3},{0,0}};
    g.make(line);
    g.normalize();CHECK(g.size()==2 && g[0]==P(0,0) && g[1]==P(3,3));

    vector<P> v{{0,0},{1,0},{2,0},{4,0},{4,2},{4,3},{2,3},{2,1},{0,1}};
    for(int dir:{1,-1}){
        for(int i=0;i<(int)v.size();i++){
            vector<P> input=v;
            input.push_back(v.front());input.push_back(v.front());
            input.insert(input.begin()+2,v[1]);
            g.make(input);auto area=g.signed_area2();
            g.normalize();
            CHECK(g.size()==6 && g.orientation()==dir && g.signed_area2()==area);
            CHECK(!g.contains({1,2}) && g.contains({3,2}));
            int idx=0;
            for(const auto& pt:as_const(g))CHECK(&pt==&g[idx++]);
            CHECK(idx==g.size());
            auto saved=g.ret();g.normalize();CHECK(g.ret()==saved);
            rotate(v.begin(),v.begin()+1,v.end());
        }
        reverse(v.begin(),v.end());
    }
}

void check_polygon(){
    check_polygon_normalize<__int128_t>();
    check_polygon_normalize<numeric_templates::_frac<>>();
    using G=geometry::_polygon<>;using F=numeric_templates::_frac<>;using P=G::point;using L=G::location;
    using Q=geometry::_polygon<F>;using R=Q::point;
    static_assert(same_as<P,geometry::_vec<__int128_t>> && same_as<R,geometry::_vec<F>>);
    using Real=geometry::_vec<long double>;
    static_assert(same_as<decltype(G().area2()),__int128_t> && same_as<decltype(Q().area2()),F>);
    static_assert(same_as<decltype(G().area()),long double> && same_as<decltype(Q().area()),long double>);
    static_assert(same_as<decltype(G().area<F>()),F> && same_as<decltype(Q().area<F>()),F>);
    static_assert(same_as<decltype(G().centroid()),optional<Real>> && same_as<decltype(Q().centroid()),optional<Real>>);
    static_assert(same_as<decltype(G().centroid<F>()),optional<R>> && same_as<decltype(Q().centroid<F>()),optional<R>>);
    static_assert(polygon_boundary<G> && polygon_interior<G> && !polygon_boundary<Q> && !polygon_interior<Q>);
    G p;
    CHECK(p.size()==0 && p.area()==0 && !p.centroid());
    CHECK(p.add({0,0})==0 && p.add(2,0)==1);
    CHECK(!p.contains({1,0}) && !p.contains_convex({1,0}));
    p.add(4,0);
    CHECK(!p.centroid() && p.orientation()==0);
    p.add(4,2);p.add(0,2);
    CHECK(p.perimeter()==12);
    int edges=0;
    p.it_edge([&](const P& a,const P& b){
        CHECK(a==p[edges] && b==p.ret()[(edges+1)%p.size()]);edges++;
    });
    CHECK(edges==5 && p.centroid<F>()==R(2,1));
    p.clear();CHECK(p.ret().empty());
    vector<P> unit{{0,0},{1,0},{0,1}};
    p.make(unit);
    CHECK(p.area()==0.5L && p.centroid()==Real(1.L/3,1.L/3));
    CHECK(p.area2()==1 && p.area<F>()==F(1,2) && p.centroid<F>()==R(F(1,3),F(1,3)));
    CHECK(p.boundary_count()==3 && p.interior_count()==0);
    Q box;
    box.add(F(1,2),0);box.add(0,0);box.add(0,1);box.add(1,1);box.add(1,0);
    box.normalize();ranges::reverse(box);
    CHECK(box.size()==4 && box.contains_convex({F(1,2),F(1,2)}));
    vector<R> tri{{0,0},{F(3,2),0},{0,F(1,2)}};
    Q q(tri),r;r.make(tri);
    CHECK(r.ret()==q.ret() && r.area<F>()==F(3,8) && r.centroid<F>()==R(F(1,2),F(1,6)));
    CHECK(r.locate_convex({F(3,4),F(1,4)})==Q::location::boundary);
    CHECK(r.locate({F(1,4),F(1,4)})==Q::location::inside);
    ranges::reverse(r);
    CHECK(r.orientation()==-1 && r.signed_area2()==F(-3,4) && r.centroid<F>()==q.centroid<F>());
    vector<vector<geometry::pll>> shapes{
        {{0,0},{4,0},{4,3},{0,3}},
        {{-3,-1},{0,-3},{4,-1},{3,2},{-1,4},{-4,2}},
        {{0,0},{4,0},{4,1},{1,1},{1,4},{0,4}}
    };
    for(int k=0;k<3;k++){
        auto& v=shapes[k];G g(v);p.make(v);Q exact(v);
        CHECK(g.area()==exact.area() && g.centroid()==exact.centroid());
        CHECK(p.ret()==g.ret() && g.orientation()==1);
        int boundary=0,inside=0;
        for(int i=-6;i<=6;i++)for(int j=-6;j<=6;j++){
            auto ref=polygon_location_oracle(v,{i,j});
            auto loc=g.locate({i,j});
            CHECK(loc==ref);
            CHECK(g.contains({i,j})==(ref!=L::outside));
            boundary+=loc==L::boundary;inside+=loc==L::inside;
            if(k!=2){
                CHECK(g.locate_convex({i,j})==loc && g.contains_convex({i,j})==(loc!=L::outside));
                R pt(F(i,2),F(j,2));
                CHECK(exact.locate_convex(pt)==exact.locate(pt));
            }
        }
        CHECK(g.boundary_count()==boundary && g.interior_count()==inside);
        ranges::reverse(g);
        CHECK(g.area2()==p.area2() && g.centroid<F>()==p.centroid<F>());
        CHECK(g.boundary_count()==boundary && g.interior_count()==inside);
    }
}

template<class F,class A,class B>
concept frac_settable=requires(F& f,A a,B b){f.set(a,b);};

void check_frac_api(){
    using frac=numeric_templates::_frac<>;using wide=__int128_t;
    static_assert(!frac_public_parts<frac>);
    static_assert(same_as<decltype(declval<const frac&>().num()),wide> && same_as<decltype(declval<const frac&>().den()),wide>);
    static_assert(same_as<decltype(declval<frac&>()+=declval<const frac&>()),frac&>);
    static_assert(same_as<decltype(declval<frac&>()-=declval<const frac&>()),frac&>);
    static_assert(same_as<decltype(declval<frac&>()*=declval<const frac&>()),frac&>);
    static_assert(same_as<decltype(declval<frac&>()/=declval<const frac&>()),frac&>);
    static_assert(three_way_comparable<frac,strong_ordering>);
    frac v;CHECK(v.num()==0 && v.den()==1);
    v.set(6,-8);CHECK(v.num()==-3 && v.den()==4);CHECK(v.floor()==-1 && v.ceil()==0 && v.to_ld()==-0.75L);
    CHECK(v.inv()==frac(-4,3) && -v==frac(3,4));v.set(0,-7);CHECK(v.num()==0 && v.den()==1);
    wide maximum=numeric_limits<wide>::max();
    CHECK(frac(maximum,2).ceil()==maximum/2+1 && frac(maximum,2).floor()==maximum/2);
    CHECK(frac(-maximum,2).floor()==-maximum/2-1 && frac(-maximum,2).ceil()==-maximum/2);
    CHECK(frac(1,maximum).ceil()==1 && frac(-1,maximum).floor()==-1);
    CHECK(frac(maximum).ceil()==maximum && frac(-maximum).floor()==-maximum);
    wide big=(wide)1<<100;frac tiny(1,big);
    CHECK(tiny+tiny==frac(1,big/2));CHECK(tiny-tiny==0);
    auto self=tiny;CHECK(&(self+=self)==&self);CHECK(self==frac(1,big/2));self-=self;CHECK(self==0 && self.den()==1);
    wide g=(wide)1<<124;frac a(1,3*g),b(1,5*g);
    CHECK(a+b==frac(1,15*(g/8)));CHECK(a-b==frac(1,15*(g/2)));
    frac large(big+1,big-1),inverse(big-1,big+1);
    CHECK(large*inverse==1);CHECK(large/large==1);CHECK((-large)/large==-1);
    self=large;self/=self;CHECK(self==1);
    self=frac(-3,7);self*=self;CHECK(self==frac(9,49));
    v=frac(1,2);v+=1;CHECK(v==frac(3,2));v-=2;CHECK(v==frac(-1,2));v*=-6;CHECK(v==3);v/=4;CHECK(v==frac(3,4));
    CHECK(2+v==frac(11,4) && 2-v==frac(5,4) && 2*v==frac(3,2) && 2/v==frac(8,3));
    CHECK((frac(1,2)<=>frac(2,3))==strong_ordering::less);
    CHECK((frac(2)<=>frac(2))==strong_ordering::equal && (frac(3)<=>frac(2))==strong_ordering::greater);
    vector<frac> values{frac(2,3),frac(-1,2),frac(0),frac(1,2)};sort(values.begin(),values.end());
    CHECK(values==vector<frac>({frac(-1,2),frac(0),frac(1,2),frac(2,3)}));
}

template<class T>
concept frac_integer=requires{typename numeric_templates::_frac<T>;};

template<signed_integral T>
void check_frac_type(){
    using frac=numeric_templates::_frac<T>;using wide=__int128_t;
    static_assert(convertible_to<int,frac> && constructible_from<frac,unsigned,long long>);
    static_assert(!constructible_from<frac,double> && !constructible_from<frac,int,long double> && !constructible_from<frac,float,int>);
    static_assert(!frac_settable<frac,int,double> && !frac_settable<frac,long double,int>);
    static_assert(!is_invocable_v<equal_to<>,frac,double> && !is_invocable_v<less<>,float,frac>);
    static_assert(!is_invocable_v<plus<>,frac,long double> && !is_invocable_v<multiplies<>,double,frac>);
    frac normalized; normalized.set(6u,-8LL);
    CHECK(normalized==frac(-3,4) && 0>normalized && normalized<0 && frac(2)==2 && 2==frac(2));
    static_assert(is_constructible_v<long double,const frac&>);
    static_assert(!is_convertible_v<const frac&,long double>);
    static_assert(same_as<decltype(declval<const frac&>().num()),T> && same_as<decltype(declval<const frac&>().den()),T>);
    static_assert(same_as<decltype(declval<const frac&>().floor()),T> && same_as<decltype(declval<const frac&>().ceil()),T>);
    T maximum=numeric_limits<T>::max();
    CHECK(frac(maximum,2).ceil()==maximum/2+1 && frac(maximum,2).floor()==maximum/2);
    CHECK(frac(-maximum,2).floor()==-maximum/2-1 && frac(-maximum,2).ceil()==-maximum/2);
    T g=T(1)<<(numeric_limits<T>::digits-3);frac first(1,3*g),second(1,5*g);
    CHECK(first+second==frac(1,15*(g/8)));CHECK(first-second==frac(1,15*(g/2)));
    frac large(g+1,g-1),inverse(g-1,g+1);
    CHECK(large*inverse==1 && large/large==1);
    frac self(1,g);self+=self;CHECK(self==frac(1,g/2));self-=self;CHECK(self==0 && self.den()==1);
    self=large;self/=self;CHECK(self==1);self=frac(-3,7);self*=self;CHECK(self==frac(9,49));
    frac mixed(1,2);mixed+=1;mixed-=2;mixed*=-6;mixed/=4;CHECK(mixed==frac(3,4));
    CHECK(2+mixed==frac(11,4) && 2-mixed==frac(5,4) && 2*mixed==frac(3,2) && 2/mixed==frac(8,3));
    auto canonical=[](const frac& v){CHECK(v.den()>0 && gcd(v.num()<0?-v.num():v.num(),v.den())==1);};
    auto verify=[&](const frac& v,wide num,wide den){canonical(v);CHECK(v.num()*den==num*v.den());};
    vector<frac> values;
    for(long long p=-8;p<=8;++p)for(long long q=-4;q<=4;++q)if(q){
        frac v(p,q);
        CHECK(v.sign()==((v.num()>0)-(v.num()<0)) && v.abs()==(v<0?-v:v));
        CHECK(v.is_integer()==(p%q==0) && v.trunc()==p/q && v.round()==roundl((long double)p/q));
        verify(v,p,q);CHECK(v.floor()==(wide)floorl((long double)p/q));CHECK(v.ceil()==(wide)ceill((long double)p/q));
        CHECK(static_cast<long double>(v)==v.to_ld());
        CHECK(fabsl(v.to_ld()-(long double)p/q)<1e-15L);
        CHECK(!v.num() || v.inv().inv()==v);
        values.push_back(v);
        for(long long k=-3;k<=3;++k){
            wide lhs=v.num(),rhs=(wide)k*v.den();
            CHECK((v==k)==(lhs==rhs) && (k==v)==(lhs==rhs));
            CHECK((v!=k)==(lhs!=rhs) && (k!=v)==(lhs!=rhs));
            CHECK((v<k)==(lhs<rhs) && (k<v)==(rhs<lhs));
            CHECK((v>k)==(lhs>rhs) && (k>v)==(rhs>lhs));
            CHECK((v<=k)==(lhs<=rhs) && (k<=v)==(rhs<=lhs));
            CHECK((v>=k)==(lhs>=rhs) && (k>=v)==(rhs>=lhs));
        }
    }
    for(const auto& a:values)for(const auto& b:values){
        wide p=a.num(),q=a.den(),r=b.num(),s=b.den(),lhs=p*s,rhs=r*q;
        CHECK((a==b)==(lhs==rhs) && (a!=b)==(lhs!=rhs));
        CHECK((a<b)==(lhs<rhs) && (a>b)==(lhs>rhs) && (a<=b)==(lhs<=rhs) && (a>=b)==(lhs>=rhs));
        verify(a+b,p*s+r*q,q*s);verify(a-b,p*s-r*q,q*s);verify(a*b,p*r,q*s);
        auto v=a;v+=b;verify(v,p*s+r*q,q*s);v=a;v-=b;verify(v,p*s-r*q,q*s);v=a;v*=b;verify(v,p*r,q*s);
        if(r){verify(a/b,p*s,q*r);v=a;v/=b;verify(v,p*s,q*r);}
        CHECK(a.num()==p && a.den()==q && b.num()==r && b.den()==s);
    }
}

void check_frac_arithmetic(){
    static_assert(frac_integer<int> && frac_integer<long long> && frac_integer<__int128_t>);
    static_assert(!frac_integer<unsigned> && !frac_integer<bool> && !frac_integer<double>);
    static_assert(same_as<numeric_templates::_frac<>,numeric_templates::_frac<__int128_t>>);
    check_frac_type<int>();check_frac_type<long long>();check_frac_type<__int128_t>();
}

template<signed_integral T>
void check_frac_pow_type(){
    using frac=numeric_templates::_frac<T>;using wide=__int128_t;
    static_assert(same_as<decltype(&frac::pow),frac(frac::*)(uint64_t)const>);
    const frac a(2,3);
    CHECK(a.pow(3)==frac(8,27) && a.pow(2)==frac(4,9));CHECK(a==frac(2,3));
    CHECK(frac().pow(0)==1 && frac().pow(7)==0);
    CHECK(frac(-2,3).pow(3)==frac(-8,27) && frac(-2,3).pow(2)==frac(4,9));
    T maximum=numeric_limits<T>::max();
    CHECK(frac(maximum).pow(1)==maximum && frac(maximum).pow(0)==1);
    CHECK(frac(1,maximum).pow(1)==frac(1,maximum));
    for(uint64_t k:array<uint64_t,7>{0,1,2,LLONG_MAX,uint64_t(1)<<63,UINT64_MAX-1,UINT64_MAX}){
        CHECK(frac(1).pow(k)==1);CHECK(frac(-1).pow(k)==(k%2?-1:1));
        CHECK(frac().pow(k)==(k?0:1));
    }
    for(int p=-4;p<=4;++p)for(int q=-4;q<=4;++q)if(q)for(int k=0;k<=6;++k){
        wide num=1,den=1;
        for(int i=0;i<k;++i){num*=p;den*=q;}
        if(den<0){num=-num;den=-den;}
        const frac v(p,q);auto result=v.pow(k);
        CHECK((wide)result.num()*den==num*result.den());
        CHECK(result.den()>0 && gcd(result.num()<0?-result.num():result.num(),result.den())==1);
        CHECK(v.num()==frac(p,q).num() && v.den()==frac(p,q).den());
    }
}

void check_frac_pow(){
    check_frac_pow_type<int>();check_frac_pow_type<long long>();check_frac_pow_type<__int128_t>();
}

namespace angle_api=geometry::_angle_sort;
template<class R>
concept angle_sort_input=requires(R& r){angle_api::sort(r);};
template<class P>
concept angle_same_input=requires(const P& p){angle_api::is_same(p,p);};
template<class T>
void check_angle_polygon(){
    using G=geometry::_polygon<T>;using P=typename G::point;
    static_assert(angle_sort_input<G> && !angle_sort_input<const G>);
    static_assert(angle_sort_input<vector<P>> && angle_same_input<P>);
    vector<P> v{{0,0},{2,0},{0,1},{-1,0},{0,-1}};
    G g(v);
    ranges::reverse(g);
    angle_api::sort(g);
    CHECK(g.ret()==v);
    ranges::sort(g);
    CHECK(ranges::is_sorted(g));
    angle_api::sort(g,P(0,0),true);
    CHECK(g.ret()==vector<P>({{0,0},{2,0},{0,-1},{-1,0},{0,1}}));
    for(auto& p:g)p+=P(2,3);
    CHECK(g[0]==P(2,3));
    angle_api::sort(g,g[0]);
    for(int i=0;i<g.size();i++)CHECK(g[i]==v[i]+P(2,3));
}

void check_angle_sort_api(){
    using F=numeric_templates::_frac<>;using Q=geometry::_vec<F>;
    check_angle_polygon<__int128_t>();check_angle_polygon<F>();
    const Q center(F(21,2),F(-5,2));
    vector<Q> corners{{11,-2},{10,-3},{10,-2},{11,-3}};
    geometry::_polygon<F> c(corners);
    angle_api::sort(c,center);
    CHECK(c.ret()==vector<Q>({{11,-2},{10,-2},{10,-3},{11,-3}}));
    CHECK(c.area()==1 && c.centroid<F>()==center);
    ranges::sort(c,angle_api::cmp(center,true));
    CHECK(c.orientation()==-1 && c.area()==1);
    Q u(F(-1,3),F(1,7));
    CHECK(angle_api::is_same(center+u,center+u*2,center));
    CHECK(!angle_api::is_same(center+u,center-u,center));
    CHECK(angle_api::cmp(center)(center+u,center+u*2));
    vector<Q> rays{center+u*2,center-u,center,center+u};
    angle_api::sort(rays,center);
    CHECK(rays==vector<Q>({center,center+u,center+u*2,center-u}));
    using point=geometry::_vec<>;
    static_assert(angle_sort_input<vector<point>> && angle_sort_input<array<point,5>> && angle_sort_input<point[5]>);
    static_assert(angle_sort_input<span<point>> && angle_sort_input<span<point,5>> && angle_sort_input<const span<point>>);
    static_assert(!angle_sort_input<const vector<point>> && !angle_sort_input<span<const point>>);
    static_assert(!angle_sort_input<vector<pair<double,double>>> && !angle_sort_input<array<pair<int,float>,2>>);
    static_assert(!angle_sort_input<vector<geometry::pll>> && !angle_same_input<geometry::pll>);
    const vector<point> input{{1,2},{1,0},{1,1},{0,1},{2,1}};
    const vector<point> ccw{{1,1},{2,1},{1,2},{0,1},{1,0}},cw{{1,1},{2,1},{1,0},{0,1},{1,2}};
    struct node{ point p; int idx; };
    vector<node> tagged;
    for(int i=0;i<(int)input.size();i++)tagged.push_back({input[i],i});
    angle_api::sort(tagged,{1,1},false,&node::p);
    for(int i=0;i<5;i++)CHECK(tagged[i].p==ccw[i] && input[tagged[i].idx]==ccw[i]);
    angle_api::sort(span{tagged},{},true,[offset=point{1,1}](const node& a){return a.p-offset;});
    for(int i=0;i<5;i++)CHECK(tagged[i].p==cw[i] && input[tagged[i].idx]==cw[i]);
    vector<pair<Q,int>> labeled{{center+u*2,2},{center+u,1},{center,0}};
    angle_api::sort(labeled,center,false,&pair<Q,int>::first);
    for(int i=0;i<3;i++)CHECK(labeled[i].second==i);
    auto v=input;angle_api::sort(v,{1,1});CHECK(v==ccw);
    array<point,5> a;copy(input.begin(),input.end(),a.begin());angle_api::sort(a,{1,1},true);CHECK(vector<point>(a.begin(),a.end())==cw);
    point raw[5];copy(input.begin(),input.end(),raw);angle_api::sort(raw,{1,1});CHECK(vector<point>(begin(raw),end(raw))==ccw);
    v=input;span<point> dynamic=v;angle_api::sort(dynamic,{1,1},true);CHECK(v==cw);
    copy(input.begin(),input.end(),a.begin());angle_api::sort(span{a},{1,1});CHECK(vector<point>(a.begin(),a.end())==ccw);
    v={{99,99}};v.insert(v.end(),input.begin(),input.end());v.push_back({-99,-99});
    angle_api::sort(span{v}.subspan(1,5),{1,1},true);
    CHECK(v.front()==point(99,99) && v.back()==point(-99,-99));CHECK(vector<point>(v.begin()+1,v.end()-1)==cw);
    vector<point> empty;angle_api::sort(empty);array<point,0> none;angle_api::sort(none);CHECK(empty.empty() && none.empty());
    CHECK(angle_api::is_same({1,0},{2,0}));CHECK(!angle_api::is_same({1,0},{-2,0}));
    CHECK(!angle_api::is_same({0,0},{0,0}));CHECK(!angle_api::is_same({0,0},{1,0}));
    CHECK(angle_api::is_same(point{2,2},point{3,3},{1,1}));
    auto cmp=angle_api::cmp();CHECK(cmp({0,0},{1,0}));
    vector<point> records{{0,1},{1,0},{0,1},{0,0},{1,0}};
    stable_sort(records.begin(),records.end(),cmp);
    CHECK(lower_bound(records.begin(),records.end(),point{0,1},cmp)-records.begin()==3);
    CHECK(upper_bound(records.begin(),records.end(),point{0,1},cmp)-records.begin()==5);
    auto shifted=[](){return angle_api::cmp({1,1},true);}();v=input;sort(v.begin(),v.end(),shifted);CHECK(v==cw);
    set<point,decltype(cmp)> ordered(cmp);for(auto p:vector<point>{{0,2},{0,1},{2,0},{1,0},{0,0}})ordered.insert(p);
    CHECK(vector<point>(ordered.begin(),ordered.end())==vector<point>({{0,0},{1,0},{2,0},{0,1},{0,2}}));
}

void check_angle_sort_order(){
    using point=geometry::_vec<>;
    vector<point> grid;for(int i=-3;i<=3;++i)for(int j=-3;j<=3;++j)grid.push_back({i,j});
    mt19937 rng(719);
    for(point center:vector<point>{{0,0},{1,-2},{-2,1}}){
        auto ray=[&](point p){long long dx=p.get_x()-center.get_x(),dy=p.get_y()-center.get_y(),g=gcd(abs(dx),abs(dy));return g?point{dx/g,dy/g}:point{0,0};};
        for(auto a:grid)for(auto b:grid)CHECK(angle_api::is_same(a,b,center)==(ray(a)!=point{0,0} && ray(a)==ray(b)));
        for(bool clock:{false,true})for(int trial=0;trial<30;++trial){
            auto input=grid;shuffle(input.begin(),input.end(),rng);auto expected=input;
            auto angle=[&](point p){long double dx=p.get_x()-center.get_x(),dy=p.get_y()-center.get_y();long double a=atan2l(clock?-dy:dy,dx);return a<0?a+2*acosl(-1.0L):a;};
            sort(expected.begin(),expected.end(),[&](point a,point b){
                long double aa=angle(a),ab=angle(b);if(fabsl(aa-ab)>1e-15L)return aa<ab;
                auto dist=[&](point p){long long dx=p.get_x()-center.get_x(),dy=p.get_y()-center.get_y();return dx*dx+dy*dy;};
                return dist(a)<dist(b);
            });
            auto direct=input;sort(direct.begin(),direct.end(),angle_api::cmp(center,clock));CHECK(direct==expected);
            angle_api::sort(input,center,clock);CHECK(input==expected);
        }
    }
}

namespace li_api=geometry::_li;
void check_li_api(){
    using point=pair<long long,long long>;using segment=pair<point,point>;using wide=__int128_t;
    using kind=li_api::kind;
    static_assert(same_as<decltype(li_api::on_segment(point{},point{},point{})),bool>);
    static_assert(same_as<decltype(li_api::on_segment(segment{},point{})),bool>);
    static_assert(same_as<decltype(li_api::intersect(point{},point{},point{},point{})),li_api::result>);
    static_assert(same_as<decltype(li_api::intersect(segment{},segment{})),li_api::result>);
    static_assert((int)kind::none==0 && (int)kind::touch==1 && (int)kind::cross==2 && (int)kind::overlap==3);
    auto on=[](point a,point b,point p){
        wide dx=(wide)b.first-a.first,dy=(wide)b.second-a.second;
        if(!dx && !dy)return p==a;
        wide px=(wide)p.first-a.first,py=(wide)p.second-a.second,dot=px*dx+py*dy;
        return dx*py-dy*px==0 && 0<=dot && dot<=dx*dx+dy*dy;
    };
    auto intersection=[&](point a,point b,point c,point d){
        if(a==b)return on(c,d,a)?kind::touch:kind::none;
        if(c==d)return on(a,b,c)?kind::touch:kind::none;
        wide rx=(wide)b.first-a.first,ry=(wide)b.second-a.second,sx=(wide)d.first-c.first,sy=(wide)d.second-c.second;
        wide qx=(wide)c.first-a.first,qy=(wide)c.second-a.second,den=rx*sy-ry*sx;
        if(den){
            auto inside=[&](wide v,bool strict){return den>0?(strict?0<v&&v<den:0<=v&&v<=den):(strict?den<v&&v<0:den<=v&&v<=0);};
            wide t=qx*sy-qy*sx,u=qx*ry-qy*rx;
            if(!inside(t,false) || !inside(u,false))return kind::none;
            return inside(t,true) && inside(u,true)?kind::cross:kind::touch;
        }
        if(qx*ry-qy*rx)return kind::none;
        auto coordinate=[&](point p){return rx?p.first:p.second;};
        auto [al,ar]=minmax({coordinate(a),coordinate(b)});
        auto [cl,cr]=minmax({coordinate(c),coordinate(d)});
        auto l=max(al,cl),r=min(ar,cr);
        if(l>r)return kind::none;
        return l==r?kind::touch:kind::overlap;
    };
    vector<point> grid;for(int i=-1;i<=1;++i)for(int j=-1;j<=1;++j)grid.push_back({i,j});
    for(auto a:grid)for(auto b:grid)for(auto p:grid){
        bool expected=on(a,b,p);
        CHECK(li_api::on_segment(a,b,p)==expected);CHECK(li_api::on_segment(segment{a,b},p)==expected);
        CHECK(li_api::on_segment(b,a,p)==expected);
        CHECK(li_api::on_segment(a,b,p)==li_api::intersect(a,b,p,p).touches());
    }
    auto verify=[&](point a,point b,point c,point d){
        auto expected=intersection(a,b,c,d);
        auto result=li_api::intersect(a,b,c,d);
        CHECK(result.type==expected);CHECK(li_api::intersect(segment{a,b},segment{c,d}).type==expected);
        CHECK(li_api::intersect(b,a,c,d).type==expected);CHECK(li_api::intersect(c,d,a,b).type==expected);
        CHECK(result.intersects()==(expected!=kind::none));CHECK(result.touches()==(expected==kind::touch));
        CHECK(result.proper()==(expected==kind::cross));CHECK(result.overlaps()==(expected==kind::overlap));
    };
    for(auto a:grid)for(auto b:grid)for(auto c:grid)for(auto d:grid)verify(a,b,c,d);
    mt19937_64 rng(441);auto p=[&](){return point{(long long)(rng()%2000000000001ULL)-1000000000000LL,(long long)(rng()%2000000000001ULL)-1000000000000LL};};
    for(int i=0;i<1000;++i)verify(p(),p(),p(),p());
    verify({LLONG_MIN,0},{LLONG_MAX,0},{0,-1},{0,1});
    CHECK(li_api::on_segment({LLONG_MIN,0},{LLONG_MAX,0},{0,0}));
    CHECK(!li_api::on_segment({LLONG_MIN,0},{LLONG_MAX,0},{0,1}));
    vector<point> polygon{{-2,-2},{2,-2},{2,2},{-2,2}};
    geometry::_polygon<> square(polygon);
    for(auto v:vector<point>{{0,0},{-2,-2},{2,2},{0,-2},{2,0},{0,2},{-2,0}})CHECK(square.contains(geometry::_vec<>(v)));
    for(auto v:vector<point>{{-3,0},{3,0},{0,3},{0,-3}})CHECK(!square.contains(geometry::_vec<>(v)));
}

void check_polygon_regressions(){
    using point=pair<long long,long long>;using G=geometry::_polygon<>;
    vector<point> large{{-2000000000000LL,-2},{2000000000000LL,-2},{2000000000000LL,2},{-2000000000000LL,2}};
    G large_poly(large);
    CHECK(large_poly.contains({0,0}));CHECK(!large_poly.contains({4000000000000LL,0}));
    vector<point> vertex{{-1,-2},{1000000000000LL,1},{-1,2}};
    G vertex_poly(vertex);
    CHECK(vertex_poly.contains({0,0}));
    vector<point> high{{-2,LLONG_MAX-2},{2,LLONG_MAX-2},{2,LLONG_MAX},{-2,LLONG_MAX}};
    G high_poly(high);
    CHECK(high_poly.contains({0,LLONG_MAX}));CHECK(high_poly.contains({0,LLONG_MAX-1}));
    CHECK(!high_poly.contains({3,LLONG_MAX}));
}

void check_polygon_locations(){
    using G=geometry::_polygon<>;using location=G::location;using point=geometry::pll;
    static_assert(same_as<decltype(G().locate(G::point{})),location>);
    static_assert(same_as<decltype(G().contains(G::point{})),bool>);
    auto verify=[&](const vector<point>& p,point q,location expected){
        G poly(p);G::point query(q);
        CHECK(poly.locate(query)==expected);CHECK(poly.contains(query)==(expected!=location::outside));
    };
    for(const auto& p:vector<vector<point>>{{},{{0,0}},{{0,0},{2,0}}})for(auto q:vector<point>{{0,0},{1,0},{1,1}})verify(p,q,location::outside);
    vector<vector<point>> shapes{
        {{0,0},{4,0},{4,4},{0,4}},{{0,0},{6,0},{6,6},{4,6},{4,2},{2,2},{2,6},{0,6}},
        {{0,2},{2,0},{4,2},{2,4}},{{0,0},{2,0},{4,0},{4,2},{4,4},{0,4}},
        {{0,0},{0,0},{4,0},{4,4},{0,4}},{{0,0},{2,0},{4,0}}
    };
    for(auto offset:vector<point>{{0,0},{1000000000000LL,1000000000000LL},{-1000000000000LL,-1000000000000LL},{LLONG_MAX-100,LLONG_MIN+100}}){
        for(auto p:shapes){
            for(auto& q:p){q.first+=offset.first;q.second+=offset.second;}
            for(int direction=0;direction<2;++direction){
                for(size_t rotation=0;rotation<p.size();++rotation){
                    for(int dx=-1;dx<=7;++dx)for(int dy=-1;dy<=7;++dy){
                        point q{offset.first+dx,offset.second+dy};auto expected=polygon_location_oracle(p,q);verify(p,q,expected);
                        auto closed=p;closed.push_back(closed.front());verify(closed,q,expected);
                    }
                    rotate(p.begin(),p.begin()+1,p.end());
                }
                reverse(p.begin(),p.end());
            }
        }
    }
    vector<point> grid;for(int px=-1;px<=1;++px)for(int py=-1;py<=1;++py)grid.push_back({px,py});
    for(size_t i=0;i<grid.size();++i)for(size_t j=i+1;j<grid.size();++j)for(size_t k=j+1;k<grid.size();++k){
        vector<point> triangle{grid[i],grid[j],grid[k]};
        for(int px=-2;px<=2;++px)for(int py=-2;py<=2;++py)verify(triangle,{px,py},polygon_location_oracle(triangle,{px,py}));
    }
    vector<point> wide_polygon{{LLONG_MIN,-1},{LLONG_MAX,-1},{LLONG_MAX,1},{LLONG_MIN,1}};
    verify(wide_polygon,{0,0},location::inside);verify(wide_polygon,{LLONG_MIN,0},location::boundary);verify(wide_polygon,{0,2},location::outside);
    vector<point> tall{{-1,LLONG_MIN},{1,LLONG_MIN},{1,LLONG_MAX},{-1,LLONG_MAX}};
    verify(tall,{0,0},location::inside);verify(tall,{0,LLONG_MAX},location::boundary);verify(tall,{0,LLONG_MIN},location::boundary);verify(tall,{2,0},location::outside);
    mt19937_64 rng(8127);
    for(int round=0;round<1000;++round){
        long long left=(long long)(rng()%4000000000001ULL)-2000000000000LL,bottom=(long long)(rng()%4000000000001ULL)-2000000000000LL;
        long long right=left+1+(long long)(rng()%20),top=bottom+1+(long long)(rng()%20);
        vector<point> p{{left,bottom},{right,bottom},{right,top},{left,top}};
        if(round&1)reverse(p.begin(),p.end());
        for(int i=0;i<16;++i){
            point q{left-2+(long long)(rng()%(right-left+5)),bottom-2+(long long)(rng()%(top-bottom+5))};
            auto expected=q.first<left || q.first>right || q.second<bottom || q.second>top?location::outside:
                q.first==left || q.first==right || q.second==bottom || q.second==top?location::boundary:location::inside;
            verify(p,q,expected);
        }
    }
}

void check_polygon_convex(){
    using G=geometry::_polygon<>;using location=G::location; using point=G::point;
    auto verify=[](span<const point> p,point q){
        G poly(p);G::point query(q);auto expected=poly.locate(query);
        CHECK(poly.locate_convex(query)==expected);
        CHECK(poly.contains_convex(query)==(expected!=location::outside));
    };
    const array<point,2> segment{{{0,0},{2,0}}};
    for(int n=0;n<=2;n++)verify(span<const point>(segment).first(n),{0,0});

    geometry::_ch<> hull;
    for(int mask=0;mask<(1<<9);mask++){
        hull.clear();
        for(int i=0;i<9;i++)if(mask&(1<<i))hull.add(2*(i%3),2*(i/3));
        hull.build();
        auto p=hull.ret();
        if(p.size()<3)continue;
        for(size_t shift=0;shift<p.size();shift++){
            for(int px=-1;px<=5;px++)for(int py=-1;py<=5;py++)verify(p,{px,py});
            rotate(p.begin(),p.begin()+1,p.end());
        }
    }

    const vector<point> far{{LLONG_MIN,0},{LLONG_MIN+2,0},{LLONG_MIN,2}};
    verify(far,{LLONG_MAX,0});
    const vector<point> wide{{LLONG_MIN,-1},{LLONG_MAX,-1},{LLONG_MAX,1},{LLONG_MIN,1}};
    verify(wide,{0,0}); verify(wide,{LLONG_MAX,0}); verify(wide,{0,2});
}

void check_ccw_api(){
    namespace ccw=geometry::_ccw;using point=pair<long long,long long>;using wide=__int128_t;
    static_assert(same_as<decltype(ccw::ret(point{},point{},point{})),int>);
    static_assert(same_as<decltype(ccw::ret(0,0,1,0,0,1)),int>);
    static_assert(same_as<decltype(ccw::cross(point{},point{},point{})),wide>);
    static_assert(same_as<decltype(ccw::cross(0,0,1,0,0,1)),wide>);
    geometry::_ch<> hull;
    auto verify=[&](point a,point b,point c){
        wide value=(wide)a.first*b.second+(wide)b.first*c.second+(wide)c.first*a.second;
        value-=(wide)a.second*b.first+(wide)b.second*c.first+(wide)c.second*a.first;
        int sign=(value>0)-(value<0);
        CHECK(ccw::cross(a,b,c)==value);
        CHECK(ccw::cross(a.first,a.second,b.first,b.second,c.first,c.second)==value);
        CHECK(ccw::ret(a,b,c)==sign);
        CHECK(ccw::ret(a.first,a.second,b.first,b.second,c.first,c.second)==sign);
        CHECK(ccw::cross(b,c,a)==value && ccw::cross(a,c,b)==-value);
        CHECK(geometry::_li::ccw(a,b,c)==sign);
    };
    vector<point> grid;for(int i=-1;i<=1;++i)for(int j=-1;j<=1;++j)grid.push_back({i,j});
    for(auto a:grid)for(auto b:grid)for(auto c:grid)verify(a,b,c);
    mt19937_64 rng(381);
    auto make_point=[&](){return point{(long long)(rng()%2000000000001ULL)-1000000000000LL,(long long)(rng()%2000000000001ULL)-1000000000000LL};};
    for(int i=0;i<2000;++i)verify(make_point(),make_point(),make_point());
    verify({LLONG_MIN,0},{LLONG_MAX,1},{0,2});
    CHECK(ccw::cross(-2000000000LL,-2000000000LL,2000000000LL,-2000000000LL,-2000000000LL,2000000000LL)==(wide)16000000000000000000ULL);
    CHECK(geometry::_li::intersect({-2,-2},{2,2},{-2,2},{2,-2}).proper());
    CHECK(geometry::_li::intersect({0,0},{2,0},{1,0},{3,0}).overlaps());
    CHECK(!geometry::_li::intersect({0,0},{2,0},{3,0},{4,0}).intersects());
    CHECK(geometry::_li::intersect({0,0},{1,1},{1,1},{2,0}).touches());
    CHECK(geometry::_li::intersect({1,1},{1,1},{0,0},{2,2}).touches());
    CHECK(!geometry::_li::intersect({1,2},{1,2},{0,0},{2,2}).intersects());
    for(auto p:vector<geometry::_vec<>>{{-2,0},{0,-2},{2,0},{0,2},{0,0},{-2,0}})hull.add(p);
    hull.build();CHECK(hull.ret()==vector<geometry::_vec<>>({{-2,0},{0,-2},{2,0},{0,2}}));
    hull.build();CHECK(hull.ret()==vector<geometry::_vec<>>({{-2,0},{0,-2},{2,0},{0,2}}));
}

void check_ccw_large_coordinates(){
    namespace ccw=geometry::_ccw;
    CHECK(ccw::ret(-2000000000LL,-2000000000LL,2000000000LL,-2000000000LL,-2000000000LL,2000000000LL)==1);
    CHECK(ccw::ret(-2000000000LL,-2000000000LL,-2000000000LL,2000000000LL,2000000000LL,-2000000000LL)==-1);
    CHECK(ccw::ret({-2000000000LL,-2000000000LL},{0,0},{2000000000LL,2000000000LL})==0);
    CHECK(ccw::ret({LLONG_MIN,0},{LLONG_MAX,1},{0,2})==1);
}

void check_dlog_small_moduli(){
    numeric_templates::_dlog d;
    CHECK(d.ret(1)==-1);
    d.build(0,1);
    CHECK(d.ret(-2)==0);
    for(int m = 2;m <= 40;m++)for(int a = 0;a < m;a++){
        d.build(a,m);
        vector<int> expected(m,-1);
        if(gcd(a,m)==1){
            int cur = 1, exponent = 0;
            do{
                expected[cur] = exponent++;
                cur = cur * a % m;
            }while(cur != 1);
        }
        for(int b = 0;b < m;b++)CHECK(d.ret(b)==expected[b]);
    }
}

void check_dlog_large_arithmetic(){
    constexpr long long p = 4294967291LL, q = 2147483647LL;
    numeric_templates::_dlog d(-1,p*q);
    CHECK(d.ret(p*q-1)==1);
    CHECK(d.ret(1)==0);
    CHECK(d.ret(2)==-1);
    CHECK(d.ret(q)==-1);

    d.build(p-1,p);
    CHECK(d.ret(p-1)==1);
    CHECK(d.ret(1)==0);

    constexpr long long mod=7450580596923828125LL;
    d.build(2,mod);
    for(long long k:{0LL,1LL,mod/5,mod/5*4-1}){
        auto target=numeric_templates::_dynamic_mint(2,mod).pow(k);
        CHECK(d.ret(target.get_value())==k);
    }
    constexpr long long prime=998244353;
    d.build(3,prime);
    for(long long k:{0LL,1LL,17LL,123456789LL,prime-2,prime-1,prime+1}){
        auto target=numeric_templates::_dynamic_mint(3,prime).pow(k);
        CHECK(d.ret(target.get_value())==k%(prime-1));
    }
    d.build(5,1LL<<62);
    CHECK(d.ret(1776141834606079005LL)==(1LL<<59)+123);
    CHECK(d.ret(1)==0);
    CHECK(d.ret(3)==-1);
}

void check_dlog_normalized_target(){
    numeric_templates::_dlog d;
    for(auto [a,b,p,expected]:vector<tuple<long long,long long,long long,long long>>{
        {2,8,7,0},{2,15,7,0},{2,-6,7,0},{2,-13,7,0},
        {2,9,7,1},{2,-5,7,1},{2,11,7,2},{2,-3,7,2},
        {2,10,7,-1},{2,-4,7,-1},{2,7,7,-1},
        {2,LLONG_MAX-6,7,0},{2,LLONG_MIN+2,7,0},
        {2,14,13,0},{2,-11,13,1},{3,16,13,1},{3,-4,13,2},{3,15,13,-1}}){
        d.build(a,p);
        CHECK(d.ret(b)==expected);
    }
}

void check_vec_dot(){
    using V=geometry::_vec<>;using point=geometry::pll;using wide=__int128_t;
    static_assert(same_as<decltype(V().dot(V())),wide>);
    CHECK(V(2,1).in_box({3,1},{2,-1}) && !V(1,0).in_box({3,1},{2,-1}));
    CHECK(V(1,1).cross({1,4},{3,1})==-6);
    auto vectors=[&](point a,point b){
        wide expected=(wide)a.first*b.first+(wide)a.second*b.second;
        CHECK(V(a).dot(V(b))==expected);CHECK(V(b).dot(V(a))==expected);
        CHECK(V(point{},a).dot(V(point{},b))==expected);
    };
    auto points=[&](point l,point m,point r){
        wide expected=((wide)l.first-m.first)*((wide)r.first-m.first)+((wide)l.second-m.second)*((wide)r.second-m.second);
        CHECK(V(m,l).dot(V(m,r))==expected);CHECK(V(m,r).dot(V(m,l))==expected);
        CHECK((V(l)-V(m)).dot(V(r)-V(m))==expected);
    };
    vector<point> grid;for(int px=-2;px<=2;++px)for(int py=-2;py<=2;++py)grid.push_back({px,py});
    for(auto a:grid)for(auto b:grid)vectors(a,b);
    for(auto l:grid)for(auto m:grid)for(auto r:grid)points(l,m,r);
    vectors({4000000000LL,0},{4000000000LL,0});
    vectors({4000000000LL,4000000000LL},{4000000000LL,-4000000000LL});
    vectors({LLONG_MAX,LLONG_MAX},{LLONG_MAX,-LLONG_MAX});
    vectors({LLONG_MIN,LLONG_MIN},{-1,1});vectors({LLONG_MIN,0},{1,0});vectors({LLONG_MAX,0},{1,0});
    points({-4000000000LL,4000000000LL},{0,0},{-4000000000LL,-4000000000LL});
    points({LLONG_MIN,LLONG_MIN},{0,0},{-1,1});points({LLONG_MIN,0},{1,0},{1,1});
    points({LLONG_MIN,0},{0,0},{1,0});points({-LLONG_MAX,0},{0,0},{-1,0});
    for(long long offset:{1000000000000LL,-1000000000000LL}){
        points({offset-2,offset+1},{offset,offset},{offset+3,offset+4});
    }
    mt19937_64 rng(1954);auto point_value=[&](){return point{(long long)(rng()%2000000001ULL)-1000000000LL,(long long)(rng()%2000000001ULL)-1000000000LL};};
    for(int i=0;i<2000;++i){auto l=point_value(),m=point_value(),r=point_value();vectors(l,r);points(l,m,r);}
}

void check_polygon_area_translated(){
    using G=geometry::_polygon<>;
    using F=numeric_templates::_frac<>;
    geometry::_polygon<F> q;
    CHECK(q.area()==0);
    q.add(0,0);q.add(F(1,2),0);CHECK(q.area()==0);
    q.add(0,F(1,3));CHECK(fabsl(q.area()-1.L/12)<1e-18L);
    F tiny(1,(__int128_t)1<<80);
    q.clear();q.add(0,0);q.add(tiny,0);q.add(0,tiny);
    CHECK(q.area()==ldexpl(1.L,-161));
    CHECK(q.centroid()->get_x()==ldexpl(1.L,-80)/3);
    G concave;
    for(auto v:vector<G::point>{{0,0},{4,0},{4,4},{2,1},{0,4}})concave.add(v);
    CHECK(concave.area()==10);
    for(long long offset:{1000000000000LL,-1000000000000LL,0LL}){
        for(long long width:{1LL,2000000000LL}){
            vector<pair<long long,long long>> polygon{{offset,offset},{offset+width,offset},{offset+width,offset+1},{offset,offset+1}};
            for(int rotation=0;rotation<4;rotation++){
                CHECK(G(polygon).area2()==2*width && G(polygon).area()==width);
                reverse(polygon.begin(),polygon.end());CHECK(G(polygon).area2()==2*width && G(polygon).area()==width);
                reverse(polygon.begin(),polygon.end());rotate(polygon.begin(),polygon.begin()+1,polygon.end());
            }
        }
    }
    vector<geometry::pll> big{{0,0},{4000000000LL,0},{0,4000000000LL}};
    CHECK(G(big).area2()==(__int128_t)4000000000LL*4000000000LL);
    vector<pair<long long,long long>> empty;CHECK(G(empty).area2()==0);
    vector<pair<long long,long long>> triangle{{0,0},{3,0},{0,1}};CHECK(G(triangle).area2()==3);
}

void check_lcs_build_api(){
    offline::_lcs lcs;
    static_assert(is_same_v<decltype(lcs.ret()),int>);
    const auto& read=lcs;
    CHECK(read.ret()==0);CHECK(read.track().empty());
    lcs.build("abcde","ace");CHECK(lcs.ret()==3);CHECK(lcs.track()=="ace");
    CHECK(read.ret()==3);CHECK(read.track()=="ace");
    lcs.build("abc","xyz");CHECK(lcs.ret()==0);CHECK(lcs.track().empty());
    lcs.build("","abc");CHECK(lcs.ret()==0);CHECK(lcs.track().empty());
    lcs.build("abc","");CHECK(lcs.ret()==0);CHECK(lcs.track().empty());
    lcs.build("a","aa");CHECK(lcs.ret()==1);CHECK(lcs.track()=="a");
    string first="ab",second="ac";lcs.build(first,second);lcs.build(second,first);
    first.clear();second.clear();CHECK(lcs.ret()==1);CHECK(lcs.track()=="a");
    lcs.build("ab","ab");CHECK(lcs.ret()==2);CHECK(lcs.track()=="ab");
    string a("a\0b",3),b("\0b",2);lcs.build(a,b);CHECK(lcs.ret()==2);CHECK(lcs.track()==b);
    lcs.build("","");CHECK(lcs.ret()==0);CHECK(lcs.track().empty());
    CHECK(read.ret()==0);CHECK(read.track().empty());
    static_assert(same_as<decltype(read.track()),const string&>);
    CHECK(offline::_lcs::length(a,b)==2 && offline::_lcs::length(b,a)==2);
    CHECK(offline::_lcs::length("",a)==0);
    lcs.build("ab","ba");CHECK(read.track()=="b");
    lcs.build(read.track(),"abc");CHECK(read.track()=="b");
    mt19937 rng(215);
    for(int i=0;i<200;i++){
        string s(rng()%30,'a'),t(rng()%30,'a');
        for(auto& c:s)c+=rng()%4;
        for(auto& c:t)c+=rng()%4;
        lcs.build(s,t);
        CHECK(offline::_lcs::length(s,t)==lcs.ret());
        for(auto& text:{s,t}){
            size_t j=0;
            for(char c:text)if(j<read.track().size() && c==read.track()[j])j++;
            CHECK(j==read.track().size());
        }
    }
    offline::_lcs seeded("banana","ana");CHECK(seeded.ret()==3);CHECK(seeded.track()=="ana");
    seeded.build("ab","ab");CHECK(seeded.ret()==2);CHECK(seeded.track()=="ab");
}

void check_string_build_api(){
    string s="ababa";vector<long long> v{1,2,1,2,1};
    strings::_kmp<> kmp;strings::_sa<> sa;strings::_mnc<> mnc;strings::_z<> z;
    auto verify=[&]{
        CHECK(kmp.fail()==vector<int>({0,0,1,2,3}));
        CHECK(sa.get_sa()==vector<int>({4,2,0,3,1}));
        CHECK(mnc.cnt()==9 && mnc.max_len()==5);
        CHECK(z.result()==vector<int>({5,0,3,0,1}));
    };
    kmp.build(s);sa.build(s);mnc.build(s);z.build(s);verify();
    kmp.build(span<const long long>(v));sa.build(span<const long long>(v));mnc.build(span<const long long>(v));z.build(span<const long long>(v));verify();
    kmp.clear();sa.clear();mnc.clear();z.clear();
    CHECK(kmp.fail().empty() && z.result().empty());
    CHECK(sa.get_sa().empty() && sa.get_pos().empty() && sa.get_lcp().empty());
    CHECK(sa.distinct_count()==0 && sa.longest()==make_pair(0,-1));
    CHECK(mnc.get_rad().empty() && mnc.cnt()==0 && mnc.longest()==make_pair(0,-1));
    kmp.build(s);sa.build(s);mnc.build(s);z.build(s);verify();
    string empty;
    kmp.build(empty);sa.build(empty);mnc.build(empty);z.build(empty);
    CHECK(kmp.fail().empty());CHECK(sa.get_sa().empty());CHECK(mnc.cnt()==0);CHECK(z.result().empty());
    kmp.build(s);sa.build(s);mnc.build(s);z.build(s);verify();
    span<const long long> no_values;
    kmp.build(no_values);sa.build(no_values);mnc.build(no_values);z.build(no_values);
    CHECK(kmp.fail().empty());CHECK(sa.get_sa().empty());CHECK(mnc.cnt()==0);CHECK(z.result().empty());
    kmp.build(span<const long long>(v));sa.build(span<const long long>(v));mnc.build(span<const long long>(v));z.build(span<const long long>(v));verify();
}

void check_suffix_array_bytes(){
    vector<string> inputs;
    string example;example.push_back(char(255));example.push_back('a');inputs.push_back(example);
    inputs.push_back("");inputs.push_back("banana");inputs.push_back("aaaa");inputs.emplace_back("a\0b\0a",5);
    string bytes;for(int i=0;i<256;i++)bytes.push_back(char(i));inputs.push_back(bytes);
    reverse(bytes.begin(),bytes.end());inputs.push_back(bytes);
    mt19937 rng(418);
    for(int trial=0;trial<50;trial++){
        string s;for(int i=0,n=rng()%40;i<n;i++)s.push_back(char(array<int,5>{0,97,127,128,255}[rng()%5]));
        inputs.push_back(s);
    }
    auto verify=[&](const string& s,const auto& sa){
        int n=s.size();vector<int> expected(n);iota(expected.begin(),expected.end(),0);
        sort(expected.begin(),expected.end(),[&](int a,int b){return s.compare(a,string::npos,s,b,string::npos)<0;});
        CHECK(sa.get_sa()==expected);
        vector<int> lcp(n);
        for(int i=0;i<n;i++){
            CHECK(sa.get_pos()[expected[i]]==i);
            if(i+1==n)continue;
            int a=expected[i],b=expected[i+1];
            while(a+lcp[i]<n&&b+lcp[i]<n&&s[a+lcp[i]]==s[b+lcp[i]])lcp[i]++;
        }
        CHECK(sa.get_lcp()==lcp);
    };
    strings::_sa<> reusable;
    for(int n=0;n<=9;n++)for(int mask=0;mask<(1<<n);mask++){
        string s(n,'a');
        for(int i=0;i<n;i++)s[i]+=(mask>>i)&1;
        reusable.build(s);
        set<string> unique;int start=0,len=0;
        for(int i=0;i<n;i++)for(int j=i;j<n;j++){
            string part=s.substr(i,j-i+1);
            unique.insert(part);
            if(j-i+1>len && s.find(part,i+1)!=string::npos)start=i,len=j-i+1;
        }
        CHECK(reusable.distinct_count()==(long long)unique.size());
        CHECK(reusable.max_len()==len && reusable.longest()==make_pair(start,start+len-1));
    }
    reusable.clear();CHECK(reusable.distinct_count()==0 && reusable.longest()==make_pair(0,-1));
    for(const auto& s:inputs){
        verify(s,strings::_sa<>(s));verify(s,strings::_sa<unsigned char>(s));
        reusable.build(s);verify(s,reusable);reusable.build(s);verify(s,reusable);
    }
    vector<int> signed_values{-1,97,-2};strings::_sa<int> numeric{span<const int>(signed_values)};
    CHECK(numeric.get_sa()==vector<int>({2,0,1}));
}

int main(){
    int failures = 0;
    for(auto [name, test] : vector<pair<string,void(*)()>>{
        {"vec",check_vec},{"circle",check_circle},{"segment",check_segment},{"polygon",check_polygon},
        {"matrix",check_matrix},{"gauss",check_gauss},
        {"gcd",check_gcd},
        {"kmp_policy",check_kmp_policy},{"kmp_go",check_kmp_go},{"rc_split",check_rc_split},{"rc_precision_and_ties",check_rc_precision_and_ties},{"ch_api",check_ch_api},{"gf2",check_gf2},{"gf2_row_api",check_gf2_row_api},{"gf2_basis",check_gf2_basis},{"xor_basis",check_xor_basis},{"xor_basis_merge_kth",check_xor_basis_merge_kth},{"fixed_comb",check_fixed_comb},{"fixed_matrix",check_fixed_matrix},{"floor_sum",check_floor_sum},{"fixed_mint",check_fixed_mint},{"es",check_es},{"ls",check_ls},{"dynamic_mint",check_dynamic_mint},{"dynamic_mint_unsigned",check_dynamic_mint_unsigned},{"crt",check_crt},{"crt_dependents",check_crt_dependents},{"fft_arrays",check_fft_arrays},{"fft_span",check_fft_span},{"fft_precision",check_fft_precision},{"fft_output",check_fft_output},{"fft_carry",check_fft_carry},{"manacher_values",check_manacher_values},{"manacher",check_manacher},{"cht",check_cht},{"pollard_one",check_pollard_one},{"pollard_brent",check_pollard_brent},{"line_same",check_line_same},{"line_extended",check_line_extended},
        {"multinomial",check_multinomial},{"catalan",check_catalan},
        {"quotient",check_quotient},{"lucas",check_lucas},{"comb_crt",check_comb_crt},{"xor_thresholds",check_xor_thresholds},{"bcc_parallel",check_bcc_parallel},{"alphabet_policies",check_alphabets},{"sparse_trie",check_sparse_trie},
        {"lift_large_cost",check_lift_large_cost},{"binary_search_large_bounds",check_binary_search_large_bounds},
        {"ternary_search_large_bounds",check_ternary_search_large_bounds},{"real_ternary_search_large_bounds",check_real_ternary_search_large_bounds},{"frac_api",check_frac_api},{"frac_arithmetic",check_frac_arithmetic},{"frac_pow",check_frac_pow},{"angle_sort_api",check_angle_sort_api},{"angle_sort_order",check_angle_sort_order},{"li_api",check_li_api},{"polygon_regressions",check_polygon_regressions},{"polygon_locations",check_polygon_locations},{"ccw_api",check_ccw_api},{"ccw_large_coordinates",check_ccw_large_coordinates},{"vec_dot",check_vec_dot},
        {"polygon_convex",check_polygon_convex},
        {"dlog_small_moduli",check_dlog_small_moduli},{"dlog_large_arithmetic",check_dlog_large_arithmetic},
        {"dlog_normalized_target",check_dlog_normalized_target},{"polygon_area_translated",check_polygon_area_translated},
        {"suffix_array_bytes",check_suffix_array_bytes},{"string_build_api",check_string_build_api},{"lcs_build_api",check_lcs_build_api}}){
        try { test(); cout << "PASS " << name << '\n'; }
        catch(const exception& e){ ++failures; cerr << "FAIL " << name << ": " << e.what() << '\n'; }
    }
    cout << checks << " bug-regression checks, " << failures << " failed groups\n";
    return failures != 0;
}
