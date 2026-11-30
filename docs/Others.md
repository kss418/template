# Others.cpp

## Binary Search

`_bs`는 단조 조건 `f`를 만족하는 정수 구간의 경계를 구한다. 두 함수 모두 양 끝을 포함한 `[l, r]`에서 탐색하며 `l <= r`이어야 한다. [소스](../Others.cpp#L14) · [VS Code 스니펫 `>>bs`](../snippets/bs.code-snippets)

### Binary Search API

`N`은 구간에 있는 정수의 개수다. 시간은 `f`의 호출 횟수 기준이다. 끝점 조건은 호출자가 보장한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `max_right(ll l, ll r, const F& f)` | `f`가 참인 뒤 거짓이 되는 구간에서 참인 가장 큰 정수를 반환한다. `f(l)`은 참이어야 한다. | `O(1 + log N)` |
| `min_left(ll l, ll r, const F& f)` | `f`가 거짓인 뒤 참이 되는 구간에서 참인 가장 작은 정수를 반환한다. `f(r)`은 참이어야 한다. | `O(1 + log N)` |

### 사용 예시

```cpp
constexpr auto fits = [](ll v){ return v * v <= 50; };
constexpr auto reaches = [](ll v){ return v * v >= 50; };
static_assert(_bs::max_right(0, 50, fits) == 7); // 7² <= 50
static_assert(_bs::min_left(0, 50, reaches) == 8); // 8² >= 50
```

## Real Binary Search

`_fbs`는 단조 조건의 경계를 `ld`(`long double`)로 근사한다. `l <= r`인 유한 구간과 `iter >= 0`을 넘긴다. 반복마다 두 경계의 합이 `ld` 범위에 들어야 한다. [소스](../Others.cpp#L39) · [VS Code 스니펫 `>>fbs`](../snippets/fbs.code-snippets)

### Real Binary Search API

두 함수는 `iter`번 조건을 평가하고 마지막 왼쪽 경계를 반환한다. `iter = 0`이면 `l`을 반환한다. 근사의 정밀도는 초기 구간 폭, 반복 횟수, 부동소수점 정밀도에 따라 달라진다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `max_right(ld l, ld r, const F& f, int iter = 80)` | 참에서 거짓으로 바뀌는 경계를 왼쪽에서 근사한다. `f(l)`은 참이어야 하며 반환값도 조건을 만족한다. | `O(1 + iter)` |
| `min_left(ld l, ld r, const F& f, int iter = 80)` | 거짓에서 참으로 바뀌는 경계를 왼쪽에서 근사한다. `f(r)`은 참이어야 한다. `f(l)`이 처음에 거짓이면 반환값에서도 거짓이다. | `O(1 + iter)` |

### 사용 예시

```cpp
ld root = _fbs::max_right(0, 2, [](ld v){ return v * v <= 2; });
assert(fabsl(root - sqrtl(2)) < 1e-12L);

constexpr auto reaches = [](ld v){ return v >= 0.5L; };
constexpr ld lo = _fbs::min_left(0, 1, reaches, 3);
static_assert(lo == 0.375L && !reaches(lo)); // 0.5에 못 미치는 왼쪽 경계
```

## Ternary Search

`_ts`는 양 끝을 포함한 정수 구간 `[l, r]`에서 단봉 함수의 최댓값이나 최솟값을 구한다. `l <= r`이어야 하고 `f(ll)`은 `ll` 값을 반환한다. [소스](../Others.cpp#L65) · [VS Code 스니펫 `>>ts`](../snippets/ts.code-snippets)

### Ternary Search API

최댓값 탐색은 최적 구간까지 엄격히 증가하고 이후 엄격히 감소하는 함수를 사용한다. 최솟값 탐색은 증가와 감소를 바꿔 적용한다. 최적값이 같은 연속 구간이나 최적값이 끝점에 있는 경우를 포함한다. `N`은 구간의 정수 개수이며 시간은 `f` 호출 횟수 기준이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `max(ll l, ll r, const F& f)` | 구간의 최댓값을 반환한다. 최댓값은 초기값 `MINF` 이상이어야 한다. | `O(1 + log N)` |
| `min(ll l, ll r, const F& f)` | 구간의 최솟값을 반환한다. 최솟값은 초기값 `INF` 이하여야 한다. | `O(1 + log N)` |

### 사용 예시

```cpp
auto loss = [](ll v){ return (v - 8) * (v - 8) + 3; };
assert(_ts::min(-20, 20, loss) == 3); // v = 8에서의 함수값

auto score = [](ll v){ return 10 - (v - 2) * (v - 2); };
assert(_ts::max(-20, 20, score) == 10);
```

## Real Ternary Search

`_fts`는 연속인 단봉 함수에서 최댓값이나 최솟값을 `ld`로 근사한다. `l <= r`인 유한 구간과 `iter >= 0`을 넘긴다. [소스](../Others.cpp#L94) · [VS Code 스니펫 `>>fts`](../snippets/fts.code-snippets)

### Real Ternary Search API

함수는 최적 구간의 양쪽에서 엄격히 단조여야 한다. `iter`번 구간을 줄인 뒤 남은 구간의 양 끝에서 함수값을 평가한다. 근사의 정밀도는 구간 폭, 반복 횟수, `f`의 형태와 부동소수점 정밀도에 따라 달라진다. 시간은 `f` 호출 횟수 기준이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `max(ld l, ld r, const F& f, int iter = 120)` | 최적 구간까지 증가하고 이후 감소하는 함수에서 최댓값을 근사한다. 마지막 양 끝의 함수값 중 큰 값을 반환한다. | `O(1 + iter)` |
| `min(ld l, ld r, const F& f, int iter = 120)` | 최적 구간까지 감소하고 이후 증가하는 함수에서 최솟값을 근사한다. 마지막 양 끝의 함수값 중 작은 값을 반환한다. | `O(1 + iter)` |

### 사용 예시

```cpp
auto loss = [](ld v){ return 2.L + fabsl(v - 1.25L); };
assert(fabsl(_fts::min(-5, 5, loss) - 2.L) < 1e-12L);

auto score = [](ld v){ return 4.L - (v + 0.75L) * (v + 0.75L); };
assert(fabsl(_fts::max(-5, 5, score) - 4.L) < 1e-12L);
```
