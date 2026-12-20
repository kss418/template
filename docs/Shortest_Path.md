# Shortest_Path.cpp

세 템플릿에서 `n`은 최대 정점 번호이며 유효 정점은 `[base, n]`이다. 기본은 `base = 1`이다. `build()`는 저장된 간선으로 결과를 다시 계산한다. 첫 결과 조회 전과 간선 추가 후에는 `build()`를 호출한다. 스니펫은 [`>>sp_policy`](#sp-policy)를 먼저 넣는다.

## Dijkstra

`_dij<Policy>`는 음이 아닌 간선 비용에서 하나 이상의 시작점으로부터 최단거리를 구한다. 최단경로를 복원하거나 계산에서 선택된 간선만 순회할 수 있다. [소스](../Shortest_Path.cpp#L24) · [VS Code 스니펫 `>>dij`](../snippets/dijkstra.code-snippets)

### Dijkstra API

`N`은 정점 수, `M`은 등록된 간선 수, `K`는 입력 시작점 수다. 공간은 `O(N + M + 1)`이다. 순회 시간에는 콜백 비용을 제외한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_dij(int n = 0, bool base = 1)` | 간선이 없는 그래프를 초기화한다. | `O(N)` |
| `clear(int n, bool base = 1)` | 정점 범위를 바꾸고 간선과 계산 결과를 지운다. 간선 ID는 0부터 다시 시작한다. | `O(N + M)` |
| `addsol(int st, int en, cost c)` | 비용 `c`인 단방향 간선 `st → en`을 추가하고 삽입 순서의 0 기반 ID를 반환한다. | `O(1)` amortized |
| `add(int st, int en, cost c)` | 비용 `c`인 양방향 간선 `st ↔ en`을 추가하고 두 방향이 공유하는 ID 하나를 반환한다. | `O(1)` amortized |
| `build(int source, dist fi = policy::id())` | 초기 거리 `fi`로 시작점 하나에서 최단거리를 계산한다. | `O((N + M) log(N + M))` |
| `build(span<const int> source, dist fi = policy::id())` | 모든 시작점의 초기 거리를 `fi`로 두고, 어느 시작점에서든 각 정점까지 갈 수 있는 최소 비용을 계산한다. 중복은 한 번만 사용한다. | `O(K + (N + M) log(N + M))` |
| `ret(int x)` | 정점 `x`의 최단거리를 반환한다. 도달할 수 없으면 `policy::id()`를 반환한다. | `O(1)` |
| `reachable(int x)` | 정점 `x`에 도달 가능한지 반환한다. | `O(1)` |
| `parent(int x)` | 선택된 최단경로에서 `x` 바로 앞 정점을 반환한다. `x`가 시작점이거나 도달 불가능하면 `-1`이다. | `O(1)` |
| `parent_edge(int x)` | 선택된 최단경로에서 `x`로 들어오는 간선 ID를 반환한다. 시작점이거나 도달 불가능하면 `-1`이다. | `O(1)` |
| `used(int id)` | 마지막 `build()`에서 해당 간선이 부모 간선으로 선택됐으면 `true`다. | `O(1)` |
| `source(int x)` | 선택된 최단경로의 시작점을 반환한다. 도달 불가능하면 `-1`이다. | `O(1)` |
| `it_path(int x, const F& f, bool rev = false)` | 시작점부터 `x`까지 `f(v)`를 호출한다. `rev = true`면 역순으로 순회하며 추가 공간은 `O(1)`이다. 도달 불가능하면 호출하지 않는다. | `O(경로 정점 수)` |
| `it_adj(int cur, const F& f)` | `cur`에서 나가는 간선마다 `f(cur, e)`를 호출한다. `build()` 전에도 사용할 수 있다. | `O(deg(cur))` |
| `it_used_edge(const F& f)` | 선택된 간선마다 경로 방향으로 `f(cur, e)`를 호출한다. 도착 정점 번호 오름차순이다. | `O(N)` |
| `it_unused_edge(const F& f)` | 선택되지 않은 간선마다 `f(cur, e)`를 호출한다. 양방향 간선은 어느 쪽도 선택되지 않았을 때 작은 정점 번호를 앞에 두고 한 번 호출한다. | `O(N + M)` |

간선 순회에서 `cur`은 출발 정점이고 `e`는 `const edge&`다. `e.nxt`는 도착 정점, `e.w`는 비용, `e.id`는 간선 ID다. `add()`로 등록한 두 방향은 ID를 공유하며 큰 번호에서 작은 번호로 향하는 쪽에 `e.rev = true`가 붙는다. 자기 루프는 두 번째 항목에 붙는다.

거리가 더 짧아질 때만 `parent()`와 선택 간선이 갱신된다. 최단거리가 같은 경로가 여러 개면 실제로 선택된 한 경로를 순회한다. 평행 간선은 각각 별도 간선으로 취급한다.

### 사용 예시

```cpp
_dij<> g(5);
int a = g.add(1, 2, 2);
int b = g.addsol(1, 2, 6); // 같은 두 정점 사이의 다른 간선
g.addsol(2, 3, 3);
g.addsol(4, 3, 9);
g.build(array{1, 4});

assert(g.ret(3) == 5 && g.source(3) == 1 && g.parent(3) == 2);
assert(g.parent_edge(2) == a && g.used(a) && !g.used(b));
assert(!g.reachable(5) && g.parent_edge(5) == -1);

g.it_adj(2, [&](int cur, const auto& e){
    if(e.id == a) assert(cur == 2 && e.nxt == 1 && e.rev);
});

vector<int> used, unused;
g.it_used_edge([&](int, const auto& e){ used.push_back(e.id); });
g.it_unused_edge([&](int, const auto& e){ unused.push_back(e.id); });
assert((used == vector<int>{a, 2})); // 1 → 2 → 3
assert((unused == vector<int>{b, 3}));

g.build(array{1, 4}, 10); // 두 시작점의 초기 거리는 모두 10
assert(g.ret(3) == 15);
```

## Floyd Warshall

`_floyd<Policy>`는 모든 정점 쌍의 최단거리를 구한다. 음수 간선도 사용할 수 있으며, 최단거리 계산에는 음수 사이클이 없는 그래프를 넘긴다. [소스](../Shortest_Path.cpp#L143) · [VS Code 스니펫 `>>floyd`](../snippets/floyd.code-snippets)

### Floyd Warshall API

`N`은 정점 수다. 공간은 `O((N + 1)²)`이다. 직접 간선 비용을 저장한 `input`에서 `build()`를 시작해 결과 행렬 `d`를 채운다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_floyd(int n = 0, bool base = 1)` | 간선이 없는 그래프를 초기화한다. | `O(N²)` |
| `clear(int n, bool base = 1)` | 정점 범위를 바꾸고 간선과 계산 결과를 지운다. | `O(N²)` |
| `addsol(int st, int en, cost c)` | `st → en`의 직접 간선으로 `c`를 등록한다. 기존 직접 비용보다 작을 때만 갱신한다. | `O(1)` |
| `add(int st, int en, cost c)` | 양쪽 방향에 `addsol()`을 호출한다. | `O(1)` |
| `build()` | 모든 정점 쌍의 최단거리와 경로를 계산한다. | `O(N³)` |
| `ret(int st, int en)` | `st`에서 `en`까지의 최단거리를 반환한다. 도달할 수 없으면 `policy::id()`를 반환한다. | `O(1)` |
| `reachable(int st, int en)` | `st`에서 `en`으로 도달 가능한지 반환한다. | `O(1)` |
| `it_path(int st, int en, const F& f)` | `st`에서 `en`까지 경로 위 정점마다 `f(v)`를 호출한다. 도달 불가능하면 호출하지 않는다. | `O(경로 정점 수)` |

### 사용 예시

```cpp
_floyd<> g(3);
g.addsol(1, 2, 4);
g.addsol(2, 3, -1);
g.addsol(1, 3, 8);
g.build();
assert(g.ret(1, 3) == 3 && !g.reachable(3, 1));

vector<int> path;
g.it_path(1, 3, [&](int v){ path.push_back(v); });
assert((path == vector<int>{1, 2, 3}));

g.addsol(1, 3, 2);
g.build();
assert(g.ret(1, 3) == 2); // 추가한 직접 간선을 반영한다
```

## SPFA

`_spfa<Policy>`는 음수 간선을 포함한 그래프에서 하나 이상의 시작점으로부터 최단거리를 구한다. 시작점에서 도달 가능한 음수 사이클을 검사하고 그 영향을 받는 정점을 표시한다. [소스](../Shortest_Path.cpp#L218) · [VS Code 스니펫 `>>spfa`](../snippets/spfa.code-snippets)

### SPFA API

`N`은 정점 수, `M`은 등록된 간선 수다. 시작점 목록의 길이는 `K`다. 공간은 `O(N + M)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_spfa(int n = 0, bool base = 1)` | 간선이 없는 그래프를 초기화한다. | `O(N)` |
| `clear(int n, bool base = 1)` | 정점 범위를 바꾸고 간선과 계산 결과를 지운다. | `O(N + M)` |
| `addsol(int st, int en, cost c)` | 비용 `c`인 단방향 간선 `st → en`을 추가한다. | `O(1)` amortized |
| `add(int st, int en, cost c)` | 비용 `c`인 양방향 간선 `st ↔ en`을 추가한다. | `O(1)` amortized |
| `build(int source, dist fi = policy::id())` | 시작점의 초기 거리를 `fi`로 두고 계산한다. 도달 가능한 음수 사이클이 있으면 `false`를 반환한다. | 최악 `O(N + NM)` |
| `build(span<const int> source, dist fi = policy::id())` | 모든 시작점의 초기 거리를 `fi`로 두고 중복은 한 번만 사용한다. 도달 가능한 음수 사이클이 있으면 `false`를 반환한다. | 최악 `O(K + N + NM)` |
| `ret(int x)` | 정점 `x`에 저장된 거리를 반환한다. 도달 불가능하면 `policy::id()`다. `is_cycle(x)`가 참이면 저장값을 최단거리로 사용할 수 없다. | `O(1)` |
| `is_cycle(int x)` | `x`가 시작점에서 도달 가능한 음수 사이클의 영향을 받는지 반환한다. 사이클에서 나가는 경로로 도달할 수 있는 정점도 포함한다. | `O(1)` |
| `reachable(int x)` | `x`에 도달할 수 있고 음수 사이클의 영향을 받지 않으면 참이다. | `O(1)` |
| `parent(int x)` | 선택된 경로에서 `x` 바로 앞 정점을 반환한다. 이전 정점이 없거나 `reachable(x)`가 거짓이면 `-1`이다. | `O(1)` |
| `source(int x)` | 선택된 경로의 시작점을 반환한다. `reachable(x)`가 거짓이면 `-1`이다. | `O(1)` |
| `it_path(int x, const F& f, bool rev = false)` | 선택된 시작점부터 `x`까지 경로 위 정점마다 `f(v)`를 호출한다. `rev = true`면 역순으로 순회하며 추가 공간은 `O(1)`이다. 도달 불가능하거나 음수 사이클의 영향을 받으면 호출하지 않는다. | `O(경로 정점 수)` |

### 사용 예시

```cpp
_spfa<> g(5);
g.addsol(1, 2, 2);
g.addsol(2, 3, -4);
g.addsol(3, 4, 1);
bool ok = g.build(1);
assert(ok && g.ret(4) == -1);
assert(g.source(4) == 1 && g.parent(4) == 3);
vector<int> path;
g.it_path(4, [&](int v){ path.push_back(v); }, true);
assert((path == vector<int>{4, 3, 2, 1}));

g.addsol(3, 2, 1); // 2 → 3 → 2의 비용은 -3
ok = g.build(1);
assert(!ok && g.is_cycle(2));
assert(g.is_cycle(4) && !g.reachable(4)); // 사이클에서 4로 갈 수 있다
assert(!g.is_cycle(5));
```

## SP Policy

`_dij`, `_floyd`, `_spfa`의 기본 정책 `sp_policy`는 거리와 간선 비용에 `ll`을 사용하고 비용을 더한다. [소스](../Shortest_Path.cpp#L13) · [VS Code 스니펫 `>>sp_policy`](../snippets/sp_policy.code-snippets)

| 항목 | 역할 |
| --- | --- |
| `dist`, `cost` | 경로 거리와 간선 비용의 타입이다. |
| `static dist id()` | 빈 경로의 거리다. 미도달 시에도 이 값을 반환하므로 `reachable()`로 구분한다. |
| `static dist leaf(const cost& c)` | 간선 하나의 비용을 거리로 변환한다. 기본 정책은 `c`를 그대로 반환한다. |
| `static dist op(const dist& a, const dist& b)` | 두 경로의 거리를 순서대로 합친다. 간선 하나를 붙일 때는 `op(d, leaf(c))`를 사용한다. |

거리 비교에는 `<=`가 필요하며 `_dij`는 `>`와 `!=`도 사용한다. `op`는 거리 순서를 보존해야 하며 `_dij`에서는 간선을 붙여도 거리가 줄어들면 안 된다. `_floyd`의 경로 결합은 결합법칙을 만족하고 `id()`를 항등원으로 가져야 한다. 음수 사이클 설명은 기본 덧셈 정책 기준이다.

### 사용 예시

경로에서 가장 비싼 간선의 비용을 최소화한다.

```cpp
struct max_policy{
    using dist = ll;
    using cost = ll;
    static dist id(){ return LLONG_MIN; }
    static dist leaf(cost c){ return c; }
    static dist op(dist a, dist b){ return max(a, b); }
};

_dij<max_policy> g(3);
g.add(1, 3, 6);
g.add(1, 2, 4);
g.add(2, 3, 5);
g.build(1);
assert(g.ret(3) == 5); // 1 → 2 → 3
```

분수 가중치는 [`>>frac`](Number_Theory.md#frac)을 함께 사용한다. 덧셈과 비교의 중간값은 기반 정수 타입 범위에 들어야 한다.

```cpp
struct frac_policy{
    using dist = _frac<>;
    using cost = dist;
    static dist id(){ return 0; }
    static dist leaf(const cost& c){ return c; }
    static dist op(const dist& a, const dist& b){ return a + b; }
};

_dij<frac_policy> g(4);
g.add(1, 2, {1, 2});
g.add(2, 3, {1, 3});
g.add(1, 3, 1);
g.build(1);
assert(g.ret(3) == _frac<>(5, 6));
assert(g.reachable(1) && !g.reachable(4));
```
