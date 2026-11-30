# Segtree.cpp

## Segment Tree

`_seg<policy>`는 점 대입과 구간 집계를 지원한다. `op(l, r)`은 왼쪽 구간에서 오른쪽 구간 순으로 적용되므로 결합법칙을 만족하는 비가환 연산도 사용할 수 있다. [소스](../Segtree.cpp#L28) · [VS Code 스니펫 `>>seg`](../snippets/seg.code-snippets)

### Segment Tree API

`n`은 최대 인덱스이며 유효 범위는 `[base, n]`이다. 기본은 `base = 1`이다. `N`은 원소 수이며, 아래 복잡도는 정책 연산과 `f` 호출이 `O(1)`일 때 기준이다. 공간은 `O(N + 1)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_seg(int n = 0, bool base = 1)` | `[base, n]`의 모든 원소를 `policy::leaf()`로 초기화한다. 기본 생성 시 빈 트리다. | `O(N + 1)` |
| `_seg(span<const node> arr, bool base = 1)` | `base`를 저장하고 `make(arr)`로 재구성한다. | `O(N + 1)` |
| `clear(int n, bool base = 1)` | 인덱스 범위를 바꾸고 모든 원소를 `policy::leaf()`로 초기화한다. | `O(N + 1)` |
| `make(span<const node> arr)` | 저장된 `base`를 유지하고 `arr[i]`를 인덱스 `i`의 값으로 사용한다. `base = 1`이면 `arr[0]`을 건너뛰며 빈 입력이면 빈 트리가 된다. | `O(N + 1)` |
| `set(int idx, const node& v)` | 인덱스 `idx`의 값을 `v`로 바꾼다. 범위 밖 인덱스는 건너뛴다. | `O(log(N + 2))` |
| `query(int st, int en)` | 양 끝을 포함한 `[st, en]`과 유효 범위가 겹치는 부분을 집계한다. 빈 구간이면 `id()`를 반환한다. | `O(log(N + 2))` |
| `max_right(int l, const F& f)` | `f(query(l, r))`가 참인 가장 큰 오른쪽 끝 `r`을 반환한다. 조건을 만족하는 비어 있지 않은 구간이 없으면 `l - 1`을 반환한다. `base <= l <= n + 1`이어야 한다. | `O(log(N + 2))` |
| `min_left(int r, const F& f)` | `f(query(l, r))`가 참인 가장 작은 왼쪽 끝 `l`을 반환한다. 조건을 만족하는 비어 있지 않은 구간이 없으면 `r + 1`을 반환한다. `base - 1 <= r <= n`이어야 한다. | `O(log(N + 2))` |
| `op(const node& l, const node& r)` | 두 집계값을 `policy::op(l, r)`로 결합한다. | `O(1)` |
| `id()` | 빈 구간의 집계값인 `policy::id()`를 반환한다. | `O(1)` |

경계 탐색은 `f(id())`가 참이어야 한다. 탐색 방향으로 구간을 늘리다가 `f`가 거짓이 되면 이후에도 거짓이어야 한다. 예를 들어 음이 아닌 수의 구간 합에서 `sum <= limit`을 사용할 수 있다.

### 정책

| 항목 | 동작 |
| --- | --- |
| `node` | 원소와 집계값의 타입이다. |
| `id()` | `op()`의 양쪽 항등원을 반환한다. |
| `leaf()` | `clear()`에서 각 원소를 초기화할 값을 반환한다. |
| `op(const node& l, const node& r)` | 인접한 두 구간을 `l`, `r` 순서로 합친다. 결합법칙을 만족해야 한다. |

기본 `monoid`는 `node::v`에 `ll` 구간 합을 저장하고, `id()`와 `leaf()` 모두 `{0}`을 반환한다. `>>seg`에 포함돼 있다.

### 사용 예시

```cpp
vector<monoid::node> a{0, 2, 1, 4, 3}; // a[0]은 건너뛴다
_seg<> seg(a);
assert(seg.query(2, 4).v == 8); // 1 + 4 + 3

auto fits = [](const monoid::node& sum){ return sum.v <= 5; };
assert(seg.max_right(1, fits) == 2); // [1, 2]까지 합 3
assert(seg.min_left(4, fits) == 4); // [4, 4]까지 합 3

seg.set(3, {0});
assert(seg.query(2, 4).v == 4);
assert(seg.min_left(4, fits) == 2); // [2, 4]까지 합 4
```
