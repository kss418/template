# Number Theory

## Modint

`_mint<mod>`는 컴파일 타임에 정한 모듈러로 정수 연산을 한다. `mod`는 양의 `u64` 상수이며 합성수와 `1`도 허용한다. [소스](../Number_Theory.cpp#L14) · [VS Code 스니펫 `>>mint`](../snippets/mint.code-snippets)

### Modint API

원소는 `[0, mod)`의 나머지 `v`를 `u64`로 저장한다. 값을 바꿀 때는 정수 대입으로 정규화한다. 생성, 대입, 정수와의 연산에는 부호 있는 정수와 `u64` 전체 범위를 사용할 수 있다. 정규화는 `i128`에서 하므로 그 최댓값을 넘는 부호 없는 128비트 입력은 먼저 원래 자료형에서 나머지를 구해 넘긴다. 입출력 외의 계산은 `constexpr`에서 사용할 수 있다.

이항 연산은 같은 `_mint<mod>`끼리 하거나 한쪽에 정수를 넣는다. 정수는 같은 모듈러로 정규화한 뒤 계산한다. 역원과 나눗셈에는 정규화된 대상 값이 `0`이 아니고 `mod`와 서로소여야 한다. `mod = 1`에서는 모든 값이 `0`이다. 아래의 `L`은 입출력에서 처리하는 문자 수다.

| 함수·연산 | 동작 | 시간 |
| --- | --- | --- |
| `_mint(i128 x = 0)`, `a = x` | 정수 `x`를 정규화해 생성하거나 대입한다. 기본 생성값은 `0`이다. | `O(1)` |
| `get_mod()` | 컴파일 타임 모듈러를 `u64`로 반환하는 정적 함수다. | `O(1)` |
| `a.get_value()` | 저장된 나머지를 `u64`로 반환한다. | `O(1)` |
| `norm(i128 x)` | 정수 `x`의 정규화된 나머지를 `u64`로 반환하는 정적 함수다. | `O(1)` |
| `gcd(u64 a, u64 b)` | 확장 유클리드 알고리즘으로 `{g, x, y}`를 반환한다. `g = gcd(a, b)`는 `u64`이고 `a*x + b*y = g`를 만족하는 계수는 `i128`이다. | `O(log min(a, b))` |
| `a.inv()` | `a`의 모듈러 역원을 반환한다. | `O(log mod)` |
| `a.pow(u64 e)` | 이진 거듭제곱으로 `a`의 `e`제곱을 구한다. `e = 0`이면 `1 % mod`다. | `O(log e)` |
| `+a`, `-a`, `a + b`, `a - b`, `a * b` | 단항 부호 연산과 합, 차, 곱의 결과를 모듈러 정수로 반환한다. | `O(1)` |
| `a / b`, `a /= b` | `b`의 모듈러 역원을 곱한다. `/=`는 `a`에 대입하고 참조를 반환한다. | `O(log mod)` |
| `a += b`, `a -= b`, `a *= b` | 결과를 `a`에 대입하고 `a`의 참조를 반환한다. | `O(1)` |
| `a == b`, `a != b` | 정규화한 나머지를 비교한다. | `O(1)` |
| `in >> a`, `out << a` | 입력은 부호 있는 `ll`로 읽어 성공할 때만 대입한다. 출력은 저장된 `u64` 나머지를 쓴다. 두 연산 모두 스트림을 반환한다. | `O(L)` |

### 사용 예시

```cpp
using mint = _mint<12>;
static_assert(mint::get_mod() == 12);
static_assert(mint(5).inv() == 5);

mint a = -5;
assert(a.get_value() == 7 && 3 + a == 10);
assert(a / 5 == 11 && a.pow(2) == 1);

istringstream in("-9");
in >> a;
ostringstream out;
out << a;
assert(out.str() == "3");
```

## Dynamic Modint

`_dynamic_mint`는 런타임에 지정한 양의 `u64` 모듈러를 객체마다 저장한다. 합성수와 `1`도 허용한다. [소스](../Number_Theory.cpp#L74) · [VS Code 스니펫 `>>dynamic_mint`](../snippets/dynamic_mint.code-snippets)

### Dynamic Modint API

각 객체는 모듈러와 `[0, mod)`의 나머지를 저장한다. 모듈러를 바꿀 때는 원래 정수와 새 모듈러로 만든 객체를 대입한다. 다른 객체와 이전 복사본은 각각 저장된 모듈러로 계속 계산한다.

정수 인자의 범위는 고정 모듈러 정수와 같다. 산술에서는 두 모듈러 정수의 `mod`가 같아야 하며, 구현은 이를 `assert`로 확인한다. 한쪽이 정수이면 상대 객체의 모듈러로 정규화한다. 역원과 나눗셈에는 정규화된 대상 값이 `0`이 아니고 모듈러와 서로소여야 한다. 입출력 외의 계산은 `constexpr`에서 사용할 수 있다. 아래의 `L`은 입출력에서 처리하는 문자 수다. [Modint](#modint)

| 함수·연산 | 동작 | 시간 |
| --- | --- | --- |
| `_dynamic_mint()` | 모듈러 `1`, 나머지 `0`으로 생성한다. | `O(1)` |
| `_dynamic_mint(i128 x, u64 mod)` | 양의 `mod`와 정수 `x`를 받아 정규화된 값을 생성한다. | `O(1)` |
| `a = x`, `a = b` | 정수 `x`를 대입하면 `a`의 모듈러를 사용한다. 객체 `b`를 대입하면 `b`의 모듈러와 나머지를 복사한다. | `O(1)` |
| `a.get_mod()` | 현재 모듈러를 `u64`로 반환한다. | `O(1)` |
| `a.get_value()` | 저장된 나머지를 `u64`로 반환한다. | `O(1)` |
| `norm(i128 x, u64 mod)` | 양의 `mod`로 정규화한 `x`의 나머지를 `u64`로 반환하는 정적 함수다. | `O(1)` |
| `gcd(u64 a, u64 b)` | 고정 모듈러 정수와 같은 정적 확장 유클리드 함수다. | `O(log min(a, b))` |
| `a.inv()`, `a / b`, `a /= b` | 역원을 반환하거나 역원을 곱해 나눈다. `/=`는 `a`에 대입하고 참조를 반환한다. | `O(log mod)` |
| `a.pow(u64 e)` | 이진 거듭제곱으로 `a`의 `e`제곱을 구한다. `e = 0`이면 `1 % mod`다. | `O(log e)` |
| `+a`, `-a`, `a + b`, `a - b`, `a * b` | 단항 부호 연산과 합, 차, 곱의 결과를 같은 모듈러의 값으로 반환한다. | `O(1)` |
| `a += b`, `a -= b`, `a *= b` | 결과를 `a`에 대입하고 `a`의 참조를 반환한다. | `O(1)` |
| `a == b`, `a != b` | 두 객체의 모듈러와 나머지를 비교한다. 정수와는 정규화한 나머지를 비교한다. | `O(1)` |
| `in >> a`, `out << a` | 입력은 부호 있는 `ll`로 읽어 성공할 때만 현재 모듈러로 대입한다. 출력은 저장된 `u64` 나머지를 쓴다. 두 연산 모두 스트림을 반환한다. | `O(L)` |

### 사용 예시

```cpp
using mint = _dynamic_mint;
mint a(-1, 7);
mint old = a;
a = mint(-1, 11);
assert(a.get_mod() == 11 && a.get_value() == 10);
assert(old.get_mod() == 7 && old.get_value() == 6);
assert(old != mint(6, 11));
assert(9 / old == 5);

istringstream in("25");
in >> a;
assert(a.get_mod() == 11 && a == 3);
```

## Sieve of Eratosthenes

`_es<n>`은 홀수만 비트셋에 기록하는 에라토스테네스의 체로, `n` 이하의 소수를 구한다. [소스](../Number_Theory.cpp#L161) · [VS Code 스니펫 `>>es`](../snippets/es.code-snippets)

### Sieve of Eratosthenes API

`n`은 컴파일 시 지정하는 상한이며 `0 <= n < INT_MAX`여야 한다. 공개 상수 `static constexpr size_t sz`는 비트셋의 비트 수 `(n >> 1) + 1`이다. `π(n)`은 `n` 이하의 소수 수다. 비트셋에 `sz`비트, 소수 목록에 `O(π(n))`개의 `int`를 사용한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_es()` | 생성과 함께 `build()`를 호출한다. | `O(n log log n)` |
| `build()` | 고정 상한 `n`까지의 체와 소수 목록을 다시 계산한다. | `O(n log log n)` |
| `ret()` | 소수 목록을 오름차순 `const vector<int>&`로 반환한다. | `O(1)` |
| `count()` | 저장한 소수 수를 `int`로 반환한다. | `O(1)` |
| `count(int l, int r)` | 양 끝을 포함한 `[l, r]`에 속하는 저장된 소수 수를 `int`로 반환한다. `l > r`이면 `0`이다. | `O(log π(n))` |
| `it_prime(const F& f)` | 소수를 오름차순으로 순회하며 `f(p)`를 호출한다. | `O(π(n))` + 콜백 비용 |
| `is_prime(int x)` | 소수이면 `true`다. `x < 2`이면 `false`이고, `x >= 2`이면 `x <= n`이어야 한다. | `O(1)` |

### 사용 예시

```cpp
_es<20> sieve; // 생성하면서 20까지 전처리
assert(sieve.is_prime(19) && !sieve.is_prime(1));
assert(sieve.count() == 8);
assert(sieve.count(10, 19) == 4); // 11, 13, 17, 19
assert(sieve.count(15, 30) == 2); // 상한 20까지 저장한 소수만 셈

sieve.build();
assert((sieve.ret() == vector<int>{2, 3, 5, 7, 11, 13, 17, 19}));
```

## Segmented Sieve

`_es_segment<n>`은 `_es<n>`의 소수를 재사용해 정수 구간의 소수를 구한다. 스니펫은 `>>es` 다음에 `>>es_segment`를 넣는다. [소스](../Number_Theory.cpp#L198) · [VS Code 스니펫 `>>es_segment`](../snippets/es_segment.code-snippets)

### Segmented Sieve API

구간 `[l, r]`은 양 끝을 포함하는 `ll` 범위다. 비어 있지 않고 `r >= 2`인 구간을 처리하려면 `n >= ⌊√r⌋`여야 한다. `n`은 기본 체의 상한 조건도 만족해야 한다. `l > r`이면 빈 구간으로 처리하고, 음수와 `0`, `1`은 소수 목록에서 제외한다. [기본 체](#sieve-of-eratosthenes)

`w`는 구간 길이 `r - l + 1`이며, 빈 구간의 길이는 `0`이다. 길이는 `ll` 범위와 사용 가능한 메모리에 맞아야 한다. `k`는 저장한 구간 소수 수다. `R = max(r, 4)`일 때 구간 전처리는 `O(w log log R + π(⌊√R⌋))` 시간과 기본 체 외 `O(1 + w)` 공간을 사용한다. 빈 구간의 전처리는 `O(1)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_es_segment()` | 기본 체를 만들고 현재 구간을 빈 구간 `[0, -1]`로 둔다. | `O(n log log n)` |
| `_es_segment(ll l, ll r)` | 기본 체를 만들고 `build(l, r)`를 실행한다. | `O(n log log n)` + 구간 전처리 비용 |
| `build(ll l, ll r)` | 저장 구간을 바꾸고 그 구간의 소수를 구한다. | 구간 전처리 비용 |
| `build()` | 저장한 구간으로 다시 전처리한다. | 구간 전처리 비용 |
| `ret()` | 구간 소수를 오름차순 `const vector<ll>&`로 반환한다. | `O(1)` |
| `count()` | 저장한 구간 소수 수를 `ll`로 반환한다. | `O(1)` |
| `count(ll l, ll r)` | 양 끝을 포함한 질의 구간에 속하는 저장된 소수 수를 `ll`로 반환한다. `l > r`이면 `0`이다. | `O(log k)` |
| `it_prime(const F& f)` | 저장한 소수를 오름차순으로 순회하며 `f(p)`를 호출한다. | `O(k)` + 콜백 비용 |
| `is_prime(ll x)` | `x`는 전처리한 구간 안이어야 한다. 소수이면 `true`이고, `x < 2`이면 `false`다. | `O(1)` |

### 사용 예시

```cpp
_es_segment<10> sieve(90, 105); // floor(sqrt(105)) == 10
assert((sieve.ret() == vector<ll>{97, 101, 103}));
assert(sieve.is_prime(103) && !sieve.is_prime(100));
assert(sieve.count(97, 101) == 2);

sieve.build(-3, 3); // 기본 체를 재사용해 구간을 바꿈
sieve.build(); // 저장한 [-3, 3]을 다시 계산
assert(!sieve.is_prime(-3) && sieve.count() == 2);
```

## GCD

`_gcd`는 최대공약수, 베주 계수, 모듈러 역원과 일차 합동식의 해를 계산한다. 모든 함수는 `constexpr`다. [소스](../Number_Theory.cpp#L234) · [VS Code 스니펫 `>>gcd`](../snippets/gcd.code-snippets)

### GCD API

음수 입력도 허용한다. 중간 계산은 `i128`을 사용하고, 반환하는 최대공약수와 계수는 `ll` 범위에 있어야 한다. `A = max(|a|, |b|)`다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `build(ll a, ll b)` | 확장 유클리드 알고리즘으로 `{g, x, y}`를 `tll`로 반환한다. `g >= 0`이며 `a * x + b * y = g`다. 두 입력이 `0`이면 `{0, 1, 0}`이다. | `O(log A)` |
| `ret(ll a, ll b)` | 음이 아닌 최대공약수를 `ll`로 반환한다. 두 입력이 `0`이면 `0`이다. | `O(log A)` |
| `inv(ll a, ll mod)` | `mod > 0`에서 `a`의 역원을 `[0, mod)` 범위로 반환한다. 서로소가 아니면 `-1`이다. | `O(log mod)` |
| `solve(ll a, ll b, ll mod)` | `mod > 0`에서 `a * x ≡ b (mod mod)`를 푼다. 해가 있으면 `{x0, period}`를 `optional<pll>`로 반환한다. `0 <= x0 < period`이고 모든 해는 `x0 + k * period`다. 해가 없으면 `nullopt`다. | `O(log mod)` |

### 사용 예시

```cpp
auto [g, x, y] = _gcd::build(-30, 18);
assert(g == 6 && -30 * x + 18 * y == g);
static_assert(_gcd::inv(-4, 7) == 5);

auto sol = _gcd::solve(6, 8, 14);
assert(sol && sol->first == 6 && sol->second == 7); // x = 6 + 7k
assert(!_gcd::solve(6, 5, 14)); // gcd(6, 14)는 5를 나누지 못한다.
```

## CRT

`_crt`는 여러 합동식 `x ≡ a (mod m)`을 하나로 합친다. 모듈러에 공약수가 있어도 나머지 조건이 양립하면 해를 구한다. 스니펫은 `>>dynamic_mint` 다음에 `>>crt`를 넣는다. [소스](../Number_Theory.cpp#L271) · [VS Code 스니펫 `>>crt`](../snippets/crt.code-snippets) · [`>>dynamic_mint`](../snippets/dynamic_mint.code-snippets)

### CRT API

각 모듈러는 `1 <= m <= LLONG_MAX`여야 한다. `ll` 나머지 `a`는 음수일 수 있으며 `add()`에서 `[0, m)`으로 정규화한다. `_dynamic_mint`를 전달할 때도 양의 모듈러 범위와 정규화된 나머지 조건을 지킨다. 합치기에 성공한 각 단계의 최소공배수는 `LLONG_MAX` 이하여야 한다.

`k`는 저장한 조건 수, `B`는 입력 모듈러의 최댓값이며 입력이 없으면 `B = 1`로 둔다. 입력 저장 공간은 `O(1 + k)`, 빌드 중 확장 유클리드 재귀에 쓰는 추가 공간은 `O(1 + log(B + 1))`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `add(ll a, ll m)` | 합동식 `x ≡ a (mod m)`을 추가한다. | `O(1)` amortized |
| `add(pll a)` | `{나머지, 모듈러}` 순서로 합동식을 추가한다. | `O(1)` amortized |
| `add(const _dynamic_mint& a)` | `a`의 나머지와 모듈러로 합동식을 추가한다. | `O(1)` amortized |
| `clear()` | 조건을 모두 지우고 저장된 결과를 `0 mod 1`로 초기화한다. | `O(k)` 상한 |
| `build()` | 저장한 조건을 처음부터 차례대로 합치며, 모순이 생기면 중단한다. 조건이 없으면 `0 mod 1`을 저장한다. | 최악 `O(k + k log B)` |
| `ret()` | 저장된 결과를 `const result&`로 반환한다. | `O(1)` |

최초 조회 전과 입력 변경 후에는 `build()`를 호출한다. `ret()`의 참조는 객체에 저장된 결과를 가리키므로 이후 `build()`나 `clear()`가 결과를 덮어쓴다. 이전 결과를 보관하려면 복사한다.

### Result API

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `inconsistent()` | 모순으로 공통 해가 없으면 `true`를 반환한다. | `O(1)` |
| `get_value()` | 해의 대표값을 `[0, get_mod())` 범위의 `ll`로 반환한다. 모순이면 `0`이다. | `O(1)` |
| `get_mod()` | 모듈러의 최소공배수를 `ll`로 반환한다. 모순이면 `0`이다. | `O(1)` |
| `min_ge(ll l)` | `l` 이상인 최소 해를 `optional<ll>`로 반환한다. 모순이거나 해가 `LLONG_MAX`를 넘으면 `nullopt`다. | `O(1)` |
| `max_le(ll r)` | `r` 이하인 최대 해를 `optional<ll>`로 반환한다. 모순이거나 해가 `LLONG_MIN`보다 작으면 `nullopt`다. | `O(1)` |
| `count(ll l, ll r)` | 닫힌 구간 `[l, r]`의 해 개수를 `i128`로 반환한다. 모순이거나 `l > r`이면 `0`이다. | `O(1)` |

### 사용 예시

```cpp
_crt crt;
crt.add(-1, 6);
crt.add(pll{7, 8});
crt.build();

auto solution = crt.ret();
assert(!solution.inconsistent());
assert(solution.get_value() == 23 && solution.get_mod() == 24);
assert(solution.min_ge(-10) == -1);
assert(solution.max_le(50) == 47);
assert(solution.count(-1, 47) == 3); // -1, 23, 47

crt.add(_dynamic_mint(0, 2));
crt.build();
assert(crt.ret().inconsistent());
```

## Discrete Logarithm

`_dlog`는 밑 `a`와 모듈러 `m`을 전처리하고, 각 `b`에 대해 `a^x ≡ b (mod m)`을 만족하는 가장 작은 음이 아닌 지수 `x`를 구한다. Pohlig–Hellman과 baby-step giant-step을 사용한다. [소스](../Number_Theory.cpp#L543) · [VS Code 스니펫 `>>dlog`](../snippets/dlog.code-snippets) · [Dynamic Modint](#dynamic-modint)

스니펫은 `>>dynamic_mint` → `>>pr` → `>>dlog` 순서로 넣는다. [Pollard Rho](#pollard-rho)

### Discrete Logarithm API

`m > 1`에서 밑 `a`와 `m`은 서로소여야 한다. 합성수 모듈러도 쓸 수 있다. `a`와 `b`는 음수도 허용하며 `[0, m)`의 나머지로 정규화한다. 같은 `(a, m)`에 대해 전처리한 표를 여러 `ret(b)` 호출에서 재사용한다.

표의 합은 `a`의 곱셈 위수에 포함된 서로 다른 소인수 `p`에 대해 계산하며, `e`는 각 소인수의 지수다. 전처리한 탐색 표는 `O(Σ √p)` 공간을 쓴다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_dlog()` | 빈 객체를 생성한다. `build(a, m)`으로 전처리할 수 있다. | `O(1)` |
| `_dlog(ll a, ll m)` | 생성하면서 `build(a, m)`을 호출한다. | `build()`와 동일 |
| `build(ll a, ll m)` | 밑과 모듈러를 교체하고 `_pr::order`로 구한 위수의 소인수별로 탐색 표와 CRT 계수를 저장한다. | 기대 `O(m^(1/4) + Σ √p log p)` + 기존 표 정리 비용 |
| `ret(ll b) const` | 가장 작은 음이 아닌 지수를 `ll`로 반환한다. `m = 1`이면 `0`, 해가 없거나 유효한 전처리가 없으면 `-1`을 반환한다. | `O(log m + Σ e(log m + √p log p))` |

### 사용 예시

```cpp
_dlog d(2, 7);
assert(d.ret(-3) == 2);
assert(d.ret(8) == 0);
assert(d.ret(3) == -1);

d.build(2, 15); // 합성수 모듈러로 다시 전처리
assert(d.ret(8) == 3);
assert(d.ret(7) == -1);
```

## Pollard Rho

`_pr`은 `u64` 정수를 결정적 Miller–Rabin으로 소수 판정하고, Brent 방식의 Pollard Rho로 소인수분해한다. 분해 결과로 오일러 피 함수, 뫼비우스 함수, 양의 약수 개수와 합을 계산할 수 있다. [소스](../Number_Theory.cpp#L344) · [VS Code 스니펫 `>>pr`](../snippets/pr.code-snippets)

### Pollard Rho API

`factorize()`와 `factorize_cnt()`는 `0`과 `1`에서 빈 벡터를 반환한다. 부호 있는 입력은 절댓값을 `u64`로 넘긴다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_pr()` | 시계값을 난수 생성기의 시드로 쓴다. | `O(1)` |
| `is_prime(u64 n)` | 정적 `constexpr` 함수로 소수 여부를 반환한다. `0`과 `1`은 `false`다. | `O(log n)` |
| `factorize(u64 n)` | 소인수를 중복을 포함해 오름차순인 `vector<u64>`로 반환한다. | 기대 `O(n^(1/4))` |
| `factorize_cnt(u64 n)` | 서로 다른 소수 `p`의 지수 `e`를 묶어 `vector<pair<u64, int>>`로 반환한다. 쌍은 `p`의 오름차순이다. | 기대 `O(n^(1/4))` |
| `it_factor(u64 n, const F& f)` | 서로 다른 소인수마다 오름차순으로 `f(u64 p, int e)`를 호출한다. `0`과 `1`에서는 호출하지 않는다. | 기대 `O(n^(1/4))` |
| `order(u64 a, u64 m)` | `a^k ≡ 1 (mod m)`인 최소 양의 `k`를 `u64`로 반환한다. `m = 1`이면 `1`, `m = 0`이거나 서로소가 아니면 `0`이다. | 기대 `O(m^(1/4))` |
| `order(u64 a, u64 m, vector<pair<u64, int>>& factors)` | 위수를 반환하고 `factors`를 위수의 소인수분해 결과로 교체한다. 위수가 `0` 또는 `1`이면 비운다. | 기대 `O(m^(1/4))` |
| `it_divisor(u64 n, const F& f)` | 양의 약수마다 순서 없이 `f(u64 d)`를 한 번씩 호출한다. `0`에서는 호출하지 않는다. | 기대 `O(n^(1/4) + d)` |
| `it_divisor(span<const pair<u64, int>> fc, const F& f)` | 분해 결과를 재사용해 약수를 순회한다. 빈 입력이면 `f(1)`만 호출한다. | `O(d)` |
| `divisor(u64 n)` | 양의 약수를 오름차순인 `vector<u64>`로 반환한다. `0`이면 빈 벡터, `1`이면 `{1}`이다. | 기대 `O(n^(1/4) + d log d)` |
| `divisor(span<const pair<u64, int>> fc)` | 소인수분해 결과를 재사용해 정렬된 약수를 반환한다. 빈 입력이면 `{1}`이다. | `O(d log d)` |

`d`는 양의 약수 개수다. 아래 네 산술 함수는 정수 `n` 또는 이미 구한 `span<const pair<u64, int>> fc`를 받는다. 정수 오버로드는 분해부터 수행하고, 정적 `constexpr`인 `fc` 오버로드는 분해 결과를 재사용한다. `fc`에는 `u64` 정수의 서로 다른 소인수와 양의 지수를 넣는다. 네 함수 모두 정수 `0`에는 `0`, 정수 `1`이나 빈 `fc`에는 `1`을 반환한다.

`k`는 중복을 포함한 소인수 개수다.

| 함수 | 반환값 | `fc` 오버로드의 시간 |
| --- | --- | --- |
| `phi(n)` / `phi(fc)` | 오일러 피 함수 `φ(n)`을 `u64`로 반환한다. | `O(k)` |
| `mobius(n)` / `mobius(fc)` | 제곱 소인수가 있으면 `0`, 그 외에는 서로 다른 소인수가 홀수 개면 `-1`, 짝수 개면 `1`을 `int`로 반환한다. | `O(fc.size())` |
| `divisor_num(n)` / `divisor_num(fc)` | 양의 약수 개수를 `int`로 반환한다. | `O(fc.size())` |
| `divisor_sum(n)` / `divisor_sum(fc)` | 양의 약수 합을 `__uint128_t`로 반환한다. | `O(k)` |

### 사용 예시

```cpp
_pr factorizer;
assert(factorizer.order(2, 7) == 3); // 2³ ≡ 1 (mod 7)
assert(factorizer.order(2, 10) == 0);
static_assert(_pr::is_prime(18446744073709551557ULL));
assert((factorizer.factorize(82861) == vector<u64>{41, 43, 47}));

assert((factorizer.divisor(12) == vector<u64>{1, 2, 3, 4, 6, 12}));
vector<pair<u64, int>> factors;
factorizer.it_factor(360, [&](u64 p, int e){ factors.emplace_back(p, e); });
int count = 0;
_pr::it_divisor(factors, [&](u64 d){ if(d % 2 == 0) count++; });
assert(count == 18); // 360의 짝수 약수
assert(_pr::divisor(factors).size() == 24);
assert((factors == vector<pair<u64, int>>{{2, 3}, {3, 2}, {5, 1}}));
assert(_pr::phi(factors) == 96 && _pr::mobius(factors) == 0);
assert(_pr::divisor_num(factors) == 24 && _pr::divisor_sum(factors) == 1170);
```

## Linear Sieve

`_ls`는 각 수의 최소 소인수를 선형 시간에 전처리한다. 소수 판정, 소인수분해, 약수 조회를 지원하고 플래그로 오일러 피 함수와 뫼비우스 함수를 함께 전처리할 수 있다. [소스](../Number_Theory.cpp#L629) · [VS Code 스니펫 `>>ls`](../snippets/ls.code-snippets)

### Linear Sieve API

상한은 `0 <= n < INT_MAX`다. 단일 값 조회는 가장 최근 상한 `n`에 대해 `|x| <= n`인 정수를 받으며 절댓값을 사용한다. `0`에서는 수치 조회가 `0`, 소수 판정은 `false`, 목록 조회는 빈 벡터다. `it_factor(0, f)`는 콜백을 호출하지 않는다.

`with_phi = 1`과 `with_mobius = 2`는 공개 `int` 플래그다. 기본값 `0`은 소수와 최소 소인수만 전처리하고, `with_phi | with_mobius`로 두 기능을 함께 켤 수 있다. 각 `build(n, flag)`가 사용할 상한과 플래그를 새로 정한다. 가장 최근 상한의 표는 `O(1 + n)` 공간을 사용한다. `π(n)`은 저장한 소수 수, `d`는 반환할 약수 수다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_ls()` | 전처리 전 상태로 생성한다. 조회 전에 `build(n, flag)`를 호출한다. | `O(1)` |
| `_ls(int n, int flag = 0)` | 생성과 함께 `build(n, flag)`를 호출한다. | `O(n)` |
| `build(int n, int flag = 0)` | `[0, n]`에서 소수와 최소 소인수, 지정한 추가 함수를 전처리한다. | `O(n)` |
| `ret()` | 소수 목록을 오름차순 `const vector<int>&`로 반환한다. | `O(1)` |
| `count()` | 저장한 소수 수를 `int`로 반환한다. | `O(1)` |
| `count(int l, int r)` | 양 끝을 포함한 질의 구간에서 저장한 소수 수를 `int`로 반환한다. `l > r`이면 `0`이다. | `O(log π(n))` |
| `it_prime(const F& f)` | 소수를 오름차순으로 순회하며 `f(p)`를 호출한다. | `O(π(n))` + 콜백 비용 |
| `is_prime(int x)` | `abs(x)`가 소수이면 `true`다. | `O(1)` |
| `it_factor(int x, const F& f)` | 서로 다른 소인수마다 `f(p, exponent)`를 소인수 오름차순으로 호출한다. | `O(log abs(x))` + 콜백 비용 |
| `factorize(int x)` | 중복을 포함한 소인수를 오름차순 `vector<int>`로 반환한다. | `O(log abs(x))` |
| `factorize_cnt(int x)` | `(소인수, 지수)`를 소인수 오름차순의 `vector<pair<int, int>>`로 반환한다. | `O(log abs(x))` |
| `divisor_num(int x)` | 양의 약수 수를 `int`로 반환한다. | `O(log abs(x))` |
| `divisor_sum(int x)` | 양의 약수의 합을 `ll`로 반환한다. | `O(log abs(x))` |
| `it_divisor(int x, const F& f)` | `abs(x)`의 양의 약수마다 순서 없이 `f(int d)`를 한 번씩 호출한다. `0`에서는 호출하지 않는다. | `O(log abs(x) + d)` |
| `divisor(int x)` | 모든 양의 약수를 오름차순 `vector<int>`로 반환한다. | `O(log abs(x) + d log d)` |
| `phi(int x)` | `φ(abs(x))`를 `int`로 반환한다. `x != 0`이면 `with_phi`가 필요하다. | `O(1)` |
| `mobius(int x)` | `μ(abs(x))`를 `int`로 반환한다. `x != 0`이면 `with_mobius`가 필요하다. | `O(1)` |

`|x| == 1`이면 소인수 목록은 비어 있고, 약수 목록은 `{1}`이다. 약수 수와 합, 전처리한 `φ(1)`과 `μ(1)`은 각각 `1`이다.

### 사용 예시

```cpp
_ls sieve(60, _ls::with_phi | _ls::with_mobius);
assert((sieve.factorize(-12) == vector<int>{2, 2, 3})); // 절댓값을 분해
assert((sieve.divisor(12) == vector<int>{1, 2, 3, 4, 6, 12}));
int sum = 0;
sieve.it_divisor(-12, [&](int d){ sum += d; });
assert(sum == 28 && sieve.divisor_sum(12) == sum);
assert(sieve.phi(12) == 4 && sieve.mobius(12) == 0);
assert(sieve.divisor_num(0) == 0);

sieve.build(10); // 상한을 바꾸고 기본 기능으로 다시 전처리
assert(sieve.count() == 4 && sieve.is_prime(-7));
```

## Prime Tower

`_pt`는 등록 순서대로 아래쪽부터 쌓은 거듭제곱 탑 `a₀^(a₁^(a₂^...))`의 나머지를 계산한다. 각 등록 모듈러에 대한 나머지를 중국인의 나머지 정리로 합쳐, 등록 값의 최소공배수 `M`을 최종 모듈러로 쓴다. 스니펫은 `>>dynamic_mint`, `>>crt`, `>>pr`, `>>pt` 순서로 넣는다. [소스](../Number_Theory.cpp#L756) · [VS Code 스니펫 `>>pt`](../snippets/pt.code-snippets)

### Prime Tower API

`add()`에는 음이 아닌 항을 넘긴다. 처음으로 `0` 또는 `1`을 등록하면 그 항은 저장되고 그 위의 항은 이후 `add()`에서 건너뛴다. 마지막 항이 `0`이면 바로 아래의 거듭제곱 값은 `1`이다. 모듈러가 `1`보다 크면 탑에 항이 하나 이상 있어야 한다. 결과를 읽기 전과 입력을 추가·변경한 뒤에는 `build()`를 호출한다.

등록한 `p^e`와 최종 모듈러 `M`은 `ll` 범위에 들어야 한다. 높이 `h`는 저장한 탑의 항 수, `k`는 등록 모듈러 개수, `Q`는 개별 모듈러 최댓값이며 등록 값이 없으면 `Q = 1`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `add(ll v)` | 현재 탑의 맨 위에 `v`를 추가한다. | `O(1)` amortized |
| `add_mod(ll p, ll e)` | 소수 `p`와 음이 아닌 지수 `e`에 대해 `p^e`를 등록한다. `e = 0`이면 `1`을 등록한다. | `O(e)` amortized |
| `add_mod(ll m)` | 양의 `m`을 Pollard Rho로 분해해 각 소수의 거듭제곱을 등록한다. `m = 1`이면 등록할 값이 없다. | 기대 `O(m^(1/4))` amortized |
| `clear()` | 등록한 항과 모듈러, CRT 결과를 지운다. | `O(h + k)` |
| `build()` | 저장한 탑과 모듈러로 각 나머지와 CRT 결과를 다시 계산한다. | 기대 `O(k(h · Q^(1/4) + log M))` |
| `ret()` | 전처리 결과를 `const _crt::result&`로 반환한다. 등록 모듈러가 없으면 `0 mod 1`이다. | `O(1)` |

`ret()`의 결과에서 `get_value()`와 `get_mod()`는 각각 `[0, M)` 범위의 나머지와 `M`을 `ll`로 반환한다. `inconsistent()`는 나머지 조건의 충돌 여부를 반환한다. [CRT 결과 API](#result-api)

### 사용 예시

```cpp
_pt tower;
tower.add(2);
tower.add(3);
tower.add(2);
tower.add_mod(72);
tower.build();

assert(tower.ret().get_mod() == 72 && tower.ret().get_value() == 8);
tower.add_mod(5, 1);
tower.build();
assert(!tower.ret().inconsistent());
assert(tower.ret().get_mod() == 360 && tower.ret().get_value() == 152);

tower.clear();
for(int v : {2, 2, 2, 2, 2, 0}) tower.add(v);
tower.add_mod(2, 17);
tower.build();
assert(tower.ret().get_value() == 65536);
```

## Floor Sum

`floor_sum::ret()`은 각 항을 음의 무한대 방향으로 내림한 뒤 합산한다. [소스](../Number_Theory.cpp#L809) · [VS Code 스니펫 `>>floor_sum`](../snippets/floor_sum.code-snippets)

$$
\sum_{i=0}^{n-1}\left\lfloor\frac{ai+b}{m}\right\rfloor
$$

### Floor Sum API

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `floor_sum::ret(ll n, ll m, ll a, ll b)` | `n >= 0`, `m > 0`에서 합을 `i128`로 반환한다. `a`와 `b`는 음수도 허용하며 `n == 0`이면 `0`이다. 최종 합은 `i128` 범위에 들어야 한다. | `O(log m)` |

### 사용 예시

```cpp
static_assert(floor_sum::ret(4, 3, 2, 1) == 4);   // 0 + 1 + 1 + 2
static_assert(floor_sum::ret(4, 3, -2, 1) == -4); // 0 - 1 - 1 - 2
```

## Quotient

`_quotient`은 정수 나눗셈의 몫이 일정한 최대 구간 `[l, r]`을 왼쪽부터 순회한다. 입력은 음이 아닌 `ll`이며, 순회 범위가 비면 콜백을 호출하지 않는다. [소스](../Number_Theory.cpp#L829) · [VS Code 스니펫 `>>quotient`](../snippets/quotient.code-snippets)

### Quotient API

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `it(ll n, const F& f)` | `[1, n]`에서 구간마다 `f(l, r, n / l)`을 호출한다. | `O(√n)` |
| `it(ll n, ll m, const F& f)` | `[1, min(n, m)]`에서 두 몫이 모두 일정한 구간마다 `f(l, r, n / l, m / l)`을 호출한다. | `O(√n + √m)` |

### 사용 예시

```cpp
ll sum = 0;
_quotient::it(10, [&](ll l, ll r, ll v){
    sum += (r - l + 1) * v; // 구간 안의 모든 i에서 10 / i == v
});
assert(sum == 27); // 1부터 10까지 각 수의 약수 개수 합

ll pairs = 0;
_quotient::it(4, 6, [&](ll l, ll r, ll a, ll b){
    pairs += (r - l + 1) * a * b; // 각 i의 배수를 두 범위에서 하나씩 선택
});
assert(pairs == 33); // 4*6 + 2*3 + 1*2 + 1*1
```

## Frac

`_frac<T = i128>`은 분모가 양수인 기약분수를 저장한다. `T`는 부호 있는 정수 타입이고, `0`은 항상 `0/1`로 저장한다. [소스](../Number_Theory.cpp#L854) · [VS Code 스니펫 `>>frac`](../snippets/frac.code-snippets)

### Frac API

`_frac_t<T>`는 부호 있는 정수 `T`를 `_frac<T>`로 바꾸고 나머지 타입은 그대로 유지한다.

`A`와 `B`는 서로 다른 정수 타입이어도 된다. 입력값과 정규화 및 연산 중의 부호 변경, 절댓값, 곱셈 등 모든 중간값이 `T` 범위에 있어야 한다. 표에서 `M`은 해당 연산의 `gcd`에 넘기는 정수의 최대 크기다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_frac(A p = 0, B q = 1)` | `p/q`를 정규화해 생성한다. `q != 0`이어야 한다. | `O(log M)` |
| `set(A p, B q)` | 값을 `p/q`로 바꾸고 정규화한다. `q != 0`이어야 한다. | `O(log M)` |
| `num()` | 정규화된 분자를 `T`로 반환한다. | `O(1)` |
| `den()` | 정규화된 분모를 `T`로 반환한다. | `O(1)` |
| `to_ld()`, `explicit operator ld()` | 분수의 근삿값을 `long double`로 반환한다. `(ld)a`처럼 명시적으로 변환할 수 있다. | `O(1)` |
| `abs()` | 절댓값을 분수로 반환한다. | `O(log M)` |
| `sign()` | 음수면 `-1`, 0이면 `0`, 양수면 `1`을 반환한다. | `O(1)` |
| `is_integer()` | 분모가 `1`이면 `true`다. | `O(1)` |
| `trunc()` | 0 방향으로 버린 정수를 `T`로 반환한다. | `O(1)` |
| `round()` | 가장 가까운 정수를 `T`로 반환한다. 정확히 절반이면 0에서 먼 쪽으로 반올림한다. | `O(1)` |
| `floor()` | 분수 이하의 가장 큰 정수를 `T`로 반환한다. | `O(1)` |
| `ceil()` | 분수 이상의 가장 작은 정수를 `T`로 반환한다. | `O(1)` |
| `-a` | `a`의 부호를 바꾼 분수를 반환한다. | `O(log M)` |
| `inv()` | 역수를 반환한다. 값이 `0`이면 호출할 수 없다. | `O(log M)` |
| `pow(u64 k)` | 이진 거듭제곱으로 `k`제곱을 반환한다. `k == 0`이면 `1`이다. | `O(log k · log M)`, `k = 0`이면 `O(1)` |

### 산술과 비교

같은 `_frac<T>`끼리 연산한다. 정수는 분모가 `1`인 분수로 사용할 수 있다. 실수와 연산하거나 비교하려면 `(ld)a`로 먼저 변환한다. 덧셈·뺄셈에서는 분모의 최대공약수를 활용하고, 곱셈·나눗셈에서는 약분할 수 있는 항을 먼저 줄인다.

| 연산 | 동작 | 시간 |
| --- | --- | --- |
| `a + b` | 합을 반환한다. | `O(log M)` |
| `a - b` | 차를 반환한다. | `O(log M)` |
| `a * b` | 곱을 반환한다. | `O(log M)` |
| `a / b` | 몫을 분수로 반환한다. `b`는 `0` 이외의 값이어야 한다. | `O(log M)` |
| `a += b` | `a`를 합으로 바꾸고 `a`의 참조를 반환한다. | `O(log M)` |
| `a -= b` | `a`를 차로 바꾸고 `a`의 참조를 반환한다. | `O(log M)` |
| `a *= b` | `a`를 곱으로 바꾸고 `a`의 참조를 반환한다. | `O(log M)` |
| `a /= b` | `a`를 몫으로 바꾸고 `a`의 참조를 반환한다. `b`는 `0` 이외의 값이어야 한다. | `O(log M)` |
| `a == b` | 정규화된 분수 또는 정수와 값이 같은지 확인한다. | `O(1)` |
| `a <=> b` | 분자와 상대의 분모를 교차 곱해 대소를 비교한다. 두 곱이 `T` 범위에 있어야 한다. | `O(1)` |

### 사용 예시

```cpp
_frac<> a(6u, -8LL); // -3/4로 정규화
assert(a.num() == -3 && a.den() == 4);
assert((ld)a == -0.75L);
assert(a.floor() == -1 && a.ceil() == 0);
assert(a.sign() == -1 && !a.is_integer());
assert(a.abs() == _frac<>(3, 4));
assert(a.trunc() == 0 && a.round() == -1);
assert(_frac<>(-3, 2).round() == -2);

_frac<ll> b(2, 3), c(5, 6);
assert(b + c == _frac<ll>(3, 2));
assert(b * c == _frac<ll>(5, 9));
assert(c.inv() == _frac<ll>(6, 5));
assert(b.pow(3) == _frac<ll>(8, 27));

a.set(0, -5);
assert(a == 0 && a.den() == 1); // 0/1
```
