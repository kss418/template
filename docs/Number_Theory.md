# Number Theory

## Modint

`_mint<mod>`는 컴파일 타임에 정한 모듈러로 정수 연산을 한다. `mod`는 양의 `u64` 상수이며 합성수와 `1`도 허용한다. [소스](../Number_Theory.cpp#L14) · [VS Code 스니펫 `>>mint`](../snippets/mint.code-snippets)

### Modint API

원소는 `[0, mod)`의 나머지 `v`를 `u64`로 저장한다. 값을 바꿀 때는 정수 대입으로 정규화한다. 생성, 대입, 정수와의 연산에는 부호 있는 정수와 `u64` 전체 범위를 사용할 수 있다. 정규화는 `i128`에서 하므로 그 최댓값을 넘는 부호 없는 128비트 입력은 먼저 원래 자료형에서 나머지를 구해 넘긴다. 입출력 외의 계산은 `constexpr`에서 사용할 수 있다.

이항 연산은 같은 `_mint<mod>`끼리 하거나 한쪽에 정수를 넣는다. 정수는 같은 모듈러로 정규화한 뒤 계산한다. 역원과 나눗셈에는 정규화된 대상 값이 `0`이 아니고 `mod`와 서로소여야 한다. `mod = 1`에서는 모든 값이 `0`이다. 아래의 `L`은 입출력에서 처리하는 문자 수다.

| 함수·연산 | 동작 | 시간 |
| --- | --- | --- |
| `_mint(T x = 0)`, `a = x` | 정수 `x`를 정규화해 생성하거나 대입한다. 기본 생성값은 `0`이다. | `O(1)` |
| `get_mod()`, `a.v` | 정적 함수 `get_mod()`로 모듈러를, 공개 멤버 `v`로 저장된 나머지를 읽는다. 둘 다 `u64`다. | `O(1)` |
| `norm(i128 x)` | 정수 `x`의 정규화된 나머지를 `u64`로 반환하는 정적 함수다. | `O(1)` |
| `gcd(u64 a, u64 b)` | 확장 유클리드 알고리즘으로 `{g, x, y}`를 반환한다. `g = gcd(a, b)`는 `u64`이고 `a*x + b*y = g`를 만족하는 계수는 `i128`이다. | `O(1 + log(min(a, b) + 1))` |
| `a.inv()` | `a`의 모듈러 역원을 반환한다. | `O(1 + log mod)` |
| `a.pow(u64 e)` | 이진 거듭제곱으로 `a`의 `e`제곱을 구한다. `e = 0`이면 `1 % mod`다. | `O(1 + log(e + 1))` |
| `+a`, `-a`, `a + b`, `a - b`, `a * b` | 단항 부호 연산과 합, 차, 곱의 결과를 모듈러 정수로 반환한다. | `O(1)` |
| `a / b`, `a /= b` | `b`의 모듈러 역원을 곱한다. `/=`는 `a`에 대입하고 참조를 반환한다. | `O(1 + log mod)` |
| `a += b`, `a -= b`, `a *= b` | 결과를 `a`에 대입하고 `a`의 참조를 반환한다. | `O(1)` |
| `a == b`, `a != b` | 정규화한 나머지를 비교한다. | `O(1)` |
| `in >> a`, `out << a` | 입력은 부호 있는 `ll`로 읽어 성공할 때만 대입한다. 출력은 저장된 `u64` 나머지를 쓴다. 두 연산 모두 스트림을 반환한다. | `O(1 + L)` |

### 사용 예시

```cpp
using mint = _mint<12>;
static_assert(mint::get_mod() == 12);
static_assert(mint(5).inv() == 5);

mint a = -5;
assert(a.v == 7 && 3 + a == 10);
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

각 객체는 공개 `u64` 멤버 `mod`와 `[0, mod)`의 나머지 `v`를 갖는다. 모듈러를 바꿀 때는 원래 정수와 새 모듈러로 만든 객체를 대입한다. 다른 객체와 이전 복사본은 각각 저장된 모듈러로 계속 계산한다.

정수 인자의 범위는 고정 모듈러 정수와 같다. 산술에서는 두 모듈러 정수의 `mod`가 같아야 하며, 구현은 이를 `assert`로 확인한다. 한쪽이 정수이면 상대 객체의 모듈러로 정규화한다. 역원과 나눗셈에는 정규화된 대상 값이 `0`이 아니고 모듈러와 서로소여야 한다. 입출력 외의 계산은 `constexpr`에서 사용할 수 있다. 아래의 `L`은 입출력에서 처리하는 문자 수다. [Modint](#modint)

| 함수·연산 | 동작 | 시간 |
| --- | --- | --- |
| `_dynamic_mint()` | 모듈러 `1`, 나머지 `0`으로 생성한다. | `O(1)` |
| `_dynamic_mint(T x, u64 mod)` | 양의 `mod`와 정수 `x`를 받아 정규화된 값을 생성한다. | `O(1)` |
| `a = x`, `a = b` | 정수 `x`를 대입하면 `a`의 모듈러를 사용한다. 객체 `b`를 대입하면 `b`의 모듈러와 나머지를 복사한다. | `O(1)` |
| `a.get_mod()`, `a.v` | 현재 모듈러와 저장된 나머지를 각각 `u64`로 읽는다. | `O(1)` |
| `norm(i128 x, u64 mod)` | 양의 `mod`로 정규화한 `x`의 나머지를 `u64`로 반환하는 정적 함수다. | `O(1)` |
| `gcd(u64 a, u64 b)` | 고정 모듈러 정수와 같은 정적 확장 유클리드 함수다. | `O(1 + log(min(a, b) + 1))` |
| `a.inv()`, `a / b`, `a /= b` | 역원을 반환하거나 역원을 곱해 나눈다. `/=`는 `a`에 대입하고 참조를 반환한다. | `O(1 + log mod)` |
| `a.pow(u64 e)` | 이진 거듭제곱으로 `a`의 `e`제곱을 구한다. `e = 0`이면 `1 % mod`다. | `O(1 + log(e + 1))` |
| `+a`, `-a`, `a + b`, `a - b`, `a * b` | 단항 부호 연산과 합, 차, 곱의 결과를 같은 모듈러의 값으로 반환한다. | `O(1)` |
| `a += b`, `a -= b`, `a *= b` | 결과를 `a`에 대입하고 `a`의 참조를 반환한다. | `O(1)` |
| `a == b`, `a != b` | 두 객체의 모듈러와 나머지를 비교한다. 정수와는 정규화한 나머지를 비교한다. | `O(1)` |
| `in >> a`, `out << a` | 입력은 부호 있는 `ll`로 읽어 성공할 때만 현재 모듈러로 대입한다. 출력은 저장된 `u64` 나머지를 쓴다. 두 연산 모두 스트림을 반환한다. | `O(1 + L)` |

### 사용 예시

```cpp
using mint = _dynamic_mint;
mint a(-1, 7);
mint old = a;
a = mint(-1, 11);
assert(a.get_mod() == 11 && a.v == 10);
assert(old.get_mod() == 7 && old.v == 6);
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
| `_es()` | 생성과 함께 `build()`를 호출한다. | `O(1 + n log log(n + 3))` |
| `build()` | 고정 상한 `n`까지의 체와 소수 목록을 다시 계산한다. | `O(1 + n log log(n + 3))` |
| `ret()` | 소수 목록을 오름차순 `const vector<int>&`로 반환한다. | `O(1)` |
| `count()` | 저장한 소수 수를 `int`로 반환한다. | `O(1)` |
| `count(int l, int r)` | 양 끝을 포함한 `[l, r]`에 속하는 저장된 소수 수를 `int`로 반환한다. `l > r`이면 `0`이다. | `O(1 + log(π(n) + 1))` |
| `it_prime(const F& f)` | 소수를 오름차순으로 순회하며 `f(p)`를 호출한다. | `O(1 + π(n))` + 콜백 비용 |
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

`w`는 구간 길이 `r - l + 1`이며, 빈 구간의 길이는 `0`이다. 길이는 `ll` 범위와 사용 가능한 메모리에 맞아야 한다. `k`는 저장한 구간 소수 수다. `R = max(r, 2)`일 때 구간 전처리는 `O(1 + w log log(R + 2) + π(⌊√R⌋))` 시간과 기본 체 외 `O(1 + w)` 공간을 사용한다. 빈 구간의 전처리는 `O(1)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_es_segment()` | 기본 체를 만들고 현재 구간을 빈 구간 `[0, -1]`로 둔다. | `O(1 + n log log(n + 3))` |
| `_es_segment(ll l, ll r)` | 기본 체를 만들고 `build(l, r)`를 실행한다. | `O(1 + n log log(n + 3))` + 구간 전처리 비용 |
| `build(ll l, ll r)` | 저장 구간을 바꾸고 그 구간의 소수를 구한다. | 구간 전처리 비용 |
| `build()` | 저장한 구간으로 다시 전처리한다. | 구간 전처리 비용 |
| `ret()` | 구간 소수를 오름차순 `const vector<ll>&`로 반환한다. | `O(1)` |
| `count()` | 저장한 구간 소수 수를 `ll`로 반환한다. | `O(1)` |
| `count(ll l, ll r)` | 양 끝을 포함한 질의 구간에 속하는 저장된 소수 수를 `ll`로 반환한다. `l > r`이면 `0`이다. | `O(1 + log(k + 1))` |
| `it_prime(const F& f)` | 저장한 소수를 오름차순으로 순회하며 `f(p)`를 호출한다. | `O(1 + k)` + 콜백 비용 |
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
| `build(ll a, ll b)` | 확장 유클리드 알고리즘으로 `{g, x, y}`를 `tll`로 반환한다. `g >= 0`이며 `a * x + b * y = g`다. 두 입력이 `0`이면 `{0, 1, 0}`이다. | `O(1 + log(A + 1))` |
| `ret(ll a, ll b)` | 음이 아닌 최대공약수를 `ll`로 반환한다. 두 입력이 `0`이면 `0`이다. | `O(1 + log(A + 1))` |
| `inv(ll a, ll mod)` | `mod > 0`에서 `a`의 역원을 `[0, mod)` 범위로 반환한다. 서로소가 아니면 `-1`이다. | `O(1 + log mod)` |
| `solve(ll a, ll b, ll mod)` | `mod > 0`에서 `a * x ≡ b (mod mod)`를 푼다. 해가 있으면 `{x0, period}`를 `optional<pll>`로 반환한다. `0 <= x0 < period`이고 모든 해는 `x0 + k * period`다. 해가 없으면 `nullopt`다. | `O(1 + log mod)` |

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

각 모듈러는 `1 <= m <= LLONG_MAX`여야 한다. `ll` 나머지 `a`는 음수일 수 있으며 `add()`에서 `[0, m)`으로 정규화한다. `_dynamic_mint`를 전달하거나 공개 벡터 `arr`에 직접 넣을 때도 양의 모듈러 범위와 정규화된 나머지 조건을 지킨다. 합치기에 성공한 각 단계의 최소공배수는 `LLONG_MAX` 이하여야 한다.

`k`는 저장한 조건 수, `B`는 입력 모듈러의 최댓값이며 입력이 없으면 `B = 1`로 둔다. 입력 저장 공간은 `O(1 + k)`, 빌드 중 확장 유클리드 재귀에 쓰는 추가 공간은 `O(1 + log(B + 1))`이다.

| 함수·멤버 | 동작 | 시간 |
| --- | --- | --- |
| `add(ll a, ll m)` | 합동식 `x ≡ a (mod m)`을 추가한다. | `O(1)` amortized |
| `add(pll a)` | `{나머지, 모듈러}` 순서로 합동식을 추가한다. | `O(1)` amortized |
| `add(const _dynamic_mint& a)` | `a.v`를 나머지, `a.mod`를 모듈러로 사용해 합동식을 추가한다. | `O(1)` amortized |
| `arr` | 저장한 합동식을 담는 `vector<_dynamic_mint>`다. | 벡터 연산에 따름 |
| `clear()` | 조건을 모두 지우고 저장된 결과를 `{known, 0, 1}`로 초기화한다. | `O(1 + k)` 상한 |
| `build()` | 저장한 조건을 처음부터 차례대로 합치며, 모순이 생기면 중단한다. 조건이 없으면 `0 mod 1`을 저장한다. | 최악 `O(1 + k log(B + 1))` |
| `ret()` | 저장된 결과를 `const result&`로 반환한다. | `O(1)` |

최초 조회 전과 입력 변경 후에는 `build()`를 호출한다. `ret()`의 참조는 객체에 저장된 결과를 가리키므로 이후 `build()`나 `clear()`가 결과를 덮어쓴다. 이전 결과를 보관하려면 복사한다.

### Result API

`status == _crt::state::known`이면 전체 해는 `x ≡ value (mod mod)`이다. `mod`는 입력 모듈러의 최소공배수, `value`는 `[0, mod)` 범위의 대표값이다. 모순이면 상태는 `_crt::state::inconsistent`이고 `value`와 `mod`는 모두 `0`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `inconsistent()` | 모순으로 공통 해가 없으면 `true`를 반환한다. | `O(1)` |
| `get_value()` | 공개 멤버 `value`를 `ll`로 반환한다. | `O(1)` |
| `get_mod()` | 공개 멤버 `mod`를 `ll`로 반환한다. | `O(1)` |

### 사용 예시

```cpp
_crt crt;
crt.add(-1, 6);
crt.add(pll{7, 8});
crt.build();

auto solution = crt.ret();
assert(!solution.inconsistent());
assert(solution.get_value() == 23 && solution.get_mod() == 24);

crt.add(_dynamic_mint(0, 2));
crt.build();
assert(crt.ret().inconsistent());
```

## Discrete Logarithm

`_dlog`는 소수 모듈러에서 `a^x ≡ b (mod p)`를 만족하는 가장 작은 음이 아닌 지수 `x`를 baby-step giant-step으로 구한다. [소스](../Number_Theory.cpp#L321) · [VS Code 스니펫 `>>dlog`](../snippets/dlog.code-snippets)

### Discrete Logarithm API

`ret(a, b, p)`는 소수 `2 <= p <= LLONG_MAX`와 `a % p != 0`인 밑을 받는다. `a`, `b`는 음수도 가능하며 모듈러 나머지로 처리한다. 해가 있으면 결과는 `0 <= x < ord_p(a)`이고, `ord_p(a)`는 `a`의 곱셈 위수다. `a`가 원시근이면 모든 0이 아닌 나머지에 해가 있다. `b ≡ 0 (mod p)`를 포함해 해가 없으면 `-1`을 반환한다.

`ret()`은 호출마다 소인수와 탐색 표를 다시 계산한다. `K`는 호출 직전에 `num`에 들어 있던 항목 수다. 입력이 유효하면 탐색 표의 공간은 `O(sqrt(p))`다.

| 함수·멤버 | 동작 | 시간 |
| --- | --- | --- |
| `_dlog()` | 빈 소인수 목록과 탐색 표를 만든다. | `O(1)` |
| `ret(ll a, ll b, ll p)` | 최소 지수 또는 `-1`을 `ll`로 반환한다. | 최악 `O(K + sqrt(p) log(p + 1))` |
| `factor(ll p)` | `p >= 1`의 서로 다른 소인수를 시험 나눗셈으로 구해 `prime`에 오름차순으로 저장한다. | `O(1 + sqrt(p))` |
| `phi(ll p)` | `p >= 1`의 오일러 피 함수 값을 `ll`로 반환하고 `prime`을 갱신한다. | `O(1 + sqrt(p))` |
| `sqrt(ll num)` | `num > 0`이면 `r² < num`인 가장 큰 음이 아닌 정수 `r`을 반환한다. `num == 0`이면 `0`이다. | `O(1 + log(num + 1))` |
| `pow(ll a, ll b, ll p)` | `a^b mod p`를 `[0, p)` 범위의 `ll`로 반환한다. `b >= 0`, `p >= 1`이어야 한다. | `O(1 + log(b + 1))` |
| `prime` | 마지막 소인수분해의 서로 다른 소인수를 담는 `vector<ll>`이다. | 벡터 연산에 따름 |
| `num` | 마지막 `ret()`에서 만든 `map<ll, ll>` 탐색 표다. 나머지 `b · a^(-j) mod p`마다 탐색 범위 안의 가장 작은 `j`를 저장한다. | 맵 연산에 따름 |

### 사용 예시

```cpp
_dlog d;
assert(d.ret(2, -3, 7) == 2);
assert(d.ret(-2, 4, 7) == 2);
assert(d.ret(2, 8, 7) == 0);
assert(d.ret(2, 3, 7) == -1);
```

## Pollard Rho

`_pr`은 `u64` 정수를 결정적 Miller–Rabin으로 소수 판정하고, Brent 방식의 Pollard Rho로 소인수분해한다. 분해 결과로 오일러 피 함수, 뫼비우스 함수, 양의 약수 개수와 합을 계산할 수 있다. [소스](../Number_Theory.cpp#L382) · [VS Code 스니펫 `>>pr`](../snippets/pr.code-snippets)

### Pollard Rho API

`u64`는 `uint64_t`다. 소수 판정은 `0`부터 `UINT64_MAX`까지, 소인수분해는 `1`부터 `UINT64_MAX`까지 받는다. `1`의 분해는 빈 벡터이고 소수 `p`는 `{p}`로 분해된다. 부호 있는 입력을 다룰 때는 호출자가 절댓값을 `u64`로 만들고 부호를 따로 처리한다.

`k`는 중복을 포함한 소인수 개수다. 분해 과정의 소수 판정 비용은 `O(1 + k log(n + 1))`이다. 합성수에서 인수를 찾는 시간은 Pollard Rho의 난수 선택과 재시도 횟수에 따라 달라진다. 표의 분해 비용에는 이 탐색과 분해 결과의 정렬이 들어간다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_pr()` | 시계값을 난수 생성기의 시드로 쓴다. | `O(1)` |
| `explicit _pr(u64 seed)` | 지정한 시드로 난수 생성기를 초기화한다. | `O(1)` |
| `isprime(u64 n)` | 정적 `constexpr` 함수로 소수 여부를 반환한다. `0`과 `1`은 `false`다. | `O(1 + log(n + 1))` |
| `factorize(u64 n)` | 소인수를 중복을 포함해 오름차순인 `vector<u64>`로 반환한다. | Pollard Rho 탐색 및 소수 판정에 정렬 `O(k log(k + 1))` 추가 |
| `factorize_cnt(u64 n)` | 서로 다른 소수 `p`의 지수 `e`를 묶어 `vector<pair<u64, int>>`로 반환한다. 쌍은 `p`의 오름차순이다. | 분해 비용에 `O(1 + k)` 추가 |

산술 함수는 정수 `n` 또는 이미 구한 `span<const pair<u64, int>> fc`를 받는다. 정수 오버로드는 분해부터 수행하고, 정적 `constexpr`인 `fc` 오버로드는 분해 결과를 재사용한다. `fc`에는 `u64` 정수의 서로 다른 소인수와 양의 지수를 넣는다. 네 함수 모두 정수 `0`에는 `0`, 정수 `1`이나 빈 `fc`에는 `1`을 반환한다.

| 함수 | 반환값 | `fc` 오버로드의 시간 |
| --- | --- | --- |
| `phi(n)` / `phi(fc)` | 오일러 피 함수 `φ(n)`을 `u64`로 반환한다. | `O(1 + k)` |
| `mobius(n)` / `mobius(fc)` | 제곱 소인수가 있으면 `0`, 그 외에는 서로 다른 소인수가 홀수 개면 `-1`, 짝수 개면 `1`을 `int`로 반환한다. | `O(1 + fc.size())` |
| `divisor_num(n)` / `divisor_num(fc)` | 양의 약수 개수를 `u64`로 반환한다. | `O(1 + fc.size())` |
| `divisor_sum(n)` / `divisor_sum(fc)` | 양의 약수 합을 `u64`로 반환한다. 합이 범위를 넘으면 하위 64비트가 반환된다. | `O(1 + k)` |

### 사용 예시

```cpp
_pr factorizer(42);
static_assert(_pr::isprime(18446744073709551557ULL));
assert((factorizer.factorize(82861) == vector<u64>{41, 43, 47}));

auto factors = factorizer.factorize_cnt(360);
assert((factors == vector<pair<u64, int>>{{2, 3}, {3, 2}, {5, 1}}));
assert(_pr::phi(factors) == 96 && _pr::mobius(factors) == 0);
assert(_pr::divisor_num(factors) == 24 && _pr::divisor_sum(factors) == 1170);
```

## Linear Sieve

`_ls`는 각 수의 최소 소인수를 선형 시간에 전처리한다. 소수 판정, 소인수분해, 약수 조회를 지원하고 플래그로 오일러 피 함수와 뫼비우스 함수를 함께 전처리할 수 있다. [소스](../Number_Theory.cpp#L527) · [VS Code 스니펫 `>>ls`](../snippets/ls.code-snippets)

### Linear Sieve API

상한은 `0 <= n < INT_MAX`다. 단일 값 조회는 가장 최근 상한 `n`에 대해 `|x| <= n`인 정수를 받으며 절댓값을 사용한다. `0`에서는 수치 조회가 `0`, 소수 판정은 `false`, 목록 조회는 빈 벡터다. `it_factor(0, f)`는 콜백을 호출하지 않는다.

`with_phi = 1`과 `with_mobius = 2`는 공개 `int` 플래그다. 기본값 `0`은 소수와 최소 소인수만 전처리하고, `with_phi | with_mobius`로 두 기능을 함께 켤 수 있다. 각 `build(n, flag)`가 사용할 상한과 플래그를 새로 정한다. 가장 최근 상한의 표는 `O(1 + n)` 공간을 사용한다. `π(n)`은 저장한 소수 수, `d`는 반환할 약수 수다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_ls()` | 전처리 전 상태로 생성한다. 조회 전에 `build(n, flag)`를 호출한다. | `O(1)` |
| `_ls(int n, int flag = 0)` | 생성과 함께 `build(n, flag)`를 호출한다. | `O(1 + n)` |
| `build(int n, int flag = 0)` | `[0, n]`에서 소수와 최소 소인수, 지정한 추가 함수를 전처리한다. | `O(1 + n)` |
| `ret()` | 소수 목록을 오름차순 `const vector<int>&`로 반환한다. | `O(1)` |
| `count()` | 저장한 소수 수를 `int`로 반환한다. | `O(1)` |
| `count(int l, int r)` | 양 끝을 포함한 질의 구간에서 저장한 소수 수를 `int`로 반환한다. `l > r`이면 `0`이다. | `O(1 + log(π(n) + 1))` |
| `it_prime(const F& f)` | 소수를 오름차순으로 순회하며 `f(p)`를 호출한다. | `O(1 + π(n))` + 콜백 비용 |
| `is_prime(int x)` | `abs(x)`가 소수이면 `true`다. | `O(1)` |
| `it_factor(int x, const F& f)` | 서로 다른 소인수마다 `f(p, exponent)`를 소인수 오름차순으로 호출한다. | `O(1 + log(abs(x) + 1))` + 콜백 비용 |
| `factorize(int x)` | 중복을 포함한 소인수를 오름차순 `vector<int>`로 반환한다. | `O(1 + log(abs(x) + 1))` |
| `factorize_cnt(int x)` | `(소인수, 지수)`를 소인수 오름차순의 `vector<pair<int, int>>`로 반환한다. | `O(1 + log(abs(x) + 1))` |
| `divisor_num(int x)` | 양의 약수 수를 `int`로 반환한다. | `O(1 + log(abs(x) + 1))` |
| `divisor_sum(int x)` | 양의 약수의 합을 `ll`로 반환한다. | `O(1 + log(abs(x) + 1))` |
| `divisor(int x)` | 모든 양의 약수를 오름차순 `vector<int>`로 반환한다. | `O(1 + log(abs(x) + 1) + d log(d + 1))` |
| `phi(int x)` | `φ(abs(x))`를 `int`로 반환한다. `x != 0`이면 `with_phi`가 필요하다. | `O(1)` |
| `mobius(int x)` | `μ(abs(x))`를 `int`로 반환한다. `x != 0`이면 `with_mobius`가 필요하다. | `O(1)` |

`|x| == 1`이면 소인수 목록은 비어 있고, 약수 목록은 `{1}`이다. 약수 수와 합, 전처리한 `φ(1)`과 `μ(1)`은 각각 `1`이다.

### 사용 예시

```cpp
_ls sieve(60, _ls::with_phi | _ls::with_mobius);
assert((sieve.factorize(-12) == vector<int>{2, 2, 3})); // 절댓값을 분해
assert((sieve.divisor(12) == vector<int>{1, 2, 3, 4, 6, 12}));
assert(sieve.divisor_sum(12) == 28);
assert(sieve.phi(12) == 4 && sieve.mobius(12) == 0);
assert(sieve.divisor_num(0) == 0);

sieve.build(10); // 상한을 바꾸고 기본 기능으로 다시 전처리
assert(sieve.count() == 4 && sieve.is_prime(-7));
```

## Prime Tower

`_pt`는 등록 순서대로 아래쪽부터 쌓은 거듭제곱 탑 `a₀^(a₁^(a₂^...))`의 나머지를 계산한다. 각 등록 모듈러에 대한 나머지를 중국인의 나머지 정리로 합쳐, 등록 값의 최소공배수 `M`을 최종 모듈러로 쓴다. 스니펫은 `>>dynamic_mint`, `>>crt`, `>>pt` 순서로 넣는다. [소스](../Number_Theory.cpp#L649) · [VS Code 스니펫 `>>pt`](../snippets/pt.code-snippets)

### Prime Tower API

`add()`에는 음이 아닌 항을 넘긴다. 처음으로 `0` 또는 `1`을 등록하면 그 항은 저장되고 그 위의 항은 이후 `add()`에서 건너뛴다. 모듈러가 `1`보다 크면 탑에 항이 하나 이상 있어야 한다. 결과를 읽기 전과 입력을 추가·변경한 뒤에는 `build()`를 호출한다.

`M <= LLONG_MAX`여야 한다. 개별 모듈러의 계산에서도 `p^e`, 시험 나눗셈의 `i * i`, 피 함수 계산의 곱셈, 지수를 보정하는 `100 * φ(mod) + r`이 `ll` 범위에 있어야 한다. 높이 `h`는 저장한 탑의 항 수, `k`는 등록 모듈러 개수, `Q`는 개별 모듈러 최댓값이며 등록 값이 없으면 `Q = 1`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `add(ll v)` | 현재 탑의 맨 위에 `v`를 추가한다. | `O(1)` amortized |
| `add_mod(ll p, ll e)` | 소수 `p`와 음이 아닌 지수 `e`에 대해 `p^e`를 등록한다. `e = 0`이면 `1`을 등록한다. | `O(1 + e)` amortized |
| `add_mod(ll m)` | 양의 `m`을 소인수분해해 각 소수의 거듭제곱을 등록한다. `m = 1`이면 등록할 값이 없다. | `O(1 + √m)` amortized |
| `clear()` | 등록한 항과 모듈러, CRT 결과를 지운다. | `O(1 + h + k)` |
| `build()` | 저장한 탑과 모듈러로 각 나머지와 CRT 결과를 다시 계산한다. | `O(1 + k(1 + h√Q + log(M + 1)))` |
| `ret()` | 전처리 결과를 `const _crt::result&`로 반환한다. 등록 모듈러가 없으면 `0 mod 1`이다. | `O(1)` |

공개 입력 벡터 `arr`와 `mods`에는 각각 탑의 항과 개별 모듈러가 들어 있다. `crt`는 매번 `build()`에서 각 나머지로 다시 채운다. `result`의 `get_value()`와 `get_mod()`는 각각 `[0, M)` 범위의 나머지와 `M`을 `ll`로 반환한다. `inconsistent()`는 CRT의 나머지 조건이 서로 충돌하는지 확인한다. 세 조회는 `O(1)`이다.

높이가 5 이상인 지수 부분 탑은 작은 지수 검사에서 제외된다. `add()`에 양수만 넣으면 중간 항이 모두 2 이상이고 마지막 항은 1 이상이므로, 높이 5에서 가능한 최소 지수도 `2^(2^(2^(2^1))) = 65536`으로 검사 상한 100을 넘는다. 마지막 항이 0이면 이 경계가 성립하지 않는다. 실제로 `[2, 2, 2, 2, 2, 0]`을 `2^17`로 계산하면 올바른 나머지는 `65536`이지만 현재 구현은 `0`을 반환한다. 마지막 두 항이 `a, 0`이면 `a^0 = 1`로 접어 마지막에 1을 등록하면 이 경우를 피할 수 있다.

### 보조 함수

`cur`는 0부터 시작하는 유효한 탑 인덱스다. `tower_le()`의 상한은 `0 <= num < LLONG_MAX`다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `mul_cap(ll a, ll b, ll cap)` | 음이 아닌 `a`, `b`와 양의 `cap`으로 `min(a * b, cap)`을 구해 `i128`로 반환한다. | `O(1)` |
| `pow_cap(ll a, ll b, ll cap)` | `a^b`를 `cap`으로 잘라 반환한다. `a, b >= 0`, `cap > 0`이어야 한다. | `O(1 + log(b + 1))` |
| `pow_mod(ll a, ll b, ll p)` | `a^b mod p`를 반환한다. `b >= 0`, `p > 0`이어야 한다. | `O(1 + log(b + 1))` |
| `cal_phi(ll m)` | 시험 나눗셈으로 양의 `m`의 오일러 피 함수를 계산한다. | `O(1 + √m)` |
| `cal_exact(int cur)` | `arr[cur]`부터 맨 위까지 역순으로 값을 계산한다. 마지막 항은 그대로 쓰고 각 거듭제곱의 상한은 100이다. | `O(1 + h + log(arr.back() + 1))` |
| `tower_le(int cur, ll num)` | `arr[cur]`부터 맨 위까지 항이 네 개 이하일 때 탑이 `num` 이하인지 검사한다. 다섯 개 이상이면 `false`다. | `O(1 + log(num + 1))` |
| `cal(int cur, ll mod)` | `arr[cur]`부터 맨 위까지의 탑을 양의 `mod`로 나눈 나머지를 계산한다. | `O(1 + h√mod)` |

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
```
