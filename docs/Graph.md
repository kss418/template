# Graph.cpp

## LCA

`_lca`는 트리나 포리스트에서 이진 리프팅으로 최소 공통 조상을 구한다. 두 정점 사이의 거리와 경로 위 정점도 조회할 수 있다. [소스](../Graph.cpp#L14) · [VS Code 스니펫 `>>lca`](../snippets/lca.code-snippets)

### LCA API

`n`은 최대 정점 번호이고 정점 범위는 `[base, n]`이다. `V`는 정점 수, `E`는 저장한 방향 간선 수다. 공간은 `O(1 + V log(V + 1) + E)`다. 첫 조회 전과 간선 구성이 바뀐 뒤에는 `build()`를 호출한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_lca(int n = 0, bool base = 1)` | 간선이 없는 포리스트를 생성한다. | `O(1 + V log(V + 1))` |
| `clear(int n, bool base = 1)` | 기존 간선을 지우고 새 정점 범위로 초기화한다. | `O(1 + V log(V + 1))` + 기존 저장 공간 해제 비용 |
| `add(int a, int b)` | `a`와 `b` 사이에 무방향 간선을 추가한다. | `O(1)` amortized |
| `addsol(int a, int b)` | `a → b` 방향만 추가한다. 부모에서 자식 방향으로 넣고, 각 트리의 루트에서 탐색이 시작되도록 한다. | `O(1)` amortized |
| `build(int root = -1)` | 저장한 간선으로 다시 전처리한다. `root`가 지정되면 그 정점부터 탐색한다. 남은 트리는 방문하지 않은 가장 작은 정점에서 시작한다. | `O(1 + V log(V + 1) + E)` |
| `component(int v)` | 정점 `v`의 컴포넌트 번호를 반환한다. 번호는 이번 전처리의 컴포넌트 방문 순서로 `1`부터 붙는다. | `O(1)` |
| `same_comp(int a, int b)` | 두 정점이 같은 컴포넌트에 속하는지 반환한다. | `O(1)` |
| `depth(int v)` | 루트에서 `v`까지의 간선 수를 반환한다. 루트의 깊이는 `0`이다. | `O(1)` |
| `parent(int v)` | 부모 정점을 반환한다. 루트이면 `-1`이다. | `O(1)` |
| `subtree_size(int v)` | `v` 자신을 포함한 서브트리 정점 수를 반환한다. | `O(1)` |
| `subtree_range(int v)` | 정방향 DFS 순서에서 서브트리가 차지하는 양 끝을 포함한 구간 `[lo, hi]`를 반환한다. 순서의 첫 위치는 `base`다. | `O(1)` |
| `is_ancestor(int a, int b)` | `a`가 `b`의 조상이면 `true`다. `a == b`도 포함한다. 다른 컴포넌트면 `false`다. | `O(1)` |
| `ancestor(int v, int k)` | `v`에서 부모 쪽으로 `k`칸 이동한 정점을 반환한다. `k == 0`이면 `v`, 범위를 벗어나면 `-1`이다. | `O(log(V + 1))` |
| `it(const F& f, bool rev = true)` | DFS 순서로 정점마다 `f(v)`를 호출한다. 기본은 역방향이라 자식이 부모보다 먼저 나오고, `false`이면 정방향이다. | `O(1 + V)` + 콜백 비용 |
| `ret(int a, int b)` | 전처리한 루트 기준으로 최소 공통 조상을 반환한다. 다른 컴포넌트면 `-1`이다. | `O(log(V + 1))` |
| `ret(int a, int b, int root)` | `root`를 이 질의의 루트로 봤을 때의 최소 공통 조상을 반환한다. 세 정점이 같은 컴포넌트에 있어야 하며, 다르면 `-1`이다. | `O(log(V + 1))` |
| `dist(int a, int b)` | 두 정점 사이 경로의 간선 수를 반환한다. 다른 컴포넌트면 `-1`이다. | `O(log(V + 1))` |
| `jump(int a, int b, int k)` | `a`에서 `b` 쪽으로 `k`칸 이동한 정점을 반환한다. 다른 컴포넌트이거나 `k`가 `0`부터 경로 길이 사이를 벗어나면 `-1`이다. | `O(log(V + 1))` |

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
assert(lca.jump(4, 3, 2) == 1); // 4 → 2 → 1 → 3
assert(lca.ret(4, 7) == -1);

vector<int> order(8);
int pos = 1;
lca.it([&](int v){ order[pos++] = v; }, false);
auto [lo, hi] = lca.subtree_range(2);
assert(order[lo] == 2 && hi - lo + 1 == 3);
```
