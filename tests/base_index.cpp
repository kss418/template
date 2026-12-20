#include <bits/stdc++.h>
namespace range_templates {
#include "../Segtree.cpp"
}
namespace sets {
#include "../DSU.cpp"
}
namespace graphs {
using sets::_uf;
#include "../Graph.cpp"
}
namespace flows {
#include "../Flow.cpp"
}
namespace paths {
#include "../Shortest_Path.cpp"
}
namespace numbers_life {
#include "../Number_Theory.cpp"
}
namespace geometry_life {
using numbers_life::_frac_t;
#include "../Geometry.cpp"
}
namespace offline {
#include "../Others.cpp"
}
using namespace std;
static int checks = 0;
#define CHECK(c) do { ++checks; if (!(c)) throw runtime_error(string("line ") + to_string(__LINE__) + ": " + #c); } while (0)
class uf_leaf_policy{
public:
    class node{
    public:
        long long v;
        node(long long v):v(v){}
    };
    static node leaf(){ return {7}; }
    static void merge(node& a, node& b){ a.v += b.v; }
};
static_assert(!is_default_constructible_v<uf_leaf_policy::node>);
static_assert(is_convertible_v<sets::_uf_value<uf_leaf_policy>&,sets::_uf&>);
class uf_consuming_policy{
public:
    using node=uf_leaf_policy::node;
    static node leaf(){return {7};}
    static void merge(node& a,node& b){a.v+=b.v;b.v=0;}
};
class sum_mo {
public:
    class node {
    public:
        long long v;
        node(long long v):v(v){}
    };
    using ret=node;
    static node leaf(){return {0};}
    static ret id(){return {0};}
    static void push_front(int,const node& v,ret& cur){cur.v+=v.v;}
    static void push_back(int i,const node& v,ret& cur){push_front(i,v,cur);}
    static void pop_front(int,const node& v,ret& cur){cur.v-=v.v;}
    static void pop_back(int i,const node& v,ret& cur){pop_front(i,v,cur);}
};
class lift_sum {
public:
    class node {
    public:
        long long v;
        node(long long v):v(v){}
    };
    using cost=long long;
    static node id(){return {0};}
    static node lift(cost v){return {v};}
    static node merge(const node&a,const node&b){return {a.v+b.v};}
};
class product_mo{
public:
    class node{
    public:
        long long v;
        node(long long v):v(v){}
    };
    class ret{
    public:
        long long v;int size;
        ret(long long v,int size):v(v),size(size){}
    };
    static node leaf(){return {2};}
    static ret id(){return {1,0};}
    static void push_front(int,const node& v,ret& cur){cur.v=cur.v*v.v%101;++cur.size;}
    static void push_back(int i,const node& v,ret& cur){push_front(i,v,cur);}
    static void pop_front(int,const node& v,ret& cur){
        long long inverse=1;
        for(int i=0;i<99;++i)inverse=inverse*v.v%101;
        cur.v=cur.v*inverse%101;--cur.size;
    }
    static void pop_back(int i,const node& v,ret& cur){pop_front(i,v,cur);}
};
static_assert(!is_default_constructible_v<offline::mos_policy::node>);
static_assert(!is_default_constructible_v<offline::mos_policy::ret>);
static_assert(!is_default_constructible_v<product_mo::node>);
static_assert(!is_default_constructible_v<product_mo::ret>);
void check_mos_factories(bool base){
    int n=base+8;offline::_mos<product_mo> mo(n,2,base);
    vector<long long> values(n+1,2);vector<pair<int,int>> queries;
    auto check_leaf=[&](int first){
        for(int i=first;i<=n;++i)mo.add(i,i);
        mo.build();CHECK(mo.get_result().size()==n-first+1);
        for(const auto& ans:mo.get_result())CHECK(ans.v==2 && ans.size==1);
    };
    check_leaf(base);mo.clear(n,2,base);
    mo.build();CHECK(mo.get_result().empty());
    mt19937 rng(714+base);
    for(int i=0;i<100;++i){int l=base+rng()%9,r=base+rng()%9;if(l>r)swap(l,r);mo.add(l,r);queries.push_back({l,r});}
    auto verify=[&](){
        mo.build();CHECK(mo.get_result().size()==queries.size());
        for(size_t i=0;i<queries.size();++i){
            auto[l,r]=queries[i];long long value=1;
            for(int j=l;j<=r;++j)value=value*values[j]%101;
            CHECK(mo.get_result()[i].v==value);CHECK(mo.get_result()[i].size==r-l+1);
        }
    };
    verify();verify();
    for(int i=base;i<=n;i+=2){values[i]=3+i;mo.set(i,{values[i]});}
    mo.add(base,n);queries.push_back({base,n});verify();verify();
    mo.clear(n,0,!base);CHECK(mo.get_result().empty());mo.build();CHECK(mo.get_result().empty());
    check_leaf(!base);mo.clear(n,0,!base);
    mo.add(!base,n);mo.build();long long expected=1;
    for(int i=!base;i<=n;++i)expected=expected*2%101;
    CHECK(mo.get_result()[0].v==expected);CHECK(mo.get_result()[0].size==n-int(!base)+1);
    mo.clear(0,0,1);mo.build();mo.build();CHECK(mo.get_result().empty());
    mo.clear(0,0,0);mo.add(0,0);mo.build();CHECK(mo.get_result()[0].v==2);CHECK(mo.get_result()[0].size==1);
    offline::_mos<> defaults;defaults.build();CHECK(defaults.get_result().empty());
    defaults.clear(n,2,base);
    for(int i=base;i<=n;i++)defaults.set(i,{i-base-2});
    CHECK(defaults.add(n,n)==0);CHECK(defaults.add(base,n)==1);
    defaults.build();
    CHECK(defaults.get_result(0).v==6 && defaults.get_result(1).v==18);
    defaults.set(base,{8});CHECK(defaults.add(base,base+1)==2);
    defaults.build();
    CHECK(defaults.get_result(1).v==28 && defaults.get_result(2).v==7);
    CHECK(&defaults.get_result(0)==&defaults.get_result()[0]);
}
class pbs_sum_policy{
public:
    class query{
    public:
        long long limit;bool prefix;
        query(long long limit,bool prefix):limit(limit),prefix(prefix){}
    };
    static inline vector<long long> values;
    static inline long long lower=0,sum=0;
    static inline int position=0,resets=0;
    static void reset(){sum=0;position=0;++resets;}
    static void apply(long long t){
        CHECK(position<(int)values.size());CHECK(t==lower+position);
        sum+=values[position++];
    }
    static bool check(const query& q){return q.prefix?sum<=q.limit:sum>=q.limit;}
};
static_assert(!is_default_constructible_v<pbs_sum_policy::query>);

void check_pbs_range(bool first,long long lo,int width,unsigned seed){
    mt19937 rng(seed);long long hi=lo+(width-1);
    pbs_sum_policy::lower=lo;pbs_sum_policy::values.assign(width,0);
    for(auto& value:pbs_sum_policy::values)value=rng()%4;
    long long total=accumulate(all(pbs_sum_policy::values),0LL);
    offline::_pbs<pbs_sum_policy> tree(lo,hi);
    vector<long long> limits={-1,0,1,3,total,total+1};
    for(int i=0;i<8;++i)limits.push_back((int)(rng()%(total+4))-1);
    for(int i=0;i<(int)limits.size();++i)CHECK(tree.add({limits[i],!first})==i);
    auto verify=[&](){
        pbs_sum_policy::sum=99999;pbs_sum_policy::position=999;
        int resets=pbs_sum_policy::resets;tree.build(first);CHECK(pbs_sum_policy::resets>resets);
        const auto& result=as_const(tree).get_result();CHECK(result.size()==limits.size());
        for(size_t i=0;i<limits.size();++i){
            long long expected=first?hi+1:lo-1,sum=0;
            for(int offset=0;offset<width;++offset){
                sum+=pbs_sum_policy::values[offset];
                bool ok=first?sum>=limits[i]:sum<=limits[i];
                if(ok){expected=lo+offset;if(first)break;}
            }
            CHECK(result[i]==expected && tree.get_result(i)==expected);
        }
    };
    verify();verify();
    pbs_sum_policy::values[0]+=2;
    CHECK(tree.add({total+2,!first})==(int)limits.size());limits.push_back(total+2);verify();
    tree.clear(lo,hi);limits={0};CHECK(tree.add({0,!first})==0);verify();
    tree.clear();tree.build(first);CHECK(tree.get_result().empty());
    CHECK(tree.add({0,!first})==0);tree.build(first);CHECK(tree.get_result()==vector<long long>{first?0:-1});
}

class pbs_connect_policy{
public:
    class query{
    public:
        int a,b;
        query(int a,int b):a(a),b(b){}
    };
    static inline int n=0;static inline bool base=1;
    static inline sets::_uf uf;
    static inline vector<pair<int,int>> edges;
    static void reset(){uf.clear(n,base);}
    static void apply(long long t){if(t){auto[a,b]=edges[t-1];uf.merge(a,b);}}
    static bool check(const query& q){return uf.same(q.a,q.b);}
};

void check_pbs_connect(bool base,unsigned seed){
    mt19937 rng(seed);int n=base+5,m=8;
    pbs_connect_policy::base=base;pbs_connect_policy::n=n;pbs_connect_policy::edges.clear();
    for(int i=0;i<m;++i)pbs_connect_policy::edges.push_back({base+(int)(rng()%6),base+(int)(rng()%6)});
    offline::_pbs<pbs_connect_policy> tree(0,m);
    vector<pbs_connect_policy::query> queries;
    for(int a=base;a<=n;++a)for(int b=base;b<=n;++b){
        CHECK(tree.add({a,b})==(int)queries.size());queries.emplace_back(a,b);
    }
    auto verify=[&](){
        tree.build();const auto& result=as_const(tree).get_result();CHECK(result.size()==queries.size());
        for(size_t id=0;id<queries.size();++id){
            auto q=queries[id];long long expected=m+1;
            for(int t=0;t<=m;++t){
                vector<vector<int>> adj(n+1);
                for(int i=0;i<t;++i){auto[a,b]=pbs_connect_policy::edges[i];adj[a].push_back(b);adj[b].push_back(a);}
                vector<bool> seen(n+1);queue<int> bfs;bfs.push(q.a);seen[q.a]=true;
                while(!bfs.empty()){int cur=bfs.front();bfs.pop();for(int next:adj[cur])if(!seen[next]){seen[next]=true;bfs.push(next);}}
                if(seen[q.b]){expected=t;break;}
            }
            CHECK(result[id]==expected);
        }
    };
    verify();verify();CHECK(tree.add({base,n})==36);queries.emplace_back(base,n);
    swap(pbs_connect_policy::edges.front(),pbs_connect_policy::edges.back());verify();
    tree.clear(0,0);CHECK(tree.add({base,n})==0);tree.build();CHECK(tree.get_result()==vector<long long>{1});
}

void check_pbs(){
    for(bool first:{false,true})for(long long lo:{-11LL,0LL,1LL,1000000000000LL,-1000000000000LL}){
        for(int width:{1,2,9})check_pbs_range(first,lo,width,721+width);
    }
    check_pbs_range(true,LLONG_MIN,5,31);check_pbs_range(false,LLONG_MAX-4,5,41);
    for(bool base:{false,true})for(unsigned seed=1;seed<=8;++seed)check_pbs_connect(base,seed);
    pbs_sum_policy::lower=0;pbs_sum_policy::values.assign(8,1);
    offline::_pbs<pbs_sum_policy> early(0,7);
    int id=early.add({1,false});early.build();
    CHECK(early.get_result(id)==0 && pbs_sum_policy::position==1);
    offline::_pbs<> empty;empty.build();CHECK(empty.get_result().empty());
    CHECK(empty.add({0})==0);empty.build();CHECK(empty.get_result()==vector<long long>{0});
    empty.clear(2,2);CHECK(empty.add({0})==0);empty.build();CHECK(empty.get_result()==vector<long long>{3});
    empty.build(0);CHECK(empty.get_result()==vector<long long>{1});
}

void check_ranges(bool base){
    const int n=4, first=base, count=n-first+1;
    long long total=0;
    vector<range_templates::monoid::node> a(n+1,range_templates::monoid::leaf());
    vector<range_templates::action::node> lazy_a(n+1,range_templates::action::leaf());
    vector<range_templates::group::node> group_a(n+1,range_templates::group::leaf());
    vector<long long> sorted_a(n+1);
    for(int i=0;i<=n;++i){a[i]={i+1};lazy_a[i]={i+1,1};group_a[i]={i+1};sorted_a[i]={i+1};if(i>=first)total+=i+1;}
    range_templates::_seg<> seg(span<const range_templates::monoid::node>(a),base);
    range_templates::_prop<> prop(span<const range_templates::action::node>(lazy_a),base);
    range_templates::_fw<> fw(span<const range_templates::group::node>(group_a),base);
    range_templates::_mt<> mt(sorted_a,base);
    CHECK(seg.query(-5,n+5).v==total);CHECK(prop.query(-5,n+5).v==total);CHECK(fw.query(-5,n+5).v==total);
    CHECK(mt.geq(-5,n+5,{0})==count);CHECK(fw.pre(first-1).v==0);
    auto zero=[](const auto&v){return v.v<=0;};
    CHECK(seg.max_right(first,zero)==first-1);CHECK(seg.max_right(n,zero)==n-1);
    CHECK(seg.min_left(first,zero)==first+1);CHECK(seg.min_left(n,zero)==n+1);
    CHECK(prop.max_right(n,zero)==n-1);CHECK(prop.min_left(first,zero)==first+1);
    prop.update(first,n,{2});CHECK(prop.query(first,n).v==total+2*count);
    range_templates::_pst_diff<> pst(n,base);int root=0;
    for(int i=first;i<=n;++i)root=pst.set(root,i,{i+1});
    CHECK(pst.query(root,-5,n+5).v==total);CHECK(pst.query(0,first,n).v==0);
    CHECK(pst.diff_query(0,root,first,n).v==total);
    CHECK(pst.diff_max_right(0,root,n,zero)==n-1);CHECK(pst.diff_min_left(0,root,first,zero)==first+1);
    range_templates::_fw2d<> fw2(n,n,base);for(int i=first;i<=n;++i)for(int j=first;j<=n;++j)fw2.update(i,j,{1});
    CHECK(fw2.query(-5,-5,n+5,n+5).v==count*count);
    CHECK(fw2.pre(first-1,n).v==0);
    offline::_mos<sum_mo> mo(n,0,base);for(int i=0;i<=n;++i)mo.set(i,{i+1});mo.add(first,n);mo.add(n,n);mo.build();
    CHECK(mo.get_result()[0].v==total);CHECK(mo.get_result()[1].v==n+1);
    seg.clear(n,!base);seg.set(!base,{7});CHECK(seg.query(-5,n+5).v==7);
    pst.clear(n,!base);CHECK(pst.node_count()==0);
}
void check_sets(bool base){
    int n=4, first=base, count=n-first+1;
    sets::_uf uf(n,base);CHECK(uf.count()==count);CHECK(uf.merge(first,n));CHECK(uf.count()==count-1);CHECK(uf.same(first,n));
    uf.clear(n,!base);CHECK(uf.count()==n-int(!base)+1);
    sets::_uf_value<uf_leaf_policy> meta(n,base);
    for(int i=first;i<=n;++i)CHECK(meta.get(i).v==7);
    CHECK(meta.merge(first,first+1));CHECK(meta.get(first+1).v==14);
    CHECK(meta.merge(n,first+1));CHECK(meta.get(n).v==21);CHECK(meta.size(n)==3);
    CHECK(!meta.merge(first,n));CHECK(meta.get(first).v==21);
    meta.set(n,{25});CHECK(meta.get(first+1).v==25);
    CHECK(meta.merge(first+2,n));CHECK(meta.get(first+2).v==32);
    meta.clear(n,base);CHECK(meta.count()==count);
    for(int i=first;i<=n;++i){CHECK(meta.get(i).v==7);CHECK(meta.size(i)==1);}
    meta.clear(0,1);CHECK(meta.count()==0);
    meta.clear(0,0);CHECK(meta.count()==1);CHECK(meta.get(0).v==7);
    CHECK(!meta.merge(0,0));CHECK(meta.get(0).v==7);
    sets::_wuf w(n,base);w.merge(first,n,9);
    auto difference=w.diff(first,n);
    CHECK(!difference.disconnected()&&!difference.inconsistent());CHECK(difference.get_value()==9);
    w.clear(n,!base);CHECK(!w.same(!base,n));
    sets::_ufset intervals(n,base);CHECK(intervals.count()==count);CHECK(intervals.prv(first)==first-1);CHECK(intervals.nxt(n)==n+1);
    CHECK(intervals.merge_nxt(first));CHECK(intervals.same(first,first+1));CHECK(intervals.prv(first+1)==first-1);CHECK(intervals.nxt(first)==first+2);
}
void check_ufset(bool base){
    auto intervals=[](sets::_ufset& uf){
        vector<pair<int,int>> ret;
        uf.it_interval([&](int l,int r){ret.emplace_back(l,r);});
        return ret;
    };
    auto verify=[&](sets::_ufset& uf,int n,const vector<int>& component){
        set<int> components;for(int i=base;i<=n;i++)components.insert(component[i]);
        CHECK(uf.count()==(int)components.size());
        if(!components.empty()){
            CHECK(!uf.merge_prv(base));CHECK(!uf.merge_nxt(n));CHECK(uf.count()==(int)components.size());
        }
        CHECK(uf.find(base-1)==int(base)-1);CHECK(uf.find(n+1)==n+1);
        CHECK(uf.left(base-1)==int(base)-1);CHECK(uf.right(base-1)==int(base)-1);
        CHECK(uf.left(n+1)==n+1);CHECK(uf.right(n+1)==n+1);
        vector<int> roots;as_const(uf).it_root([&](int root){CHECK(as_const(uf).root(root));roots.push_back(root);});
        CHECK(roots.size()==components.size());CHECK(is_sorted(roots.begin(),roots.end()));
        CHECK(adjacent_find(roots.begin(),roots.end())==roots.end());
        auto ranges=intervals(uf);CHECK(ranges.size()==roots.size());
        int next=base;
        for(auto [l,r]:ranges){
            CHECK(l==next);CHECK(l<=r && r<=n);
            for(int i=l;i<=r;i++) CHECK(component[i]==component[l]);
            CHECK(r==n || component[r+1]!=component[l]);
            next=r+1;
        }
        CHECK(next==n+1);
        for(int i=base;i<=n;i++){
            int left=n+1,right=base-1,size=0;
            for(int j=base;j<=n;j++)if(component[i]==component[j]){left=min(left,j);right=max(right,j);size++;}
            CHECK(size==right-left+1);CHECK(uf.size(i)==size);CHECK(as_const(uf).root(i)==(uf.find(i)==i));
            CHECK(uf.left(i)==left);CHECK(uf.right(i)==right);
            CHECK(uf.prv(i)==uf.find(left-1));CHECK(uf.nxt(i)==uf.find(right+1));
            for(int j=base;j<=n;j++)CHECK(uf.same(i,j)==(component[i]==component[j]));
        }
        CHECK(uf.nxt(base-1)==(components.empty()?n+1:uf.find(base)));
        CHECK(uf.prv(n+1)==(components.empty()?int(base)-1:uf.find(n)));
    };
    mt19937 rng(415+base);
    for(int length=0;length<=10;length++){
        int n=int(base)+length-1;sets::_ufset uf(n,base);vector<int> component(n+1);
        iota(component.begin(),component.end(),0);verify(uf,n,component);
        for(int step=0;step<80&&length;step++){
            int a=base+rng()%length,left=a,right=a;
            for(int i=base;i<=n;i++)if(component[i]==component[a]){left=min(left,i);right=max(right,i);}
            bool previous=rng()&1;int b=previous?left-1:right+1;bool joined=base<=b&&b<=n;
            CHECK((previous?uf.merge_prv(a):uf.merge_nxt(a))==joined);
            if(joined){
                int from=component[b],to=component[a];
                for(int i=base;i<=n;i++)if(component[i]==from)component[i]=to;
            }
            if(step%5==0)verify(uf,n,component);
            if(step==39){uf.clear(n,base);iota(component.begin(),component.end(),0);verify(uf,n,component);}
        }
        verify(uf,n,component);
    }
    sets::_ufset ordered(base+4,base);
    CHECK(ordered.merge_nxt(base+3));CHECK(ordered.merge_prv(base+3));CHECK(ordered.find(base+2)==base+3);
    CHECK((intervals(ordered)==vector<pair<int,int>>{{base,base},{base+1,base+1},{base+2,base+4}}));
    CHECK(ordered.prv(base+2)==base+1);CHECK(ordered.nxt(base+2)==base+5);CHECK(!ordered.same(base+2,base+1));
    CHECK(ordered.merge_prv(base+4));CHECK(ordered.find(base+1)==base+3);CHECK(ordered.size(base+1)==4);
    CHECK(!ordered.merge_nxt(base+1));CHECK(ordered.merge_nxt(base));CHECK(ordered.find(base)==base+3);
    CHECK(ordered.count()==1);CHECK(ordered.left(base)==int(base));CHECK(ordered.right(base)==base+4);
    sets::_ufset blocks(base+3,base);blocks.merge_nxt(base);blocks.merge_nxt(base+2);
    CHECK(blocks.prv(base+3)==int(base));CHECK(blocks.nxt(base)==base+2);
    vector<int> forward,backward;
    for(int cur=blocks.nxt(base-1);cur<=base+3;cur=blocks.nxt(cur))forward.push_back(cur);
    for(int cur=blocks.prv(base+4);cur>=base;cur=blocks.prv(cur))backward.push_back(cur);
    CHECK((forward==vector<int>{base,base+2}));CHECK((backward==vector<int>{base+2,base}));
    ordered.clear(0,1);CHECK(intervals(ordered).empty());CHECK(ordered.count()==0);
    as_const(ordered).it_root([&](int){CHECK(false);});
    ordered.clear(0,0);CHECK((intervals(ordered)==vector<pair<int,int>>{{0,0}}));CHECK(as_const(ordered).root(0));
    CHECK(ordered.prv(0)==-1);CHECK(ordered.nxt(0)==1);
    CHECK(!ordered.merge_prv(0));CHECK(!ordered.merge_nxt(0));CHECK(ordered.count()==1);
}

void check_uf_split(bool base){
    sets::_uf basic;sets::_uf_value<> empty;
    CHECK(basic.count()==0);CHECK(empty.count()==0);
    CHECK(basic.groups().empty());CHECK(empty.groups().empty());
    as_const(basic).it_root([&](int){CHECK(false);});as_const(empty).it_root([&](int){CHECK(false);});
    empty.clear(0,0);CHECK(empty.count()==1);CHECK(!empty.merge(0,0));
    CHECK(as_const(empty).root(0));CHECK((empty.groups()==vector<vector<int>>{{0}}));
    CHECK(empty.get(0).sum == 0);
    sets::_uf_value<> summed(base + 1, base);
    summed.set(base, {2}); summed.set(base + 1, {3});
    CHECK(summed.merge(base, base + 1)); CHECK(summed.get(base + 1).sum == 5);
    sets::_uf ordered(base+4,base);
    CHECK(ordered.merge(base+3,base+4));CHECK(ordered.merge(base+3,base));CHECK(ordered.find(base)==base+3);
    CHECK((ordered.groups()==vector<vector<int>>{{base+1},{base+2},{base,base+3,base+4}}));
    vector<int> ordered_roots;as_const(ordered).it_root([&](int root){ordered_roots.push_back(root);});
    CHECK((ordered_roots==vector<int>{base+1,base+2,base+3}));
    vector<int> members;
    auto collect = [&](int v){ members.push_back(v); };
    ordered.it_group(base, collect);
    CHECK((members == vector<int>{base, base + 3, base + 4}));
    members.clear();
    ordered.it_group(base + 2, collect);
    CHECK((members == vector<int>{base + 2}));
    CHECK(ordered.merge(base+1,base));CHECK(ordered.find(base+1)==base+3);CHECK(ordered.size(base)==4);
    const int n=base+8;
    sets::_uf plain(n,base);sets::_uf_value<uf_leaf_policy> values(n,base);
    vector<int> component(n+1);iota(component.begin(),component.end(),0);
    vector<long long> weight(n+1,7);mt19937 rng(813+base);
    for(int step=0;step<200;++step){
        int a=base+rng()%9,b=base+rng()%9;
        if(step%4==0){
            long long v=(int)(rng()%101)-50;values.set(a,{v});
            int group=component[a];bool first=true;
            for(int i=base;i<=n;++i)if(component[i]==group){weight[i]=first?v:0;first=false;}
        }else{
            int from=component[b],to=component[a];bool joined=from!=to;
            CHECK(plain.merge(a,b)==joined);CHECK(values.merge(a,b)==joined);
            if(joined)for(int i=base;i<=n;++i)if(component[i]==from)component[i]=to;
        }
        set<int> groups;
        for(int i=base;i<=n;++i){
            groups.insert(component[i]);int size=0;long long sum=0;
            for(int j=base;j<=n;++j)if(component[i]==component[j]){++size;sum+=weight[j];}
            CHECK(plain.find(i)==values.find(i));CHECK(plain.size(i)==size);CHECK(values.size(i)==size);
            CHECK(values.get(i).v==sum);CHECK(plain.root(i)==values.root(i));
            CHECK(plain.same(i,a)==(component[i]==component[a]));
        }
        CHECK(plain.count()==(int)groups.size());CHECK(values.count()==plain.count());
        const auto& read=plain;const auto& value_read=values;
        vector<int> roots,value_roots;
        read.it_root([&](int root){CHECK(read.root(root));roots.push_back(root);});
        value_read.it_root([&](int root){CHECK(value_read.root(root));value_roots.push_back(root);});
        CHECK(roots==value_roots);CHECK((int)roots.size()==plain.count());CHECK(is_sorted(roots.begin(),roots.end()));
        CHECK(adjacent_find(roots.begin(),roots.end())==roots.end());
        auto listed=plain.groups();CHECK(listed==values.groups());CHECK(listed.size()==roots.size());
        vector<int> seen(n+1,0);
        for(int g=0;g<(int)listed.size();g++){
            CHECK(!listed[g].empty());CHECK(is_sorted(listed[g].begin(),listed[g].end()));
            CHECK((int)listed[g].size()==plain.size(roots[g]));
            for(int vertex:listed[g]){
                CHECK(base<=vertex&&vertex<=n);CHECK(component[vertex]==component[roots[g]]);
                CHECK(plain.find(vertex)==roots[g]);seen[vertex]++;
            }
        }
        for(int vertex=base;vertex<=n;vertex++){
            CHECK(seen[vertex]==1);CHECK(read.root(vertex)==(plain.find(vertex)==vertex));
        }
        if(step==99){
            plain.clear(n,base);values.clear(n,base);iota(component.begin(),component.end(),0);fill(weight.begin(),weight.end(),7);
        }
    }
    plain.clear(0,1);values.clear(0,1);CHECK(plain.count()==0);CHECK(values.count()==0);
    CHECK(plain.groups().empty());CHECK(values.groups().empty());
    as_const(plain).it_root([&](int){CHECK(false);});as_const(values).it_root([&](int){CHECK(false);});
    plain.clear(0,0);values.clear(0,0);CHECK(plain.size(0)==1);CHECK(values.get(0).v==7);
    CHECK(as_const(plain).root(0));CHECK((plain.groups()==vector<vector<int>>{{0}}));
    vector<int> singleton;as_const(plain).it_root([&](int root){singleton.push_back(root);});CHECK(singleton==vector<int>{0});
}
void check_uf_value_api(bool base){
    using uf=sets::_uf_value<uf_leaf_policy>;
    using node=uf_leaf_policy::node;
    uf values(0,base);const auto& read=values;
    for(int length:{8,3,0,1,6}){
        vector<node> input;for(int i=0;i<length;i++)input.push_back({100+i*13});
        values.make(input,base);int count=max(0,length-int(base));
        CHECK(values.count()==count);
        vector<vector<int>> singletons;for(int i=base;i<length;i++)singletons.push_back({i});
        CHECK(values.groups()==singletons);
        vector<int> roots;
        values.it_component([&](int root,const auto& value){
            CHECK(base<=root&&root<length);CHECK(read.root(root));CHECK(values.size(root)==1);
            CHECK(value.v==input[root].v);CHECK(&value==&values.get(root));roots.push_back(root);
        });
        vector<int> wanted;for(int i=base;i<length;i++)wanted.push_back(i);CHECK(roots==wanted);
        long long sum=0;
        values.it_component([&](int root,node& value){value.v+=root+1;sum+=value.v;});
        for(int i=base;i<length;i++)CHECK(values.get(i).v==input[i].v+i+1);
        if(count){
            int winner=length-1;for(int i=base;i<winner;i++)CHECK(values.merge(winner,i));
            CHECK(values.get(base).v==sum);int calls=0;
            values.it_component([&](int root,const node& value){CHECK(root==winner);CHECK(value.v==sum);calls++;});
            CHECK(calls==1);values.set(base,{55});
            for(int i=base;i<length;i++)CHECK(values.get(i).v==55);
            CHECK(values.size(base)==count);
        }
    }
    vector<node> reset{{900},{11},{13},{17}};values.make(reset,base);
    CHECK(values.count()==4-int(base));for(int i=base;i<4;i++)CHECK(values.get(i).v==reset[i].v);
    values.make(reset,!base);
    CHECK(values.count()==4-int(!base));for(int i=!base;i<4;i++)CHECK(values.get(i).v==reset[i].v);
    values.make(reset,0);CHECK(values.count()==4);CHECK(values.get(0).v==900);
    values.make(reset);CHECK(values.count()==3);CHECK((values.groups()==vector<vector<int>>{{1},{2},{3}}));
    values.clear(base+2,base);auto& previous=values.get(base);
    values.merge(base+1,base+2);values.merge(base+1,base);
    CHECK(previous.v==7);CHECK(values.get(base).v==21);previous.v=99;CHECK(values.get(base).v==21);
    values.set(base,{31});CHECK(values.get(base+1).v==31);CHECK(values.size(base)==3);
    auto copied=values;values.make(reset,base);CHECK(copied.get(base).v==31);
    sets::_uf_value<uf_consuming_policy> consuming(0,base);consuming.make(reset,base);
    long long sum=0;for(int i=base;i<4;i++)sum+=reset[i].v;
    for(int i=base+1;i<4;i++)CHECK(consuming.merge(base,i));
    CHECK(consuming.get(3).v==sum);CHECK(!consuming.merge(base,3));CHECK(consuming.get(base).v==sum);
    consuming.it_component([&](int root,node& value){CHECK(root==base);CHECK(value.v==sum);value.v=42;});
    CHECK(consuming.get(3).v==42);
    uf alias(0,0);alias.set(0,{81});alias.make(span<const node>(&alias.get(0),1),0);CHECK(alias.get(0).v==81);
}

void check_weighted_uf(bool base){
    using F=numbers_life::_frac<>;
    sets::_wuf<F> rational(base+3,base);
    CHECK(rational.merge(base,base+1,F(1,2)));
    rational.merge(base+1,base+2,F(1,3));
    CHECK(rational.diff(base,base+2).get_value()==F(5,6));
    CHECK(rational.diff(base+2,base).get_value()==F(-5,6));
    CHECK(rational.diff(base,base+3).disconnected());
    CHECK(!rational.merge(base,base+2,F(5,6)));CHECK(!rational.diff(base,base+2).inconsistent());
    CHECK(!rational.merge(base,base+2,F(4,5)));CHECK(rational.diff(base,base+1).inconsistent());
    CHECK(rational.inconsistent(base+1) && !rational.inconsistent(base+3));
    rational.clear(base+3,base);CHECK(rational.diff(base,base+1).disconnected());
    const int first=base,n=base+7;
    sets::_wuf w(n,base);
    vector<vector<pair<int,long long>>> edges(n+1);
    auto add=[&](int a,int b,long long c){
        bool separate=!w.same(a,b);
        CHECK(w.merge(a,b,c)==separate);
        edges[a].push_back({b,c});edges[b].push_back({a,-c});
    };
    auto verify=[&](){
        vector<int> component(n+1,-1);vector<long long> potential(n+1);vector<bool> bad(n+1);
        for(int root=first;root<=n;++root)if(component[root]==-1){
            queue<int> q;q.push(root);component[root]=root;
            while(!q.empty()){
                int cur=q.front();q.pop();
                for(auto[next,c]:edges[cur]){
                    if(component[next]==-1){component[next]=root;potential[next]=potential[cur]+c;q.push(next);}
                    else if(potential[next]!=potential[cur]+c)bad[root]=true;
                }
            }
        }
        set<int> components;for(int i=first;i<=n;i++)components.insert(component[i]);
        CHECK(w.count()==(int)components.size());
        vector<int> roots;as_const(w).it_root([&](int root){CHECK(as_const(w).root(root));roots.push_back(root);});
        CHECK(roots.size()==components.size());CHECK(is_sorted(roots.begin(),roots.end()));
        CHECK(adjacent_find(roots.begin(),roots.end())==roots.end());
        auto groups=w.groups();CHECK(groups.size()==roots.size());vector<int> seen(n+1,0);
        for(int g=0;g<(int)groups.size();g++){
            CHECK(!groups[g].empty());CHECK(is_sorted(groups[g].begin(),groups[g].end()));
            CHECK((int)groups[g].size()==w.size(roots[g]));
            for(int vertex:groups[g]){
                CHECK(first<=vertex&&vertex<=n);CHECK(component[vertex]==component[roots[g]]);
                CHECK(w.find(vertex).first==roots[g]);seen[vertex]++;
            }
        }
        for(int i=first;i<=n;i++){
            int size=0;for(int j=first;j<=n;j++)size+=component[i]==component[j];
            CHECK(w.inconsistent(i)==bad[component[i]]);
            CHECK(seen[i]==1);CHECK(w.size(i)==size);CHECK(as_const(w).root(i)==(w.find(i).first==i));
        }
        for(int a=first;a<=n;++a)for(int b=first;b<=n;++b){
            const auto result=w.diff(a,b);bool same=component[a]==component[b];
            CHECK(w.same(a,b)==same);
            if(!same){CHECK(result.disconnected());CHECK(!result.inconsistent());CHECK(result.get_value()==0);}
            else if(bad[component[a]]){CHECK(!result.disconnected());CHECK(result.inconsistent());CHECK(result.get_value()==0);}
            else{CHECK(!result.disconnected());CHECK(!result.inconsistent());CHECK(result.get_value()==potential[b]-potential[a]);}
        }
    };
    verify();
    add(first,first+1,7);add(first+1,first+2,-3);add(first+3,first+1,9);verify();
    add(first,first+2,4);verify();add(first,first+2,99);verify();
    add(first+4,first+5,2);add(first+4,first+1,6);verify();
    w.clear(n,base);for(auto& e:edges)e.clear();
    add(first,first+1,0);add(first,first+1,1);
    add(first+2,first+3,-2);add(first+3,first+4,0);add(first+2,first,5);verify();
    vector<int> members;
    w.it_group(first,[&](int v){members.push_back(v);});
    CHECK((members==vector<int>{first,first+1,first+2,first+3,first+4}));
    mt19937 rng(942+base);
    for(int trial=0;trial<30;++trial){
        w.clear(n,base);for(auto& e:edges)e.clear();
        vector<long long> hidden(n+1);for(auto& v:hidden)v=(int)(rng()%31)-15;
        for(int step=0;step<20;++step){
            int a=first+rng()%8,b=first+rng()%8;
            long long c=hidden[b]-hidden[a];if(step%7==6)++c;
            add(a,b,c);verify();
        }
    }
    w.clear(0,1);CHECK(w.count()==0);CHECK(w.groups().empty());as_const(w).it_root([&](int){CHECK(false);});
    w.clear(0,0);CHECK(w.count()==1);CHECK(as_const(w).root(0));CHECK((w.groups()==vector<vector<int>>{{0}}));
    auto zero=w.diff(0,0);CHECK(!zero.disconnected()&&!zero.inconsistent());CHECK(zero.get_value()==0);
    w.merge(0,0,-1);CHECK(w.diff(0,0).inconsistent());
    w.clear(0,0);zero=w.diff(0,0);CHECK(!zero.disconnected()&&!zero.inconsistent());
    const int last=100000;sets::_wuf chain(last,base);
    for(int i=first;i<last;++i)chain.merge(i,i+1,1);
    auto forward=chain.diff(first,last);
    CHECK(!forward.disconnected()&&!forward.inconsistent());CHECK(forward.get_value()==last-first);
    CHECK(chain.diff(last,first).get_value()==first-last);
}
void check_weighted_uf_large(bool base){
    const long long big=8000000000000000000ll;
    sets::_wuf w(base+3,base);w.merge(base,base+1,big);w.merge(base+2,base+3,-big);
    w.merge(base,base+2,big);array<long long,4> potential{0,big,big,0};
    CHECK(w.count()==1);CHECK(w.size(base)==4);
    for(int a=0;a<4;a++)for(int b=0;b<4;b++){
        auto result=w.diff(base+a,base+b);CHECK(!result.disconnected()&&!result.inconsistent());
        CHECK(result.get_value()==potential[b]-potential[a]);
    }
    auto copy=w;w.clear(base+3,base);CHECK(copy.diff(base,base+2).get_value()==big);CHECK(w.count()==4);
    w.clear(base+2,base);w.merge(base,base+1,big);w.merge(base+2,base+1,-big);
    w.merge(base,base+2,0);CHECK(w.diff(base,base+2).inconsistent());CHECK(w.same(base,base+2));
    CHECK(w.count()==1);CHECK(w.size(base)==3);
    w.clear(base+2,base);w.merge(base,base+1,0);w.merge(base+1,base+2,LLONG_MIN);
    auto minimum=w.diff(base+1,base+2);
    CHECK(!minimum.disconnected()&&!minimum.inconsistent());CHECK(minimum.get_value()==LLONG_MIN);
    w.merge(base+1,base+2,LLONG_MIN);CHECK(!w.diff(base+1,base+2).inconsistent());
    w.merge(base+2,base+1,LLONG_MAX);CHECK(w.diff(base+2,base+1).inconsistent());
}
void check_square_assignment(bool base){
    mt19937 rng(174);
    graphs::_hungarian<int> h;
    static_assert(is_void_v<decltype(h.build())>);
    for(int n=0;n<=6;n++){
        h.clear(n+base-1,base);
        vector<vector<int>> cost(n,vector<int>(n));
        for(int rep=0;rep<6;rep++){
            for(int i=0;i<n;i++)for(int j=0;j<n;j++){
                cost[i][j]=rep?int(rng()%21)-10:0;
                h.set(i+base,j+base,cost[i][j]);
            }
            vector<int> perm(n);iota(all(perm),0);
            int best=INT_MAX;
            do{
                int sum=0;
                for(int i=0;i<n;i++)sum+=cost[i][perm[i]];
                best=min(best,sum);
            }while(next_permutation(all(perm)));
            h.build();CHECK(h.ret()==best);
            vector<int> left(n,-1),right(n,-1);
            int cnt=0,total=0;
            h.it_matched([&](int i,int j){
                CHECK(i>=base&&i<n+base&&j>=base&&j<n+base);
                CHECK(left[i-base]==-1&&right[j-base]==-1);
                left[i-base]=j;right[j-base]=i;
                total+=cost[i-base][j-base];cnt++;
            });
            CHECK(cnt==n&&total==best);
            for(int i=0;i<n;i++)CHECK(h.match_left(i+base)==left[i]);
            for(int j=0;j<n;j++)CHECK(h.match_right(j+base)==right[j]);
        }
    }
}

void check_fw_boundary(bool base){
    for(int len=0;len<35;len++){
        vector<range_templates::group::node> a(len+base,{0});
        for(int i=base;i<(int)a.size();i++)a[i].v=i%4;
        range_templates::_fw<> fw(a,base);
        for(int rep=0;rep<2;rep++){
            for(int k=1;k<=70;k++){
                int i=base,sum=0;
                while(i<(int)a.size()&&sum+a[i].v<k)sum+=a[i++].v;
                CHECK(as_const(fw).max_right([&](auto v){return v.v<k;})==i-1);
            }
            if(len){fw.update(base,{2});a[base].v+=2;}
        }
    }
}

void check_graphs(bool base){
    check_square_assignment(base);check_fw_boundary(base);
    int n=4, first=base, count=n-first+1;
    graphs::_lca lca(n,base);graphs::_lca_path<lift_sum> weighted(n,base);
    range_templates::_hld_path<range_templates::_seg<>> hld(n,0,base);
    graphs::_vtree vt(n,base);graphs::_mst<> mst(n,base);
    for(int i=first;i<n;++i){lca.add(i,i+1);weighted.add(i,i+1,1);hld.add(i,i+1);vt.add(i,i+1);mst.add(i,i+1,1);}
    lca.build();weighted.build();hld.build();vt.build();
    CHECK(lca.depth(first)==0);CHECK(lca.ancestor(n,n-first)==first);CHECK(lca.ret(first,n)==first);CHECK(lca.dist(first,n)==n-first);
    CHECK(weighted.query(first,n).v==n-first);CHECK(vt.dist_tree(first,n)==n-first);CHECK(vt.make(array{first,n}).front()==first);
    for(int i=first;i<=n;++i)hld.set(i,{1});CHECK(hld.query(first,n).v==count);CHECK(hld.query_sub(first).v==count);
    range_templates::_hld_path<range_templates::_seg<>> edge_hld(n,1,base);
    for(int i=first;i<n;++i)edge_hld.add(i,i+1);
    edge_hld.build();edge_hld.set(first,{99});for(int i=first+1;i<=n;++i)edge_hld.set(i,{2});
    CHECK(edge_hld.query(first,n).v==2*(count-1));CHECK(edge_hld.query_sub(first).v==2*(count-1));
    CHECK(mst.build());CHECK(mst.ret()==count-1);
    graphs::_mst<> disconnected(n,base);for(int i=first+1;i<n;++i)disconnected.add(i,i+1,1);CHECK(!disconnected.build());
    graphs::_st lift(n,32,base);for(int i=first;i<=n;++i)lift.set(i,min(i+1,n));lift.build();CHECK(lift.ret(first,n-first).first==n);
    graphs::_scc scc(n,base);scc.build();CHECK(scc.comp_cnt()==count);CHECK(scc.component(first)>=0);
    scc.clear(n,!base);scc.build();CHECK(scc.comp_cnt()==n-int(!base)+1);
    graphs::_2sat sat(n,base);CHECK(sat.neg(first)!=sat.pos(n));sat.add_true(sat.pos(first));sat.add_false(sat.pos(n));sat.build();CHECK(sat.ret());
    graphs::_2sat impossible(n,base);impossible.add_eq(impossible.pos(first),impossible.pos(n));impossible.add_true(impossible.pos(first));impossible.add_false(impossible.pos(n));impossible.build();CHECK(!impossible.ret());
    graphs::_bm match(n,n,base);for(int i=first;i<=n;++i)match.addsol(i,i);match.build();CHECK(match.ret()==count);
    graphs::_clist<int> list(n,base);CHECK(list.size()==count);list[first].push_front(7);CHECK(list[first].front()==7);
    graphs::_bcc bcc(n,base);for(int i=first+1;i<=n;++i)bcc.add(first,i);bcc.build();
    vector<int> cuts; int bridges=0;
    bcc.it_point([&](int v){cuts.push_back(v);}); bcc.it_bridge_id([&](int){++bridges;});
    CHECK(cuts==vector<int>{first}); CHECK(bridges==count-1);
    int last=first+3;
    graphs::_3cycle triangle(last,base);triangle.add(first,first+1);triangle.add(first+1,first+2);triangle.add(first+2,first);triangle.add(first,first+3);triangle.build();CHECK(triangle.ret()==1);
    graphs::_4cycle square(last,base);for(int i=first;i<=last;++i)square.add(i,i==last?first:i+1);square.build();CHECK(square.ret()==1);
    graphs::_hungarian<> assignment(n,base);long long expected=0;
    for(int i=first;i<=n;++i){expected+=i+1;for(int j=first;j<=n;++j)assignment.set(i,j,i==j?i+1:1000);}
    assignment.build();CHECK(assignment.ret()==expected);
}
template<class T>
concept flow_public_augment=requires(T& f){f.augment(0,1);};

template<class F>
concept flow_outer_edge_api=requires(F& f,typename F::state s){f.get_flow(s);} ||
    requires(F& f,typename F::state s){f.set_flow(s,0);} ||
    requires(F& f,typename F::state s){f.add_flow(s,0);} ||
    requires(F& f,typename F::state s){f.get_cap(s);} ||
    requires(F& f,typename F::state s){f.set_cap(s,0);} ||
    requires(F& f,typename F::state s){f.add_cap(s,0);};

void check_flow_build_api(bool base){
    using flow=flows::_flow<>;
    static_assert(!flow_public_augment<flow>);
    static_assert(same_as<decltype(declval<flow&>().build(1,2)),void>);
    static_assert(same_as<decltype(declval<const flow&>().ret()),long long>);
    static_assert(same_as<decltype(declval<const flows::_flow<int>&>().ret()),int>);
    static_assert(same_as<decltype(declval<const flows::_flow<__int128_t>&>().ret()),__int128_t>);
    int first=base,n=first+2;
    flow f(n,base);const auto& read=f;
    f.addsol(first,first+1,5);auto h=f.addsol(first+1,n,3);f.addsol(first,n,2);
    f.build(first,n,1);CHECK(read.ret()==1 && read.ret()==1);
    CHECK(f.reachable(first,n));
    f.build(first,n,0);CHECK(read.ret()==0 && f.reachable(first,n));
    f.build(first,n);CHECK(read.ret()==5 && !f.reachable(first,n));
    f.build(first,n);CHECK(read.ret()==5);
    f.build(n,first);CHECK(read.ret()==0);
    h.set_cap(7);f.build(first,n);CHECK(read.ret()==7);
    f.addsol(first,n,4);f.build(first,n);CHECK(read.ret()==11);
    f.clear(n,base);f.addsol(first,n,9);f.build(first,n);CHECK(read.ret()==9);
    flows::_flow<int> full(n,base);
    auto default_edge=full.addsol(first,n);
    CHECK(default_edge.get_cap()==numeric_limits<int>::max());
    full.build(first,n);
    CHECK(full.ret()==numeric_limits<int>::max() && default_edge.get_flow()==full.ret());
    flows::_flow<__int128_t> wide(n,base);__int128_t big=(__int128_t)1<<80;
    wide.addsol(first,n,big);wide.build(first,n);CHECK(wide.ret()==big);
}

void check_flow_min_cut(bool base){
    using flow=flows::_flow<>;
    static_assert(same_as<decltype(declval<const flow&>().min_cut(0)),vector<bool>>);
    int first=base,n=first+4;
    flow f(n,base);const auto& read=f;
    f.addsol(first,first+1,2);f.addsol(first+1,n,1);
    f.addsol(first+1,first+2,1);f.addsol(first+2,n,2);
    auto zero=f.addsol(first,first+3,0);
    vector<bool> source(n+1,false),connected(n+1,true);
    source[first]=true;connected[first+3]=false;if(base)connected[0]=false;
    f.build(first,n,1);CHECK(read.ret()==1 && read.min_cut(first)==connected);
    CHECK(read.reachable(first,n) && read.reachable(first,first));
    f.build(first,n);CHECK(read.ret()==2 && read.min_cut(first)==source);
    CHECK(read.min_cut(n)==connected && !read.reachable(first,n));
    vector<bool> isolated(n+1,false);isolated[first+3]=true;
    CHECK(read.min_cut(first+3)==isolated);
    CHECK(read.ret()==2 && zero.get_flow()==0);
    f.reset();CHECK(read.min_cut(first)==connected);
    f.build(first,n);CHECK(read.min_cut(first)==source);
    zero.set_cap(1);f.addsol(first+3,n,1);f.build(first,n);
    CHECK(read.ret()==3 && read.min_cut(first)==source);
    connected[first+3]=true;CHECK(read.min_cut(n)==connected);
    f.clear(n,base);f.build(first,n);
    CHECK(read.ret()==0 && read.min_cut(first)==source);
    mt19937 rng(3791+base);
    for(int count=2;count<=6;++count)for(int trial=0;trial<40;++trial){
        flow g(count-1+base,base);vector<tuple<int,int,long long>> edges;
        for(int i=0,m=rng()%25;i<m;++i){
            int u=rng()%count,v=rng()%count;long long cap=rng()%8;
            if(rng()%4){g.addsol(u+base,v+base,cap);edges.push_back({u,v,cap});}
            else{g.add(u+base,v+base,cap);edges.push_back({u,v,cap});edges.push_back({v,u,cap});}
        }
        long long expected=LLONG_MAX;
        for(int mask=0;mask<(1<<count);++mask)if((mask&1) && !(mask&(1<<(count-1)))){
            long long cap=0;for(auto[u,v,c]:edges)if((mask&(1<<u)) && !(mask&(1<<v)))cap+=c;
            expected=min(expected,cap);
        }
        g.build(base,count-1+base);auto cut=g.min_cut(base);
        CHECK(cut.size()==count+base && cut[base] && !cut[count-1+base]);
        if(base)CHECK(!cut[0]);
        long long cap=0;for(auto[u,v,c]:edges)if(cut[u+base] && !cut[v+base])cap+=c;
        CHECK(cap==expected && g.ret()==expected);
    }
}

template<class F>
concept flow_const_iteration=requires(const F& f){f.it_all([](auto){});} ||
    requires(const F& f){f.it_idx(0,[](auto){});};

void check_flow_iteration(bool base){
    using flow=flows::_flow<>;using state=flow::state;
    static_assert(!flow_const_iteration<flow>);
    static_assert(same_as<decltype(declval<const state&>().from()),int>);
    static_assert(same_as<decltype(declval<const state&>().to()),int>);
    static_assert(same_as<decltype(declval<const state&>()==declval<const state&>()),bool>);
    int first=base,n=first+2;
    flow f(n,base);
    auto a=f.addsol(first+1,n,0),b=f.addsol(first,first+1,3),c=f.addsol(first,first+1,0);
    auto self=f.addsol(first+1,first+1,0);auto [forward,backward]=f.add(first,first+1,2);
    auto d=f.addsol(n,first,0);auto copy=a;
    CHECK(a.from()==first+1 && a.to()==n && copy==a);
    CHECK(b.from()==first && b.to()==first+1 && b!=c && b!=forward);
    CHECK(self.from()==first+1 && self.to()==first+1 && self!=a);
    CHECK(forward.from()==first && forward.to()==first+1);
    CHECK(backward.from()==first+1 && backward.to()==first && forward!=backward);
    flow other(n,base);auto independent=other.addsol(first+1,n,0);
    CHECK(a!=independent);
    vector<state> all,local;
    f.it_all([&](state e){all.push_back(e);e.set_cap(6);});
    CHECK(all==vector<state>({b,c,forward,a,self,backward,d}));
    for(auto e:all)CHECK(e.get_cap()==6 && e.get_flow()==0);
    f.it_idx(first+1,[&](state e){local.push_back(e);});
    CHECK(local==vector<state>({a,self,backward}));
    b.set_cap(0);all.clear();f.it_idx(first,[&](state e){all.push_back(e);});
    CHECK(all==vector<state>({b,c,forward}));
    f.build(first,n);CHECK(f.ret()==6 && a.get_flow()==6);
    int count=0;f.it_all([&](state e){++count;CHECK(e.get_flow()==f.get_edge(e).cap-f.get_edge(e).c);});
    CHECK(count==7);
    f.reset();count=0;f.it_all([&](state e){++count;CHECK(e.get_flow()==0);});CHECK(count==7);
    f.clear(n,base);count=0;f.it_all([&](state){++count;});CHECK(count==0);
    auto zero=f.addsol(first,n,0);all.clear();f.it_all([&](state e){all.push_back(e);e.set_cap(2);});
    CHECK(all==vector<state>{zero});f.build(first,n);CHECK(f.ret()==2);
    for(bool mode:{false,true}){
        flow empty(0,mode);count=0;empty.it_all([&](state){++count;});CHECK(count==0);
        if(!mode){empty.it_idx(0,[&](state){++count;});CHECK(count==0);}
    }
}

void check_flow_edge_access(bool base){
    using flow=flows::_flow<>;using state=flow::state;
    static_assert(!flow_outer_edge_api<flow>);
    static_assert(same_as<decltype(declval<flow&>().addsol(1,2)),state>);
    static_assert(same_as<decltype(declval<flow&>().add(1,2)),pair<state,state>>);
    static_assert(same_as<decltype(declval<const state&>().get_flow()),long long>);
    static_assert(same_as<decltype(declval<const state&>().get_cap()),long long>);
    static_assert(same_as<decltype(declval<flow&>().get_edge(declval<const state&>())),const flow::edge&>);
    static_assert(same_as<decltype(declval<flow&>().get_rev(declval<const state&>())),const flow::edge&>);
    int first=base,n=first+2;
    flow f(n,base);const auto& read=f;
    auto h=f.addsol(first,n,5);
    CHECK(read.get_edge(h).nxt==n && read.get_edge(h).cap==5 && read.get_edge(h).c==5);
    CHECK(read.get_rev(h).nxt==first && read.get_rev(h).cap==0 && read.get_rev(h).c==0);
    h.set_flow(2);
    CHECK(h.get_flow()==2 && read.get_edge(h).c==3 && read.get_rev(h).c==2);
    h.add_flow(1);
    CHECK(h.get_flow()==3 && read.get_edge(h).c==2 && read.get_rev(h).c==3);
    h.set_cap(8);h.add_cap(2);
    CHECK(h.get_cap()==10 && h.get_flow()==3);
    CHECK(read.get_edge(h).c==7 && read.get_rev(h).c==3);
    for(int i=0;i<30;++i)f.addsol(first,first+1,1);
    CHECK(h.get_cap()==10 && h.get_flow()==3);
    f.build(first,n);CHECK(read.ret()==10);
    CHECK(read.get_edge(h).c==0 && read.get_rev(h).c==10);
    f.reset();
    CHECK(read.get_edge(h).c==10 && read.get_rev(h).c==0);
    h.set_cap(0);f.build(first,n);CHECK(read.ret()==0);
    h.add_cap(6);f.build(first,n);CHECK(read.ret()==6);
    auto self=f.addsol(first,first,5);
    self.set_flow(2);self.set_cap(7);self.add_flow(1);
    CHECK(self.get_flow()==3 && read.get_edge(self).c==4 && read.get_rev(self).c==3);
    CHECK(&read.get_edge(self)!=&read.get_rev(self));
    f.reset();CHECK(read.get_edge(self).c==7 && read.get_rev(self).c==0);
    auto copy=h;copy.add_cap(1);CHECK(h.get_cap()==7);
    auto parallel=f.addsol(first,n,1);f.build(first,n);
    CHECK(read.ret()==8 && h.get_flow()==7 && parallel.get_flow()==1);
    flow other(n,base);auto independent=other.addsol(first,n,4);
    independent.set_cap(9);other.build(first,n);
    CHECK(other.ret()==9 && independent.get_flow()==9 && h.get_cap()==7 && h.get_flow()==7);
    flow both(n,base);auto [forward,backward]=both.add(first,n,4);
    forward.set_cap(7);backward.add_cap(2);
    both.build(first,n);CHECK(both.ret()==7 && forward.get_flow()==7 && backward.get_flow()==0);
    both.build(n,first);CHECK(both.ret()==6 && forward.get_flow()==0 && backward.get_flow()==6);
    both.reset();CHECK(forward.get_flow()==0 && backward.get_flow()==0);
}

void check_mcmf_api(bool base){
    using mcmf=flows::_mcmf<>;using state=mcmf::state;using answer=pair<long long,long long>;
    static_assert(!flow_public_augment<mcmf> && !flow_outer_edge_api<mcmf> && !flow_const_iteration<mcmf>);
    static_assert(same_as<decltype(declval<mcmf&>().build(1,2)),void>);
    static_assert(same_as<decltype(declval<const mcmf&>().ret()),answer>);
    static_assert(same_as<decltype(declval<const flows::_mcmf<int,__int128_t>&>().ret()),pair<int,__int128_t>>);
    static_assert(same_as<decltype(declval<mcmf&>().addsol(1,2,3,4)),state>);
    static_assert(same_as<decltype(declval<mcmf&>().add(1,2,3,4)),pair<state,state>>);
    static_assert(same_as<decltype(declval<const state&>().get_cost()),long long>);
    static_assert(same_as<decltype(declval<mcmf&>().get_edge(declval<const state&>())),const mcmf::edge&>);
    static_assert(same_as<decltype(declval<mcmf&>().get_rev(declval<const state&>())),const mcmf::edge&>);
    int first=base,n=first+2;
    mcmf f(n,1,base);const auto& read=f;auto h=f.addsol(first,n,5,3);
    CHECK(h.from()==first && h.to()==n && h.get_cap()==5 && h.get_flow()==0 && h.get_cost()==3);
    CHECK(read.get_edge(h).cap==5 && read.get_edge(h).c==5 && read.get_rev(h).cost==-3);
    h.set_flow(2);h.add_flow(1);CHECK(h.get_flow()==3 && read.get_edge(h).c==2 && read.get_rev(h).c==3);
    h.set_cap(8);h.add_cap(2);CHECK(h.get_cap()==10 && read.get_edge(h).c==7 && read.get_rev(h).c==3);
    h.set_cost(5);h.add_cost(-1);CHECK(h.get_cost()==4 && read.get_rev(h).cost==-4);
    auto copy=h;copy.set_cost(2);CHECK(copy==h && h.get_cost()==2 && read.get_rev(h).cost==-2);
    for(int i=0;i<30;++i)f.addsol(first,first+1,1,1);
    CHECK(h.from()==first && h.to()==n && h.get_cap()==10 && h.get_flow()==3);
    for(int i=0;i<2;++i){f.build(first,n,2);CHECK((read.ret()==answer{2,4}));}
    f.build(first,n);CHECK((read.ret()==answer{10,20}));CHECK(h.get_flow()==10 && read.get_rev(h).c==10);
    f.reset();CHECK(h.get_flow()==0 && h.get_cap()==10 && h.get_cost()==2);
    h.set_cap(0);f.build(first,n);CHECK((read.ret()==answer{0,0}));
    h.set_cost(-2);h.add_cap(3);f.build(first,n);CHECK((read.ret()==answer{3,-6}));
    f.build(n,first);CHECK((read.ret()==answer{0,0}));
    auto self=f.addsol(first,first,5,7);self.set_flow(2);self.set_cap(8);self.add_flow(1);self.set_cost(4);
    CHECK(self.from()==first && self.to()==first && self!=h && self.get_flow()==3);
    CHECK(read.get_edge(self).c==5 && read.get_rev(self).c==3 && read.get_rev(self).cost==-4);
    mcmf other(n,1,base);auto independent=other.addsol(first,n,5,9);
    independent.set_cost(8);CHECK(independent!=h && h.get_cost()==-2 && independent.get_cost()==8);
    mcmf g(n,1,base);auto zero=g.addsol(first+1,n,0,7),a=g.addsol(first,first+1,2,1);
    auto loop=g.addsol(first+1,first+1,0,3);auto [forward,backward]=g.add(first,first+1,2,4);
    vector<state> all,local;g.it_all([&](state e){all.push_back(e);e.set_cap(3);});
    CHECK(all==vector<state>({a,forward,zero,loop,backward}));
    g.it_idx(first+1,[&](state e){local.push_back(e);});CHECK(local==vector<state>({zero,loop,backward}));
    CHECK(g.get_rev(zero).cost==-7 && g.get_rev(backward).cost==-4);
    g.build(first,n);CHECK((g.ret()==answer{3,24}));
    CHECK(a.get_flow()==3 && zero.get_flow()==3 && forward.get_flow()==0 && backward.get_flow()==0);
    g.reset();a.set_cap(0);g.build(first,n);CHECK((g.ret()==answer{3,33}));
    all.clear();g.it_all([&](state e){all.push_back(e);});CHECK(all.size()==5 && all[0]==a);
    g.clear(n,1,base);all.clear();g.it_all([&](state e){all.push_back(e);});CHECK(all.empty());
    auto fresh=g.addsol(first,n,0,1);g.it_all([&](state e){CHECK(e==fresh);e.set_cap(2);});
    g.build(first,n);CHECK((g.ret()==answer{2,2}));
    using small=flows::_mcmf<int,int>;
    small reduced(first+3,1,base);
    reduced.addsol(first,first+1,1,1'000'000'000);
    reduced.addsol(first,first+2,1,5);
    reduced.addsol(first+1,first+2,1,1'500'000'000);
    reduced.addsol(first+2,first+3,1,2);
    reduced.build(first,first+3);
    CHECK((reduced.ret()==pair<int,int>{1,7}));
    small balanced(n,1,base);
    balanced.addsol(first,n,3,-1'000'000'000);
    balanced.addsol(first,n,3,1'000'000'000);
    balanced.build(first,n);
    CHECK((balanced.ret()==pair<int,int>{6,0}));
    small full(n,0,base);
    full.addsol(first,n,numeric_limits<int>::max(),0);
    full.build(first,n);
    CHECK((full.ret()==pair<int,int>{numeric_limits<int>::max(),0}));
    flows::_mcmf<__int128_t,__int128_t> wide(n,1,base);__int128_t big=(__int128_t)1<<70;
    auto big_edge=wide.addsol(first,n,big,2);wide.build(first,n);
    CHECK(wide.ret().first==big && wide.ret().second==2*big && big_edge.get_flow()==big);
    big_edge.set_cost(3);wide.build(first,n);CHECK(wide.ret().second==3*big);
    for(bool mode:{false,true}){mcmf empty(0,1,mode);int count=0;empty.it_all([&](state){++count;});CHECK(count==0);}
}

void check_mcmf_oracle(bool base){
    using mcmf=flows::_mcmf<>;using answer=pair<long long,long long>;
    mt19937 rng(19731+base);
    for(bool spfa:{false,true})for(int count=2;count<=5;++count)for(int trial=0;trial<40;++trial){
        mcmf f(count-1+base,spfa,base);vector<tuple<int,int,int,long long>> edges;
        vector<int> potential(count,0);if(spfa)for(auto&v:potential)v=(int)(rng()%9)-4;
        for(int i=0,m=rng()%9;i<m;++i){
            int u=rng()%count,v=rng()%count,cap=rng()%3;
            long long cost=(int)(rng()%5)+potential[v]-potential[u];
            f.addsol(u+base,v+base,cap,cost);edges.push_back({u,v,cap,cost});
        }
        vector<long long> best(20,LLONG_MAX),balance(count,0);
        auto enumerate=[&](auto&& self,int idx,long long cost)->void{
            if(idx==(int)edges.size()){
                for(int i=1;i<count-1;++i)if(balance[i])return;
                if(balance[0]+balance.back() || balance.back()<0)return;
                best[balance.back()]=min(best[balance.back()],cost);return;
            }
            auto[u,v,cap,c]=edges[idx];
            for(int amount=0;amount<=cap;++amount){balance[u]-=amount;balance[v]+=amount;self(self,idx+1,cost+amount*c);balance[u]+=amount;balance[v]-=amount;}
        };
        enumerate(enumerate,0,0);int maximum=0;
        for(int i=0;i<(int)best.size();++i)if(best[i]!=LLONG_MAX)maximum=i;
        for(long long limit:{0,1,3,100}){
            long long value=min<long long>(maximum,limit);f.build(base,count-1+base,limit);
            CHECK((f.ret()==answer{value,best[value]}));
            fill(balance.begin(),balance.end(),0);long long actual_cost=0;
            f.it_all([&](mcmf::state e){
                auto flow=e.get_flow();CHECK(0<=flow && flow<=e.get_cap());
                balance[e.from()-base]-=flow;balance[e.to()-base]+=flow;actual_cost+=flow*e.get_cost();
            });
            for(int i=1;i<count-1;++i)CHECK(balance[i]==0);
            CHECK(balance[0]==-value && balance.back()==value && actual_cost==best[value]);
        }
        f.build(base,count-1+base);CHECK((f.ret()==answer{maximum,best[maximum]}));
    }
    for(bool spfa:{false,true}){
        mcmf f(base+5,spfa,base);
        f.addsol(base,base+1,1,0);f.addsol(base,base+2,1,0);
        auto ac=f.addsol(base+1,base+3,1,0),ad=f.addsol(base+1,base+4,1,1);
        auto bc=f.addsol(base+2,base+3,1,1);f.addsol(base+2,base+4,1,100);
        f.addsol(base+3,base+5,1,0);f.addsol(base+4,base+5,1,0);f.build(base,base+5);
        CHECK((f.ret()==answer{2,2}));CHECK(ac.get_flow()==0 && ad.get_flow()==1 && bc.get_flow()==1);
    }
}

template<class T>
void check_fraction_paths(bool base){
    using F=numbers_life::_frac<T>;
    int s=base,a=s+1,t=s+2,u=s+3;
    struct frac_policy{
        using dist=F;
        using cost=F;
        static dist id(){return 0;}
        static dist leaf(const cost& c){return c;}
        static dist op(const dist& a,const dist& b){return a+b;}
    };
    paths::_dij<frac_policy> dij(u,base);
    paths::_floyd<frac_policy> floyd(u,base);
    paths::_spfa<frac_policy> spfa(u,base);
    auto add=[&](int from,int to,F w){
        dij.addsol(from,to,w);floyd.addsol(from,to,w);spfa.addsol(from,to,w);
    };
    add(s,t,1);add(s,a,F(1,2));add(a,t,F(1,3));
    for(F want:{F(5,6),F(1,4)}){
        dij.build(s);floyd.build();CHECK(spfa.build(s));
        CHECK(dij.ret(t)==want && floyd.ret(s,t)==want && spfa.ret(t)==want);
        CHECK(dij.ret(u)==F{} && floyd.ret(s,u)==F{} && spfa.ret(u)==F{});
        CHECK(!dij.reachable(u) && !floyd.reachable(s,u) && !spfa.reachable(u));
        if(want==F(5,6))add(s,t,F(1,4));
    }
}

void check_paths_and_flow(bool base){
    check_fraction_paths<int>(base);
    check_fraction_paths<long long>(base);
    check_fraction_paths<__int128_t>(base);
    int n=4, first=base, count=n-first+1;
    paths::_dij<> dij(n,base);paths::_floyd<> floyd(n,base);paths::_spfa<> spfa(n,base);
    flows::_flow<> flow(n,base);flows::_mcmf<> mincost(n,1,base);
    for(int i=first;i<n;++i){dij.addsol(i,i+1,1);floyd.addsol(i,i+1,1);spfa.addsol(i,i+1,1);flow.addsol(i,i+1,3);mincost.addsol(i,i+1,2,1);}
    dij.build(first);floyd.build();CHECK(spfa.build(first));
    CHECK(dij.ret(n)==count-1);CHECK(floyd.ret(first,n)==count-1);CHECK(floyd.ret(first,first)==0);CHECK(spfa.ret(n)==count-1);
    flow.build(first,n);CHECK(flow.ret()==3);flow.reset();flow.build(first,n);CHECK(flow.ret()==3);
    mincost.build(first,n);CHECK((mincost.ret()==pair<long long,long long>{2,2*(count-1)}));
    vector<int> sources{first,first,first+1,first+1};
    CHECK(spfa.build(sources));CHECK(spfa.ret(n)==count-2);
    paths::_spfa<> parallel(n,base);for(long long w:{5,4,3,2,1})parallel.addsol(first,n,w);CHECK(parallel.build(first));CHECK(parallel.ret(n)==1);
    paths::_spfa<> negative(n,base);negative.addsol(first,n,-1);negative.addsol(n,first,0);CHECK(!negative.build(first));CHECK(negative.is_cycle(first));
    paths::_floyd<> via(n,base);via.addsol(n,first,1);via.addsol(first,first+1,1);via.build();CHECK(via.ret(n,first+1)==2);
    flows::_flow<> self(n,base);auto handle=self.addsol(first,first,5);handle.set_flow(2);CHECK(handle.get_flow()==2);
}
void check_defaults(){
    CHECK(sets::_uf(0).count()==0);CHECK(sets::_ufset(0).count()==0);CHECK(graphs::_clist<int>(0).size()==0);
    graphs::_scc scc;scc.build();CHECK(scc.comp_cnt()==0);
    graphs::_2sat sat;sat.build();CHECK(sat.ret());graphs::_bm bm;bm.build();CHECK(bm.ret()==0);
    graphs::_hungarian<> assignment;assignment.build();CHECK(assignment.ret()==0);
    graphs::_lca lca;lca.build();graphs::_vtree vt;vt.build();CHECK(vt.make({}).empty());
    range_templates::_hld_path<range_templates::_seg<>> hld;hld.build();
    range_templates::_mt<> single(0,0);single.set(0,{3});CHECK(single.eq(0,0,{3})==1);
    vector<range_templates::monoid::node> empty;
    range_templates::_seg<> seg(span<const range_templates::monoid::node>(empty),0);CHECK(seg.query(0,0).v==0);
    range_templates::_seg<> default_seg(4);default_seg.set(0,{99});default_seg.set(1,{3});CHECK(default_seg.query(0,4).v==3);
    CHECK(sets::_uf(4).count()==4);CHECK(graphs::_clist<int>(4).size()==4);
}
void check_oracles(bool base){
    mt19937 rng(418+base);
    int first=base,n=7;
    vector<long long> values(n+1),lazy_values(n+1);
    vector<range_templates::monoid::node> a(n+1,range_templates::monoid::leaf());
    vector<range_templates::group::node> ga(n+1,range_templates::group::leaf());
    vector<range_templates::action::node> la(n+1,range_templates::action::leaf());
    for(int i=first;i<=n;++i){values[i]=lazy_values[i]=i+1;a[i]={i+1};ga[i]={i+1};la[i]={i+1,1};}
    range_templates::_seg<> seg(span<const range_templates::monoid::node>(a),base);
    range_templates::_prop<> prop(span<const range_templates::action::node>(la),base);
    range_templates::_fw<> fw(span<const range_templates::group::node>(ga),base);
    range_templates::_pst<> pst(n,base);int root=0;
    for(int i=first;i<=n;++i)root=pst.set(root,i,{values[i]});
    for(int trial=0;trial<200;++trial){
        int pos=first+rng()%(n-first+1),old_root=root;long long old=values[pos];
        values[pos]=rng()%20;seg.set(pos,{values[pos]});fw.set(pos,{values[pos]});root=pst.set(root,pos,{values[pos]});
        CHECK(pst.get(old_root,pos).v==old);
        int l=first+rng()%(n-first+1),r=first+rng()%(n-first+1);if(l>r)swap(l,r);
        long long sum=accumulate(values.begin()+l,values.begin()+r+1,0LL);
        CHECK(seg.query(l,r).v==sum);CHECK(fw.query(l,r).v==sum);CHECK(pst.query(root,l,r).v==sum);
        long long cap=rng()%50,acc=0;auto pred=[cap](const auto&v){return v.v<=cap;};
        int right=l-1;while(right<n && acc+values[right+1]<=cap)acc+=values[++right];
        CHECK(seg.max_right(l,pred)==right);CHECK(pst.max_right(root,l,pred)==right);
        int left=r+1;acc=0;while(left>first && acc+values[left-1]<=cap)acc+=values[--left];
        CHECK(seg.min_left(r,pred)==left);CHECK(pst.min_left(root,r,pred)==left);
        long long delta=rng()%4;prop.update(l,r,{delta});for(int i=l;i<=r;++i)lazy_values[i]+=delta;
        CHECK(prop.query(l,r).v==accumulate(lazy_values.begin()+l,lazy_values.begin()+r+1,0LL));
        right=l-1;acc=0;while(right<n && acc+lazy_values[right+1]<=cap)acc+=lazy_values[++right];
        left=r+1;acc=0;while(left>first && acc+lazy_values[left-1]<=cap)acc+=lazy_values[--left];
        CHECK(prop.max_right(l,pred)==right);CHECK(prop.min_left(r,pred)==left);
    }
    for(int trial=0;trial<40;++trial){
        bool edge[5][5]{};graphs::_3cycle triangles(first+4,base);graphs::_4cycle squares(first+4,base);
        for(int i=0;i<5;++i)for(int j=i+1;j<5;++j)if(rng()%2){edge[i][j]=edge[j][i]=1;triangles.add(first+i,first+j);squares.add(first+i,first+j);}
        long long tri=0,square=0;
        for(int a=0;a<5;++a)for(int b=a+1;b<5;++b)for(int c=b+1;c<5;++c){
            tri+=edge[a][b]&&edge[b][c]&&edge[c][a];
            for(int d=c+1;d<5;++d){
                square+=edge[a][b]&&edge[b][c]&&edge[c][d]&&edge[d][a];
                square+=edge[a][b]&&edge[b][d]&&edge[d][c]&&edge[c][a];
                square+=edge[a][c]&&edge[c][b]&&edge[b][d]&&edge[d][a];
            }
        }
        triangles.build();squares.build();CHECK(triangles.ret()==tri);CHECK(squares.ret()==square);
    }
    for(int trial=0;trial<80;++trial){
        graphs::_2sat solver(first+3,base);vector<pair<int,int>> clauses;
        for(int i=0,sz=rng()%15;i<sz;++i){
            int a=rng()%8,b=rng()%8;clauses.push_back({a,b});
            auto literal=[&](int v){int result=solver.pos(first+v/2);return v%2?solver.op(result):result;};
            solver.add_or(literal(a),literal(b));
        }
        auto value=[](int mask,int literal){return bool((mask>>(literal/2))&1) != bool(literal%2);};
        bool possible=0;
        for(int mask=0;mask<16;++mask){bool valid=1;for(auto[a,b]:clauses)valid&=value(mask,a)||value(mask,b);possible|=valid;}
        solver.build();CHECK(solver.ret()==possible);
        if(possible){int assignment=0;solver.it([&](int i,int v){if(v)assignment|=1<<(i-first);});for(auto[a,b]:clauses)CHECK(value(assignment,a)||value(assignment,b));}
    }
}
int main(){
    try {for(bool base:{false,true}){check_ranges(base);check_mos_factories(base);check_sets(base);check_ufset(base);check_uf_split(base);check_uf_value_api(base);check_weighted_uf(base);check_weighted_uf_large(base);check_graphs(base);check_flow_build_api(base);check_flow_min_cut(base);check_flow_iteration(base);check_flow_edge_access(base);check_mcmf_api(base);check_mcmf_oracle(base);check_paths_and_flow(base);check_oracles(base);}check_defaults();check_pbs();cout<<"PASS "<<checks<<" base-index checks\n";return 0;}
    catch(const exception& e){cerr<<"FAIL "<<e.what()<<'\n';return 1;}
}
