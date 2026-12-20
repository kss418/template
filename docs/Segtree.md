# Segtree.cpp

여러 스니펫을 함께 쓸 때 `monoid`, `action`, `group`, `has_inv`가 중복되면 각 정의를 한 번만 넣는다.

`_seg`, `_prop`, `_fw`, `_fw2d`, `_pst`, `_pst_diff`는 전달받은 정책을 `policy`로 공개한다. 예를 들어 `_fw<>::policy::id()`로 항등원을 얻는다.

## Segment Tree

`_seg<policy>`는 점 갱신과 구간 집계를 지원한다. `op(l, r)`은 왼쪽 구간에서 오른쪽 구간 순으로 적용되므로 결합법칙을 만족하는 비가환 연산도 사용할 수 있다. [소스](../Segtree.cpp#L29) · [VS Code 스니펫 `>>seg`](../snippets/seg.code-snippets)

### Segment Tree API

`n`은 최대 인덱스이며 유효 범위는 `[base, n]`이다. 기본은 `base = 1`이다. `N`은 원소 수이며, 아래 복잡도는 정책 연산과 `f` 호출이 `O(1)`일 때 기준이다. 공간은 `O(N + 1)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_seg(int n = 0, bool base = 1)` | `[base, n]`의 모든 원소를 `policy::leaf()`로 초기화한다. 기본 생성 시 빈 트리다. | `O(N)` |
| `_seg(span<const node> arr, bool base = 1)` | `base`를 저장하고 `make(arr)`로 재구성한다. | `O(N)` |
| `clear(int n, bool base = 1)` | 인덱스 범위를 바꾸고 모든 원소를 `policy::leaf()`로 초기화한다. | `O(N)` |
| `make(span<const node> arr)` | 저장된 `base`를 유지하고 `arr[i]`를 인덱스 `i`의 값으로 사용한다. `base = 1`이면 `arr[0]`을 건너뛰며 빈 입력이면 빈 트리가 된다. | `O(N)` |
| `set(int idx, const node& v)` | 인덱스 `idx`의 값을 `v`로 바꾼다. 범위 밖 인덱스는 건너뛴다. | `O(log N)` |
| `update(int idx, const F& f)` | `f(node&)`를 한 번 호출해 원소를 직접 변경한다. 범위 밖이면 건너뛴다. | `O(log N)` |
| `query() const` | 전체 구간의 집계값을 반환한다. 빈 트리에서는 `id()`를 반환한다. | `O(1)` |
| `query(int idx) const` | 유효 인덱스 `idx`의 값을 반환한다. | `O(1)` |
| `query(int st, int en)` | 양 끝을 포함한 `[st, en]`과 유효 범위가 겹치는 부분을 집계한다. 빈 구간이면 `id()`를 반환한다. | `O(log N)` |
| `max_right(int l, const F& f)` | `f(query(l, r))`가 참인 가장 큰 오른쪽 끝 `r`을 반환한다. 조건을 만족하는 비어 있지 않은 구간이 없으면 `l - 1`을 반환한다. `base <= l <= n + 1`이어야 한다. | `O(log N)` |
| `min_left(int r, const F& f)` | `f(query(l, r))`가 참인 가장 작은 왼쪽 끝 `l`을 반환한다. 조건을 만족하는 비어 있지 않은 구간이 없으면 `r + 1`을 반환한다. `base - 1 <= r <= n`이어야 한다. | `O(log N)` |

경계 탐색은 `f(id())`가 참이어야 한다. 탐색 방향으로 구간을 늘리다가 `f`가 거짓이 되면 이후에도 거짓이어야 한다. 예를 들어 음이 아닌 수의 구간 합에서 `sum <= limit`을 사용할 수 있다.

### Monoid Policy

| 항목 | 동작 |
| --- | --- |
| `node` | 원소와 집계값의 타입이다. |
| `id()` | `op()`의 양쪽 항등원을 반환한다. |
| `leaf()` | `clear()`에서 각 원소를 초기화할 값을 반환한다. |
| `op(const node& l, const node& r)` | 인접한 두 구간을 `l`, `r` 순서로 합친다. 결합법칙을 만족해야 한다. |

기본 `monoid`는 `node::v`에 `ll` 구간 합을 저장하고, `id()`와 `leaf()` 모두 `{0}`을 반환한다. `>>seg`에 포함돼 있다. [VS Code 스니펫 `>>monoid`](../snippets/monoid.code-snippets)

### 사용 예시

```cpp
vector<monoid::node> a{0, 2, 1, 4, 3}; // a[0]은 건너뛴다
_seg<> seg(a);
assert(seg.query().v == 10);
assert(seg.query(2, 4).v == 8); // 1 + 4 + 3

auto fits = [](const monoid::node& sum){ return sum.v <= 5; };
assert(seg.max_right(1, fits) == 2); // [1, 2]까지 합 3
assert(seg.min_left(4, fits) == 4); // [4, 4]까지 합 3

seg.set(3, {0});
assert(seg.query(3).v == 0);
assert(seg.query(2, 4).v == 4);
assert(seg.min_left(4, fits) == 2); // [2, 4]까지 합 4
seg.update(2, [](auto& a){ a.v *= 3; });
assert(seg.query(2).v == 3);
```

## Lazy Segment Tree

`_prop<policy>`는 점·구간 갱신을 태그로 보관하고 필요한 때 자식 구간으로 전파한다. 기본 정책은 구간 덧셈과 구간 합을 지원한다. [소스](../Segtree.cpp#L152) · [VS Code 스니펫 `>>prop`](../snippets/prop.code-snippets)

### Lazy Segment Tree API

유효 범위는 `[base, n]`이다. `N`은 원소 수다. 정책 연산이 `O(1)`일 때 공간은 `O(N + 1)`이며, 조회와 경계 탐색도 지연 태그를 전파한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_prop(int n = 0, bool base = 1)` | 각 원소를 `policy::leaf()`로 초기화한다. | `O(N)` |
| `_prop(span<const node> arr, bool base = 1)` | `base`를 저장하고 `make(arr)`로 구성한다. | `O(N)` |
| `clear(int n, bool base = 1)` | 범위를 바꾸고 모든 원소와 태그를 초기화한다. | `O(N)` |
| `make(span<const node> arr)` | 저장된 `base`를 유지하고 `arr[i]`로 트리를 다시 만든다. `base = 1`이면 `arr[0]`을 건너뛴다. | `O(N)` |
| `query() const` | 전체 구간의 집계값을 반환한다. 빈 트리에서는 `id()`를 반환한다. | `O(1)` |
| `query(int idx)` | 유효 인덱스 `idx`의 값을 반환한다. | `O(log N)` |
| `query(int st, int en)` | 양 끝을 포함한 `[st, en]`과 유효 범위가 겹치는 부분을 집계한다. 빈 구간이면 `id()`를 반환한다. | `O(log N)` |
| `set(int idx, const node& v)` | 이전 갱신을 반영한 뒤 `idx`의 값을 `v`로 덮어쓴다. 범위 밖이면 건너뛴다. | `O(log N)` |
| `update(int idx, const F& f)` | 대기 중인 태그를 반영한 뒤 `f(node&)`를 한 번 호출한다. 범위 밖이면 건너뛴다. | `O(log N)` |
| `update(int idx, const lazy& lz)` | 인덱스 `idx`에 태그를 적용한다. 범위 밖이면 건너뛴다. | `O(log N)` |
| `update(int st, int en, const lazy& lz)` | 양 끝을 포함한 `[st, en]`과 유효 범위가 겹치는 부분에 태그를 적용한다. | `O(log N)` |
| `max_right(int l, const F& f)` | `f(query(l, r))`가 참인 가장 큰 `r`을 반환한다. 빈 구간만 가능하면 `l - 1`이다. `base <= l <= n + 1`이어야 한다. | `O(log N)` |
| `min_left(int r, const F& f)` | `f(query(l, r))`가 참인 가장 작은 `l`을 반환한다. 빈 구간만 가능하면 `r + 1`이다. `base - 1 <= r <= n`이어야 한다. | `O(log N)` |

경계 탐색은 `f(id())`가 참이고 구간을 늘리면서 한 번 거짓이 된 조건이 계속 거짓이어야 한다.

### Action Policy

| 항목 | 동작 |
| --- | --- |
| `node`, `lazy` | 각각 구간 집계값과 갱신 태그 타입이다. `lazy`는 `==`로 비교할 수 있어야 한다. |
| `id()`, `leaf()` | 각각 빈 구간의 집계값과 초기 원소를 반환한다. |
| `op(const node& l, const node& r)` | 두 구간을 왼쪽에서 오른쪽 순서로 합친다. 결합법칙을 만족해야 한다. |
| `lz_id()` | 아무 변화도 주지 않는 태그를 반환한다. |
| `apply(node& seg, const lazy& lz)` | 구간 집계값에 태그를 반영한다. 합친 구간에 적용한 결과는 각 구간에 적용한 뒤 합친 결과와 같아야 한다. |
| `compose(lazy& s, const lazy& p)` | 기존 태그 `s`를 먼저, 새 태그 `p`를 나중에 적용하는 태그로 `s`를 갱신한다. |

기본 `action`의 `node`는 합 `v`와 원소 수 `sz`를 저장한다. `id()`는 `{0, 0}`, `leaf()`는 `{0, 1}`이다. `lazy`의 `v`는 각 원소에 더할 값이다. `>>prop`에 포함돼 있다. [VS Code 스니펫 `>>action`](../snippets/action.code-snippets)

### 사용 예시

```cpp
vector<action::node> a{0, 1, 2, 3};
_prop<> seg(a);
seg.update(1, 2, {5}); // [6, 7, 3]
assert(seg.query().v == 16);
seg.update(2, [](auto& a){ a.v *= 2; }); // (2 + 5) × 2
assert(seg.query(2).v == 14);

auto fits = [](const action::node& sum){ return sum.v <= 20; };
assert(seg.max_right(1, fits) == 2); // [1, 2]의 합은 20
seg.set(2, {1}); // [6, 1, 3]
assert(seg.query(1, 3).v == 10);
```

## Heavy Light Decomposition

`_hld`는 포리스트를 heavy path로 분해해 서브트리를 하나의 구간으로, 경로를 `O(log N)`개의 구간으로 표현한다. 이 구간에는 세그먼트 트리 같은 자료구조를 연결할 수 있다. [소스](../Segtree.cpp#L302) · [VS Code 스니펫 `>>hld`](../snippets/hld.code-snippets)

### Heavy Light Decomposition API

`n`은 최대 외부 정점 번호이며 유효 범위는 `[base, n]`이다. `N`은 정점 수다. 분해 인덱스는 `base`와 관계없이 `[0, N - 1]`이다. 각 트리의 루트는 번호가 가장 작은 정점이다. 공간은 `O(N + 1)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_hld(int n = 0, int m = 0, bool base = 1)` | 정점 범위와 모드를 정한다. `m = 0`은 정점 모드, `m = 1`은 간선 모드다. | `O(N)` |
| `void clear(int n, int m = 0, bool base = 1)` | 정점 범위와 모드를 다시 정하고 간선과 분해 결과를 지운다. | `O(N)` |
| `void add(int s, int e)` | 무방향 간선 `s–e`를 추가한다. | `O(1)` amortized |
| `void addsol(int s, int e)` | `s → e`를 추가한다. 단방향으로 넣는 간선은 루트 기준 부모에서 자식으로 향해야 한다. | `O(1)` amortized |
| `void build()` | 저장된 간선으로 분해를 다시 계산한다. | `O(N)` |
| `index(int v)` | 정점 `v`의 분해 인덱스를 반환한다. | `O(1)` |
| `vertex(int i)` | 분해 인덱스 `i`에 대응하는 정점 번호를 반환한다. | `O(1)` |
| `parent(int v)` | 정점 `v`의 부모 번호를 반환한다. 루트는 `-1`이다. | `O(1)` |
| `depth(int v)` | 정점 `v`의 깊이를 반환한다. 루트의 깊이는 `0`이다. | `O(1)` |
| `pair<int, int> subtree(int v) const` | 서브트리의 양 끝을 포함한 분해 구간 `[l, r]`을 반환한다. 간선 모드에서는 `v` 칸을 제외하므로 리프에서 `l > r`이다. | `O(1)` |
| `void it_path(int st, int en, const F& f) const` | `st → en` 순서대로 각 구간에서 `f(int l, int r, bool rev)`를 호출한다. 각 구간은 `l <= r`이고, `rev`가 참이면 `r`부터 `l`까지 방문한다. | 콜백 비용을 제외하고 `O(log N)` |

입력은 사이클과 중복 간선이 없는 포리스트여야 한다. 간선을 넣은 뒤 `build()`를 호출해야 조회할 수 있다. 경로의 양 끝은 같은 트리에 있어야 한다. 간선 모드에서는 부모와 자식 사이의 간선을 자식 정점의 칸에 대응시킨다. 경로에서 최소 공통 조상의 칸을 제외하며, `st == en`이면 콜백을 호출하지 않는다.

### 사용 예시

```cpp
_hld hld(4);
hld.add(1, 2);
hld.add(1, 3);
hld.add(2, 4);
hld.build();

auto [left, right] = hld.subtree(2);
assert(right - left + 1 == 2); // 정점 2, 4

vector<int> path;
hld.it_path(4, 3, [&](int l, int r, bool rev){
    if (rev) {
        for (int i = r; i >= l; --i) path.push_back(hld.vertex(i));
    } else {
        for (int i = l; i <= r; ++i) path.push_back(hld.vertex(i));
    }
});
assert((path == vector<int>{4, 2, 1, 3}));
```

## Heavy Light Path Operations

`_hld_path<backend>`는 `_hld`의 구간에 저장소를 연결해 정점, 경로, 서브트리를 조회하거나 갱신한다. `>>hld_path`를 쓸 때는 `>>hld`와 `>>seg`, `>>prop`, `>>fw` 중 사용할 저장소 스니펫을 함께 넣는다. [소스](../Segtree.cpp#L387) · [VS Code 스니펫 `>>hld_path`](../snippets/hld_path.code-snippets)

### Heavy Light Path Operations API

`node`는 `backend::node`의 별칭이다. 공개 멤버 `backend seg`에는 0 기반 분해 인덱스로 접근한다. `add()`, `addsol()`과 분해 조회 함수는 `_hld`에서 상속한다. 아래 시간은 위에 열거한 저장소에서 정책 연산이 `O(1)`일 때 기준이다. 공간은 `O(N + 1)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_hld_path(int n = 0, int m = 0, bool base = 1)` | 정점 범위와 모드를 정하고 저장소를 초기화한다. | `O(N)` |
| `clear(int n, int m = 0, bool base = 1)` | 분해와 저장소를 초기화하고 간선과 값을 지운다. | `O(N)` |
| `void build()` | 분해를 계산한다. 다시 호출하면 각 외부 정점 번호에 저장된 값을 새 분해 인덱스로 옮긴다. | 최초 또는 `_seg` 재빌드 `O(N)`, 그 외 재빌드 `O(N log N)` |
| `void make(span<const node> values)` | 분해를 유지하면서 정점 `v`의 칸을 `values[v]`로 채운다. 빠진 값은 `policy::id()`로 채우고 범위 밖 입력은 건너뛴다. | `O(N)` |
| `node query(int v)` | 정점 `v`의 칸 하나를 조회한다. 간선 모드에서는 부모에서 `v`로 이어지는 간선의 칸이다. | `_seg`는 `O(1)`, 그 외 `O(log N)` |
| `node query(int st, int en)` | `st → en` 경로를 집계한다. 간선 모드에서 빈 경로는 `policy::id()`를 반환한다. | `O(log² N)` |
| `node query_sub(int v)` | `subtree(v)`의 구간을 분해 인덱스 순서대로 집계한다. 빈 구간이면 항등원을 반환한다. | `O(log N)` |
| `set(int v, const node& a)` | 정점 `v`의 칸에 저장소의 점 대입을 적용한다. 저장소에 `set()`이 필요하다. | `O(log N)` |
| `update(int v, const backend::update_type& a)` | 정점 `v`의 칸을 갱신한다. `update_type`은 `_prop`에서 `lazy`, `_fw`에서 `node`다. 사용자 정의 저장소도 점 갱신을 지원하려면 이 별칭과 `update(idx, a)`를 제공한다. | `O(log N)` |
| `update(int v, const F& f)` | 정점 `v`의 칸을 `f(node&)`로 변경한다. `_seg`와 `_prop`에서 지원한다. | `O(log N)` |
| `update(int st, int en, const lazy& tag)` | 경로의 각 구간에 태그를 적용한다. `backend::lazy`와 구간 갱신이 필요하다. | `O(log² N)` |
| `update_sub(int v, const lazy& tag)` | `subtree(v)`에 태그를 적용한다. `backend::lazy`와 구간 갱신이 필요하다. | `O(log N)` |

`build()` 후 `make()`와 값 조회·갱신을 할 수 있다. `base = 1`이면 `make()`가 `values[0]`을 건너뛴다. `_prop<>`에서 빠진 칸은 길이가 0인 항등원으로 채워지므로, 값이 0이고 구간 덧셈의 대상이 되는 칸에는 `action::leaf()`를 넣는다. 간선 모드에서 루트의 칸은 경로와 서브트리에 포함되지 않는다. 재빌드 시 간선 값도 자식 정점의 번호를 기준으로 보존된다.

저장소는 기본 생성, `clear(N - 1, 0)` 또는 0 기반으로 초기화하는 `clear(N - 1)`, `query(l, r)`를 지원해야 한다. 점 조회와 재빌드에는 `query(i)`를 우선 사용하고, 없으면 `query(i, i)`를 호출한다. `backend::policy`는 정적 함수 `id()`와 `op(l, r)`을 제공한다. `make(span<const node>)`가 없으면 `set(i, value)`로 각 칸을 채우므로 시간이 점 대입 비용에 비례해 늘어난다. 상수 객체의 조회는 저장소의 `query(l, r)`를 상수 객체에서 호출할 수 있을 때 제공된다.

비가환 경로 집계를 하려면 `node reversed() const`로 구간의 역방향 집계값을 제공한다. [Bidirectional Monoid](#bidirectional-monoid)와 [Bidirectional Action](#bidirectional-action)을 쓸 수 있다. 순회 방향에 따라 갱신 태그를 바꿔야 한다면 `it_path()`의 `rev`를 사용해 `seg.update()`를 직접 호출한다.

### 사용 예시

```cpp
_hld_path<_seg<>> hld(4);
hld.add(1, 2);
hld.add(2, 3);
hld.build();
hld.make(vector<monoid::node>{0, 2, 4, 8, 16});
assert(hld.query(1, 3).v == 14); // 정점 1, 2, 3의 합

hld.add(2, 4);
hld.build();
assert(hld.query(3, 4).v == 28); // 값은 재빌드 후에도 정점 번호에 대응한다

_hld_path<_prop<>> edges(3, 1); // 간선 모드
edges.add(1, 2);
edges.add(2, 3);
edges.build();
edges.update(1, 3, {5}); // 두 간선에 각각 5를 더한다
assert(edges.query(3, 1).v == 10);
assert(edges.query_sub(2).v == 5); // 서브트리 안의 간선 2–3만 집계한다
edges.update(3, {2}); // 간선 2–3에만 2를 더한다
assert(edges.query(3, 1).v == 12);
edges.update(3, [](auto& a){ a.v *= 2; });
assert(edges.query(3, 1).v == 19);
```

## Merge Sort Tree

`_mt<T = ll>`는 구간마다 정렬된 값을 저장해 구간에서 기준값과의 비교 조건을 만족하는 원소 수를 구한다. [소스](../Segtree.cpp#L494) · [VS Code 스니펫 `>>mt`](../snippets/mt.code-snippets)

### Merge Sort Tree API

유효 범위는 `[base, n]`이며 `n`은 최대 인덱스다. `N`은 원소를 저장할 수 있는 칸 수다. 조회 구간은 양 끝을 포함하며 유효 범위를 벗어난 부분은 잘라낸다. 빈 구간의 개수는 `0`이다. 공간은 최대 `O((N + 1) log(N + 2))`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_mt(int n = 0, bool base = 1)` | 모든 칸을 비운 상태로 생성한다. | `O(N)` |
| `_mt(span<const T> arr, bool base = 1)` | `base`를 저장하고 `make(arr)`로 구성한다. | `O(N log N)` |
| `clear(int n, bool base = 1)` | 범위를 바꾸고 모든 칸의 값을 제거한다. | `O(N)` |
| `make(span<const T> arr)` | 저장된 `base`를 유지하고 `arr[i]`로 다시 구성한다. `base = 1`이면 `arr[0]`을 건너뛴다. | `O(N log N)` |
| `set(int idx, const T& v)` | `idx`에 `v`를 넣고 기존 값이 있으면 교체한다. 범위 밖 인덱스는 건너뛴다. | `O(N)` |
| `greater(int st, int en, const T& v)` | `v`보다 큰 값의 개수를 반환한다. | `O(log² N)` |
| `less(int st, int en, const T& v)` | `v`보다 작은 값의 개수를 반환한다. | `O(log² N)` |
| `geq(int st, int en, const T& v)` | `v` 이상인 값의 개수를 반환한다. | `O(log² N)` |
| `leq(int st, int en, const T& v)` | `v` 이하인 값의 개수를 반환한다. | `O(log² N)` |
| `count(int st, int en, const T& lo, const T& hi)` | 값이 `[lo, hi]`에 속하는 원소 수를 반환한다. `hi < lo`이면 `0`이다. | `O(log² N)` |
| `eq(int st, int en, const T& v)` | `v`와 같은 순서에 놓이는 값의 개수를 반환한다. | `O(log² N)` |

`T`는 복사 생성과 복사 대입이 가능해야 한다. `<`는 엄격 약순서를 정의하고 결과를 `bool`로 변환할 수 있어야 한다. `eq()`는 양방향 비교가 모두 거짓인 값을 센다.

### 사용 예시

```cpp
vector<ll> a{0, 5, 1, 5, 3};
_mt<> tree(a);
assert(tree.eq(1, 4, 5) == 2); // 같은 값도 각각 센다
assert(tree.less(2, 4, 5) == 2); // 1과 3

assert(tree.count(1, 4, 3, 5) == 3); // 3, 5, 5
tree.set(2, 7);
assert(tree.geq(1, 4, 5) == 3); // 5, 7, 5
```

## Persistent Segment Tree

`_pst<policy>`는 점 갱신마다 새 루트 번호를 반환하고 이전 버전을 보존한다. 루트 `0`은 모든 원소가 `id()`인 초기 버전이다. 점 갱신은 바뀐 위치까지의 경로만 복사하므로 큰 좌표 범위도 전체를 할당하지 않고 사용할 수 있다. [소스](../Segtree.cpp#L588) · [VS Code 스니펫 `>>pst`](../snippets/pst.code-snippets)

### Persistent Segment Tree API

`n`은 `ll` 타입의 최대 인덱스이며 유효 범위는 `[base, n]`이다. 기본은 `base = 1`이다. 루트와 노드 개수는 `int`다. `N`은 인덱스 범위의 원소 수, `K`는 저장된 노드 수다. 아래 복잡도는 노드 복사, 정책 연산과 `f` 호출이 `O(1)`일 때 기준이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_pst(ll n = 0, bool base = 1)` | 주어진 범위에 초기 버전 `0`을 만든다. 기본 생성 시 범위가 비어 있다. | `O(1)` |
| `void clear(ll n, bool base = 1)` | 기존 버전을 지우고 새 인덱스 범위에 초기 버전 `0`을 만든다. | `O(K)` |
| `int node_count()` | 초기 루트 `0`을 제외한 저장 노드 수를 반환한다. | `O(1)` |
| `int set(int rt, ll idx, const node& v)` | 버전 `rt`의 인덱스 `idx`에 `v`를 대입한 새 버전의 루트를 반환한다. `base <= idx <= n`이어야 한다. | `O(log N)` amortized |
| `int update(int rt, ll idx, const F& f)` | 버전 `rt`에서 복사한 `idx`의 원소에 `f(node&)`를 한 번 호출하고 새 루트를 반환한다. `base <= idx <= n`이어야 한다. | `O(log N)` amortized |
| `node get(int rt, ll idx)` | 버전 `rt`의 인덱스 `idx` 값을 반환한다. 범위 밖이면 `id()`를 반환한다. | `O(log N)` |
| `node query(int rt, ll l, ll r)` | 버전 `rt`에서 양 끝을 포함한 `[l, r]`과 유효 범위가 겹치는 부분을 집계한다. 빈 구간이면 `id()`를 반환한다. | `O(log N)` |
| `ll max_right(int rt, ll l, const F& f)` | `f(query(rt, l, r))`가 참인 가장 큰 오른쪽 끝 `r`을 반환한다. 조건을 만족하는 비어 있지 않은 구간이 없으면 `l - 1`을 반환한다. `base <= l <= n + 1`이어야 한다. | `O(log N)` |
| `ll min_left(int rt, ll r, const F& f)` | `f(query(rt, l, r))`가 참인 가장 작은 왼쪽 끝 `l`을 반환한다. 조건을 만족하는 비어 있지 않은 구간이 없으면 `r + 1`을 반환한다. `base - 1 <= r <= n`이어야 한다. | `O(log N)` |

루트는 같은 객체의 현재 인덱스 범위에서 사용한다. `clear()`를 호출하면 이전에 받은 루트는 무효가 된다. `set()`과 `update()`마다 `O(log N)`개의 노드가 추가되고, 조회는 노드를 추가하지 않는다. 경계 탐색에서는 `n + 1`을 `ll`로 표현할 수 있어야 하며, `f(id())`가 참이어야 한다. 선택한 버전에서 탐색 방향으로 구간을 늘리다가 `f`가 거짓이 되면 이후에도 거짓이어야 한다.

### 정책

| 항목 | 동작 |
| --- | --- |
| `node` | 원소와 집계값의 타입이다. 복사 생성과 대입을 지원해야 한다. |
| `id()` | `op()`의 양쪽 항등원을 반환한다. 초기 버전의 각 원소와 빈 구간도 이 값을 사용한다. |
| `op(const node& l, const node& r)` | 인접한 두 구간을 `l`, `r` 순서로 합친다. 결합법칙을 만족해야 한다. |

기본 `monoid`는 `node::v`에 `ll` 구간 합을 저장한다. `>>pst`에 포함돼 있다.

### 사용 예시

```cpp
_pst<> pst(5);
int a = pst.set(0, 2, {3});
int b = pst.set(a, 5, {4});
int c = pst.update(a, 2, [](auto& v){ v.v -= 2; }); // a는 그대로 유지

assert(pst.get(a, 2).v == 3);
assert(pst.query(b, 1, 5).v == 7);
assert(pst.query(c, 1, 5).v == 1);

auto fits = [](const monoid::node& sum){ return sum.v <= 4; };
assert(pst.max_right(b, 2, fits) == 4); // [2, 4]의 합은 3
assert(pst.min_left(b, 5, fits) == 3); // [3, 5]의 합은 4
```

## Persistent Segment Tree Difference

`_pst_diff<policy>`는 `_pst<policy>`를 상속하고 두 버전의 원소별 차이를 집계한다. 스니펫은 `>>pst` 다음에 `>>pst_diff`를 넣는다. [소스](../Segtree.cpp#L702) · [VS Code 스니펫 `>>pst_diff`](../snippets/pst_diff.code-snippets) · [VS Code 스니펫 `>>pst`](../snippets/pst.code-snippets)

### Persistent Segment Tree Difference API

기본 버전의 생성과 갱신, 조회는 `_pst`와 같다. 아래에서 `rt1`과 `rt2`는 같은 객체의 루트이며, 각 인덱스의 차이는 `op(get(rt2, idx), inv(get(rt1, idx)))`다. 기본 합 정책에서는 `rt2`의 값에서 `rt1`의 값을 뺀다. 차이 조회와 탐색은 새 버전을 만들지 않는다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_pst_diff(ll n = 0, bool base = 1)` | `_pst<policy>`와 같은 초기 버전 `0`을 만든다. | `O(1)` |
| `node diff_get(int rt1, int rt2, ll idx)` | 인덱스 `idx`의 차이를 반환한다. 범위 밖이면 `id()`를 반환한다. | `O(log N)` |
| `node diff_query(int rt1, int rt2, ll l, ll r)` | 양 끝을 포함한 `[l, r]`과 유효 범위가 겹치는 부분의 차이를 집계한다. 빈 구간이면 `id()`를 반환한다. | `O(log N)` |
| `ll diff_max_right(int rt1, int rt2, ll l, const F& f)` | `f(diff_query(rt1, rt2, l, r))`가 참인 가장 큰 `r`을 반환한다. 조건을 만족하는 비어 있지 않은 구간이 없으면 `l - 1`을 반환한다. `base <= l <= n + 1`이어야 한다. | `O(log N)` |
| `ll diff_min_left(int rt1, int rt2, ll r, const F& f)` | `f(diff_query(rt1, rt2, l, r))`가 참인 가장 작은 `l`을 반환한다. 조건을 만족하는 비어 있지 않은 구간이 없으면 `r + 1`을 반환한다. `base - 1 <= r <= n`이어야 한다. | `O(log N)` |

경계 탐색에서 `f(id())`는 참이어야 하며, 탐색 방향으로 차이 구간을 늘리다가 `f`가 거짓이 되면 이후에도 거짓이어야 한다. 예를 들어 각 위치의 차이가 음이 아닐 때 `sum <= limit`으로 차이의 합을 탐색할 수 있다.

### Group Policy

`policy`는 `_pst`의 정책에 더해 `op()`의 교환법칙을 만족하고, 각 원소의 역원을 반환하는 `static node inv(const node& a)`를 제공해야 한다. `has_inv`는 `policy::inv(a)`의 반환 타입이 정확히 `policy::node`인지 확인한다. 기본 `group`은 `node::v`에 `ll` 합을 저장하고 덧셈의 역원으로 `{-a.v}`를 반환한다. `>>pst_diff`에 `group`과 `has_inv`가 포함돼 있다. [`group` 소스](../Segtree.cpp#L571) · [`has_inv` 소스](../Segtree.cpp#L566)

### 사용 예시

```cpp
_pst_diff<> pst(5);
int before = pst.set(0, 2, {2});
int after = pst.set(before, 2, {5});
after = pst.set(after, 4, {2});

assert(pst.diff_get(before, after, 2).v == 3); // 5 - 2
assert(pst.diff_query(before, after, 1, 5).v == 5); // 3 + 2

auto fits = [](const group::node& sum){ return sum.v <= 3; };
assert(pst.diff_max_right(before, after, 1, fits) == 3); // [1, 3]의 차이 합은 3
assert(pst.diff_min_left(before, after, 5, fits) == 3); // [3, 5]의 차이 합은 2
```

## Fenwick Tree

`_fw<policy>`는 점 누적과 접두 구간 집계를 지원한다. 정책에 역원이 있으면 점 대입과 임의 구간 집계도 할 수 있다. [소스](../Segtree.cpp#L771) · [VS Code 스니펫 `>>fw`](../snippets/fw.code-snippets)

### Fenwick Tree API

`n`은 최대 인덱스이며 유효 범위는 `[base, n]`이다. 기본은 `base = 1`이다. `N`은 원소 수다. 정책 연산이 `O(1)`일 때 아래 시간 복잡도를 따르며 공간은 `O(N + 1)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_fw(int n = 0, bool base = 1)` | 각 원소를 `id()`로 초기화한다. 기본 생성 시 빈 트리다. | `O(N)` |
| `_fw(span<const node> arr, bool base = 1)` | `base`를 저장하고 `make(arr)`로 구성한다. | `O(N)` |
| `void clear(int n, bool base = 1)` | 인덱스 범위를 바꾸고 각 원소를 `id()`로 초기화한다. | `O(N)` |
| `void make(span<const node> arr)` | 저장된 `base`를 유지하고 `arr[i]`를 인덱스 `i`에 넣는다. `base = 1`이면 `arr[0]`을 건너뛴다. 빈 입력은 빈 트리를 만든다. | `O(N)` |
| `void update(int idx, const node& v)` | 인덱스 `idx`의 기존 값에 `v`를 `op()`로 누적한다. | `O(log N)` |
| `void set(int idx, const node& v)` | 인덱스 `idx`의 값을 `v`로 바꾼다. `has_inv<policy>`가 필요하다. | `O(log N)` |
| `node pre(int idx) const` | `[base, idx]`의 집계값을 반환한다. | `O(log N)` |
| `int max_right(const F& f) const` | `f(pre(r))`가 참인 가장 큰 `r`을 반환한다. 빈 접두사만 가능하면 `base - 1`이다. `f(id())`가 참이고 한 번 거짓이 되면 계속 거짓이어야 한다. | `O(log N)` |
| `node query(int idx) const` | 인덱스 `idx`의 값을 반환한다. `has_inv<policy>`가 필요하다. | `O(log N)` |
| `node query(int l, int r) const` | 양 끝을 포함한 `[l, r]`의 집계값을 반환한다. `has_inv<policy>`가 필요하다. | `O(log N)` |

조회는 요청 범위와 유효 범위가 겹치는 부분을 집계하며 빈 구간은 `id()`를 반환한다. `update()`와 `set()`은 범위 밖 인덱스를 건너뛴다.

### Fenwick Tree Policy

이 정책의 요구 사항은 `_fw`와 `_fw2d`에 공통으로 적용된다.

| 항목 | 동작 |
| --- | --- |
| `node` | 원소와 집계값의 타입이다. |
| `id()` | `op()`의 양쪽 항등원을 반환한다. 초기 원소와 빈 구간의 값으로 사용한다. |
| `op(const node& l, const node& r)` | 두 값을 결합한다. 결합법칙과 교환법칙을 만족해야 한다. |
| `inv(const node& a)` | 선택 항목이다. `a`와 결합하면 `id()`가 되는 역원을 반환한다. |

`has_inv<policy>`는 `const node&`로 호출한 `policy::inv(a)`의 반환 타입이 정확히 `node`인지 검사한다. `query()`와 `set()`은 이 조건을 만족할 때 사용할 수 있으며, 접두 집계와 점 누적에는 역원이 필요 없다. 기본 `group`은 `node::v`에 `ll` 합을 저장한다. [Group Policy](#group-policy) · [제약 소스](../Segtree.cpp#L566)

### 사용 예시

```cpp
vector<group::node> a{0, 2, 1, 4}; // a[0]은 건너뛴다
_fw<> fw(a);
assert(fw.pre(2).v == 3); // [1, 2]의 합
int idx = fw.max_right([](auto v){ return v.v < 4; }) + 1;
assert(idx == 3); // 누적합이 처음으로 4 이상이 되는 위치

fw.update(2, {3}); // 인덱스 2의 값에 3을 더한다
assert(fw.query(2, 3).v == 8);
fw.set(3, {5}); // 인덱스 3의 값을 5로 바꾼다
assert(fw.query(3).v == 5);
```

## 2D Fenwick Tree

`_fw2d<policy>`는 격자에서 점 누적과 접두 직사각형 집계를 지원한다. 정책에 역원이 있으면 점 대입과 임의 직사각형 집계도 할 수 있다. [소스](../Segtree.cpp#L838) · [VS Code 스니펫 `>>fw2d`](../snippets/fw2d.code-snippets)

### 2D Fenwick Tree API

좌표는 `(y, x)` 순서이며, `n`과 `m`은 각각 행과 열의 최대 인덱스다. 유효 범위는 `[base, n] × [base, m]`이며 두 축에 같은 `base`를 사용한다. 기본은 `base = 1`이다. `N`과 `M`은 행과 열의 개수다. 정책 연산이 `O(1)`일 때 아래 시간 복잡도를 따르며 공간은 `O((N + 1)(M + 1))`이다. 크기가 1인 축의 로그 비용은 상수로 본다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_fw2d(int n = 0, int m = 0, bool base = 1)` | 각 칸을 `id()`로 초기화한다. 기본 생성 시 빈 격자다. | `O(NM + N + M)` |
| `void clear(int n, int m, bool base = 1)` | 좌표 범위를 바꾸고 각 칸을 `id()`로 초기화한다. | `O(NM + N + M)` |
| `void update(int y, int x, const node& v)` | `(y, x)`의 기존 값에 `v`를 `op()`로 누적한다. | `O(log N log M)` |
| `void set(int y, int x, const node& v)` | `(y, x)`의 값을 `v`로 바꾼다. `has_inv<policy>`가 필요하다. | `O(log N log M)` |
| `node pre(int y, int x) const` | `[base, y] × [base, x]`의 집계값을 반환한다. | `O(log N log M)` |
| `node query(int y, int x) const` | `(y, x)`의 값을 반환한다. `has_inv<policy>`가 필요하다. | `O(log N log M)` |
| `node query(int y1, int x1, int y2, int x2) const` | 양 끝을 포함한 `[y1, y2] × [x1, x2]`의 집계값을 반환한다. `has_inv<policy>`가 필요하다. | `O(log N log M)` |

조회는 요청 범위와 유효 범위가 겹치는 부분을 집계하며 빈 직사각형은 `id()`를 반환한다. `update()`와 `set()`은 범위 밖 좌표를 건너뛴다. 기존 행렬의 값은 `update()`로 칸마다 넣는다. 기본 정책은 `group`이며 정책의 요구 사항은 1차원과 같다. [Fenwick Tree Policy](#fenwick-tree-policy)

### 사용 예시

```cpp
_fw2d<> grid(1, 2, 0); // 행 0~1, 열 0~2
grid.update(0, 1, {4});
grid.update(1, 2, {7});
assert(grid.pre(0, 2).v == 4); // 행 0까지의 합
assert(grid.query(0, 2, 1, 2).v == 7); // 열 2만 집계

grid.set(1, 2, {3});
assert(grid.query(1, 2).v == 3);
```

## Bidirectional Monoid

`bidirectional<P>`는 정책 `P`의 정방향과 역방향 집계값을 한 노드에 저장한다. `_seg<bidirectional<P>>`와 같이 쓸 수 있으며, `_hld_path`는 경로가 분해 인덱스의 감소 방향으로 진행하는 구간에서 `reversed()`를 호출한다. [소스](../Segtree.cpp#L894) · [VS Code 스니펫 `>>bidirectional`](../snippets/bidirectional.code-snippets)

### Bidirectional Monoid API

`P`는 `node`, `id()`, `leaf()`, 결합법칙을 만족하는 `op(l, r)`을 제공한다. `value`는 `P::node`의 별칭이다. 아래 시간은 원본 정책 연산과 `value`의 복사·이동이 `O(1)`일 때 기준이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `node(value forward, value backward)` | 공개 멤버 `forward`, `backward`에 두 방향의 값을 저장한다. | `O(1)` |
| `node node::reversed() const` | 두 방향의 값을 맞바꾼 노드를 반환한다. | `O(1)` |
| `static node lift(const value& v)` | 두 방향에 같은 값 `v`를 넣는다. | `O(1)` |
| `id()` | `P::id()`를 두 방향에 넣는다. | `O(1)` |
| `leaf()` | `P::leaf()`를 두 방향에 넣는다. | `O(1)` |
| `static node op(const node& l, const node& r)` | 정방향은 `P::op(l.forward, r.forward)`, 역방향은 `P::op(r.backward, l.backward)`로 결합한다. | `O(1)` |

방향에 따라 값이 달라지는 간선은 자식의 칸에 `{부모→자식 값, 자식→부모 값}`으로 저장한다. `query(st, en).forward`는 `st → en`, `.backward`는 `en → st`의 집계값이다.

### 사용 예시

```cpp
class text_monoid{
public:
    using node = string;
    static node id(){ return ""; }
    static node leaf(){ return ""; }
    static node op(const node& l, const node& r){ return l + r; }
};

using policy = bidirectional<text_monoid>;
_hld_path<_seg<policy>> hld(3, 1); // 간선 모드
hld.add(1, 2);
hld.add(1, 3);
hld.build();
hld.set(2, {"A", "a"}); // 1→2는 A, 2→1은 a
hld.set(3, {"B", "b"}); // 1→3은 B, 3→1은 b

auto result = hld.query(2, 3);
assert(result.forward == "aB"); // 2→1→3
assert(result.backward == "bA"); // 3→1→2
```

## Bidirectional Action

`bidirectional_action<P>`는 `bidirectional<P>`에 lazy 갱신을 더한 정책이다. `_prop<bidirectional_action<P>>`와 같이 쓸 수 있다. 스니펫은 `>>bidirectional`과 원본 lazy 정책을 필요로 한다. [소스](../Segtree.cpp#L914) · [VS Code 스니펫 `>>bidirectional_action`](../snippets/bidirectional_action.code-snippets)

### Bidirectional Action API

`P`는 `_prop`에 사용할 수 있는 lazy 정책이어야 한다. `node`, `lift()`, `id()`, `leaf()`, `op()`은 `bidirectional<P>`에서 상속한다. `lazy`는 `P::lazy`의 별칭이다. 아래 시간은 원본 정책 연산이 `O(1)`일 때 기준이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `static lazy lz_id()` | `P::lz_id()`로 항등 태그를 얻는다. | `O(1)` |
| `static void apply(node& v, const lazy& tag)` | `P::apply()`로 정방향과 역방향 값에 같은 태그를 적용한다. | `O(1)` |
| `static void compose(lazy& old, const lazy& next)` | `P::compose(old, next)`로 기존 태그 뒤에 새 태그를 합성한다. | `O(1)` |

방향마다 태그 적용 방식이 다르면 정책에서 각 방향의 `apply()`를 정의한다.

### 사용 예시

```cpp
using policy = bidirectional_action<action>; // 기본 구간 합·덧셈 정책
_prop<policy> seg(3);
seg.update(1, 3, {2});
seg.update(2, 3, {1});
auto result = seg.query(1, 3);
assert(result.forward.v == 8); // 2 + 3 + 3
assert(result.backward.v == 8); // 3 + 3 + 2
```
