# DSU.cpp

## UF

`_uf`는 두 집합을 합치고 원소가 같은 집합에 속하는지 확인한다. 경로 압축과 크기 기준 합치기를 사용한다. [소스](../DSU.cpp#L13) · [VS Code 스니펫 `>>uf`](../snippets/uf.code-snippets)

### UF API

`n`은 최대 원소 번호다. 모든 원소 인자는 `[base, n]`에 있어야 한다. 공간은 `O(n)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_uf(int n = 0, bool base = 1)` | 각 원소가 별도 집합인 상태로 생성한다. `_uf()`는 빈 상태다. | `O(n)` |
| `clear(int n, bool base = 1)` | 기존 합치기를 모두 지우고 새 범위의 각 원소를 별도 집합으로 초기화한다. | `O(n)` |
| `find(int x)` | `x`가 속한 집합의 대표 번호를 반환하고 경로를 압축한다. | `O(α(n))` amortized |
| `merge(int a, int b)` | 두 집합을 합쳤으면 `true`, 이미 같은 집합이면 `false`를 반환한다. 대표는 합치기 후 바뀔 수 있다. | `O(α(n))` amortized |
| `same(int a, int b)` | 두 원소가 같은 집합에 속하면 `true`를 반환한다. | `O(α(n))` amortized |
| `size(int x)` | `x`가 속한 집합의 원소 수를 반환한다. | `O(α(n))` amortized |
| `count()` | 현재 집합 수를 반환한다. | `O(1)` |
| `root(int x)` | `x` 자체가 현재 집합의 대표면 `true`를 반환한다. | `O(1)` |
| `it_root(const F& f)` | 대표 번호의 오름차순으로 `f(int r)`을 호출한다. | `O(n)` + 콜백 비용 |
| `it_group(int x, const F& f)` | `x`가 속한 집합의 원소를 오름차순으로 방문하며 `f(int v)`를 호출한다. 순회 중에는 집합을 합치거나 초기화하지 않는다. | `O(n)` + 콜백 비용 |
| `groups()` | 모든 집합을 `vector<vector<int>>`로 반환한다. 집합은 대표 번호 순이고, 집합 안의 원소도 오름차순이다. | `O(n)` |

### 사용 예시

```cpp
_uf uf(4); // 1~4번이 각자 별도 집합
bool joined = uf.merge(1, 2);
assert(joined);
uf.merge(2, 3);
assert(uf.same(1, 3));
assert(uf.size(2) == 3 && uf.count() == 2);
assert(uf.root(uf.find(3))); // 3이 속한 집합의 대표를 확인

vector<int> roots;
uf.it_root([&](int r){ roots.push_back(r); }); // {1, 4}
auto groups = uf.groups();                   // {{1, 2, 3}, {4}}

vector<int> members;
uf.it_group(2, [&](int v){ members.push_back(v); });
assert((members == vector<int>{1, 2, 3})); // 2가 속한 집합

uf.clear(2, 0); // 0~2번으로 초기화
assert(uf.count() == 3 && uf.size(0) == 1);
```

<a name="uf_policy"></a>

## UF Policy

`uf_policy`는 `_uf_value`의 기본 합계 정책이다. `node::sum`은 `ll`이며, 각 원소에서 `0`으로 시작해 집합을 합칠 때 더한다. 사용자 정의 정책은 아래 세 멤버를 제공한다. [소스](../DSU.cpp#L67) · [VS Code 스니펫 `>>uf_value`](../snippets/uf_value.code-snippets)

| 멤버 | 계약 |
| --- | --- |
| `node` | 집합의 값 타입이다. 복사 생성과 복사 대입이 가능해야 한다. |
| `static node leaf()` | 원소 하나로 이루어진 집합의 기본값을 반환한다. |
| `static void merge(node& a, node& b)` | 대표를 유지하는 쪽이 `a`, 흡수되는 쪽이 `b`다. 합친 값을 `a`에 저장하며 `b`도 수정할 수 있다. |

집합 크기가 큰 쪽의 대표를 유지한다. 크기가 같으면 `_uf_value::merge()`의 첫 번째 인자가 속한 집합의 대표를 유지한다.

### 사용 예시

```cpp
struct minmax_policy{
    struct node{
        ll mn, mx;
    };
    static node leaf(){ return {0, 0}; }
    static void merge(node& a, node& b){
        a.mn = min(a.mn, b.mn);
        a.mx = max(a.mx, b.mx);
    }
};
```

<a name="uf_value"></a>

## UF Value

`_uf_value<policy>`는 집합마다 [`policy::node`](#uf-policy) 값을 하나씩 관리한다. 스니펫은 `>>uf` 다음에 `>>uf_value`를 넣는다. [소스](../DSU.cpp#L76) · [VS Code 스니펫 `>>uf_value`](../snippets/uf_value.code-snippets)

### UF Value API

원소 범위는 `[base, n]`이며 조회와 순회에는 [UF API](#uf-api)도 사용할 수 있다. 공간은 `O(n)`이고, 표의 시간은 `leaf()`와 `node` 복사가 `O(1)`일 때 기준이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_uf_value(int n = 0, bool base = 1)` | 각 원소를 별도 집합으로 만들고 `policy::leaf()`의 값으로 초기화한다. | `O(n)` |
| `clear(int n, bool base = 1)` | 범위를 다시 지정하고 모든 원소를 별도 집합으로 초기화한다. 값은 `policy::leaf()`로 돌아가고 기존 값 참조는 무효가 된다. | `O(n)` |
| `make(span<const node> v, bool base = 1)` | 원소 범위를 `[base, v.size() - 1]`로 다시 정하고, 각 원소를 값이 `v[i]`인 별도 집합으로 만든다. 빈 입력이면 집합이 없다. 기존 값 참조는 무효가 된다. | `O(v.size())` |
| `merge(int a, int b)` | 서로 다른 집합을 합치고 정책으로 값을 병합한 뒤 `true`를 반환한다. 이미 같은 집합이면 `false`를 반환한다. | `O(α(n))` amortized + 정책 병합 비용 |
| `get(int x)` | `x`가 속한 집합의 값을 수정할 수 있는 `node&`로 반환한다. 합치기로 대표가 바뀌면 기존 참조는 이전 대표의 값을 가리키므로 `get(x)`를 다시 호출한다. | `O(α(n))` amortized |
| `set(int x, const node& v)` | `x`가 속한 집합의 값 전체를 `v`로 교체한다. | `O(α(n))` amortized |
| `it_component(const F& f)` | 대표 번호의 오름차순으로 `f(int r, node& value)`를 호출한다. 콜백에서 집합 값을 수정할 수 있다. 집합 합치기와 초기화는 순회가 끝난 뒤에 한다. | `O(n)` + 콜백 비용 |

### 사용 예시

```cpp
_uf_value<minmax_policy> uf;
const minmax_policy::node values[]{{0, 0}, {2, 2}, {3, 3}, {5, 5}, {7, 7}};
uf.make(values); // 1~4번 원소에 2, 3, 5, 7을 넣는다.

uf.merge(2, 3);
uf.merge(1, 2); // 크기가 큰 2번 집합이 대표를 유지한다.
auto merged = uf.get(1);
assert(uf.find(1) == 2 && merged.mn == 2 && merged.mx == 5);

uf.set(3, {10, 20}); // 집합 전체의 최솟값과 최댓값을 교체한다.
auto updated = uf.get(1);
assert(updated.mn == 10 && updated.mx == 20);

vector<tuple<int, ll, ll>> components;
uf.it_component([&](int r, minmax_policy::node& value){
    components.emplace_back(r, value.mn, value.mx);
}); // {{2, 10, 20}, {4, 7, 7}}
```

<a name="wuf"></a>

## Weighted UF

`_wuf<T = ll>`는 두 원소의 값 차이 조건을 추가하고, 그 조건들로 계산한 차이를 조회한다. `merge(a, b, c)`와 `diff(a, b)`의 방향은 모두 `val[b] - val[a]`다. [소스](../DSU.cpp#L111) · [VS Code 스니펫 `>>wuf`](../snippets/weight%20uf.code-snippets)

`T`는 기본값이 0이고 덧셈, 뺄셈, 부호 반전과 정확한 동등 비교를 지원해야 한다. 분수에는 [`>>frac`](Number_Theory.md#frac)을 사용한다.

### Weighted UF API

`n`은 최대 원소 번호이며 원소 범위는 `[base, n]`이다. 내부에 저장되는 차이와 조회하는 차이는 `T` 범위에 있어야 한다. 부호 있는 정수의 `merge()` 중간 계산은 `i128`로 한다. 공간은 `O(n)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_wuf(int n = 0, bool base = 1)` | 각 원소를 별도 집합으로 초기화한다. | `O(n + 1)` |
| `clear(int n, bool base = 1)` | 기존 차이 조건과 모순 상태를 지우고 새 범위로 초기화한다. | `O(n + 1)` |
| `find(int num)` | `{대표 번호, 대표와의 차이}`를 `pair<int, T>`로 반환한다. 대표 번호는 항상 유효하고, 두 번째 값은 모순이 없는 집합에서만 `val[num] - val[대표]`를 나타낸다. | `O(α(n))` amortized |
| `merge(int a, int b, T c)` | `val[b] - val[a] = c` 조건을 추가한다. 두 집합을 합치면 `true`, 이미 같은 집합이면 `false`를 반환한다. 같은 집합에서 차이가 충돌하면 모순으로 표시한다. | `O(α(n))` amortized |
| `inconsistent(int x)` | `x`가 속한 집합에 모순이 있으면 `true`를 반환한다. 모순 상태는 병합 후에도 유지된다. | `O(α(n))` amortized |
| `diff(int a, int b)` | 두 원소가 다른 집합이면 `disconnected`, 같은 집합에 모순이 있으면 `inconsistent`, 그 외에는 `known`과 `val[b] - val[a]`를 담아 반환한다. | `O(α(n))` amortized |
| `same(int a, int b)` | 같은 집합이면 모순 상태여도 `true`를 반환한다. | `O(α(n))` amortized |
| `size(int x)` | `x`가 속한 집합의 원소 수를 반환한다. | `O(α(n))` amortized |
| `count()` | 현재 집합 수를 반환한다. | `O(1)` |
| `root(int x)` | `x`가 현재 집합의 대표면 `true`를 반환한다. | `O(1)` |
| `it_root(const F& f)` | 대표 번호의 오름차순으로 `f(int r)`을 호출한다. | `O(n)` + 콜백 비용 |
| `it_group(int x, const F& f)` | 모순 여부와 관계없이 `x`가 속한 집합의 원소를 오름차순으로 방문하며 `f(int v)`를 호출한다. 집합 합치기와 초기화는 순회가 끝난 뒤에 한다. | `O(n)` + 콜백 비용 |
| `groups()` | 집합을 대표 번호 순으로 반환한다. 각 집합의 원소도 오름차순이다. | `O(n)` |

### Result API

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `disconnected()` | 두 원소가 서로 다른 집합이면 `true`를 반환한다. | `O(1)` |
| `inconsistent()` | 두 원소가 같은 집합에 있고 그 집합에 모순이 있으면 `true`를 반환한다. | `O(1)` |
| `get_value()` | 두 상태 확인 함수가 모두 `false`일 때 계산한 차이를 `T`로 반환한다. 그 외에는 `0`을 반환한다. | `O(1)` |

### 사용 예시

```cpp
_wuf uf(4);
uf.merge(1, 2, 5);  // val[2] - val[1] = 5
uf.merge(2, 3, -2); // val[3] - val[2] = -2

auto res = uf.diff(1, 3);
assert(!res.disconnected() && !res.inconsistent());
assert(res.get_value() == 3);
assert(uf.diff(3, 1).get_value() == -3); // 순서를 뒤집으면 부호도 바뀐다.
assert(uf.diff(1, 4).disconnected());

bool joined = uf.merge(1, 3, 4); // 이미 계산된 차이 3과 충돌
assert(!joined && uf.inconsistent(2));
assert(uf.diff(2, 3).inconsistent());

vector<int> members;
uf.it_group(2, [&](int v){ members.push_back(v); });
assert((members == vector<int>{1, 2, 3})); // 모순이 있어도 순회할 수 있다.

uf.merge(3, 4, 1); // 4번이 모순 상태인 집합에 합쳐진다.
assert(uf.same(1, 4) && uf.inconsistent(4));
```

```cpp
using F = _frac<>;
_wuf<F> w(3);
w.merge(1, 2, F(1, 2));
w.merge(2, 3, F(1, 3));
assert(w.diff(1, 3).get_value() == F(5, 6));
```

<a name="ufset"></a>

## UF Set

`_ufset`은 정수 범위를 연속된 구간들로 관리한다. 처음에는 원소 하나가 구간 하나이며, `merge_prv()`와 `merge_nxt()`로 바로 이웃한 구간을 합친다. [소스](../DSU.cpp#L193) · [VS Code 스니펫 `>>ufset`](../snippets/ufset.code-snippets)

### UF Set API

`n`은 최대 원소 번호, `k`는 구간 수다. 원소 범위는 `[base, n]`이고, 그 밖의 경계값은 표에 명시된 호출에서 사용할 수 있다. 공간은 `O(n)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_ufset(int n = 0, bool base = 1)` | 각 원소를 한 칸짜리 구간으로 초기화한다. | `O(n + 1)` |
| `clear(int n, bool base = 1)` | 병합 기록을 지우고 새 범위로 초기화한다. | `O(n + 1)` |
| `find(int num)` | `num`이 속한 구간의 대표를 반환한다. `base - 1`과 `n + 1`은 그대로 반환한다. | `O(α(n))` amortized |
| `merge_prv(int x)` | `x`의 구간과 왼쪽 이웃을 합쳐 `true`를 반환한다. 왼쪽 이웃이 없으면 `false`다. | `O(α(n))` amortized |
| `merge_nxt(int x)` | `x`의 구간과 오른쪽 이웃을 합쳐 `true`를 반환한다. 오른쪽 이웃이 없으면 `false`다. | `O(α(n))` amortized |
| `left(int x)` | `x`의 구간에서 가장 작은 원소를 반환한다. `base - 1`과 `n + 1`은 그대로 반환한다. | `O(α(n))` amortized |
| `right(int x)` | `x`의 구간에서 가장 큰 원소를 반환한다. `base - 1`과 `n + 1`은 그대로 반환한다. | `O(α(n))` amortized |
| `prv(int x)` | 왼쪽 이웃 구간의 대표를 반환한다. `prv(n + 1)`은 마지막 구간의 대표를 반환한다. 이웃이 없거나 빈 상태면 `base - 1`이다. | `O(α(n))` amortized |
| `nxt(int x)` | 오른쪽 이웃 구간의 대표를 반환한다. `nxt(base - 1)`은 첫 구간의 대표를 반환한다. 이웃이 없거나 빈 상태면 `n + 1`이다. | `O(α(n))` amortized |
| `same(int a, int b)` | 두 원소가 같은 구간에 속하면 `true`를 반환한다. | `O(α(n))` amortized |
| `size(int x)` | `x`가 속한 구간의 원소 수를 반환한다. | `O(α(n))` amortized |
| `count()` | 현재 구간 수를 반환한다. | `O(1)` |
| `root(int x)` | `x`가 현재 구간의 대표면 `true`를 반환한다. | `O(1)` |
| `it_root(const F& f)` | 대표 번호의 오름차순으로 `f(int r)`을 호출한다. | `O(n)` + 콜백 비용 |
| `it_interval(const F& f)` | 왼쪽부터 각 구간 `[lo, hi]`에 대해 `f(int lo, int hi)`를 호출한다. 구간 합치기와 초기화는 순회가 끝난 뒤에 한다. | `O(k α(n))` amortized + 콜백 비용 |

### 사용 예시

```cpp
_ufset uf(5);
uf.merge_nxt(2); // [2, 3], 대표는 2
uf.merge_prv(5); // [4, 5], 대표는 5

assert(uf.left(3) == 2 && uf.right(3) == 3);
assert(uf.prv(5) == 2 && uf.nxt(3) == 5); // 이웃 구간의 대표를 조회
assert(!uf.merge_prv(1) && !uf.merge_nxt(5)); // 양 끝의 이웃은 없다.

uf.merge_prv(5); // 두 구간을 [2, 5]로 합친다.
assert(uf.same(2, 5) && uf.size(2) == 4);

vector<pair<int, int>> intervals;
uf.it_interval([&](int lo, int hi){
    intervals.emplace_back(lo, hi);
}); // {{1, 1}, {2, 5}}
```
