# Linear_Algebra.cpp

## Matrix

`_matrix<T = ll>`은 0번부터 시작하는 `n × m` 행렬이다. 원소는 행 순서대로 연속 저장한다. 기본 연산은 `>>matrix`만으로 사용할 수 있다. 랭크, 행렬식, 역행렬은 [Gauss-Jordan Elimination](#gauss-jordan-elimination)에서 구한다. [소스](../Linear_Algebra.cpp#L12) · [VS Code 스니펫 `>>matrix`](../snippets/matrix.code-snippets)

### Matrix API

| 함수 | 동작 | 산술 연산 수 |
| --- | --- | --- |
| `_matrix(int n = 0, int m = 0)`, `clear(int n, int m)` | 모든 원소를 0으로 초기화한다. | `O(nm)` |
| `rows()`, `cols()` | 행 수와 열 수를 각각 반환한다. | `O(1)` |
| `operator[](int i)` | `i`번째 행을 복사 없이 `span<T>`로 반환한다. 상수 행렬에서는 `span<const T>`를 반환한다. | `O(1)` |
| `at(int i, int j)` | 원소의 참조를 반환한다. | `O(1)` |
| `set(int i, int j, const T& v)`, `add(int i, int j, const T& v)` | 원소를 `v`로 바꾸거나 `v`를 더한다. | `O(1)` |
| `id(int n)` | `n`차 단위행렬을 반환한다. | `O(n²)` |
| `+`, `-`, `+=`, `-=`, `==` | 같은 크기의 행렬을 더하거나 빼거나 비교한다. | `O(nm)` |
| `*`, `*=` | 오른쪽의 `m × k` 행렬을 곱한다. | `O(nmk)` |
| `operator*(span<const T> v)` | 길이 `m`인 열벡터를 곱해 길이 `n`인 `vector<T>`를 반환한다. | `O(nm)` |
| `pow(u64 k)` | 정사각 행렬의 `k`제곱을 반환한다. 0제곱은 단위행렬이다. | `O(n³ log k)` |
| `pow_sum(u64 k)` | 정사각 행렬 `A`의 `I + A + … + A^(k-1)`을 반환한다. `k == 0`이면 영행렬이다. | `O(n³ log k)` |
| `out << a` | `T`가 스트림 출력을 지원해야 한다. 원소마다 공백 한 칸, 행마다 줄바꿈을 덧붙인다. | `O(nm)` |
| `transpose()` | 전치행렬을 반환한다. | `O(nm)` |

### 사용 예시

```cpp
_matrix<> a(2, 2);
a[0][0] = a[0][1] = a[1][0] = 1;
vector<ll> v{1, 0};
auto result = a.pow(10) * v; // {F(11), F(10)}
assert(result[0] == 89 && result[1] == 55);
```

모듈러 행렬은 [`>>mint`](Number_Theory.md#modint)를 함께 사용한다. 거듭제곱과 거듭제곱 합은 합성수 모듈러에서도 계산할 수 있다.

```cpp
_matrix<_mint<1000>> a(2, 2);
a.set(0, 0, 6); a.set(0, 1, -4);
a.set(1, 0, 1);
assert(a.at(0, 1).get_value() == 996);
assert(a.pow_sum(2) == _matrix<_mint<1000>>::id(2) + a);
cout << a; // 첫 행은 6 996, 둘째 행은 1 0
```

## Gauss-Jordan Elimination

`_gauss<T = i128>`는 [`_matrix<F>`](#matrix)를 공개 상속한다. 행렬은 `Ax = b`의 계수 `A`를 저장하고 우변 `b`는 별도로 관리한다. 스니펫은 `>>frac`, `>>matrix`, `>>gauss` 순서로 넣는다. [소스](../Linear_Algebra.cpp#L116) · [분수 연산](Number_Theory.md#frac) · [VS Code 스니펫 `>>gauss`](../snippets/gauss.code-snippets)

계수와 우변에는 [`F = _frac_t<T>`](Number_Theory.md#frac)를 쓴다. 부호 있는 정수는 분수로 바꾸고, 분수·실수·`_mint<소수>`는 그대로 계산한다. 분수의 중간값까지 기반 정수 범위에 들어야 한다. 실수는 열에서 절댓값이 가장 큰 피벗을 고르고 절댓값이 `eps` 이하면 0으로 본다.

### 행렬 소거 API

세 함수는 `build()` 없이 계수 행렬만 소거한다. 원본은 유지된다. 이미 `build()`를 호출했다면 `ret().rank()`로 저장된 랭크를 `O(1)`에 읽을 수 있다.

| 함수 | 동작 | 산술 연산 수 |
| --- | --- | --- |
| `rank(ld eps = 1e-12L)` | 랭크를 `int`로 반환한다. | `O(nm · min(n, m))` |
| `det(ld eps = 1e-12L)` | 정사각 행렬의 행렬식을 `F`로 반환한다. | `O(n³)` |
| `inverse(ld eps = 1e-12L)` | 정사각 행렬의 역행렬을 `optional<_matrix<F>>`로 반환한다. 역행렬이 없으면 `nullopt`다. | `O(n³)` |

### 사용 예시

```cpp
_matrix<> a(2, 2);
a.set(0, 0, 2); a.set(0, 1, 1);
a.set(1, 1, 3);

_gauss g(a); // _gauss<ll>로 추론
assert(g.det() == 6 && g.rank() == 2);

auto inv = g.inverse(); // 정수 행렬의 역행렬은 분수로 받는다.
assert(inv && inv->at(0, 1) == _frac<ll>(-1, 6));
```

### 연립방정식 API

`n`은 방정식 수, `m`은 미지수 수다. 행과 열은 0부터 센다. 행 수를 변경할 때는 `_gauss`의 `clear(n, m)` 또는 `make()`를 사용한다. `g[i]`는 계수만 담은 행이다. `get_row(i)`로 받는 확대행렬의 각 행에는 계수 `m`개와 맨 끝에 우변 하나가 들어간다.

| 함수 | 동작 |
| --- | --- |
| `_gauss(const _matrix<T>& mat)` | 계수를 `F`로 변환해 복사하고 우변은 0으로 초기화한다. 원본을 수정해도 복사본은 유지된다. `O(nm)`이다. |
| `_gauss(n, m)`, `clear(n, m)` | 크기를 설정하고 계수와 우변을 0으로 초기화한다. |
| `clear()` | 행 수와 변수 수를 유지하고 계수와 우변을 0으로 초기화한다. |
| `rows()`, `cols()` | 방정식 수와 우변을 제외한 변수 수를 각각 반환한다. |
| `get_row(int cy)` | 계수와 우변을 합쳐 `vector<F>`로 복사해 반환한다. `O(m)`이다. |
| `set_row(int cy, span<const F> v)` | 계수와 우변을 포함한 길이 `m + 1`의 행을 복사한다. |
| `make(span<const span<const F>> v)` | 확대행렬을 복사한다. 모든 행은 같은 길이이며 우변 열을 포함해야 한다. 빈 입력은 방정식과 미지수를 모두 0개로 설정한다. |
| `set(cy, cx, v)`, `set_b(cy, v)` | 계수 또는 우변을 바꾼다. |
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
g.set(0, 0, 2); g.set(0, 1, 1); g.set_b(0, 5);
g.set(1, 0, 1); g.set(1, 1, -1); g.set_b(1, 1);
g.build();

const auto& r = g.ret();
assert(r.unique());
assert(r.get_value()[0] == 2 && r.get_value()[1] == 1);

g.clear(1, 2);
g.set(0, 0, 1); g.set(0, 1, 2); g.set_b(0, 5); // x + 2y = 5
g.build(true);
const auto& ans = g.ret();
assert(ans.multiple() && ans.rank() == 1 && ans.free_count() == 1);
const auto& v = ans.get_basis()[0];
assert(v[0] == -2 && v[1] == 1); // 모든 해는 (5, 0) + t * (-2, 1)
```

```cpp
_gauss<_mint<7>> g(1, 1); // >>mint 필요
g.set(0, 0, 2); g.set_b(0, 1);
g.build();
assert(g.ret().get_value()[0] == 4); // 2 × 4 ≡ 1 (mod 7)
```

## GF2

`_gf2<m>`은 원소가 0 또는 1인 GF(2)에서 연립방정식 `A v = b`를 가우스-조르당 소거법으로 푼다. 변수 개수 `m`은 컴파일 시 정하고, 방정식 개수 `n`은 생성자, `clear(n)` 또는 `make(v)`로 정한다. 행과 변수의 인덱스는 0부터 시작한다. [소스](../Linear_Algebra.cpp#L272) · [VS Code 스니펫 `>>gf2`](../snippets/gf2.code-snippets)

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

<a name="xor_basis"></a>

## XOR Basis

`_xor_basis<N = 64>`는 삽입한 `u64` 값의 부분집합으로 만들 수 있는 XOR 값들을 선형 기저로 관리한다. 빈 부분집합의 XOR은 0이며, 랭크가 `r`이면 서로 다른 값이 `2^r`개다. [소스](../Linear_Algebra.cpp#L350) · [VS Code 스니펫 `>>xor_basis`](../snippets/xor_basis.code-snippets)

### XOR Basis API

`u64`는 `uint64_t`이고 비트 폭 `N`은 `0 <= N <= 64`이다. `insert()`에 넘기는 값은 하위 `N`비트에 들어가야 하며, 호출자가 이 조건을 보장한다. `N = 0`이면 삽입할 수 있는 값과 만들 수 있는 값은 모두 0뿐이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_xor_basis()` | 랭크가 0인 빈 기저를 생성한다. | `O(N)` |
| `clear()` | 기존 기저를 비우고 랭크를 0으로 만든다. | `O(N)` |
| `insert(u64 x)` | `x`를 추가해 랭크가 증가하면 `true`, 이미 만들 수 있으면 `false`를 반환한다. | `O(N)` |
| `merge(const _xor_basis& ot)` | 같은 폭의 두 기저가 생성하는 공간의 합을 현재 기저에 저장한다. 자기 자신도 넘길 수 있다. | `O(N²)` |
| `can_make(u64 x)` | `x`를 부분집합의 XOR로 만들 수 있는지 확인한다. `N`비트 범위 위에 1이 있으면 `false`다. | `O(N)` |
| `max_xor(u64 x = 0)` | 만들 수 있는 값 `v`에 대해 `x ^ v`의 최댓값을 `u64`로 반환한다. `x`의 상위 비트는 결과에 그대로 남는다. | `O(N)` |
| `min_xor(u64 x = 0)` | 만들 수 있는 값 `v`에 대해 `x ^ v`의 최솟값을 `u64`로 반환한다. `x`의 상위 비트는 결과에 그대로 남는다. | `O(N)` |
| `kth(u64 k)` | 서로 다른 XOR 값을 부호 없는 오름차순으로 놓았을 때 인덱스 `k`의 값을 `optional<u64>`로 반환한다. `k = 0`은 0에 대응하며, `k >= 2^r`이면 `nullopt`다. 랭크가 64이면 모든 `u64` 인덱스가 유효하다. | `O(N)` |
| `index(u64 x)` | `x`의 0부터 시작하는 순위를 `optional<u64>`로 반환한다. 만들 수 없으면 `nullopt`다. | `O(N)` |
| `less(u64 x)` | 만들 수 있는 서로 다른 XOR 값 중 `x`보다 작은 값의 개수를 `u64`로 반환한다. | `O(N)` |
| `get_basis()` | 피벗별 기저 배열을 `const array<u64, N>&`로 반환한다. `i`번째 칸에는 최상위 1비트가 `i`인 기저 벡터가 들어가며, 빈 칸의 값은 0이다. | `O(1)` |
| `rank()` | 기저 벡터의 개수를 `int`로 반환한다. | `O(1)` |

### 사용 예시

```cpp
_xor_basis<3> basis;
bool added = basis.insert(6);
assert(added);
basis.insert(5);
assert(basis.rank() == 2 && basis.can_make(3)); // 6 XOR 5 = 3
assert(basis.kth(0) == 0 && basis.kth(2) == 5 && !basis.kth(4));
assert(basis.index(5) == 2 && !basis.index(4)); // 0, 3, 5, 6
assert(basis.less(4) == 2 && basis.less(8) == 4);
assert(basis.max_xor(8) == 14 && basis.min_xor(8) == 8);

_xor_basis<3> other;
other.insert(1);
basis.merge(other);
assert(basis.rank() == 3 && basis.kth(7) == 7);
```
