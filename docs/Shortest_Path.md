# Shortest_Path.cpp

세 템플릿에서 `n`은 최대 정점 번호이며 유효 정점은 `[base, n]`이다. 기본은 `base = 1`이다. `build()`는 저장된 간선으로 결과를 다시 계산한다. 첫 조회 전과 간선 추가 후에는 `build()`를 호출한다. [거리와 간선 비용 타입](#distance-and-cost)

## Dijkstra

`_dij<Dist, Cost>`는 음이 아닌 간선 비용에서 하나 이상의 시작점으로부터 최단거리를 구한다. 최단경로를 복원하거나 계산에서 선택된 간선만 순회할 수 있다. [소스](../Shortest_Path.cpp#L14) · [VS Code 스니펫 `>>dij`](../snippets/dijkstra.code-snippets)

### Dijkstra API

`N`은 정점 수, `M`은 등록된 간선 수, `K`는 입력 시작점 수다. 공간은 `O(N + M + 1)`이다. 순회 시간에는 콜백 비용을 제외한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_dij(int n = 0, bool base = 1)` | 간선이 없는 그래프를 초기화한다. | `O(N)` |
| `clear(int n, bool base = 1)` | 정점 범위를 바꾸고 간선과 계산 결과를 지운다. 간선 ID는 0부터 다시 시작한다. | `O(N + M)` |
| `addsol(int st, int en, Cost c)` | 비용 `c`인 단방향 간선 `st → en`을 추가하고 삽입 순서의 0 기반 ID를 반환한다. | `O(1)` amortized |
| `add(int st, int en, Cost c)` | 비용 `c`인 양방향 간선 `st ↔ en`을 추가하고 두 방향이 공유하는 ID 하나를 반환한다. | `O(1)` amortized |
| `build(int source)` | 시작점 하나에서 최단거리를 계산한다. | `O((N + M) log(N + M))` |
| `build(span<const int> source)` | 각 시작점의 초기 거리를 `Dist{}`로 두고, 어느 시작점에서든 각 정점까지 갈 수 있는 최소 비용을 계산한다. 중복은 한 번만 사용한다. | `O(K + (N + M) log(N + M))` |
| `ret(int x)` | 정점 `x`의 최단거리를 반환한다. 도달할 수 없으면 `Dist{}`를 반환한다. | `O(1)` |
| `reachable(int x)` | 정점 `x`에 도달 가능한지 반환한다. | `O(1)` |
| `parent(int x)` | 선택된 최단경로에서 `x` 바로 앞 정점을 반환한다. `x`가 시작점이거나 도달 불가능하면 `-1`이다. | `O(1)` |
| `parent_edge(int x)` | 선택된 최단경로에서 `x`로 들어오는 간선 ID를 반환한다. 시작점이거나 도달 불가능하면 `-1`이다. | `O(1)` |
| `used(int id)` | 마지막 `build()`에서 해당 간선이 부모 간선으로 선택됐으면 `true`다. | `O(1)` |
| `source(int x)` | 선택된 최단경로의 시작점을 반환한다. 도달 불가능하면 `-1`이다. | `O(1)` |
| `it_path(int x, const F& f)` | 시작점부터 `x`까지 `f(v)`를 호출한다. 도달 불가능하면 호출하지 않는다. | `O(경로 정점 수)` |
| `it_used_edge(const F& f)` | 선택된 간선마다 경로 방향으로 `f(from, to, cost)`를 호출한다. 도착 정점 번호 오름차순이다. | `O(N)` |
| `it_unused_edge(const F& f)` | 선택되지 않은 간선마다 `f(from, to, cost)`를 호출한다. 양방향 간선은 어느 쪽도 선택되지 않았을 때 작은 정점 번호를 앞에 두고 한 번 호출한다. | `O(N + M)` |

거리가 더 짧아질 때만 `parent()`와 선택 간선이 갱신된다. 최단거리가 같은 경로가 여러 개면 실제로 선택된 한 경로를 순회한다. 평행 간선은 각각 별도 간선으로 취급한다.

### 사용 예시

```cpp
_dij<ll, int> g(5); // 거리는 ll, 간선 비용은 int
int a = g.add(1, 2, 2);
int b = g.addsol(1, 2, 6); // 같은 두 정점 사이의 다른 간선
g.addsol(2, 3, 3);
g.addsol(4, 3, 9);
g.build(array{1, 4});

assert(g.ret(3) == 5 && g.source(3) == 1 && g.parent(3) == 2);
assert(g.parent_edge(2) == a && g.used(a) && !g.used(b));
assert(!g.reachable(5) && g.parent_edge(5) == -1);

vector<int> used, unused;
g.it_used_edge([&](int, int, int cost){ used.push_back(cost); });
g.it_unused_edge([&](int, int, int cost){ unused.push_back(cost); });
assert((used == vector<int>{2, 3})); // 1 → 2 → 3
assert((unused == vector<int>{6, 9}));
```

## Floyd Warshall

`_floyd<Dist, Cost>`는 모든 정점 쌍의 최단거리를 구한다. 음수 간선도 사용할 수 있으며, 최단거리 계산에는 음수 사이클이 없는 그래프를 넘긴다. [소스](../Shortest_Path.cpp#L119) · [VS Code 스니펫 `>>floyd`](../snippets/floyd.code-snippets)

### Floyd Warshall API

`N`은 정점 수다. 공간은 `O((N + 1)²)`이다. 직접 간선 비용을 저장한 `input`에서 `build()`를 시작해 결과 행렬 `d`를 채운다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_floyd(int n = 0, bool base = 1)` | 간선이 없는 그래프를 초기화한다. | `O(N²)` |
| `clear(int n, bool base = 1)` | 정점 범위를 바꾸고 간선과 계산 결과를 지운다. | `O(N²)` |
| `addsol(int st, int en, Cost c)` | `st → en`의 직접 간선으로 `c`를 등록한다. 기존 직접 비용보다 작을 때만 갱신한다. | `O(1)` |
| `add(int st, int en, Cost c)` | 양쪽 방향에 `addsol()`을 호출한다. | `O(1)` |
| `build()` | 모든 정점 쌍의 최단거리와 경로를 계산한다. | `O(N³)` |
| `ret(int st, int en)` | `st`에서 `en`까지의 최단거리를 반환한다. 도달할 수 없으면 `Dist{}`를 반환한다. | `O(1)` |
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

`_spfa<Dist, Cost>`는 음수 간선을 포함한 그래프에서 하나 이상의 시작점으로부터 최단거리를 구한다. 시작점에서 도달 가능한 음수 사이클을 검사하고 그 영향을 받는 정점을 표시한다. [소스](../Shortest_Path.cpp#L187) · [VS Code 스니펫 `>>spfa`](../snippets/spfa.code-snippets)

### SPFA API

`N`은 정점 수, `M`은 등록된 간선 수다. 시작점 목록의 길이는 `K`다. 공간은 `O(N + M)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_spfa(int n = 0, bool base = 1)` | 간선이 없는 그래프를 초기화한다. | `O(N)` |
| `clear(int n, bool base = 1)` | 정점 범위를 바꾸고 간선과 계산 결과를 지운다. | `O(N + M)` |
| `addsol(int st, int en, Cost c)` | 비용 `c`인 단방향 간선 `st → en`을 추가한다. | `O(1)` amortized |
| `add(int st, int en, Cost c)` | 비용 `c`인 양방향 간선 `st ↔ en`을 추가한다. | `O(1)` amortized |
| `build(int source, Dist fi = Dist{})` | 시작점의 초기 거리를 `fi`로 두고 계산한다. 도달 가능한 음수 사이클이 있으면 `false`를 반환한다. | 최악 `O(N + NM)` |
| `build(span<const int> source, Dist fi = Dist{})` | 모든 시작점의 초기 거리를 `fi`로 두고 중복은 한 번만 사용한다. 도달 가능한 음수 사이클이 있으면 `false`를 반환한다. | 최악 `O(K + N + NM)` |
| `ret(int x)` | 정점 `x`에 저장된 거리를 반환한다. 도달 불가능하면 `Dist{}`다. `is_cycle(x)`가 참이면 저장값을 최단거리로 사용할 수 없다. | `O(1)` |
| `is_cycle(int x)` | `x`가 시작점에서 도달 가능한 음수 사이클의 영향을 받는지 반환한다. 사이클에서 나가는 경로로 도달할 수 있는 정점도 포함한다. | `O(1)` |
| `reachable(int x)` | `x`에 도달할 수 있고 음수 사이클의 영향을 받지 않으면 참이다. | `O(1)` |
| `it_path(int x, const F& f)` | 선택된 시작점부터 `x`까지 경로 위 정점마다 `f(v)`를 호출한다. 도달 불가능하거나 음수 사이클의 영향을 받으면 호출하지 않는다. | `O(경로 정점 수)` |

### 사용 예시

```cpp
_spfa<> g(5);
g.addsol(1, 2, 2);
g.addsol(2, 3, -4);
g.addsol(3, 4, 1);
bool ok = g.build(1);
assert(ok && g.ret(4) == -1);

g.addsol(3, 2, 1); // 2 → 3 → 2의 비용은 -3
ok = g.build(1);
assert(!ok && g.is_cycle(2));
assert(g.is_cycle(4) && !g.reachable(4)); // 사이클에서 4로 갈 수 있다
assert(!g.is_cycle(5));
```

## Distance and Cost

`Dist`의 기본값은 `ll`이고 `Cost`의 기본값은 `Dist`다. `Dist{}`는 0에 해당한다. 표의 복잡도는 거리 비교, 덧셈과 복사가 `O(1)`일 때 기준이다.

| 항목 | 요구 사항 |
| --- | --- |
| 거리 비교 | 세 템플릿 모두 `<=`를 사용한다. `_dij`는 `>`와 `!=`도 필요하다. 동등 비교와 정렬 순서는 일치해야 한다. |
| `Dist + Cost` | 간선 하나를 경로에 붙인 거리다. 세 템플릿에서 결과를 `Dist`로 사용할 수 있어야 한다. |
| `Dist + Dist` | 두 구간 경로를 연결한 거리다. `_floyd`에서 사용한다. |

경로 비용의 덧셈은 거리 순서를 보존해야 한다. 모든 거리 계산 결과는 `Dist`로 표현할 수 있어야 한다. 도달 여부는 `reachable()`로 확인한다. 미도달과 거리 0은 `ret()`만으로 구별할 수 없다.

분수 가중치에는 [`_frac<>`](Geometry.md#frac)를 사용할 수 있다. 분수 덧셈과 비교의 교차 곱을 포함해 모든 중간값이 정수 타입 범위에 들어야 한다.

```cpp
using F = _frac<>;
_dij<F> g(4);
g.add(1, 2, F(1, 2));
g.add(2, 3, F(1, 3));
g.add(1, 3, 1);
g.build(1);
assert(g.ret(3) == F(5, 6));
assert(g.reachable(1) && !g.reachable(4)); // 두 정점 모두 ret()은 0
```
