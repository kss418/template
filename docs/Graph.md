# Graph.cpp

## LCA

`_lca`는 트리나 포리스트에서 이진 리프팅으로 최소 공통 조상을 구한다. 두 정점 사이의 거리와 경로 위 정점도 조회할 수 있다. [소스](../Graph.cpp#L14) · [VS Code 스니펫 `>>lca`](../snippets/lca.code-snippets)

### LCA API

`n`은 최대 정점 번호이고 정점 범위는 `[base, n]`이다. `V`는 정점 수, `E`는 저장한 방향 간선 수다. 공간은 `O(1 + V log(V + 1) + E)`다. 첫 조회 전과 간선 구성이 바뀐 뒤에는 `build()`를 호출한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_lca(int n = 0, bool base = 1)` | 간선이 없는 포리스트를 생성한다. | `O(V log V)` |
| `clear(int n, bool base = 1)` | 기존 간선을 지우고 새 정점 범위로 초기화한다. | `O(V log V)` + 기존 저장 공간 해제 비용 |
| `add(int a, int b)` | `a`와 `b` 사이에 무방향 간선을 추가한다. | `O(1)` amortized |
| `addsol(int a, int b)` | `a → b` 방향만 추가한다. 부모에서 자식 방향으로 넣고, 각 트리의 루트에서 탐색이 시작되도록 한다. | `O(1)` amortized |
| `build(int root = -1)` | 저장한 간선으로 다시 전처리한다. `root`가 지정되면 그 정점부터 탐색한다. 남은 트리는 방문하지 않은 가장 작은 정점에서 시작한다. | `O(V log V + E)` |
| `component(int v)` | 정점 `v`의 컴포넌트 번호를 반환한다. 번호는 이번 전처리의 컴포넌트 방문 순서로 `1`부터 붙는다. | `O(1)` |
| `same_comp(int a, int b)` | 두 정점이 같은 컴포넌트에 속하는지 반환한다. | `O(1)` |
| `depth(int v)` | 루트에서 `v`까지의 간선 수를 반환한다. 루트의 깊이는 `0`이다. | `O(1)` |
| `parent(int v)` | 부모 정점을 반환한다. 루트이면 `-1`이다. | `O(1)` |
| `subtree_size(int v)` | `v` 자신을 포함한 서브트리 정점 수를 반환한다. | `O(1)` |
| `subtree_range(int v)` | 정방향 DFS 순서에서 서브트리가 차지하는 양 끝을 포함한 구간 `[lo, hi]`를 반환한다. 순서의 첫 위치는 `base`다. | `O(1)` |
| `is_ancestor(int a, int b)` | `a`가 `b`의 조상이면 `true`다. `a == b`도 포함한다. 다른 컴포넌트면 `false`다. | `O(1)` |
| `ancestor(int v, int k)` | `v`에서 부모 쪽으로 `k`칸 이동한 정점을 반환한다. `k == 0`이면 `v`, 범위를 벗어나면 `-1`이다. | `O(log V)` |
| `it(const F& f, bool rev = true)` | DFS 순서로 정점마다 `f(v)`를 호출한다. 기본은 역방향이라 자식이 부모보다 먼저 나오고, `false`이면 정방향이다. | `O(V)` + 콜백 비용 |
| `ret(int a, int b)` | 전처리한 루트 기준으로 최소 공통 조상을 반환한다. 다른 컴포넌트면 `-1`이다. | `O(log V)` |
| `ret(int a, int b, int root)` | `root`를 이 질의의 루트로 봤을 때의 최소 공통 조상을 반환한다. 세 정점이 같은 컴포넌트에 있어야 하며, 다르면 `-1`이다. | `O(log V)` |
| `on_path(int a, int b, int v)` | 양 끝을 포함한 `a`에서 `b`까지의 경로에 `v`가 있으면 `true`다. 세 정점이 같은 컴포넌트에 없으면 `false`다. | `O(log V)` |
| `dist(int a, int b)` | 두 정점 사이 경로의 간선 수를 반환한다. 다른 컴포넌트면 `-1`이다. | `O(log V)` |
| `jump(int a, int b, int k)` | `a`에서 `b` 쪽으로 `k`칸 이동한 정점을 반환한다. 다른 컴포넌트이거나 `k`가 `0`부터 경로 길이 사이를 벗어나면 `-1`이다. | `O(log V)` |

### 사용 예시

```cpp
_lca lca(7);
lca.add(1, 2);
lca.add(1, 3);
lca.add(2, 4);
lca.add(2, 5);
lca.add(6, 7); // 별도 컴포넌트
lca.build(1);

assert(lca.ret(4, 5) == 2);
assert(lca.ret(4, 5, 4) == 4); // 이 질의에서만 4를 루트로 사용
assert(lca.dist(4, 3) == 3);
assert(lca.on_path(4, 3, 2) && !lca.on_path(4, 3, 5));
assert(lca.jump(4, 3, 2) == 1); // 4 → 2 → 1 → 3
assert(lca.ret(4, 7) == -1);

vector<int> order(8);
int pos = 1;
lca.it([&](int v){ order[pos++] = v; }, false);
auto [lo, hi] = lca.subtree_range(2);
assert(order[lo] == 2 && hi - lo + 1 == 3);
```

## LCA Policy

`lca_policy`는 `_lca_path<>`에서 사용하는 기본 정책으로, 경로에 있는 `ll` 값의 최댓값을 구한다. 스니펫은 `>>lca` 다음에 `>>lca_path`를 넣는다. [소스](../Graph.cpp#L130) · [VS Code 스니펫 `>>lca_path`](../snippets/lca_path.code-snippets)

### LCA Policy API

`cost`는 입력 값, `node`는 집계 값이다. 두 타입 모두 공개 멤버 `ll v`에 값을 저장한다.

| 항목 | 동작 | 시간 |
| --- | --- | --- |
| `cost(ll v = 0)` | 입력 값을 생성한다. `ll`에서 암시적으로 변환할 수 있다. | `O(1)` |
| `node(ll v)` | 집계 값을 생성한다. | `O(1)` |
| `id()` | 빈 경로를 나타내는 항등원 `node{numeric_limits<ll>::lowest()}`를 반환한다. | `O(1)` |
| `lift(const cost& c)` | 입력을 `node{c.v}`로 변환한다. | `O(1)` |
| `merge(const node& a, const node& b)` | 두 값 중 큰 값을 `node`로 반환한다. | `O(1)` |

### 사용 예시

```cpp
_lca_path<> tree(3);
tree.add(1, 2, -7, -4); // 1 → 2는 -7, 2 → 1은 -4
tree.add(2, 3, -2, -9);
tree.build(1);

assert(tree.query(1, 3).v == -2);
assert(tree.query(3, 1).v == -4);
assert(tree.query(2, 2).v == lca_policy::id().v); // 간선이 없는 경로
```

## LCA Path

`_lca_path<policy = lca_policy, bool edge = true>`는 포리스트에서 간선 또는 정점 값을 경로의 진행 순서대로 집계한다. 스니펫은 `>>lca` 다음에 `>>lca_path`를 넣는다. [소스](../Graph.cpp#L147) · [VS Code 스니펫 `>>lca_path`](../snippets/lca_path.code-snippets)

### LCA Path API

`policy`는 입력 타입 `cost`, 집계 타입 `node`와 정적 함수 `id()`, `lift(cost)`, `merge(node, node)`를 제공한다. `merge(a, b)`는 앞 구간 `a`와 뒤 구간 `b`를 결합하고 결합법칙을 만족해야 한다. `id()`는 양쪽 항등원이며, 결합 순서에 따라 결과가 달라지는 정책도 사용할 수 있다. `_lca_path::cost`와 `_lca_path::node`는 정책의 타입 별칭이다. [기본 정책](#lca-policy)

정점 범위는 `[base, n]`이다. 기본 간선 모드는 양방향 값을 따로 저장하고, `edge = false`이면 정점 값을 저장한다. 첫 조회 전과 간선·정점 값을 수정한 뒤에는 `build()`를 호출한다. `build(root)`는 지정된 루트를 먼저 처리하고, 남은 트리는 미방문 정점 중 번호가 가장 작은 정점부터 탐색한다. 정점 값과 간선은 재빌드 뒤에도 보존된다. 상속한 일반 LCA 조회도 사용할 수 있다. [LCA](#lca)

표에서 `V`는 정점 수, `E`는 저장한 방향 간선 수다. 시간은 정책 값의 복사·대입, 정책 함수, 조건 함수 `f` 각각이 `O(1)`일 때의 비용이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_lca_path(int n = 0, bool base = 1)` | 간선이 없는 포리스트를 생성한다. 정점 모드에서 각 값은 `policy::id()`로 시작한다. | `O(V log V)` |
| `clear(int n, bool base = 1)` | 새 정점 범위로 초기화한다. 기존 간선을 지우고 정점 모드에서 각 값을 항등원으로 되돌린다. | `O(V log V)` + 기존 저장 공간 해제 비용 |
| `add(int a, int b, cost co = cost())`, `add(int a, int b, cost ab, cost ba)` | 간선 모드에서 무방향 간선을 추가한다. 값 하나를 주면 양쪽에 사용하며, 두 값을 주면 각각 `a → b`, `b → a`에 사용한다. | `O(1)` amortized |
| `addsol(int a, int b, cost co = cost())`, `addsol(int a, int b, cost ab, cost ba)` | 간선 모드에서 탐색용 간선을 `a → b`로 추가한다. 경로를 집계할 때는 양방향 값이 각각 사용된다. | `O(1)` amortized |
| `add(int a, int b)` | 정점 모드에서 무방향 간선을 추가한다. | `O(1)` amortized |
| `addsol(int a, int b)` | 정점 모드에서 `a → b` 방향 간선을 추가한다. | `O(1)` amortized |
| `set(int v, const cost& co)` | 정점 모드에서 `v`의 값을 `policy::lift(co)`로 바꾼다. | `O(1)` |
| `make(span<const cost> v)` | 정점 모드에서 모든 값을 교체한다. `v[i]`는 정점 번호 `i`에 대응한다. `[base, n]` 안의 입력만 사용하고, 입력에 없는 정점은 항등원으로 채운다. | `O(V)` |
| `build(int root = -1)` | 모든 컴포넌트의 LCA와 경로 집계 표를 다시 계산한다. `addsol()`로 넣는 간선은 부모에서 자식 방향이어야 하며, 각 트리의 루트에서 탐색이 시작되어야 한다. | `O(V log V + E)` |
| `query(int a, int b)` | `a → b`의 집계 값 `node`를 반환한다. 정점 모드에서는 양 끝을 포함하고 LCA를 한 번 집계한다. 다른 컴포넌트면 항등원을 반환한다. | `O(log V)` |
| `query_up(int v, int k)` | `v`에서 `k`칸 위 조상으로 가는 순서로 집계한다. `0 <= k <= depth(v)`여야 한다. | `O(log V)` |
| `query_down(int v, int k)` | `v`의 `k`칸 위 조상에서 `v`로 내려오는 순서로 집계한다. `0 <= k <= depth(v)`여야 한다. | `O(log V)` |
| `bisect(int a, int b, const F& f)` | `a → b`에서 `f(query(a, v))`가 참인 마지막 정점 `v`를 반환한다. 다른 컴포넌트이거나 통과하는 정점이 없으면 `-1`이다. | `O(log V)` |

`query_up()`과 `query_down()`은 정점 모드에서 양 끝을 포함한다. `k == 0`이면 정점 모드에서는 `v`의 값, 간선 모드에서는 항등원을 반환한다. `bisect()`는 `f(policy::id()) == true`이고, 경로의 접두 구간을 늘릴 때 조건이 거짓이 된 뒤 계속 거짓이어야 한다. 간선 모드에서 같은 컴포넌트의 시작 정점은 빈 경로로 조건을 통과한다. `bisect()`의 보조 공간은 `O(log(V + 1))`이다.

### 사용 예시

```cpp
class concat_policy{
public:
    using node = string;
    using cost = string;
    static node id(){ return ""; }
    static node lift(const cost& c){ return c; }
    static node merge(const node& a, const node& b){ return a + b; }
};

_lca_path<concat_policy, false> tree(3);
tree.add(1, 2);
tree.add(1, 3);
tree.make(array<string, 4>{"", "a", "b", "c"}); // 정점 1부터 값을 읽음
tree.build(1);

assert(tree.query(2, 3) == "bac"); // 2 → 1 → 3
assert(tree.query_up(2, 1) == "ba");
assert(tree.query_down(2, 1) == "ab");
assert(tree.bisect(2, 3, [](const string& s){ return s.size() <= 2; }) == 1);
```

## Virtual Tree

`_vtree`는 가중 무방향 포리스트에서 선택한 정점과 그 최소 공통 조상을 남겨 가상 트리를 만든다. 스니펫은 `>>lca` 다음에 `>>vtree`를 넣는다. [소스](../Graph.cpp#L283) · [VS Code 스니펫 `>>vtree`](../snippets/vtree.code-snippets)

### Virtual Tree API

정점 범위는 `[base, n]`이다. 간선과 가중치를 함께 관리하는 `_vtree`의 입력 함수로 원본 포리스트를 구성한다. 첫 조회와 `make()` 전, 그리고 원본 간선을 수정한 뒤에는 `build()`를 호출한다. `build(root)`는 지정된 루트를 먼저 처리하고, 남은 트리는 미방문 정점 중 번호가 가장 작은 정점부터 탐색한다. 상속한 `ret()`, `parent()`, 서브트리 조회 등은 원본 포리스트에 적용되며, `dist()`는 원본 경로의 간선 수를 반환한다. [LCA](#lca)

`make()`에 넘기는 정점은 모두 같은 컴포넌트에 있어야 한다. 가상 간선은 루트 아래의 각 가상 정점을 가장 가까운 가상 조상과 연결하고 원본 경로의 가중치 합을 담는다. 가중치는 음수도 허용하며, 연결 여부는 `same_comp()`로 판정할 수 있다. 누적 거리와 경로 합은 `i128`로 계산하며, 반환할 거리와 각 가상 간선의 가중치는 `ll` 범위에 있어야 한다.

`V`는 원본 정점 수, `E`는 원본의 저장된 방향 간선 수, `k`는 이번에 넘긴 정점 수, `p`는 직전 가상 트리의 정점 수다. 가상 트리 결과는 `make()`, `build()`, `clear()`에서 갱신된다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_vtree(int n = 0, bool base = 1)` | 간선이 없는 포리스트를 생성한다. | `O(V log V)` |
| `clear(int n, bool base = 1)` | 원본과 가상 트리를 비우고 새 정점 범위로 초기화한다. | `O(V log V)` + 기존 저장 공간 해제 비용 |
| `add(int a, int b, ll c = 1)` | 가중치가 `c`인 무방향 간선을 원본에 추가한다. | `O(1)` amortized |
| `build(int root = -1)` | 원본의 모든 컴포넌트에 대해 LCA와 루트부터의 누적 거리를 계산하고 가상 트리를 비운다. | `O(V log V + E)` |
| `make(span<const int> v)` | 선택 정점과 필요한 LCA를 합치고 중복을 제거해 가상 트리를 만든다. 결과를 원본의 정방향 DFS 순서로 `vector<int>`에 담아 반환한다. 입력이 비면 가상 트리도 비운다. `nodes()`의 전체나 일부도 입력으로 넘길 수 있다. | `O(p + k log k + k log V)` |
| `nodes()` | 현재 가상 정점을 `const vector<int>&`로 반환한다. 순서는 `make()`의 반환값과 같다. | `O(1)` |
| `root()` | 가상 트리의 루트 정점을 반환한다. 가상 트리가 비어 있으면 `-1`이다. | `O(1)` |
| `dist_root(int v)` | 원본에서 `v`가 속한 컴포넌트의 루트부터 `v`까지의 가중치 합을 반환한다. | `O(1)` |
| `dist_tree(int a, int b)` | 원본의 `a`와 `b` 사이 경로의 가중치 합을 반환한다. 다른 컴포넌트면 `-1`이다. | `O(log V)` |
| `it_child(int v, const F& f)` | `v`의 직계 가상 자식마다 `f(child, weight)`를 호출한다. | `O(outdegree(v))` + 콜백 비용 |
| `it_edge(const F& f)` | 가상 간선마다 `f(parent, child, weight)`를 호출한다. | 가상 정점 수에 선형 + 콜백 비용 |

### 사용 예시

```cpp
_vtree tree(6);
tree.add(1, 2, 4);
tree.add(2, 3, 2);
tree.add(3, 4, 3);
tree.add(2, 5, -1);
tree.build(1);

auto selected = tree.make(array{4, 5, 4});
assert(selected.size() == 3 && tree.root() == 2); // 4와 5의 LCA
assert(tree.dist_tree(4, 5) == 4 && tree.dist(4, 5) == 3);

map<int, ll> children;
tree.it_child(2, [&](int v, ll w){ children[v] = w; });
assert((children == map<int, ll>{{4, 5}, {5, -1}})); // 2 → 3 → 4의 가중치 합은 5
```

## Binary Lifting Table

`_st`는 정점마다 다음 정점과 이동 비용을 기록한다. 정해진 횟수만큼 이동하거나, 예산 안에서 갈 수 있는 곳까지 이동한 뒤 `{도착 정점, 사용한 비용}`을 조회한다. [소스](../Graph.cpp#L372) · [VS Code 스니펫 `>>st`](../snippets/st.code-snippets)

### Binary Lifting Table API

정점 범위는 `[base, n]`이고 `n + 1`은 종료 정점이다. `set()`으로 지정하지 않은 정점은 비용 `1`로 종료 정점에 간다. 종료 정점은 비용 `0`으로 자기 자신에게 이동한다. `next()`, `ret()`, `jump()`의 시작점으로도 `n + 1`을 사용할 수 있다.

`B = max(1, bit_width(max_step))`는 전처리 레벨 수다. 공간은 `O((V + 1)B)`이고 `V`는 정점 수다. `max_step`은 테이블 크기를 정한다. 예산 조회를 할 때는 필요한 이동 횟수를 테이블이 덮도록 설정한다. 처음 조회할 때와 전이를 수정한 뒤에는 `ret()`이나 `jump()` 전에 `build()`를 호출한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_st(int n = 0, u64 max_step = 1ULL << 63, bool base = 1)` | 기본 전이로 초기화한다. | `O(VB + B)` |
| `clear(int n, u64 m = 1ULL << 63, bool base = 1)` | 정점 범위와 전처리 상한을 다시 정하고 전이를 초기화한다. | `O(VB + B)` + 기존 테이블 해제 비용 |
| `set(int st, int en, ll co = 1)` | `st`의 다음 정점을 `en`, 비용을 `co`로 설정한다. `en`은 종료 정점일 수 있다. | `O(1)` |
| `build()` | 저장한 전이로 점프와 누적 비용 테이블을 다시 계산한다. | `O(VB + B)` |
| `next(int v)` | 현재 저장한 `v`의 바로 다음 정점을 반환한다. | `O(1)` |
| `ret(int cur, ll co)` | 예산 `co`로 최대한 이동한 도착 정점과 소모한 비용을 반환한다. `co >= 0`이고 실제 정점의 전이 비용은 양수여야 한다. | `O(B)` |
| `jump(int cur, u64 k)` | 정확히 `k`번 이동한 도착 정점과 비용 합을 반환한다. `k <= max_step`이어야 하며 전이 비용에 `0`이나 음수를 쓸 수 있다. 비용 합은 `ll` 범위에 있어야 한다. | `O(B)` |

### 사용 예시

```cpp
_st walk(3, 16);
walk.set(1, 2, 3);
walk.set(2, 3, 2);
walk.build();

assert(walk.next(1) == 2);
assert((walk.ret(1, 4) == pair<int, ll>{2, 3}));
assert((walk.jump(1, 2) == pair<int, ll>{3, 5}));
assert((walk.jump(1, 16) == pair<int, ll>{4, 6})); // 3에서 종료 정점으로 가는 기본 비용은 1
```

## MST

`_mst<T = ll>`은 크루스칼 알고리즘으로 무방향 그래프의 최소 또는 최대 신장 포리스트를 구한다. 스니펫은 `>>uf` 다음에 `>>mst`를 넣는다. [소스](../Graph.cpp#L423) · [VS Code 스니펫 `>>mst`](../snippets/mst.code-snippets)

### MST API

정점 범위는 `[base, n]`이다. `V`는 정점 수, `E`는 간선 수, `K`는 선택한 간선 수다. 비용 타입 `T`는 복사와 대입, `<` 비교, `+=`를 지원해야 하고 `T{}`는 합의 항등원이어야 한다. 누적 비용은 `T` 범위에 있어야 한다. 공개 타입 `edge`에는 `int s, e`와 `T c`가 있다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_mst(int n = 0, bool base = 1)` | 간선이 없는 그래프를 초기화한다. | `O(V)` |
| `clear(int n, bool base = 1)` | 간선과 결과를 지우고 새 정점 범위로 초기화한다. 간선 ID는 `0`부터 다시 시작한다. | `O(V)` + 기존 원소 정리 비용 |
| `add(int st, int en, T c)` | 무방향 간선을 추가하고 삽입 순서의 0 기반 ID를 반환한다. | `O(1)` amortized |
| `get_edge(int id)` | 등록된 간선을 `const edge&`로 반환한다. 간선 추가나 `clear()`로 참조가 무효화될 수 있다. | `O(1)` |
| `build(int components = 1, bool maximum = false)` | 최소 비용 순으로 간선을 선택해 컴포넌트 수가 `components` 이하가 되면 `true`를 반환한다. `maximum = true`이면 큰 비용부터 선택한다. 같은 비용은 두 모드 모두 ID가 작은 간선부터 본다. 목표에 못 미치면 `false`를 반환하고 가능한 만큼 연결한 결과를 저장한다. | `O(V + E log E)` |
| `ret()` | 마지막 빌드에서 선택한 간선의 비용 합을 `T`로 반환한다. | `O(1)` |
| `it_edge(const F& f)` | 선택한 순서대로 `f(id, st, en, c)`를 호출한다. | `O(K)` + 콜백 비용 |
| `it_unused_edge(const F& f)` | 선택되지 않은 간선마다 ID 오름차순으로 `f(id, st, en, c)`를 호출한다. | `O(E)` + 콜백 비용 |

`build()`는 저장된 간선으로 항상 다시 계산한다. 자기 루프와 이미 연결된 두 정점을 잇는 간선은 선택에서 건너뛴다. 간선을 추가한 뒤에는 다시 빌드하고 결과를 조회한다.

### 사용 예시

```cpp
_mst<> tree(4);
tree.add(1, 2, 4);
int cheap = tree.add(2, 3, 1);
tree.add(1, 3, 3);

bool connected = tree.build();
assert(!connected && tree.ret() == 4); // 4번이 고립돼 있어서 포리스트가 남는다.
bool ok = tree.build(2);
assert(ok && tree.ret() == 4);

vector<int> selected;
tree.it_edge([&](int id, int, int, ll){ selected.push_back(id); });
assert((selected == vector<int>{cheap, 2}));
assert(tree.get_edge(cheap).c == 1);
vector<int> unused;
tree.it_unused_edge([&](int id, int, int, ll){ unused.push_back(id); });
assert((unused == vector<int>{0})); // 비용 4인 간선만 남는다.
```

## SCC

`_scc`는 방향 그래프의 강한 연결 요소를 코사라주 알고리즘으로 구한다. 서로 왕복할 수 있는 정점들이 같은 요소에 속한다. [소스](../Graph.cpp#L487) · [VS Code 스니펫 `>>scc`](../snippets/scc.code-snippets)

### SCC API

`n`은 최대 정점 번호이고 정점 범위는 `[base, n]`이다. `n = 0, base = 1`이면 빈 그래프이고, `n = 0, base = 0`이면 정점 `0` 하나가 있다. `V`는 정점 수, `E`는 중복을 포함해 추가한 방향 간선 수, `K`는 연결 요소 수다. 공간은 `O(1 + V + E)`이고 재귀 DFS의 깊이는 최악 `V`다.

결과를 조회하려면 생성, 간선 추가, `clear()` 뒤에 `build()`를 호출한다. 연결 요소 번호 `cid`는 정점의 `base`와 관계없이 `[0, K)`다. 서로 다른 요소를 잇는 간선 `u → v`는 `component(u) < component(v)`를 만족하므로 번호 오름차순이 위상 순서다. 다시 빌드하면 번호와 그룹 참조를 다시 얻는다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_scc(int max_index = 0, bool base = 1)` | 간선이 없는 방향 그래프를 생성한다. | `O(V)` |
| `clear(int max_index, bool base = 1)` | 간선과 결과를 지우고 새 정점 범위로 초기화한다. | `O(V)` + 기존 저장 공간 해제 비용 |
| `addsol(int s, int e)` | `s → e` 방향 간선 하나를 추가한다. 자기 루프와 중복 간선을 허용한다. | `O(1)` amortized |
| `build()` | 저장한 간선으로 모든 연결 요소를 다시 계산한다. 고립 정점도 포함한다. | `O(V + E)` |
| `component(int v)` | 정점 `v`의 연결 요소 번호를 반환한다. | `O(1)` |
| `same(int a, int b)` | 두 정점이 같은 연결 요소에 속하면 `true`다. | `O(1)` |
| `comp_cnt()` | 연결 요소 수를 반환한다. | `O(1)` |
| `group_size(int cid)` | 해당 요소의 정점 수를 반환한다. | `O(1)` |
| `root(int cid)` | 역그래프 DFS에서 해당 요소를 처음 방문한 정점을 대표로 반환한다. | `O(1)` |
| `get_group(int cid)` | 요소의 정점들을 DFS 방문 순서로 담은 `const vector<int>&`를 반환한다. | `O(1)` |
| `groups()` | 번호순으로 그룹을 담은 `const vector<vector<int>>&`를 반환한다. | `O(1)` |
| `it_cid(const F& f, bool rev = false)` | 각 요소 번호에 `f(cid)`를 호출한다. 기본은 오름차순, `rev = true`이면 내림차순이다. | `O(K)` + 콜백 비용 |
| `it_group(int cid, const F& f)` | 해당 그룹의 저장 순서대로 `f(v)`를 호출한다. | `O(group_size(cid))` + 콜백 비용 |
| `it_all(const F& f, bool rev = false)` | 모든 정점에 `f(v)`를 호출한다. `rev`가 요소 순서를 정하고, 각 그룹 안에서는 저장 순서를 따른다. | `O(V)` + 콜백 비용 |

### 사용 예시

```cpp
_scc g(2, 0);
g.addsol(0, 1);
g.addsol(1, 0);
g.addsol(1, 2);
g.build();

assert(g.comp_cnt() == 2 && g.same(0, 1));
assert(g.component(0) < g.component(2));
assert(g.group_size(g.component(0)) == 2);

g.addsol(2, 0);
g.build();
assert(g.comp_cnt() == 1 && g.same(0, 2));
```

## SCC DAG

`_scc_dag`는 각 강한 연결 요소를 정점으로 축약한 DAG를 구한다. 요소 내부 간선은 제외하며 두 요소 사이에 같은 방향의 간선이 여럿 있어도 하나만 저장한다. 스니펫은 `>>scc` 다음에 `>>scc_dag`를 넣는다. [SCC](#scc) · [소스](../Graph.cpp#L552) · [VS Code 스니펫 `>>scc_dag`](../snippets/scc_dag.code-snippets)

### SCC DAG API

정점 범위와 연결 요소 번호는 `_scc`와 같다. `V`와 `E`는 원래 그래프의 정점 수와 방향 간선 수, `K`와 `D`는 축약 DAG의 정점 수와 간선 수다. DAG는 정방향·역방향 인접 리스트와 정방향 진입·진출 차수를 저장하며 추가 공간은 `O(1 + K + D)`다.

상속받은 `addsol()`로 간선을 넣는다. 첫 조회 전과 입력을 바꾼 뒤에는 `_scc_dag::build()`로 연결 요소와 DAG를 함께 갱신한다. 다시 빌드한 뒤에는 요소 번호와 인접 리스트 원소의 참조를 다시 얻는다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_scc_dag(int max_index = 0, bool base = 1)` | 간선이 없는 방향 그래프를 생성한다. | `O(V)` |
| `clear(int max_index, bool base = 1)` | 새 정점 범위로 초기화하고 원래 간선과 DAG 결과를 지운다. | `O(V)` + 기존 저장 공간 해제 비용 |
| `build()` | 저장한 원래 간선으로 연결 요소와 DAG를 다시 계산한다. | `O(V + E)` |
| `dag(bool rev = false)` | 정방향 인접 리스트를 `const vector<vector<int>>&`로 반환한다. `rev = true`이면 역방향이다. 각 방향에서 행 번호는 출발 요소 번호다. | `O(1)` |
| `ind()` | 요소 번호로 접근하는 정방향 DAG의 진입 차수를 `const vector<int>&`로 반환한다. | `O(1)` |
| `outd()` | 요소 번호로 접근하는 정방향 DAG의 진출 차수를 `const vector<int>&`로 반환한다. | `O(1)` |
| `it_dag(const F& f, bool rev = false)` | 선택한 방향의 각 간선마다 `f(from, to)`를 호출한다. 출발 요소 번호는 두 방향 모두 오름차순이며, 각 행 안에서는 인접 리스트의 저장 순서를 따른다. | `O(K + D)` + 콜백 비용 |
| `it_top(const F& merge, const G& done, bool rev = true)` | 위상 순서로 각 요소를 방문해 `done(cur)`을 호출한 뒤 나가는 각 간선에 `merge(cur, next)`를 호출한다. 기본은 역방향 간선과 요소 번호 내림차순이며, `rev = false`이면 정방향 간선과 오름차순이다. | `O(K + D)` + 콜백 비용 |

### 사용 예시

```cpp
_scc_dag g(4);
g.addsol(1, 2);
g.addsol(2, 1);
g.addsol(1, 3);
g.addsol(2, 3);
g.addsol(3, 4);
g.build();

int a = g.component(1), b = g.component(3), c = g.component(4);
assert(g.dag()[a] == vector<int>{b} && g.ind()[b] == 1);
assert(g.dag(true)[b] == vector<int>{a});

vector<int> longest(g.comp_cnt());
g.it_top([&](int from, int to){
    longest[to] = max(longest[to], longest[from] + 1);
}, [](int){}, false);
assert(longest[c] == 2);
```

## 2-SAT

`_2sat`는 리터럴의 함의 그래프에서 강한 연결 요소를 구해 제약을 모두 만족할 수 있는지 판정하고, 가능하면 해 하나를 구한다. 스니펫은 `>>scc` 다음에 `>>2sat`를 넣는다. [SCC](#scc) · [소스](../Graph.cpp#L598) · [VS Code 스니펫 `>>2sat`](../snippets/2sat.code-snippets)

### 2-SAT API

`n`은 최대 변수 번호, `N = n - base + 1`은 변수 수다. 변수 번호는 `[base, n]`이고, 리터럴 번호는 양의 리터럴이 `[base, n]`, 음의 리터럴이 `[n + 1, n + N]`이다. 변수 번호로 `pos(v)`와 `neg(v)`를 호출해 제약에 넘길 리터럴 번호를 얻는다. `E`는 리터럴 사이에 추가된 함의 간선 수이며 공간은 `O(1 + N + E)`다.

첫 결과 조회 전과 제약을 바꾼 뒤에는 `build()`를 호출한다. `value()`, `it()`, `it_literal()`은 마지막 빌드에서 `ret() == true`일 때 사용한다. 기본 생성된 객체에는 변수가 없으며 빌드하면 만족 가능하다. `n = 0, base = 0`이면 변수 `0` 하나가 있다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_2sat(int max_index = 0, bool base = 1)` | 제약 없이 지정한 범위의 변수를 생성한다. | `O(N)` |
| `clear(int max_index, bool base = 1)` | 제약과 결과를 지우고 새 변수 범위로 초기화한다. | `O(N)` + 기존 저장 공간 해제 비용 |
| `pos(int v)` | 변수 `v`의 양의 리터럴 번호인 `v`를 반환한다. | `O(1)` |
| `neg(int v)` | 변수 `v`의 음의 리터럴 번호인 `v + N`을 반환한다. | `O(1)` |
| `op(int literal)` | 리터럴의 부정에 해당하는 번호를 반환한다. | `O(1)` |
| `build()` | 저장된 제약으로 만족 가능 여부와 가능한 해 하나를 다시 계산한다. 반환 타입은 `void`다. | `O(N + E)` |
| `ret()` | 마지막 빌드에서 해를 찾았으면 `true`다. | `O(1)` |
| `value(int v)` | 해에서 변수 번호 `v`에 배정된 `bool` 값을 반환한다. | `O(1)` |
| `it(const F& f)` | 각 변수에 번호 오름차순으로 `f(v, value(v))`를 호출한다. | `O(N)` + 콜백 비용 |
| `it_literal(const F& f)` | 각 리터럴에 `f(literal, truth)`를 호출한다. 양의 리터럴을 먼저, 음의 리터럴을 나중에 각각 번호 오름차순으로 방문한다. | `O(N)` + 콜백 비용 |

### 제약 추가

모든 인자는 인코딩된 리터럴 번호다. 각 호출은 기존 제약에 새 제약을 더하며 시간은 `O(1)` amortized다.

| 함수 | 추가하는 제약 |
| --- | --- |
| `add_imp(int a, int b)` | `a → b`를 강제한다. 함의 그래프에는 대우 `¬b → ¬a`도 추가한다. |
| `add_or(int a, int b)` | `a`, `b` 중 적어도 하나가 참이다. |
| `add_true(int a)` | `a`를 참으로 강제한다. |
| `add_false(int a)` | `a`를 거짓으로 강제한다. |
| `add_eq(int a, int b)` | `a`와 `b`의 진릿값이 같다. |
| `add_xor(int a, int b)` | `a`, `b` 중 정확히 하나가 참이다. |
| `add_most1(int a, int b)`, `add_most1(int a, int b, int c)` | 인자 중 참의 개수는 최대 하나다. |
| `add_least2(int a, int b, int c)` | 세 인자 중 적어도 둘이 참이다. |

### 사용 예시

```cpp
_2sat sat(1, 0);
sat.add_true(sat.pos(0));
sat.add_imp(sat.pos(0), sat.neg(1));
sat.build();
assert(sat.ret() && sat.value(0) && !sat.value(1));

vector<bool> truth(4);
sat.it_literal([&](int literal, bool val){ truth[literal] = val; });
assert(truth[sat.pos(0)] && truth[sat.neg(1)]);

sat.add_true(sat.pos(1));
sat.build();
assert(!sat.ret());
```

## Bipartite Matching

`_bm`은 Hopcroft–Karp 알고리즘으로 이분 그래프의 최대 매칭을 구한다. 매칭 크기와 각 정점의 상대를 조회할 수 있다. [소스](../Graph.cpp#L654) · [VS Code 스니펫 `>>bm`](../snippets/bm.code-snippets)

### Bipartite Matching API

`a`, `b`는 각각 왼쪽과 오른쪽의 최대 정점 번호다. 양쪽 정점 범위는 각각 `[base, a]`, `[base, b]`다. `base = 1`에서 상한이 `0`인 쪽은 비어 있고, `base = 0`에서 상한이 `0`인 쪽에는 정점 `0`이 하나 있다. 아래에서 `L`, `R`은 양쪽 정점 수, `D = min(L, R)`, `E`는 중복을 포함해 저장한 간선 수다. 공간은 `O(1 + L + R + E)`다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_bm(int a = 0, int b = 0, bool base = 1)` | 간선이 없는 이분 그래프를 생성한다. | `O(L + R)` |
| `clear(int a, int b, bool base = 1)` | 저장한 간선과 매칭을 지우고 양쪽 정점 범위를 초기화한다. | `O(L + R)` + 기존 저장 공간 정리 비용 |
| `addsol(int s, int e)` | 왼쪽 정점 `s`와 오른쪽 정점 `e` 사이에 간선을 추가한다. | `O(1)` amortized |
| `build()` | 저장한 간선으로 빈 매칭부터 다시 계산한다. | `O(L + R + (L + E)√D)` |
| `augment()` | 기존 매칭에서 시작해 현재 간선으로 최대 매칭까지 확장한다. 첫 계산에도 쓸 수 있고, 증강 경로에서 기존 짝을 바꿀 수 있다. | `O(L + (L + E)√D)` |
| `ret()` | 매칭된 쌍의 수를 `int`로 반환한다. | `O(1)` |
| `match_left(int v)` | 왼쪽 정점 `v`에 매칭된 오른쪽 정점 번호를 반환한다. 짝이 없으면 `-1`이다. | `O(1)` |
| `match_right(int v)` | 오른쪽 정점 `v`에 매칭된 왼쪽 정점 번호를 반환한다. 짝이 없으면 `-1`이다. | `O(1)` |
| `it_all(const F& f)` | 왼쪽 정점 번호 순으로 `f(왼쪽 정점, 오른쪽 상대)`를 호출한다. 미매칭 정점의 상대는 `-1`이다. | `O(L)` + 콜백 비용 |
| `it_matched(const F& f)` | 왼쪽 정점 번호 순으로 매칭된 쌍에만 `f(왼쪽 정점, 오른쪽 상대)`를 호출한다. | `O(L)` + 콜백 비용 |
| `it_cover(const F& left, const G& right)` | 최소 정점 덮개 하나를 순회한다. 왼쪽 정점에 `left(v)`, 오른쪽 정점에 `right(v)`를 각각 번호 순으로 호출한다. | `O(L + R)` + 콜백 비용 |

최초 조회 전과 간선 추가 후에는 `build()` 또는 `augment()`를 호출한다. 최소 정점 덮개의 크기는 `ret()`과 같다.

### 사용 예시

```cpp
_bm bm(2, 1, 0);
bm.addsol(0, 0);
bm.addsol(1, 0);
bm.build();
assert(bm.ret() == 1);

vector<int> left, right;
bm.it_cover([&](int v){ left.push_back(v); }, [&](int v){ right.push_back(v); });
assert(left.empty() && right == vector<int>{0}); // 오른쪽 0번이 두 간선을 모두 덮는다.

bm.addsol(0, 1);
bm.augment();
assert(bm.ret() == 2);
assert(bm.match_left(0) == 1 && bm.match_right(0) == 1);
assert(bm.match_left(2) == -1);

vector<pair<int, int>> pairs;
bm.it_matched([&](int a, int b){ pairs.emplace_back(a, b); });
assert((pairs == vector<pair<int, int>>{{0, 1}, {1, 0}}));
```

## BCC

`_bcc`는 무방향 그래프에서 DFS로 단절점, 단절선(bridge), 정점 이중 연결 요소의 간선 블록을 구한다. 단절선은 간선 하나짜리 블록이 되고, 단절점은 여러 블록에 속할 수 있다. [소스](../Graph.cpp#L735) · [VS Code 스니펫 `>>bcc`](../snippets/bcc.code-snippets)

### BCC API

`n`은 최대 정점 번호이고 정점 범위는 `[base, n]`이다. 정점 번호, 간선 ID, 블록 번호는 모두 `int`다. 간선 ID와 블록 번호는 정점의 `base`와 관계없이 0부터 시작한다. 평행 간선은 각각 별도 ID로 저장한다. 자기 루프도 ID를 받으며, `edge_block()` 값은 `-1`이다. 고립 정점의 블록 목록은 비어 있다.

`V`는 정점 수, `E`는 삽입한 간선 수다. 전처리를 포함해 공간은 `O(1 + V + E)`이고, 재귀 DFS 깊이는 최대 `V`다. 처음 결과를 읽을 때와 입력을 바꾼 뒤에는 `build()`를 호출한다. 입력만 읽는 `get_edge()`는 해당 간선을 추가한 직후에도 사용할 수 있다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_bcc(int n = 0, bool base = 1)` | 간선이 없는 그래프를 만든다. | `O(V)` |
| `clear(int n, bool base = 1)` | 모든 간선을 지우고 지정한 정점 범위로 초기화한다. 다음 간선 ID는 0이다. | `O(V)` + 기존 저장 공간 해제 비용 |
| `clear()` | 저장한 간선과 정점 범위를 유지하고 전처리 결과를 비운다. | `O(V + E)` |
| `add(int s, int e)` | 무방향 간선을 추가하고 삽입 순서대로 간선 ID를 반환한다. | `O(1)` amortized |
| `build()` | 저장한 간선으로 모든 연결 요소를 다시 전처리한다. 블록 번호는 이번 DFS에서 블록을 찾은 순서대로 붙인다. | `O(V + E)` |
| `is_cut(int v)` | `v`가 단절점이면 `true`를 반환한다. | `O(1)` |
| `split_count(int v)` | `v`가 속한 연결 요소에서 `v`를 지웠을 때 남는 연결 요소의 개수를 `int`로 반환한다. 2 이상이면 단절점이고, 고립 정점이면 0이다. | `O(1)` |
| `get_edge(int id)` | 간선의 두 끝점을 삽입할 때 넘긴 순서대로 반환한다. | `O(1)` |
| `block_count()` | 블록 개수를 반환한다. | `O(1)` |
| `is_cycle(int cid)` | 블록 전체가 사이클 하나면 `true`다. 평행 간선 두 개로 이루어진 블록은 길이 2인 사이클이다. | `O(1)` |
| `edge_block(int id)` | 간선이 속한 블록 번호를 반환한다. | `O(1)` |
| `vertex_blocks(int v)` | `v`가 속한 블록 번호의 목록을 반환한다. | `O(1)` |
| `it_point(const F& f)` | 각 단절점에 `f(v)`를 호출한다. | `O(단절점 수)` |
| `it_bridge_id(const F& f)` | 각 단절선에 `f(id)`를 호출한다. | `O(단절선 수)` |
| `it_block_edge(int cid, const F& f)` | 블록 `cid`의 각 간선에 `f(id)`를 호출한다. | `O(블록의 간선 수)` |
| `it_block_vertex(int cid, const F& f)` | 블록 `cid`의 서로 다른 정점에 각각 `f(v)`를 호출한다. | `O(블록의 정점 수)` |

목록과 끝점 쌍을 반환하는 함수는 const 참조를 돌려준다. 순회 시간에는 콜백 실행 비용이 추가된다. 간선 ID를 `get_edge()`에 넘기면 끝점을 읽을 수 있다.

### 사용 예시

```cpp
_bcc graph(6); // 6번은 고립 정점
int first = graph.add(1, 2); // 1–2–3–1 삼각형
graph.add(2, 3);
graph.add(3, 1);
int bridge = graph.add(3, 4); // 삼각형과 4–5 구간을 잇는 단절선
int parallel = graph.add(4, 5);
graph.add(4, 5); // 같은 끝점에 간선 두 개
int loop = graph.add(5, 5);
graph.build();

vector<int> cuts;
graph.it_point([&](int v){ cuts.push_back(v); }); // 단절점의 정점 번호
sort(cuts.begin(), cuts.end());
assert((cuts == vector<int>{3, 4}));
assert(graph.split_count(3) == 2); // 3을 지우면 {1, 2}와 {4, 5}로 분리

vector<pair<int, int>> bridges;
graph.it_bridge_id([&](int id){
    bridges.push_back(graph.get_edge(id)); // 간선 ID로 끝점 조회
});
assert((bridges == vector<pair<int, int>>{{3, 4}}));

vector<int> sizes;
for(int cid = 0;cid < graph.block_count();cid++){
    int count = 0;
    graph.it_block_edge(cid, [&](int id){
        assert(graph.edge_block(id) == cid);
        count++; // 같은 끝점의 평행 간선도 각각 한 번 방문
    });
    sizes.push_back(count);
}
sort(sizes.begin(), sizes.end());
assert((sizes == vector<int>{1, 2, 3})); // 단절선, 평행 간선, 삼각형 블록

int triangle = graph.edge_block(first); // 간선 하나로 블록 번호 조회
assert(graph.is_cycle(triangle) && graph.is_cycle(graph.edge_block(parallel)));
assert(!graph.is_cycle(graph.edge_block(bridge)));
vector<int> vertices;
graph.it_block_vertex(triangle, [&](int v){ vertices.push_back(v); });
sort(vertices.begin(), vertices.end());
assert((vertices == vector<int>{1, 2, 3})); // 블록 안에서 정점은 중복 없이 방문
assert(graph.vertex_blocks(3).size() == 2); // 삼각형과 단절선 블록
assert(graph.vertex_blocks(6).empty()); // 고립 정점
assert(graph.edge_block(loop) == -1); // 자기 루프
```

## 3 Cycle

`_3cycle`은 단순 무방향 그래프에서 삼각형 개수를 세고 각 삼각형의 세 정점을 순회한다. 서로 다른 세 정점이 이루는 삼각형마다 한 번씩 센다. [소스](../Graph.cpp#L831) · [VS Code 스니펫 `>>3cycle`](../snippets/3cycle.code-snippets)

### 3 Cycle API

`n`은 최대 정점 번호이고 정점 범위는 `[base, n]`이다. 정점 번호는 `int`다. 각 무방향 간선은 서로 다른 두 정점으로 한 번씩 추가한다. 입력에 자기 루프나 중복 간선이 있으면 호출 전에 제거한다.

`V`는 정점 수, `E`는 무방향 간선 수다. 공간은 `O(1 + V + E)`다. 처음 조회하거나 순회하기 전과 간선을 바꾼 뒤에는 `build()`를 호출한다. `mod = 0`이면 정확한 개수를 반환하며, 이때 개수는 `ll` 범위에 들어가야 한다. 나머지가 필요하면 양의 `ll` 값 `mod`를 넘긴다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_3cycle(int n = 0, bool base = 1)` | 간선이 없는 그래프를 만든다. | `O(V)` |
| `clear(int n, bool base = 1)` | 모든 간선을 지우고 지정한 정점 범위로 초기화한다. | `O(V)` + 기존 저장 공간 해제 비용 |
| `add(int st, int en)` | `st`와 `en` 사이에 무방향 간선을 추가한다. | `O(1)` amortized |
| `build(ll mod = 0)` | 전체 삼각형 개수와 정점별 참여 횟수를 다시 계산한다. `mod > 0`이면 개수를 `mod`로 나눈 나머지를 저장한다. | `O(V + E√E)` |
| `ret()` | 마지막 `build()`에서 저장한 개수를 `ll`로 반환한다. | `O(1)` |
| `count(int v)` | 정점 `v`를 포함하는 삼각형 수를 `ll`로 반환한다. `ret()`과 같은 `mod`를 적용한다. | `O(1)` |
| `it_triangle(const F& f)` | 모든 삼각형마다 `f(a, b, c)`를 한 번씩 호출한다. `mod`를 지정한 뒤에도 전체를 순회한다. | `O(V + E√E)` + 콜백 비용 |

### 사용 예시

```cpp
_3cycle graph(4);
for (auto [a, b] : vector<pair<int, int>>{{1, 2}, {2, 3}, {3, 1}, {2, 4}, {4, 1}})
    graph.add(a, b);

graph.build(2);
assert(graph.ret() == 0);
assert(graph.count(1) == 0 && graph.count(3) == 1); // 1번은 두 삼각형에 참여하므로 2 % 2 = 0
int seen = 0;
graph.it_triangle([&](int, int, int){ ++seen; });
assert(seen == 2);

graph.build();
assert(graph.ret() == 2);
```

## 4 Cycle

`_4cycle`은 단순 무방향 그래프에서 서로 다른 네 정점을 지나는 길이 4의 사이클을 센다. 같은 사이클의 시작점이나 방향만 바뀌면 한 번으로 세고, 같은 네 정점이라도 사용하는 간선이 다르면 별개로 센다. 네 정점 사이에 대각선 간선이 있어도 포함한다. [소스](../Graph.cpp#L877) · [VS Code 스니펫 `>>4cycle`](../snippets/4cycle.code-snippets)

### 4 Cycle API

`n`은 최대 정점 번호이고 정점 범위는 `[base, n]`이다. 정점 번호는 `int`다. 각 무방향 간선은 서로 다른 두 정점으로 한 번씩 추가한다. 입력에 자기 루프나 중복 간선이 있으면 호출 전에 제거한다.

`V`는 정점 수, `E`는 무방향 간선 수, `C₄`는 실제 사이클 개수다. 공간은 순회 중에도 `O(1 + V + E)`다. 처음 조회하거나 순회하기 전과 간선을 바꾼 뒤에는 `build()`를 호출한다. `mod = 0`이면 전체 개수와 정점별 개수가 `ll` 범위에 들어가야 한다. 나머지가 필요하면 양의 `ll` 값 `mod`를 넘긴다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_4cycle(int n = 0, bool base = 1)` | 간선이 없는 그래프를 만든다. | `O(V)` |
| `clear(int n, bool base = 1)` | 모든 간선을 지우고 지정한 정점 범위로 초기화한다. | `O(V)` + 기존 저장 공간 해제 비용 |
| `add(int st, int en)` | `st`와 `en` 사이에 무방향 간선을 추가한다. | `O(1)` amortized |
| `build(ll mod = 0)` | 저장한 간선으로 전체 개수와 정점별 개수를 다시 계산한다. `mod > 0`이면 각 개수를 `mod`로 나눈 나머지를 저장한다. | `O(V + E√E)` |
| `ret()` | 전체 사이클 개수를 `ll`로 반환한다. | `O(1)` |
| `count(int v)` | 정점 `v`가 포함된 사이클 개수를 `ll`로 반환한다. | `O(1)` |
| `it_cycle(const F& f)` | 각 사이클마다 `f(a, b, c, d)`를 한 번씩 호출한다. 네 인자는 `a → b → c → d → a` 순서다. `mod`를 지정한 뒤에도 전체를 순회한다. | `O(V + E√E + C₄)` + 콜백 비용 |

### 사용 예시

```cpp
_4cycle graph(3, 0);
for (int a = 0; a < 4; ++a)
    for (int b = a + 1; b < 4; ++b)
        graph.add(a, b);

graph.build();
assert(graph.ret() == 3 && graph.count(0) == 3);
graph.build(2);
assert(graph.ret() == 1 && graph.count(0) == 1);
int seen = 0;
graph.it_cycle([&](int, int, int, int){ ++seen; });
assert(seen == 3);
```

## Compressed Edge List

`_clist<T>`는 여러 리스트의 원소를 공통 배열에 저장하고 정점 번호로 각 리스트에 접근한다. 인접 리스트를 앞쪽 삽입과 순회 위주로 다룰 때 쓸 수 있다. [소스](../Graph.cpp#L946) · [VS Code 스니펫 `>>clist`](../snippets/clist.code-snippets)

### Compressed Edge List API

리스트 번호는 `[base, n]`이다. `V`는 리스트 수, `P`는 전체 `clear()` 이후 삽입한 원소 수다. 저장 슬롯 수는 `O(1 + V + P)`다. `pop_front()`와 뷰의 `clear()`는 연결만 끊으므로 슬롯은 전체 `clear()`까지 보유한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_clist(int n = 0, bool base = 1)` | 빈 리스트들을 생성한다. | `O(V)` |
| `clear(int n, bool base = 1)` | 모든 리스트와 원소를 비우고 번호 범위를 다시 정한다. | `O(V)` + 기존 원소 정리 비용 |
| `size()` | 리스트의 개수를 반환한다. | `O(1)` |
| `push_front(int x, const T& v)` | `x`번 리스트 앞에 `v`를 복사해 삽입한다. | `O(1)` amortized |
| `pop_front(int x)` | `x`번 리스트의 첫 원소를 제거한다. 빈 리스트면 건너뛴다. | `O(1)` |
| `operator[](int u)` | `u`번 리스트의 뷰를 반환한다. `auto`로 받으며 `const` 객체에서 얻은 뷰로는 원소를 읽는다. | `O(1)` |

### View API

복사한 뷰도 원래 객체의 같은 번호를 가리킨다. 원소 참조는 전체 `clear()`나 삽입으로 인한 재할당 시 무효화될 수 있다. 순회 도중에는 리스트 구성을 유지한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `size()` | 해당 리스트의 원소 개수를 반환한다. | `O(1)` |
| `empty()` | 해당 리스트가 비었으면 `true`다. | `O(1)` |
| `front()` | 첫 원소를 참조로 반환한다. 리스트에 원소가 있어야 한다. 원래 객체의 `const` 여부에 따라 `T&` 또는 `const T&`가 된다. | `O(1)` |
| `begin()` | 첫 원소의 반복자를 반환한다. | `O(1)` |
| `end()` | 순회 종료를 나타내는 반복자를 반환한다. | `O(1)` |
| `push_front(const T& v)` | 수정 가능한 뷰의 리스트 앞에 원소를 삽입한다. | `O(1)` amortized |
| `pop_front()` | 수정 가능한 뷰의 첫 원소를 제거한다. 빈 리스트면 건너뛴다. | `O(1)` |
| `clear()` | 수정 가능한 뷰의 리스트만 비운다. | `O(1)` |

앞에 넣은 원소부터 순회한다. 반복자의 역참조와 전위 `++`는 각각 `O(1)`이다. 위 시간은 `T`의 복사·이동 비용이 `O(1)`일 때 기준이다.

### 사용 예시

```cpp
_clist<int> adj(3);
auto neighbors = adj[1];
neighbors.push_front(2);
adj.push_front(1, 3);

vector<int> order;
for(int v : as_const(adj)[1]) order.push_back(v);
assert((order == vector<int>{3, 2})); // 최신 삽입부터 순회

neighbors.pop_front();
assert(neighbors.front() == 2 && adj[1].size() == 1);
neighbors.clear();
assert(adj[1].empty());
```

## Hungarian Algorithm

`_hungarian<C = ll, CINF = numeric_limits<C>::max()>`은 정방 비용표에서 각 행과 열을 한 번씩 사용하는 배정의 최소 총비용을 구한다. 비용은 음수일 수 있고 모든 칸의 초기값은 `0`이다. [소스](../Graph.cpp#L1005) · [VS Code 스니펫 `>>hungarian`](../snippets/hungarian.code-snippets)

### Hungarian Algorithm API

`n`은 행과 열의 최대 번호다. 두 범위는 모두 `[base, n]`이고 한 변의 크기는 `N = n - base + 1`이다. `n = 0, base = 1`이면 빈 비용표의 최소 비용은 `0`이고, `n = 0, base = 0`이면 한 칸의 배정 비용을 반환한다. 공간은 `O(1 + N²)`다.

`CINF`는 탐색에 쓰는 양의 상한이다. 후보 감소 비용과 슬랙은 `CINF`보다 작아야 하고, 비용·퍼텐셜·최소 총비용 및 중간 연산이 `C` 범위에 들어야 한다. 직사각형 비용표에서 작은 쪽을 모두 배정하려면 작은 쪽에 비용 `0`인 가상 행 또는 열을 추가해 정방 비용표를 만든다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_hungarian(int n = 0, bool base = 1)` | 모든 칸의 비용이 `0`인 비용표를 생성한다. | `O(N²)` |
| `clear(int n, bool base = 1)` | 행과 열의 범위를 바꾸고 모든 비용을 `0`으로 초기화한다. | `O(N²)` + 기존 저장 공간 정리 비용 |
| `set(int i, int j, C v)` | 범위 안의 `i`번 행과 `j`번 열이 만나는 칸의 비용을 `v`로 바꾼다. | `O(1)` |
| `build()` | 저장한 비용표로 최소 비용 배정을 다시 계산한다. 반환형은 `void`다. | `O(N³)` |
| `ret() const` | 최소 총비용을 `C`로 반환한다. | `O(1)` |
| `match_left(int i) const` | 행 `i`에 배정한 열 번호를 반환한다. | `O(1)` |
| `match_right(int j) const` | 열 `j`에 배정한 행 번호를 반환한다. | `O(1)` |
| `it_matched(const F& f) const` | 행 번호 순으로 각 배정에 대해 `f(행, 열)`을 호출한다. | `O(N)` |

### 사용 예시

두 행과 세 열의 비용표를 만든다. 세 번째 행의 비용 `0`은 가상 배정에 쓰인다.

```cpp
_hungarian<> assignment(2, 0);
const ll costs[2][3] = {{6, -2, 8}, {3, 1, 12}};
for(int i = 0; i < 2; i++){
    for(int j = 0; j < 3; j++) assignment.set(i, j, costs[i][j]);
}

assignment.build();
assert(assignment.ret() == 1);
assert(assignment.match_left(0) == 1 && assignment.match_right(0) == 1);
assignment.it_matched([&](int i, int j){
    if(i < 2) assert(costs[i][j] == (i == 0 ? -2 : 3)); // 가상 행 제외
});
assignment.set(1, 0, 12);
assignment.build();
assert(assignment.ret() == 7);
```

## Grid

`_grid`는 직사각형 격자에서 좌표와 칸 ID를 변환하고 4방향·8방향 이웃을 순회한다. 좌표는 `(y, x)` 순서이고 양쪽 끝을 포함한다. 격자 범위만 저장하므로 공간은 `O(1)`이다. [소스](../Graph.cpp#L1080) · [VS Code 스니펫 `>>grid`](../snippets/grid.code-snippets)

### Grid API

칸 ID는 왼쪽 위부터 행 우선 순서로 `0`부터 시작한다. `id()`에는 범위 안의 좌표, `pos()`에는 유효한 ID를 넘긴다. 두 변환을 사용할 때는 격자의 너비와 최대 ID가 `ll` 범위에 들어야 한다.

`it4()`와 `it8()`에는 `cy ± 1`과 `cx ± 1`이 모두 `ll` 범위에 드는 좌표를 넘긴다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_grid()` | 빈 격자를 만든다. | `O(1)` |
| `_grid(ll mx_y, ll mx_x)`, `clear(ll mx_y, ll mx_x)` | 범위를 `[0, mx_y] × [0, mx_x]`로 설정한다. | `O(1)` |
| `_grid(ll mn_y, ll mn_x, ll mx_y, ll mx_x)`, `clear(ll mn_y, ll mn_x, ll mx_y, ll mx_x)` | 범위를 `[mn_y, mx_y] × [mn_x, mx_x]`로 설정한다. | `O(1)` |
| `contains(ll cy, ll cx)` | 좌표가 격자 안에 있으면 `true`다. | `O(1)` |
| `id(ll cy, ll cx)` | 좌표를 `ll` 칸 ID로 변환한다. | `O(1)` |
| `pos(ll id)` | 칸 ID를 `(y, x)` 좌표 쌍으로 변환한다. | `O(1)` |
| `it4(ll cy, ll cx, const F& f)` | 위, 오른쪽, 아래, 왼쪽 순서로 격자 안의 이웃에 `f(ny, nx)`를 호출한다. | `O(1)` + 콜백 비용 |
| `it8(ll cy, ll cx, const F& f)` | 위에서 시작해 대각선을 포함한 시계 방향 순서로 격자 안의 이웃에 `f(ny, nx)`를 호출한다. | `O(1)` + 콜백 비용 |

### 사용 예시

```cpp
_grid grid(-1, 2, 1, 4); // y는 -1~1, x는 2~4
assert(grid.id(-1, 2) == 0); // 범위의 왼쪽 위
assert(grid.id(0, 3) == 4);
assert((grid.pos(4) == pll{0, 3}));
assert(!grid.contains(-2, 2));

vector<pll> neighbors;
auto collect = [&](ll ny, ll nx){ neighbors.emplace_back(ny, nx); };
grid.it4(-1, 2, collect); // 모서리에서 방문 가능한 상하좌우 이웃
assert((neighbors == vector<pll>{{-1, 3}, {0, 2}}));

neighbors.clear();
grid.it8(-1, 2, collect); // 오른쪽 아래 칸도 순회
assert((neighbors == vector<pll>{{-1, 3}, {0, 3}, {0, 2}}));
```
