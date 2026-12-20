# Combinatorics.cpp

`multinomial(v)`는 종류별 개수가 `v`일 때 서로 다른 배열의 수 `n! / (v[0]! ⋯ v[L-1]!)`를 구한다. `L`은 수열 길이, `n`은 개수의 합이다. 음수가 있으면 `0`, 빈 수열이면 `1`을 각 모듈러로 나눈 값을 사용한다.

## Comb

`_comb<mod>`는 팩토리얼 테이블로 조합과 순열을 계산한다. `mod`는 소수여야 하며 기본값은 `998244353`이다. 조회 결과는 `[0, mod)`의 `u64`다. 스니펫은 `>>mint` 다음에 `>>comb`를 넣는다. [소스](../Combinatorics.cpp#L14) · [VS Code 스니펫 `>>comb`](../snippets/comb.code-snippets)

### Comb API

`N`은 가장 최근에 전처리한 상한이다. 테이블은 `O(N + 1)` 공간을 쓴다. 표에 적힌 예외 반환 조건을 제외하면 `comb()`·`perm()`·`factorial()`·`inv_factorial()`의 `n`은 `[0, N]`이어야 한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_comb(int n = 0)` | 생성과 함께 `build(n)`을 호출한다. | `O(n + log mod)` |
| `build(int n)` | `0`부터 `n`까지 다시 전처리한다. `0 <= n < mod`여야 한다. | `O(n + log mod)` |
| `comb(int n, int r)` | 조합 `nCr`을 반환한다. `n < 0`, `r < 0`, `r > n`이면 `0`이다. | `O(1)` |
| `perm(int n, int r)` | 순열 `nPr`을 반환한다. `n < 0`, `r < 0`, `r > n`이면 `0`이다. | `O(1)` |
| `multicomb(int n, int r)` | `n`종에서 `r`개를 중복 선택하는 수를 반환한다. 음수 인자면 `0`이고, `n == 0`이면 `r == 0`일 때만 `1`이다. 그 외에는 `comb(n + r - 1, r)`로 계산하며 `n + r - 1 <= N`이어야 한다. | `O(1)` |
| `multinomial(span<const int> v)` | 다항계수를 반환한다. 모든 항이 음이 아니면 `n <= N`이어야 한다. | `O(L)` |
| `catalan(int n)` | `n`번째 카탈란 수를 반환한다. `n < 0`이면 `0`이고, 그 외에는 `2n <= N`이어야 한다. | `O(1)` |
| `factorial(int n)` | `n!`을 반환한다. | `O(1)` |
| `inv_factorial(int n)` | `n!`의 모듈러 역원을 반환한다. | `O(1)` |

### 사용 예시

```cpp
_comb<7> table(6); // 0!부터 6!까지 전처리
assert(table.comb(5, 2) == 3);      // 10 mod 7
assert(table.perm(5, 2) == 6);      // 20 mod 7
assert(table.catalan(0) == 1 && table.catalan(3) == 5); // 괄호 3쌍을 올바르게 배치하는 방법은 5가지
assert(table.multicomb(3, 4) == 1); // C(6, 4) mod 7

vector<int> counts{1, 3, 2}; // BANANA의 B, A, N 개수
assert(table.multinomial(counts) == 4); // 60 mod 7
assert(table.factorial(4) == 3);
assert(table.inv_factorial(4) == 5); // 3 * 5 mod 7 == 1
```

## Lucas

`_lucas`는 소수 `mod`로 조합과 순열을 계산한다. `n`과 `r`은 `ll`이고 전처리 공간은 `O(mod)`라 `n`이 크고 `mod`가 작을 때 쓰기 좋다. 조회 결과는 `[0, mod)`의 `int`다. [소스](../Combinatorics.cpp#L63) · [VS Code 스니펫 `>>lucas`](../snippets/lucas.code-snippets)

### Lucas API

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_lucas()` | 전처리 전 상태로 생성한다. 조합·순열을 조회하기 전에 `build(mod)`를 호출한다. | `O(1)` |
| `_lucas(int mod)` | 생성과 함께 `build(mod)`를 호출한다. | `O(mod)` |
| `build(int mod)` | 소수 `mod >= 2`를 받아 다시 전처리한다. | `O(mod)` |
| `get_mod()` | 현재 모듈러를 반환한다. 전처리 전에는 `0`이다. | `O(1)` |
| `comb(ll n, ll r)` | 조합 `nCr`을 반환한다. 음수 인자 또는 `r > n`이면 `0`이다. | `O(log_mod(min(r, n - r)))` |
| `perm(ll n, ll r)` | 순열 `nPr`을 반환한다. 음수 인자, `r > n` 또는 `r > n % mod`이면 `0`이다. | `O(1)` |
| `multicomb(ll n, ll r)` | `n`종에서 `r`개를 중복 선택하는 수를 반환한다. 음수 인자면 `0`이고, `n == 0`이면 `r == 0`일 때만 `1`이다. 그 외에는 `n + r - 1`이 `LLONG_MAX`를 넘어도 `C(n + r - 1, r)`을 계산한다. | `O(log_mod(min(r, n - 1)))` |
| `multinomial(span<const ll> v)` | 다항계수를 반환한다. 합계는 `i128`로 계산한다. | `O(L log_mod(n))` |
| `catalan(ll n)` | `n`번째 카탈란 수를 반환한다. `n < 0`이면 `0`이다. | `O(log_mod(n))` |

### 사용 예시

```cpp
_lucas table(7); // 소수 7로 전처리
assert(table.comb(10, 3) == 1); // 120 mod 7
assert(table.comb(1'000'000'000'000LL, 1) == 1); // n mod 7
assert(table.perm(10, 3) == 6); // 10 * 9 * 8 mod 7
assert(table.perm(10, 4) == 0); // 10 * 9 * 8 * 7에는 7이 포함된다.
assert(table.catalan(6) == 6); // 132 mod 7
assert(table.multicomb(4, 3) == 6); // C(6, 3) mod 7
assert(table.multicomb(2, LLONG_MAX) == 1); // 2^63 mod 7

assert(table.multinomial(array{1LL, 3LL, 2LL}) == 4); // 60 mod 7
table.build(5); // 모듈러를 바꾸고 다시 전처리
assert(table.comb(10, 3) == 0);
```

<a name="comb_crt"></a>

## Comb CRT

`_comb_crt`는 등록한 소수 거듭제곱 `p^e`의 최소공배수 `M`을 모듈러로 사용한다. 같은 소수는 가장 큰 지수만 저장한다. 등록한 인수가 없으면 `M = 1`이다. 스니펫은 `>>dynamic_mint`, `>>crt`, `>>lucas`를 준비한 뒤 `>>comb_crt`를 넣는다. [소스](../Combinatorics.cpp#L131) · [VS Code 스니펫 `>>comb_crt`](../snippets/comb_crt.code-snippets)

### Comb CRT API

`k`는 서로 다른 소수의 개수다. 소수별 최대 지수로 구한 `p^e`의 합을 `S`라 할 때 공간은 `O(S)`다. 인수를 등록하거나 지운 뒤에는 `build()`를 호출하고 조회한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `add(int p, int e)` | 소수 `p`의 거듭제곱 `p^e`를 등록한다. `e <= 0`이면 건너뛴다. | 기대 `O(1)` amortized |
| `build()` | 소수 거듭제곱별 테이블과 CRT 병합 계수를 다시 계산한다. 각 `p^e < INT_MAX`이고 `M <= LLONG_MAX`여야 한다. | `O(S)` |
| `comb(ll n, ll r)` | 조합 `nCr`의 나머지를 담은 `result`를 반환한다. 음수 인자 또는 `r > n`이면 나머지는 `0`이다. | `O(k log n + log M)` |
| `perm(ll n, ll r)` | 순열 `nPr`의 나머지를 담은 `result`를 반환한다. 음수 인자 또는 `r > n`이면 나머지는 `0`이다. | `O(k log n + log M)` |
| `multicomb(ll n, ll r)` | `n`종에서 `r`개를 중복 선택하는 수의 나머지를 담은 `result`를 반환한다. 음수 인자면 나머지는 `0`이고, `n == 0`이면 `r == 0`일 때만 `1 mod M`이다. 그 외에는 `n + r - 1`이 `LLONG_MAX`를 넘어도 `C(n + r - 1, r)`을 계산한다. | `O(k log(n + r) + log M)` |
| `multinomial(span<const ll> v)` | 다항계수의 나머지를 담은 `result`를 반환한다. 합계는 `i128`로 계산한다. | `O(kL log n + log M)` |
| `catalan(ll n)` | `n`번째 카탈란 수의 나머지를 담은 `result`를 반환한다. `n < 0`이면 나머지는 `0`이다. | `O(k log n + log M)` |
| `clear()` | 등록한 인수와 테이블을 모두 지운다. | `O(S)` |

### Result API

`result`는 [`_crt::result`](Number_Theory.md#result-api)다. 조회에서 값으로 반환하므로 테이블을 다시 전처리해도 이미 받은 결과는 유지된다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `get_value()` | 계산 결과의 나머지를 `[0, M)` 범위의 `ll`로 반환한다. | `O(1)` |
| `get_mod()` | 최종 모듈러 `M`을 `ll`로 반환한다. | `O(1)` |
| `inconsistent()` | 합칠 수 없는 나머지 조건이면 `true`다. 입력 조건을 만족하는 `_comb_crt` 조회에서는 `false`다. | `O(1)` |

### 사용 예시

```cpp
_comb_crt table;
table.add(2, 2);
table.add(2, 3);
table.add(3, 2);
table.build(); // lcm(4, 8, 9) = 72

auto result = table.comb(10, 4);
assert(result.get_mod() == 72);
assert(result.get_value() == 66); // 210 mod 72
assert(table.multinomial(array{1LL, 3LL, 2LL}).get_value() == 60);
assert(table.catalan(6).get_value() == 60); // 132 mod 72
assert(table.multicomb(2, LLONG_MAX).get_value() == 8); // 2^63 mod 72

constexpr ll n = 1'000'000'000'000LL;
auto large = table.comb(n, n - 1); // 같은 테이블로 큰 n과 r을 조회
assert(large.get_value() == n % 72);

table.add(5, 1);
table.build(); // 인수를 추가했으니 다시 전처리
auto next = table.comb(10, 4);
assert(next.get_mod() == 360 && next.get_value() == 210);
assert(result.get_mod() == 72 && result.get_value() == 66); // 이전 결과는 유지된다
```
