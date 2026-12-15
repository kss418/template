# Others.cpp

## Binary Search

`_bs`의 정적 함수는 양 끝을 포함한 정수 구간 `[l, r]`에서 단조 조건 `f`를 만족하는 경계를 구한다. `l > r`이면 두 함수 모두 `l`을 반환한다. [소스](../Others.cpp#L14) · [VS Code 스니펫 `>>bs`](../snippets/bs.code-snippets)

### Binary Search API

`N`은 구간에 있는 정수의 개수다. 시간은 `f`의 호출 횟수 기준이다. 구간이 비어 있지 않으면 각 함수의 끝점 조건을 만족해야 한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `max_right(ll l, ll r, const F& f)` | `f`가 참인 뒤 거짓이 되는 구간에서 참인 가장 큰 정수를 반환한다. `f(l)`은 참이어야 한다. | `O(log N)` |
| `min_left(ll l, ll r, const F& f)` | `f`가 거짓인 뒤 참이 되는 구간에서 참인 가장 작은 정수를 반환한다. `f(r)`은 참이어야 한다. | `O(log N)` |

### 사용 예시

```cpp
constexpr auto fits = [](ll v){ return v * v <= 50; };
constexpr auto reaches = [](ll v){ return v * v >= 50; };
static_assert(_bs::max_right(0, 50, fits) == 7); // 7² <= 50
static_assert(_bs::min_left(0, 50, reaches) == 8); // 8² >= 50
```

## Real Binary Search

`_fbs`의 정적 함수는 단조 조건의 경계를 `ld`(`long double`)로 근사한다. `l <= r`인 유한 구간과 `iter >= 0`을 넘긴다. [소스](../Others.cpp#L36) · [VS Code 스니펫 `>>fbs`](../snippets/fbs.code-snippets)

### Real Binary Search API

두 함수는 `iter`번 조건을 평가하고 마지막 왼쪽 경계를 반환한다. `iter = 0`이면 `l`을 반환한다. 근사의 정밀도는 초기 구간 폭, 반복 횟수, 부동소수점 정밀도에 따라 달라진다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `max_right(ld l, ld r, const F& f, int iter = 80)` | 참에서 거짓으로 바뀌는 경계를 왼쪽에서 근사한다. `f(l)`은 참이어야 하며 반환값도 조건을 만족한다. | `O(iter)` |
| `min_left(ld l, ld r, const F& f, int iter = 80)` | 거짓에서 참으로 바뀌는 경계를 왼쪽에서 근사한다. `f(r)`은 참이어야 한다. `f(l)`이 처음에 거짓이면 반환값에서도 거짓이다. | `O(iter)` |

### 사용 예시

```cpp
ld root = _fbs::max_right(0, 2, [](ld v){ return v * v <= 2; });
assert(fabsl(root - sqrtl(2)) < 1e-12L);

constexpr auto reaches = [](ld v){ return v >= 0.5L; };
constexpr ld lo = _fbs::min_left(0, 1, reaches, 3);
static_assert(lo == 0.375L && !reaches(lo)); // 0.5에 못 미치는 왼쪽 경계
```

## Ternary Search

`_ts`의 정적 함수는 양 끝을 포함한 정수 구간 `[l, r]`에서 단봉 함수의 최댓값이나 최솟값을 구한다. `l <= r`이어야 하고 `f(ll)`은 `ll` 값을 반환한다. [소스](../Others.cpp#L61) · [VS Code 스니펫 `>>ts`](../snippets/ts.code-snippets)

### Ternary Search API

최댓값 탐색은 최적 구간까지 엄격히 증가하고 이후 엄격히 감소하는 함수를 사용한다. 최솟값 탐색은 증가와 감소를 바꿔 적용한다. 최적값이 같은 연속 구간이나 최적값이 끝점에 있는 경우를 포함한다. `N`은 구간의 정수 개수이며 시간은 `f` 호출 횟수 기준이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `max(ll l, ll r, const F& f)` | 구간의 최댓값을 반환한다. | `O(log N)` |
| `argmax(ll l, ll r, const F& f)` | 최댓값을 갖는 가장 작은 정수 위치를 반환한다. | `O(log N)` |
| `min(ll l, ll r, const F& f)` | 구간의 최솟값을 반환한다. | `O(log N)` |
| `argmin(ll l, ll r, const F& f)` | 최솟값을 갖는 가장 작은 정수 위치를 반환한다. | `O(log N)` |

### 사용 예시

```cpp
auto loss = [](ll v){ return (v - 8) * (v - 8) + 3; };
assert(_ts::min(-20, 20, loss) == 3); // v = 8에서의 함수값
assert(_ts::argmin(-20, 20, loss) == 8);

auto score = [](ll v){ return 10 - (v - 2) * (v - 2); };
assert(_ts::max(-20, 20, score) == 10);
assert(_ts::argmax(-20, 20, score) == 2);
```

## Real Ternary Search

`_fts`의 정적 함수는 연속인 단봉 함수에서 최댓값이나 최솟값을 `ld`로 근사한다. `l <= r`인 유한 구간과 `iter >= 0`을 넘긴다. [소스](../Others.cpp#L94) · [VS Code 스니펫 `>>fts`](../snippets/fts.code-snippets)

### Real Ternary Search API

함수는 최적 구간의 양쪽에서 엄격히 단조여야 한다. `iter`번 구간을 줄인 뒤 남은 구간의 양 끝에서 함수값을 평가한다. 근사의 최적점 근처에서 함수값이 같게 반올림되면 위치 오차가 함수값 오차보다 클 수 있다. 시간은 `f` 호출 횟수 기준이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `max(ld l, ld r, const F& f, int iter = 120)` | 최적 구간까지 증가하고 이후 감소하는 함수에서 최댓값을 근사한다. 마지막 양 끝의 함수값 중 큰 값을 반환한다. | `O(iter)` |
| `argmax(ld l, ld r, const F& f, int iter = 120)` | 최댓값을 근사한 끝점의 위치를 반환한다. 두 끝점의 함수값이 같으면 왼쪽을 선택한다. | `O(iter)` |
| `min(ld l, ld r, const F& f, int iter = 120)` | 최적 구간까지 감소하고 이후 증가하는 함수에서 최솟값을 근사한다. 마지막 양 끝의 함수값 중 작은 값을 반환한다. | `O(iter)` |
| `argmin(ld l, ld r, const F& f, int iter = 120)` | 최솟값을 근사한 끝점의 위치를 반환한다. 두 끝점의 함수값이 같으면 왼쪽을 선택한다. | `O(iter)` |

### 사용 예시

```cpp
auto loss = [](ld v){ return 2.L + fabsl(v - 1.25L); };
assert(fabsl(_fts::min(-5, 5, loss) - 2.L) < 1e-12L);
assert(fabsl(_fts::argmin(-5, 5, loss) - 1.25L) < 1e-12L);

auto score = [](ld v){ return 4.L - (v + 0.75L) * (v + 0.75L); };
assert(fabsl(_fts::max(-5, 5, score) - 4.L) < 1e-12L);
assert(fabsl(_fts::argmax(-5, 5, score) + 0.75L) < 1e-7L);
```

## Longest Common Subsequence

`_lcs`는 두 문자열에서 문자 순서를 유지하며 고를 수 있는 가장 긴 공통 부분 수열을 구한다. [소스](../Others.cpp#L131) · [VS Code 스니펫 `>>lcs`](../snippets/lcs.code-snippets)

### Longest Common Subsequence API

`n`과 `m`은 각 문자열의 길이다. 공간은 `O((n + 1)(m + 1))`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_lcs()` | 두 빈 문자열로 초기화한다. | `O(1)` |
| `_lcs(const string& a, const string& b)` | `build(a, b)`로 두 문자열을 전처리한다. | `O(nm + n + m)` |
| `build(const string& a, const string& b)` | 두 입력과 DP 테이블을 교체한다. | `O(nm + n + m)` |
| `ret()` | 최장 공통 부분 수열의 길이를 `int`로 반환한다. | `O(1)` |
| `track()` | 최장 공통 부분 수열 하나를 문자열로 반환한다. | `O(n + m)` |

### 사용 예시

```cpp
_lcs lcs("abcde", "ace");
assert(lcs.ret() == 3 && lcs.track() == "ace"); // 중간 문자를 건너뛸 수 있다

lcs.build("abc", "");
assert(lcs.ret() == 0 && lcs.track().empty());
```

## Mo's Algorithm

`_mos`는 정적 배열의 구간 쿼리를 모아서 처리한다. 쿼리 사이에서 현재 구간의 왼쪽과 오른쪽 끝을 이동하며 집계값을 갱신한다. [소스](../Others.cpp#L196) · [VS Code 스니펫 `>>mos`](../snippets/mos.code-snippets)

### Mo's Algorithm API

`n`은 최대 인덱스다. 쿼리는 양 끝을 포함하며 `base <= l <= r <= n`이어야 한다. `b`는 양의 블록 크기며 `0`을 넘기면 `floor(sqrt(n + 1))`을 사용한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_mos(int n = 0, int b = 0, bool base = 1)` | 각 칸을 `policy::leaf()` 값으로 초기화한다. | `O(n)` |
| `clear(int n, int b = 0, bool base = 1)` | 배열을 초기화하고 등록된 쿼리와 결과를 지운다. | `O(n + q)` |
| `set(int idx, const node& v)` | 배열의 `idx` 값을 바꾼다. 범위를 벗어난 인덱스는 건너뛴다. | `O(1)` |
| `add(int l, int r)` | 구간 쿼리를 등록한다. | `O(1)` amortized |
| `build()` | 현재 배열과 등록된 쿼리로 결과를 다시 계산한다. 마지막 구간의 원소를 제거한 뒤 종료한다. | 아래 참고 |
| `get_result()` | 등록 순서대로 저장한 결과 벡터의 `const` 참조를 반환한다. | `O(1)` |

`q`는 쿼리 수, `B`는 실제 블록 크기, `N = n + 1`이다. 정책 연산이 `O(1)`이면 `build()`는 `O(q log q + qB + N·ceil(N/B))`, 공간은 `O(N + q)`이다.

### 정책

빈도 배열처럼 정책이 `cur` 밖에 상태를 저장하면 최초 호출 전에 빈 구간 상태로 초기화한다.

| 항목 | 동작 |
| --- | --- |
| `node`, `ret` | 각각 배열 원소와 집계값의 타입이다. |
| `leaf()`, `id()` | 각각 배열의 초기 원소와 빈 구간의 집계값을 반환한다. |
| `push_front(int idx, const node& v, ret& cur)` | 왼쪽에 `v`를 추가하고 `cur`를 갱신한다. |
| `push_back(int idx, const node& v, ret& cur)` | 오른쪽에 `v`를 추가하고 `cur`를 갱신한다. |
| `pop_front(int idx, const node& v, ret& cur)` | 왼쪽의 `v`를 제거하고 `cur`를 갱신한다. |
| `pop_back(int idx, const node& v, ret& cur)` | 오른쪽의 `v`를 제거하고 `cur`를 갱신한다. |

### 사용 예시

```cpp
class range_sum_mo{
public:
    using node = ll;
    using ret = ll;
    static node leaf(){ return 0; }
    static ret id(){ return 0; }
    static void push_front(int, const node& v, ret& cur){ cur += v; }
    static void push_back(int, const node& v, ret& cur){ cur += v; }
    static void pop_front(int, const node& v, ret& cur){ cur -= v; }
    static void pop_back(int, const node& v, ret& cur){ cur -= v; }
};

_mos<range_sum_mo> mo(3);
mo.set(1, 2); mo.set(2, 4); mo.set(3, 8);
mo.add(2, 3); mo.add(1, 2);
mo.build();
assert((mo.get_result() == vector<ll>{12, 6})); // 등록 순서대로 조회
```

## Convex Hull Trick

`_cht`는 `y = ax + b` 직선을 추가하고 주어진 `x`에서 함숫값이 가장 작거나 큰 직선을 구한다. [소스](../Others.cpp#L256) · [VS Code 스니펫 `>>cht`](../snippets/cht.code-snippets)

### Convex Hull Trick API

`H`는 현재 보관된 직선 수다. 직선을 비교할 때 사용하는 교차곱은 `i128` 범위에 들어야 하며, `line::f()`의 결과는 `ll` 범위에 들어야 한다.

`query_monotone()`과 `value_monotone()`을 섞어 호출할 때도 `x`는 함께 비감소 순서여야 한다. `clear()` 후에는 새 순서로 조회할 수 있다. 빈 상태에서 조회하면 최소 모드는 `line(0, INF)`, 최대 모드는 `line(0, MINF)`를 선택한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_cht(bool is_min = 1)` | 최소 모드로 생성한다. `is_min = 0`이면 최대 모드다. | `O(1)` |
| `clear(bool is_min = 1)` | 직선을 모두 지우고 모드와 조회 위치를 초기화한다. | `O(H)` |
| `add(line cur)` | 직선을 등록한다. 기울기는 최소 모드에서 비증가, 최대 모드에서 비감소 순서여야 한다. 기울기가 같으면 현재 모드에 유리한 절편을 남긴다. | `O(1)` amortized |
| `query(ll x) const` | 임의의 `x`에서 최적 직선을 반환한다. | `O(log H)` |
| `query_monotone(ll x)` | 비감소 순서로 `x`를 받아 최적 직선을 반환한다. | `O(1)` amortized |
| `value(ll x) const` | 임의의 `x`에서 최적 함숫값을 `ll`로 반환한다. | `O(log H)` |
| `value_monotone(ll x)` | 비감소 순서로 `x`를 받아 최적 함숫값을 `ll`로 반환한다. | `O(1)` amortized |
| `line(ll a, ll b)` | 기울기 `a`와 절편 `b`인 직선을 생성한다. | `O(1)` |
| `line::f(ll x)` | `a * x + b`를 계산한다. | `O(1)` |

### 사용 예시

```cpp
_cht cht;
cht.add({2, 0});
cht.add({1, 3});
assert(cht.query_monotone(1).f(1) == 2); // 2x 선택
assert(cht.value_monotone(5) == 8); // x + 3의 함숫값
assert(cht.value(-2) == -4); // 임의의 x에서 함숫값 조회
```

## Parallel Binary Search

`_pbs`는 여러 쿼리의 경계를 함께 이분 탐색한다. 매 라운드에 상태를 초기화한 뒤 시각을 `lo`부터 증가시키며, 중간값이 같은 쿼리에 그 시각의 상태를 공유한다. [소스](../Others.cpp#L332) · [VS Code 스니펫 `>>pbs`](../snippets/pbs.code-snippets)

### Parallel Binary Search API

탐색 범위는 양 끝을 포함한 `[lo, hi]`다. `lo > hi`이면 빈 범위로 처리한다. 비어 있지 않은 구간의 폭 `W = hi - lo + 1`과 선택한 모드의 결과 초깃값은 `ll` 범위에 들어야 한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_pbs(ll lo = 0, ll hi = -1)` | 탐색 범위를 설정한다. | `O(1)` |
| `clear(ll lo = 0, ll hi = -1)` | 탐색 범위를 교체하고 쿼리와 결과를 지운다. | `O(q)` |
| `add(query a)` | 쿼리를 등록하고 0부터 시작하는 등록 ID를 반환한다. | `O(1)` amortized |
| `build(bool first = 1)` | `first = 1`은 거짓에서 참으로 바뀌는 쿼리의 첫 참 시각을 찾고, 없으면 `hi + 1`을 저장한다. `first = 0`은 참에서 거짓으로 바뀌는 쿼리의 마지막 참 시각을 찾고, 없으면 `lo - 1`을 저장한다. | 아래 참고 |
| `get_result()` | 쿼리 ID 순서로 정리된 결과 벡터의 `const` 참조를 반환한다. | `O(1)` |

쿼리가 `q`개일 때 정책 연산이 `O(1)`이면 탐색 시간은 `O((W + q) log W)`, 공간은 `O(W + q)`이다. 폭이 0 또는 1이면 `O(q)`가 든다.

### 정책

| 항목 | 동작 |
| --- | --- |
| `query` | 각 쿼리의 판정에 필요한 값을 저장한다. |
| `reset()` | 한 라운드의 시작 상태를 복원한다. |
| `apply(ll t)` | 시각 `t`의 변화를 반영한다. 각 라운드에서 `lo`부터 `hi`까지 순서대로 호출된다. |
| `check(const query& q)` | 현재 상태에서 쿼리 조건이 참인지 반환한다. `apply(t)`가 끝난 상태를 조회한다. |

### 사용 예시

```cpp
class prefix_sum_pbs{
    static ll& sum(){ static ll value = 0; return value; }
public:
    using query = ll;
    static void reset(){ sum() = 0; }
    static void apply(ll t){ sum() += t; }
    static bool check(const query& target){ return sum() >= target; }
};

_pbs<prefix_sum_pbs> pbs(1, 4);
int a = pbs.add(6), b = pbs.add(11);
pbs.build();
assert(pbs.get_result()[a] == 3); // 1 + 2 + 3에서 처음 도달
assert(pbs.get_result()[b] == 5); // 미도달이면 hi + 1
```

## Matrix

`_matrix<T = ll>`은 0번부터 시작하는 `n × m` 행렬이다. 기본 연산은 `>>matrix`만으로 사용할 수 있다. 랭크, 행렬식, 역행렬은 [Gauss-Jordan Elimination](#gauss-jordan-elimination)에서 구한다. [소스](../Others.cpp#L383) · [VS Code 스니펫 `>>matrix`](../snippets/matrix.code-snippets)

### Matrix API

| 함수 | 동작 | 산술 연산 수 |
| --- | --- | --- |
| `_matrix(int n = 0, int m = 0)`, `clear(int n, int m)` | 모든 원소를 0으로 초기화한다. | `O(nm)` |
| `rows()`, `cols()` | 행 수와 열 수를 각각 반환한다. | `O(1)` |
| `at(int i, int j)` | 원소의 참조를 반환한다. | `O(1)` |
| `set(int i, int j, const T& v)`, `add(int i, int j, const T& v)` | 원소를 `v`로 바꾸거나 `v`를 더한다. | `O(1)` |
| `id(int n)` | `n`차 단위행렬을 반환한다. | `O(n²)` |
| `+`, `-`, `+=`, `-=`, `==` | 같은 크기의 행렬을 더하거나 빼거나 비교한다. | `O(nm)` |
| `*`, `*=` | 오른쪽의 `m × k` 행렬을 곱한다. | `O(nmk)` |
| `pow(u64 k)` | 정사각 행렬의 `k`제곱을 반환한다. 0제곱은 단위행렬이다. | `O(n³ log k)` |
| `transpose()` | 전치행렬을 반환한다. | `O(nm)` |

### 사용 예시

```cpp
_matrix<> a(2, 2);
a.set(0, 0, 1); a.set(0, 1, 1);
a.set(1, 0, 1);
assert(a.pow(10).at(0, 1) == 55); // 피보나치 수
```

## Gauss-Jordan Elimination

`_gauss<T>`는 행렬을 소거하거나 연립일차방정식의 해를 구한다. 기본값 `i128`은 분수로 계산한다. 스니펫은 `>>frac`, `>>matrix`, `>>gauss` 순서로 넣는다. [소스](../Others.cpp#L459) · [분수 연산](Number_Theory.md#frac) · [VS Code 스니펫 `>>gauss`](../snippets/gauss.code-snippets)

소거에는 [`F = _frac_t<T>`](Number_Theory.md#frac)를 쓴다. 부호 있는 정수는 분수로 바꾸고, 분수·실수·`_mint<소수>`는 그대로 계산한다. 분수의 중간값까지 기반 정수 범위에 들어야 한다. 실수는 열에서 절댓값이 가장 큰 피벗을 고르고 절댓값이 `eps` 이하면 0으로 본다.

### 행렬 소거 API

`_matrix<T>`와 같은 `T`를 지정해 정적 함수로 호출한다. `_matrix<>`의 기본값은 `ll`이므로 `_gauss<ll>`을 쓴다. 원본 행렬은 유지된다.

| 함수 | 동작 | 산술 연산 수 |
| --- | --- | --- |
| `rank(const _matrix<T>& mat, ld eps = 1e-12L)` | 랭크를 `int`로 반환한다. | `O(nm · min(n, m))` |
| `det(const _matrix<T>& mat, ld eps = 1e-12L)` | 정사각 행렬의 행렬식을 `T`로 반환한다. | `O(n³)` |
| `inverse(const _matrix<T>& mat, ld eps = 1e-12L)` | 정사각 행렬의 역행렬을 `optional<_matrix<F>>`로 반환한다. 역행렬이 없으면 `nullopt`다. | `O(n³)` |

### 사용 예시

```cpp
_matrix<> a(2, 2);
a.set(0, 0, 2); a.set(0, 1, 1);
a.set(1, 1, 3);
assert(_gauss<ll>::det(a) == 6 && _gauss<ll>::rank(a) == 2);

auto inv = _gauss<ll>::inverse(a); // 정수 행렬의 역행렬은 분수로 받는다.
assert(inv && inv->at(0, 1) == _frac<ll>(-1, 6));
```

### 연립방정식 API

`n`은 방정식 수, `m`은 미지수 수다. 행과 열은 0부터 센다. 확대행렬의 각 행에는 계수 `m`개와 맨 끝에 우변 하나가 들어간다.

| 함수 | 동작 |
| --- | --- |
| `_gauss(n, m)`, `clear(n, m)` | 크기를 설정하고 계수와 우변을 0으로 초기화한다. |
| `clear()` | 행 수와 변수 수를 유지하고 계수와 우변을 0으로 초기화한다. |
| `rows()`, `cols()` | 방정식 수와 우변을 제외한 변수 수를 각각 반환한다. |
| `get_row(int cy)` | 확대행렬의 한 행을 `const vector<F>&`로 반환한다. |
| `set_row(int cy, span<const F> v)` | 계수와 우변을 포함한 길이 `m + 1`의 행을 복사한다. |
| `make(span<const span<const F>> v)` | 확대행렬을 복사한다. 모든 행은 같은 길이이며 우변 열을 포함해야 한다. 빈 입력은 방정식과 미지수를 모두 0개로 설정한다. |
| `set_a(cy, cx, v)`, `set_b(cy, v)` | 계수 또는 우변을 바꾼다. |
| `build(bool with_basis = 0, ld eps = 1e-12L)` | 입력을 보존하고 `O(nm · min(n, m))`회의 산술 연산으로 소거한다. `true`이면 영공간 기저를 만드는 데 시간과 공간이 각각 `O(m · free_count())` 추가된다. |
| `ret()` | 마지막 계산 결과를 `const result&`로 반환한다. 입력을 바꾼 뒤에는 다시 `build()`를 호출한다. |

실수에서는 소거 후 계수가 모두 0인 행의 우변도 절댓값이 `eps` 이하면 0으로 본다.

### Result API

모든 조회는 `O(1)`이다.

| 함수 | 동작 |
| --- | --- |
| `inconsistent()` | 해가 없으면 `true`다. |
| `unique()` | 해가 정확히 하나면 `true`다. |
| `multiple()` | 해가 여러 개면 `true`다. |
| `rank()` | 해의 유무와 관계없이 계수 행렬 `A`의 랭크를 `int`로 반환한다. |
| `free_count()` | 자유 변수의 개수 `m - rank()`를 `int`로 반환한다. |
| `get_value()` | 자유 변수를 모두 0으로 둔 해를 `const vector<F>&`로 반환한다. 해가 없으면 모든 성분이 0이다. |
| `get_basis()` | `build(true)`이면 `A v = 0`의 기저를 자유 변수의 열 번호 순으로 반환한다. 원래 방정식에 해가 없어도 구할 수 있다. 반환형은 `const vector<vector<F>>&`이며 기본 `build()`에서는 비어 있다. |

### 사용 예시

```cpp
_gauss<> g(2, 2);
g.set_a(0, 0, 2); g.set_a(0, 1, 1); g.set_b(0, 5);
g.set_a(1, 0, 1); g.set_a(1, 1, -1); g.set_b(1, 1);
g.build();

const auto& r = g.ret();
assert(r.unique());
assert(r.get_value()[0] == 2 && r.get_value()[1] == 1);

g.clear(1, 2);
g.set_a(0, 0, 1); g.set_a(0, 1, 2); g.set_b(0, 5); // x + 2y = 5
g.build(true);
const auto& ans = g.ret();
assert(ans.multiple() && ans.rank() == 1 && ans.free_count() == 1);
const auto& v = ans.get_basis()[0];
assert(v[0] == -2 && v[1] == 1); // 모든 해는 (5, 0) + t * (-2, 1)
```

```cpp
_gauss<_mint<7>> g(1, 1); // >>mint 필요
g.set_a(0, 0, 2); g.set_b(0, 1);
g.build();
assert(g.ret().get_value()[0] == 4); // 2 × 4 ≡ 1 (mod 7)
```

## GF2

`_gf2<m>`은 원소가 0 또는 1인 GF(2)에서 연립방정식 `A v = b`를 가우스-조르당 소거법으로 푼다. 변수 개수 `m`은 컴파일 시 정하고, 방정식 개수 `n`은 생성자, `clear(n)` 또는 `make(v)`로 정한다. 행과 변수의 인덱스는 0부터 시작한다. [소스](../Others.cpp#L606) · [VS Code 스니펫 `>>gf2`](../snippets/gf2.code-snippets)

### GF2 API

확대 행렬의 각 행은 `bitset<m + 1>`이다. 비트 `0`부터 `m - 1`까지는 각 변수의 계수이고 비트 `m`은 우변이다. `n`은 음이 아닌 정수이고 `m = 0`과 `n = 0`도 허용한다. `build()`는 보존된 입력으로 매번 결과를 다시 계산한다. 처음 결과를 읽을 때와 입력을 바꾼 뒤에는 `ret()`보다 먼저 `build()`를 호출한다.

시간 복잡도에서 `w`는 비트셋의 워드 크기, `B = ceil((m + 1) / w)`는 한 행의 워드 수, `r = rank(A)`, `f = m - r`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_gf2(int n = 0)` | 0으로 채운 방정식 `n`개를 만든다. | `O(nB)` |
| `make(span<const bitset<m + 1>> v)` | 확대행렬을 복사하고 행 수를 `v.size()`로 바꾼다. 빈 입력에서도 변수 수는 `m`이다. | `O(nB)` |
| `cols()` | 우변을 제외한 변수 수 `m`을 반환한다. | `O(1)` |
| `rows()` | 방정식 개수 `n`을 `int`로 반환한다. | `O(1)` |
| `get_row(int cy)` | 입력 행 `cy`를 const 참조로 반환한다. | `O(1)` |
| `set_row(int cy, const bitset<m + 1>& v)` | 행 `cy`의 계수와 우변을 한꺼번에 바꾼다. | `O(B)` |
| `set_a(int cy, int cx, bool v)` | 행 `cy`의 변수 `cx` 계수를 바꾼다. | `O(1)` |
| `set_b(int cy, bool v)` | 행 `cy`의 우변을 바꾼다. | `O(1)` |
| `clear()` | 행 수를 유지하고 모든 행을 0으로 채운다. | `O(nB)` |
| `clear(int n)` | 입력을 0으로 채운 `n`개 행으로 교체한다. | `O(nB)` |
| `build(bool with_basis = 0)` | 입력의 복사본을 소거해 결과를 저장한다. `true`이면 영공간 기저도 저장한다. | 기본 `O(n + m + n(m + rB))`, 기저 생성에 `O(mf)` 추가 |
| `ret()` | 마지막으로 계산한 결과를 `const result&`로 반환한다. | `O(1)` |

### Result API

| 함수 | 동작 |
| --- | --- |
| `inconsistent()` | 해가 없으면 `true`다. |
| `unique()` | 해가 정확히 하나면 `true`다. |
| `multiple()` | 해가 여러 개면 `true`다. |
| `rank()` | 해의 유무와 관계없이 계수 행렬 `A`의 랭크를 `int`로 반환한다. |
| `free_count()` | 자유 변수의 개수 `m - rank()`를 `int`로 반환한다. |
| `get_value()` | 해가 있으면 모든 자유 변수를 0으로 놓은 해를 얻는다. 해가 없으면 모든 비트가 0이다. 비트 `i`는 변수 `i`에 대응한다. |
| `get_basis()` | `build(true)`로 만든 `ker(A)`의 기저를 얻는다. 자유 변수의 열 번호가 작은 순서이며, 벡터마다 해당 자유 변수만 1이고 나머지 자유 변수는 0이다. 기본 `build()`의 기저는 빈 벡터다. |

조회 함수는 모두 `O(1)`이다. `get_value()`와 `get_basis()`는 const 참조를 반환한다. 기저는 우변과 무관하므로 해가 없는 경우에도 `build(true)`로 얻을 수 있다. 해가 있으면 `get_value()`에 기저의 임의 부분집합을 XOR해서 모든 해를 만들 수 있다. 기저를 저장하는 데 `O(f · ceil(m / w))`워드가 든다.

### 사용 예시

```cpp
_gf2<3> system;
vector<bitset<4>> rows = {0b1111, 0}; // v[0] XOR v[1] XOR v[2] = 1
system.make(rows);
system.build(true);

const auto& answer = system.ret();
assert(answer.multiple() && answer.rank() == 1 && answer.free_count() == 2);
assert(answer.get_value() == bitset<3>(0b001));
assert((answer.get_basis() == vector<bitset<3>>{0b011, 0b101}));
assert((answer.get_value() ^ answer.get_basis()[0]) == bitset<3>(0b010));

system.set_row(1, bitset<4>(0b0111)); // 같은 좌변이 0이라는 조건 추가
system.build(true);
assert(system.ret().inconsistent() && system.ret().get_basis().size() == 2);
```
