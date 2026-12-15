# Geometry.cpp

## CCW

`_ccw`는 세 점 `a`, `b`, `c`의 방향을 판정한다. `ret()`은 `a → b`를 기준으로 `c`가 왼쪽이면 `1`(반시계), 오른쪽이면 `-1`(시계), 일직선이면 `0`을 반환한다. [소스](../Geometry.cpp#L14) · [VS Code 스니펫 `>>ccw`](../snippets/ccw.code-snippets)

### CCW API

`pll`은 `pair<ll, ll>`이다. 좌표 차이는 `i128`로 계산하며, 외적을 계산하는 두 곱과 그 차이도 `i128` 범위에 있어야 한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `cross(pll a, pll b, pll c)` | `(b - a) × (c - a)`를 `i128`로 반환한다. 절댓값은 삼각형 넓이의 두 배다. | `O(1)` |
| `cross(ll x1, ll y1, ll x2, ll y2, ll x3, ll y3)` | 세 점의 좌표를 순서대로 받아 같은 외적을 구한다. | `O(1)` |
| `ret(pll a, pll b, pll c)` | 외적의 부호를 `int` 값 `1`, `-1`, `0`으로 반환한다. 둘 이상의 점이 같아도 `0`이다. | `O(1)` |
| `ret(ll x1, ll y1, ll x2, ll y2, ll x3, ll y3)` | 세 점의 좌표를 순서대로 받아 방향을 판정한다. | `O(1)` |

### 사용 예시

```cpp
pll a{0, 0}, b{4, 0}, c{1, 3};
assert(_ccw::ret(a, b, c) == 1);  // 반시계
assert(_ccw::ret(a, c, b) == -1); // 점 순서를 뒤집으면 시계
assert(_ccw::cross(a, b, c) == 12); // 넓이의 두 배

assert(_ccw::ret(0, 0, 4, 0, 8, 0) == 0); // 선분 밖의 점도 같은 직선 위에 있으면 0
```

<a name="angle_sort"></a>

## Angle Sort

`_angle_sort`는 기준점 `center`에서 오른쪽을 가리키는 방향부터 점을 각도순으로 정렬한다. 기본은 반시계 방향이며, `is_clock = true`이면 시계 방향이다. 기준점과 같은 점은 맨 앞에 오고, 같은 방향의 점은 가까운 순서로 놓인다. [소스](../Geometry.cpp#L339) · [VS Code 스니펫 `>>angle_sort`](../snippets/angle_sort.code-snippets)

### Angle Sort API

`>>vec`을 먼저 넣는다. 점과 기준점은 같은 `_vec<T>`를 사용한다. 좌표 차이와 외적·내적은 `T`로 계산하므로 큰 정수 좌표에는 `_vec<>`(`i128`)를 권장한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `cmp(_vec<T> center = {}, bool is_clock = false)` | 기준점을 복사한 비교 함수를 반환한다. 기본 기준점은 원점이다. | 생성·비교 각각 `O(1)` |
| `sort(R&& arr, ranges::range_value_t<R> center = {}, bool is_clock = false)` | `vector`, 배열, `span`, `_polygon` 등을 제자리에서 정렬한다. | `O(n log n)` |
| `is_same(_vec<T> a, _vec<T> b, _vec<T> center = {})` | 기준점에서 본 두 점이 같은 방향이면 `true`다. 어느 한 점이 기준점과 같거나 서로 반대 방향이면 `false`다. | `O(1)` |

### 사용 예시

```cpp
vector<_vec<>> points{{0, -1}, {2, 0}, {-1, 0}, {0, 1}, {1, 0}, {0, 0}};
_angle_sort::sort(points); // 원점 기준 반시계 방향
assert((points == vector<_vec<>>{{0, 0}, {1, 0}, {2, 0}, {0, 1}, {-1, 0}, {0, -1}}));
assert(_angle_sort::is_same(points[1], points[2])); // 오른쪽 방향이 같다.
assert(!_angle_sort::is_same(points[0], points[1])); // 기준점에는 방향이 없다.

array<_vec<>, 4> shifted{{{1, 4}, {0, 3}, {2, 3}, {1, 2}}};
auto cmp = _angle_sort::cmp({1, 3}, true);
ranges::sort(shifted, cmp); // (1, 3) 기준으로 오른쪽, 아래쪽, 왼쪽, 위쪽
assert((shifted == array<_vec<>, 4>{{{2, 3}, {1, 2}, {0, 3}, {1, 4}}}));
```

볼록 다각형의 꼭짓점이 순서 없이 주어지면 내부의 점을 기준으로 정렬한다. 이 예시에서는 꼭짓점 좌표의 평균을 쓴다. 각도 정렬만으로 임의의 오목 다각형 경계를 복원할 수는 없다.

```cpp
using G = _polygon<_frac<>>;
G c;
c.add(11, -2); c.add(10, -3);
c.add(10, -2); c.add(11, -3);

G::point center;
for(const auto& p : c) center += p;
center /= c.size(); // (21/2, -5/2)
_angle_sort::sort(c, center);
assert(c.signed_area2() == 2);
_angle_sort::sort(c, center, true);
assert(c.signed_area2() == -2);
```

<a name="li"></a>

<a name="linear_intersection"></a>

## Linear Intersection

`_li`는 정수 좌표 선분의 교차 유형과 점의 선분 포함 여부를 판정한다. 스니펫은 `>>ccw` 다음에 `>>li`를 넣는다. [소스](../Geometry.cpp#L37) · [VS Code 스니펫 `>>li`](../snippets/li.code-snippets)

### Linear Intersection API

선분의 두 끝점은 어느 순서로 넣어도 된다. 끝점이 같으면 선분은 점 하나를 나타낸다. 좌표의 계산 범위는 `_ccw`와 같다. [CCW](#ccw)

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `ccw(const pll& v1, const pll& v2, const pll& v3)` | `_ccw::ret()`으로 세 점의 방향을 `1`, `-1`, `0`으로 반환한다. | `O(1)` |
| `on_segment(pll a, pll b, pll p)` | 점 `p`가 선분 `ab` 위에 있으면 `true`다. 끝점도 포함한다. | `O(1)` |
| `on_segment(pair<pll, pll> a, pll p)` | `a.first`와 `a.second`를 끝점으로 사용해 `p`의 포함 여부를 판정한다. | `O(1)` |
| `intersect(pll av1, pll av2, pll bv1, pll bv2)` | 두 선분의 끝점 네 개를 받아 교차 유형을 `result`로 반환한다. | `O(1)` |
| `intersect(pair<pll, pll> a, pair<pll, pll> b)` | 두 선분을 끝점 쌍으로 받아 교차 유형을 `result`로 반환한다. | `O(1)` |

### Result API

`result.type`으로 교차 유형을 읽는다. `intersects()`는 공통점이 하나 이상이면 `true`다. 모든 조회는 `O(1)`이다.

| `type` | 동작 | 확인 함수 |
| --- | --- | --- |
| `kind::none` (`0`) | 공통점이 없다. | `!intersects()` |
| `kind::touch` (`1`) | 공통점이 하나이고 그 점이 적어도 한 선분의 끝점이다. 점 선분이 다른 선분에 포함되는 경우도 해당한다. | `touches()` |
| `kind::cross` (`2`) | 공통점이 하나이고 두 선분 모두에서 내부에 있다. | `proper()` |
| `kind::overlap` (`3`) | 양의 길이를 갖는 구간을 공유한다. | `overlaps()` |

### 사용 예시

```cpp
using segment = pair<pll, pll>;
segment a{{0, 0}, {4, 0}};
segment crossing{{2, -1}, {2, 1}};
segment touching{{2, 0}, {2, 1}};
segment overlap{{2, 0}, {6, 0}};
segment disjoint{{5, 0}, {6, 0}};
segment point{{2, 0}, {2, 0}};

assert(_li::on_segment(a, {4, 0})); // 끝점도 포함
assert(_li::intersect(a, crossing).type == _li::kind::cross);
assert(_li::intersect(a, touching).touches()); // T자로 닿음
assert(_li::intersect(a, overlap).overlaps());
assert(!_li::intersect(a, disjoint).intersects());
assert(_li::intersect(a, point).touches());
```

## Frac

`_frac<T = i128>`은 분모가 양수인 기약분수를 저장한다. `T`는 부호 있는 정수 타입이고, `0`은 항상 `0/1`로 저장한다. [소스](../Geometry.cpp#L76) · [VS Code 스니펫 `>>frac`](../snippets/frac.code-snippets)

### Frac API

`_frac_t<T>`는 부호 있는 정수 `T`를 `_frac<T>`로 바꾸고 분수 타입은 그대로 유지한다.

`A`와 `B`는 서로 다른 정수 타입이어도 된다. 입력값과 정규화 및 연산 중의 부호 변경, 절댓값, 곱셈 등 모든 중간값이 `T` 범위에 있어야 한다. 표에서 `M`은 해당 연산의 `gcd`에 넘기는 정수의 최대 크기다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_frac(A p = 0, B q = 1)` | `p/q`를 정규화해 생성한다. `q != 0`이어야 한다. | `O(log M)` |
| `set(A p, B q)` | 값을 `p/q`로 바꾸고 정규화한다. `q != 0`이어야 한다. | `O(log M)` |
| `num()` | 정규화된 분자를 `T`로 반환한다. | `O(1)` |
| `den()` | 정규화된 분모를 `T`로 반환한다. | `O(1)` |
| `to_ld()`, `explicit operator ld()` | 분수의 근삿값을 `long double`로 반환한다. `(ld)a`처럼 명시적으로 변환할 수 있다. | `O(1)` |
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
assert(a < 0);

_frac<ll> b(2, 3), c(5, 6);
assert(b + c == _frac<ll>(3, 2));
assert(b * c == _frac<ll>(5, 9));
assert(c.inv() == _frac<ll>(6, 5));
assert(b.pow(3) == _frac<ll>(8, 27));

a.set(0, -5);
assert(a == 0 && a.den() == 1); // 0/1
```

<a name="ch"></a>

## Convex Hull

`_ch<T = i128>`는 점 집합의 볼록 껍질을 구한다. 스니펫은 `>>frac`, `>>vec`, `>>polygon`, `>>ch` 순서로 넣는다. [소스](../Geometry.cpp#L1039) · [VS Code 스니펫 `>>ch`](../snippets/ch.code-snippets)

### Convex Hull API

`_ch<T>`는 [Polygon](#polygon)을 public 상속한다. `build()` 후 `size()`, `area()`, `area_ld()`, `perimeter()` 등은 볼록 껍질을 기준으로 계산한다. 꼭짓점 순회는 읽기 전용이다. `normalize()`는 비공개이며, 부모 타입을 통해 꼭짓점을 수정하면 원본 ID와의 대응이 깨질 수 있다.

꼭짓점은 `(x, y)`의 사전순 최솟값부터 반시계 순서로 저장하며, 시작점을 끝에 반복하지 않는다. 변 위의 중간 점은 제외하고, 중복 좌표에는 가장 먼저 넣은 점의 ID를 남긴다. 빈 입력이면 결과도 비어 있고, 서로 다른 좌표가 하나면 그 점 하나, 서로 다른 좌표가 모두 일직선 위에 있으면 양 끝점만 남긴다.

`point`는 `_vec<T>`다. 분수 좌표에는 `_ch<_frac<>>`를 사용한다. `ret()`과 `idx()`는 첫 조회 전과 입력이 바뀔 때마다 `build()`한 뒤에 호출한다. 좌표 차이와 외적의 중간값은 `T` 범위에 있어야 한다. 표에서 `n`은 보관 중인 점 개수, `m`은 새 입력의 점 개수, `h`는 볼록 껍질의 꼭짓점 개수다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_ch()` | 빈 점 집합을 생성한다. | `O(1)` |
| `_ch(span<const point> v)` | 입력을 복사한다. 조회 전 `build()`를 호출한다. | `O(m)` |
| `clear()` | 입력과 결과를 비우고 다음 ID를 `0`으로 되돌린다. | `O(n)` |
| `make(span<const point> v)` | 입력 전체를 복사해 교체하고 ID를 `v`의 0 기반 위치로 부여한다. 볼록 껍질을 얻으려면 이어서 `build()`를 호출한다. `ret()`의 전체나 일부도 입력으로 넘길 수 있다. | `O(n + m)` |
| `add(const point& a)` | 점을 추가하고 그 점의 0 기반 ID를 `int`로 반환한다. 중복 좌표를 추가해도 새 ID를 부여한다. | `O(1)` amortized |
| `add(const T& x, const T& y)` | 두 좌표를 따로 받아 같은 방식으로 점을 추가한다. | `O(1)` amortized |
| `build(span<const point> v)` | `make(v)` 후 바로 볼록 껍질을 계산한다. ID는 새 입력 순서로 다시 부여한다. | `O(n + m log m)` |
| `build()` | 저장된 입력을 보존하고 볼록 껍질을 다시 계산한다. | `O(n log n)` |
| `locate(const point& p)` | 볼록 껍질에서 점의 위치를 판정한다. 꼭짓점이 3개 미만이면 `location::outside`다. | `O(log h)` |
| `contains(const point& p)` | 점이 내부 또는 경계에 있으면 `true`다. 꼭짓점이 3개 미만이면 `false`다. | `O(log h)` |
| `ret()` | 꼭짓점 좌표를 `const vector<point>&`로 반환한다. | `O(1)` |
| `idx()` | `ret()`과 같은 순서로 원본 입력 ID를 `const vector<int>&`로 반환한다. | `O(1)` |

### 사용 예시

```cpp
vector<_vec<>> points{{2, 0}, {0, 0}, {4, 0}, {4, 3}, {0, 3}, {0, 0}};
_ch<> hull;
hull.build(points);
assert((hull.ret() == vector<_vec<>>{{0, 0}, {4, 0}, {4, 3}, {0, 3}}));
assert(hull.area() == 12 && hull.contains({2, 1}));
assert(hull.idx()[0] == 1); // (0, 0)의 최초 ID

int id = hull.add(5, 0);
hull.build(); // 추가한 점을 반영
assert(id == 6 && hull.idx()[1] == id);
```

<a name="mod_matrix"></a>

## Mod Matrix

`_mod_matrix<mod = 998244353>`은 고정 모듈러로 행렬의 덧셈, 뺄셈, 곱셈과 거듭제곱을 계산한다. `mod`는 양의 컴파일 타임 `u64` 값이며 합성수와 `1`도 쓸 수 있다. 원소 타입 `mint`는 `_mint<mod>`의 별칭이다. 스니펫은 `>>mint` 다음에 `>>mod_matrix`를 넣는다. [소스](../Geometry.cpp#L155) · [VS Code 스니펫 `>>mod_matrix`](../snippets/mod_matrix.code-snippets) · [VS Code 스니펫 `>>mint`](../snippets/mint.code-snippets)

### Mod Matrix API

`n`과 `m`은 행과 열의 개수다. 차원과 인덱스는 `int`이며, 차원은 각각 `0` 이상이어야 한다. 원소에 접근할 때는 `0 <= i < n`, `0 <= j < m`이어야 하며 인덱스는 검사하지 않는다. 행렬은 `O(nm)` 공간을 쓰며 생성 직후부터 조회하고 수정할 수 있다.

`at(i, j)`는 원소 자체의 참조를 반환한다. `set()`과 `add()`는 음수와 `u64` 전체 범위를 지원한다. 저장된 나머지는 `a.at(i, j).get_value()`로 읽을 수 있다. `set`, `add`, `+=`, `-=`는 기존 원소 참조를 유지한다. `clear`와 `*=`를 호출한 뒤에는 원소 참조를 다시 얻어야 한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_mod_matrix()` | `0 × 0` 행렬을 생성한다. | `O(1)` |
| `_mod_matrix(int n, int m)` | 모든 원소가 `0`인 `n × m` 행렬을 생성한다. | `O(nm)` |
| `clear(int n, int m)` | 크기를 `n × m`으로 정하고 모든 원소를 `0`으로 채운다. 크기가 같아도 초기화한다. | `O(nm)` |
| `rows()` | 행의 개수를 `int`로 반환한다. | `O(1)` |
| `cols()` | 열의 개수를 `int`로 반환한다. | `O(1)` |
| `at(int i, int j)` | `mint&`를 반환한다. `const` 행렬에서는 `const mint&`를 반환한다. | `O(1)` |
| `set(int i, int j, i128 v)` | `v`를 `[0, mod)`로 정규화해 대입한다. | `O(1)` |
| `add(int i, int j, i128 v)` | 원소에 `v`를 더하고 `mod`로 정규화한다. | `O(1)` |
| `id(int n)` | `n × n` 항등행렬을 반환하는 정적 함수다. 대각 원소는 `1 % mod`다. | `O(n²)` |
| `pow(u64 k)` | 정사각 행렬의 `k`제곱을 이진 거듭제곱으로 구한다. `k == 0`이면 `id(n)`을 반환한다. | `O(n³ log k)`, `k <= 1`이면 `O(n²)` |
| `pow_sum(u64 k)` | 정사각 행렬 `A`의 거듭제곱 합 `I + A + … + A^(k-1)`을 반환한다. `k == 0`이면 영행렬이다. | `O(n³ log k)`, `k <= 1`이면 `O(n²)` |
| `transpose()` | 새 `m × n` 전치행렬을 반환한다. | `O(n + nm)` |
| `out << a` | 행별로 원소를 출력한다. 각 원소 뒤에 공백 한 칸, 각 행 뒤에 줄바꿈을 쓰고 스트림을 반환한다. | `O(n + nm)` |

### 산술과 비교

산술과 비교는 같은 `mod`의 행렬끼리 한다. 아래에서 `a`는 `n × m`이고, 곱셈의 `b`는 `m × p`다. 곱셈은 왼쪽 행렬에서 값이 `0`인 원소의 곱을 건너뛴다. `s`는 왼쪽 행렬의 0이 아닌 원소 수다. 덧셈·뺄셈·곱셈과 `pow()`, `pow_sum()`의 차원 조건은 `assert`로 확인하므로 호출자가 맞춰야 한다.

| 연산 | 동작 | 시간 |
| --- | --- | --- |
| `a + b`, `a - b` | 같은 크기의 두 행렬의 합이나 차를 새 행렬로 반환한다. | `O(nm)` |
| `a += b`, `a -= b` | 같은 크기의 `b`를 `a`에 더하거나 빼고 `a`의 참조를 반환한다. `b`가 `a`와 같은 객체여도 된다. | `O(nm)` |
| `a * b` | `n × m` 행렬과 `m × p` 행렬을 곱해 새 `n × p` 행렬을 반환한다. `m == 0`이면 모든 원소가 `0`이다. | `O(n + nm + np + sp)` |
| `a *= b` | `a`를 `n × p` 곱으로 바꾸고 `a`의 참조를 반환한다. 정사각 행렬이면 `a *= a`도 가능하다. | `O(n + nm + np + sp)` |
| `a == b`, `a != b` | 두 행렬의 행 수, 열 수, 각 원소를 비교한다. 원소가 없는 행렬도 크기에 따라 구분한다. | `O(nm)` |

### 사용 예시

```cpp
using matrix = _mod_matrix<7>;
matrix a(1, 2), b(2, 1);
a.set(0, 0, 12);
a.set(0, 1, -1); // -1 mod 7 = 6
b.set(0, 0, 2);
b.add(1, 0, 1);

a *= b; // (12 × 2 - 1) mod 7 = 2
assert(a.rows() == 1 && a.cols() == 1 && a.at(0, 0) == 2);
assert(a.pow(3) == matrix::id(1));
assert(a.pow_sum(2).at(0, 0) == 3); // 1 + 2
assert(a.pow_sum(0) == matrix(1, 1)); // 빈 합

a.clear(1, 1); // 같은 크기여도 원소는 0으로 초기화
assert(a.at(0, 0) == 0);
```

## Line

`_line<T = i128>`은 직선을 `y = ax + b` 또는 `x = c`로 나타낸다. 기울기, 절편, 함수값과 교점 좌표는 분수로 계산한다. 스니펫은 `>>frac`, `>>vec`, `>>line` 순서로 넣는다. [소스](../Geometry.cpp#L375) · [VS Code 스니펫 `>>line`](../snippets/line.code-snippets) · [분수](#frac) · [벡터](#vec)

### Line API

`point`는 입력 좌표를 담는 `_vec<T>`, `exact`는 분수 좌표를 담는 `_vec<frac>`이다. 부호 있는 정수 `T`를 쓰면 `frac`은 `_frac<T>`이고, 분수 좌표를 쓰면 `frac`은 `T`다. 좌표 차이와 분수 연산의 중간값은 기반 정수 타입 범위에 들어야 한다. 표에서 `M`은 해당 연산의 `gcd`에 넘기는 정수의 최대 크기다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_line()` | 직선 `y = 0`을 생성한다. | `O(1)` |
| `_line(const point& p1, const point& p2)` | 두 점을 지나는 직선을 생성한다. x좌표가 같으면 같은 점을 두 번 넘긴 경우까지 포함해 그 x좌표의 수직선을 만든다. | `O(log M)`, 수직선은 `O(1)` |
| `_line::from_slope(const frac& slope, const point& p)` | 기울기가 `slope`이고 점 `p`를 지나는 직선을 생성한다. | `O(log M)` |
| `_line::vertical(const T& x)` | 주어진 x좌표를 지나는 수직선을 생성한다. | `O(1)` |
| `parallel(const point& p)` | `p`를 지나는 평행선을 반환한다. `p`가 직선 위에 있으면 같은 직선이다. | `O(log M)` |
| `perpendicular(const point& p)` | `p`를 지나며 원래 직선과 직각을 이루는 직선을 반환한다. | `O(log M)` |
| `is_vertical()` | 수직선이면 `true`를 반환한다. | `O(1)` |
| `slope()` | 기울기를 `const frac&`로 반환한다. 수직선이 아닌 경우에 호출한다. | `O(1)` |
| `intercept()` | y절편을 `const frac&`로 반환한다. 수직선이 아닌 경우에 호출한다. | `O(1)` |
| `vertical_x()` | 수직선의 x좌표를 `const T&`로 반환한다. 수직선에만 호출한다. | `O(1)` |
| `direction()` | 약분한 방향 벡터를 `_vec<T>`로 반환한다. 입력 순서와 무관하게 x성분은 양수이고, 수직선이면 `(0, 1)`이다. | `O(1)` |
| `project(const exact& p)` | `p`에서 직선에 내린 수선의 발을 `exact`로 반환한다. | `O(log M)` |
| `project_ld(const _vec<ld>& p)` | 실수 좌표로 수선의 발을 구해 `_vec<ld>`로 반환한다. | `O(1)` |
| `reflect(const exact& p)` | 직선에 대한 `p`의 대칭점을 `exact`로 반환한다. | `O(log M)` |
| `dist2(const exact& p)` | `p`와 직선 사이의 거리 제곱을 `frac`으로 반환한다. | `O(log M)` |
| `dist(const exact& p)` | `p`와 직선 사이의 거리를 `ld`로 반환한다. | `O(log M)` |
| `side(const exact& p)` | `direction()` 기준으로 왼쪽이면 `1`, 직선 위면 `0`, 오른쪽이면 `-1`이다. | `O(log M)` |
| `f(const frac& x)` | x좌표에 대응하는 y좌표를 `frac`으로 반환한다. 수직선이 아닌 경우에 호출한다. | `O(log M)` |
| `relation(const _line& ot)` | 교점 하나면 `relation_type::point`, 서로 다른 평행선이면 `parallel`, 같은 직선이면 `coincident`를 반환한다. | `O(1)` |
| `contains(const exact& p)` | 점이 직선 위에 있으면 `true`를 반환한다. | `O(log M)`, 수직선은 `O(1)` |
| `intersect(const _line& ot)` | 유일한 교점의 좌표를 `optional<exact>`로 반환한다. 평행하거나 일치하면 `nullopt`다. | `O(log M)`, 교점이 유일하지 않으면 `O(1)` |
| `same(const _line& ot)` | 두 직선이 일치하면 `true`를 반환한다. | `O(1)` |

### 사용 예시

```cpp
using line = _line<>;
using frac = line::frac;
using exact = line::exact;
pll a{0, 0};
line diagonal(line::point(a), {2, 1}); // y = x / 2
auto vertical = line::vertical(3);
auto hit = diagonal.intersect(vertical);
assert(hit && *hit == exact(3, frac(3, 2)));
assert(diagonal.contains(*hit));

_vec<> v(1, 0);
auto foot = diagonal.project(exact(v)); // 정수 벡터를 분수 좌표로 변환
auto approx = diagonal.project_ld({1.0L, 0.0L});
assert(approx.dist(_vec<ld>(foot)) < 1e-12L);
assert(foot == exact(frac(4, 5), frac(2, 5)));
assert(diagonal.reflect({1, 0}) == exact(frac(3, 5), frac(4, 5)));
assert(diagonal.dist2({1, 0}) == frac(1, 5));
assert(diagonal.side({1, 0}) == -1); // 방향 (2, 1)의 오른쪽

auto normal = diagonal.perpendicular({1, 0});
assert(diagonal.intersect(normal) == foot);
auto other = line::from_slope(frac(1, 2), {0, 1});
assert(diagonal.parallel({0, 1}).same(other));
assert(!diagonal.intersect(other));

using Q = _line<frac>;
Q rising({frac(1, 2), 0}, {1, frac(3, 2)});
auto x_line = Q::vertical(frac(3, 4));
assert(rising.intersect(x_line) == Q::exact(frac(3, 4), frac(3, 4)));
```

## Rotating Calipers

`_rc<T = i128>`는 [볼록 껍질](#convex-hull)을 구한 뒤 회전 캘리퍼스로 가장 먼 두 점을 찾는다. 스니펫은 `>>frac`, `>>vec`, `>>polygon`, `>>ch`, `>>rc` 순서로 넣는다. [소스](../Geometry.cpp#L1102) · [VS Code 스니펫 `>>rc`](../snippets/rc.code-snippets)

### Rotating Calipers API

`_ch<T>`의 생성자와 `add()`, `make()`, `clear()`를 그대로 사용한다. 입력을 바꾼 뒤에는 `build()`를 다시 호출한다. `point`는 `_vec<T>`이며 좌표 차이, 외적, 거리 제곱의 중간값은 `T` 범위에 들어야 한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `build(span<const point> a)` | 점 집합을 교체하고 볼록 껍질과 지름을 계산한다. | `O(n log n)` |
| `build()` | 입력 점 `n`개의 볼록 껍질과 지름을 계산한다. 최대 거리가 같으면 원본 ID를 오름차순으로 정렬한 쌍 중 사전순 최소를 고른다. | `O(n log n)` |
| `hull()` | 볼록 껍질의 꼭짓점을 반시계 방향으로 담은 `const vector<point>&`를 반환한다. | `O(1)` |
| `hull_idx()` | `hull()`과 같은 순서로 원본 ID를 `const vector<int>&`로 반환한다. | `O(1)` |
| `ret()` | 가장 먼 두 점을 ID 순서로 담은 `pair<point, point>`를 반환한다. 빈 입력이면 원점 두 개, 서로 다른 점이 하나면 그 점 두 개를 반환한다. | `O(1)` |
| `idx()` | 두 점의 원본 ID를 `pair<int, int>`로 반환한다. 빈 입력이면 `{-1, -1}`이다. | `O(1)` |
| `dist2()` | 지름의 제곱을 `T`로 반환한다. 빈 입력이면 `0`이다. | `O(1)` |
| `dist()` | 지름을 `ld`로 반환한다. 빈 입력이면 `0`이다. | `O(1)` |

### 사용 예시

```cpp
vector<_vec<>> points{{4, 3}, {4, 0}, {0, 3}, {0, 0}};
_rc<> rc;
rc.build(points);
assert(rc.area() == 12 && rc.contains({2, 1}));

assert((rc.hull_idx() == vector<int>{3, 1, 0, 2}));
assert(rc.hull()[0] == points[3]);
assert(rc.idx() == make_pair(0, 3)); // 두 대각선 중 ID 쌍이 작은 쪽
assert(rc.ret() == make_pair(points[0], points[3]));
assert(rc.dist2() == 25 && rc.dist() == 5);
```

## GF2

`_gf2<m>`은 원소가 0 또는 1인 GF(2)에서 연립방정식 `A v = b`를 가우스-조르당 소거법으로 푼다. 변수 개수 `m`은 컴파일 시 정하고, 방정식 개수 `n`은 생성자 또는 `clear(n)`으로 정한다. 행과 변수의 인덱스는 0부터 시작한다. [소스](../Geometry.cpp#L475) · [VS Code 스니펫 `>>gf2`](../snippets/gf2.code-snippets)

### GF2 API

확대 행렬의 각 행은 `bitset<m + 1>`이다. 비트 `0`부터 `m - 1`까지는 각 변수의 계수이고 비트 `m`은 우변이다. `n`은 음이 아닌 정수이고 `m = 0`과 `n = 0`도 허용한다. `build()`는 보존된 입력으로 매번 결과를 다시 계산한다. 처음 결과를 읽을 때와 입력을 바꾼 뒤에는 `ret()`보다 먼저 `build()`를 호출한다.

시간 복잡도에서 `w`는 비트셋의 워드 크기, `B = ceil((m + 1) / w)`는 한 행의 워드 수, `r = rank(A)`, `f = m - r`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_gf2(int n = 0)` | 0으로 채운 방정식 `n`개를 만든다. | `O(nB)` |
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
_gf2<3> system(2);
system.set_row(0, bitset<4>(0b1111)); // v[0] XOR v[1] XOR v[2] = 1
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

`_xor_basis<N = 64>`는 삽입한 `u64` 값의 부분집합으로 만들 수 있는 XOR 값들을 선형 기저로 관리한다. 빈 부분집합의 XOR은 0이며, 랭크가 `r`이면 서로 다른 값이 `2^r`개다. [소스](../Geometry.cpp#L551) · [VS Code 스니펫 `>>xor_basis`](../snippets/xor_basis.code-snippets)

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

## Vec

`_vec<T = i128>`는 2차원 벡터다. 정수 좌표는 `_vec<>`, 실수 좌표는 `_vec<ld>`, 정확한 분수 좌표는 `_vec<_frac<>>`로 선언한다. `_vec v(3, 4)`처럼 `<>`를 생략하면 `T`가 `int`로 추론된다. [소스](../Geometry.cpp#L257) · [VS Code 스니펫 `>>vec`](../snippets/vec.code-snippets)

### Vec API

각 연산은 상수 번의 좌표 연산을 사용한다. 중간 계산도 `T` 범위에 들어야 한다. 각도는 라디안이며 반시계 방향이 양수다.

| 함수·연산 | 동작 |
| --- | --- |
| `_vec()` | 영벡터 `(0, 0)`을 생성한다. |
| `_vec(T x, T y)` | 두 좌표 `(x, y)`로 생성한다. |
| `_vec(pair<T, T> p)`, `operator pair<T, T>()` | 좌표 쌍과 벡터를 서로 변환한다. |
| `_vec(pair<T, T> a, pair<T, T> b)` | `a`에서 `b`로 향하는 벡터 `b - a`를 만든다. |
| `explicit _vec(const _vec<U>& v)` | 두 성분을 각각 `T`로 명시적으로 변환한다. |
| `get_x()`, `get_y()` | 각 성분을 `const T&`로 반환한다. |
| `+`, `-`, `+=`, `-=`, `-v` | 벡터의 합, 차, 부호 반전을 지원한다. |
| `==`, `<=>` | 두 성분이 모두 같으면 동등하다. `map`, `set`, `sort`에서는 x좌표를 먼저 비교하고 같으면 y좌표를 비교한다. |
| `v * k`, `k * v`, `v / k`, `*=`, `/=` | 스칼라를 `T`로 변환해 계산한다. 나누는 값은 0이 아니어야 한다. 실수 배율이 필요하면 먼저 벡터를 `_vec<ld>`로 변환한다. |
| `dot(const _vec& v)`, `cross(const _vec& v)` | 내적과 2차원 외적을 각각 `T`로 반환한다. |
| `cross(const _vec& b, const _vec& c)` | `a.cross(b, c)`는 `(b - a) × (c - a)`를 `T`로 반환한다. |
| `in_box(const _vec<U>& a, const _vec<U>& b)` | 두 점을 대각선의 양 끝으로 하는 축 정렬 직사각형의 내부나 경계에 있으면 `true`다. |
| `norm2()`, `dist2(const _vec& v)` | 길이의 제곱과 두 좌표 사이 거리의 제곱을 `T`로 반환한다. |
| `norm()`, `dist(const _vec& v)` | 길이와 두 좌표 사이 거리를 `ld`로 반환한다. |
| `unit()` | 같은 방향의 단위 벡터를 `_vec<ld>`로 반환한다. 영벡터면 영벡터를 반환한다. |
| `reduce()` | 부호 있는 정수 좌표를 최대공약수로 나눠 방향을 유지한다. 영벡터는 그대로 반환한다. 각 성분의 절댓값이 `T`에 들어야 한다. |
| `perp()` | 반시계로 90도 회전한 `(-y, x)`를 `_vec<T>`로 반환한다. |
| `rotate(ld rad)` | `rad`만큼 회전한 벡터를 `_vec<ld>`로 반환한다. |
| `angle()` | 양의 x축 기준 방향각을 `[-π, π]`로 반환한다. |
| `angle(const _vec& v)` | 두 벡터 사이의 작은 각을 `[0, π]`로 반환한다. |
| `signed_angle(const _vec& v)` | 현재 벡터에서 `v`로 가는 회전각을 `[-π, π]`로 반환한다. 각도 조회에는 영벡터를 사용하지 않는다. |
| `parallel(const _vec& v)`, `orthogonal(const _vec& v)` | 외적과 내적이 각각 정확히 0인지 판정한다. 영벡터와는 둘 다 `true`다. |
| `project(const _vec& v)` | 현재 벡터를 `v` 방향으로 정사영한 `_vec<T>`를 반환한다. `v`가 영벡터면 영벡터를 반환한다. 정수 타입에서는 호출할 수 없다. |

### 사용 예시

```cpp
map<_vec<>, int> mp;
mp[{1, 3}]++;
mp[{1, 2}]++;
assert(mp.begin()->first == _vec<>(1, 2));

_vec<> a(1, 0), b(2, 3);
assert(b.perp() == _vec<>(-3, 2));
assert(b.orthogonal(b.perp()));
assert(a.dot(b) == 2);
assert(a.cross(b, {0, 0}) == 3);
assert(a.in_box({0, 0}, b)); // 좌표 범위만 확인한다.

pll l{1, 0}, m{0, 0}, r{0, 1};
assert(_vec<>(m, l).dot(_vec<>(m, r)) == 0); // 각 lmr은 직각

auto p = _vec<ld>(a).project(_vec<ld>(b)); // 실수 정사영
assert(fabsl(p.get_x() - 4.0L / 13) < 1e-12L);
```

분수 좌표를 쓸 때는 `>>frac`도 추가한다.

```cpp
using F = _frac<>;
_vec<F> u(1, 0), v(2, 3);
assert(v * F(1, 2) == _vec<F>(1, F(3, 2))); // 분수 배율
assert(_vec<ld>(v) * 0.5L == _vec<ld>(1, 1.5L)); // 실수 배율
auto q = u.project(v); // (u · v) / (v · v) 배의 v
assert(q == _vec<F>(F(4, 13), F(6, 13)));
assert((u - q).orthogonal(v));
```

## Circle

`_circle<T = i128>`은 중심과 반지름을 저장한다. `point`는 `_vec<T>`, `real`은 `_vec<ld>`다. [소스](../Geometry.cpp#L635) · [VS Code 스니펫 `>>circle`](../snippets/circle.code-snippets)

`>>vec` 다음에 `>>circle`을 추가한다. 반지름은 음이 아니어야 하며 거리 제곱 등 중간값은 `T` 범위에 들어야 한다. 기본 타입에서 모든 연산은 `O(1)`이다.

### Circle API

| 함수 | 동작 |
| --- | --- |
| `_circle(const point& c = {}, T r = 0)`, `_circle(T x, T y, T r)` | 중심과 반지름으로 원을 만든다. |
| `center()`, `radius()` | 중심과 반지름을 각각 `const point&`, `const T&`로 반환한다. |
| `area()`, `perimeter()` | 넓이와 둘레를 각각 `ld`로 반환한다. |
| `locate(const point& p)` | `location`으로 외부 `outside`, 원주 `boundary`, 내부 `inside`를 구분한다. |
| `contains(const point& p)` | 원주 또는 내부에 있으면 `true`다. |
| `relation(const _circle& ot)` | `relation_type`으로 외부 분리 `separate`, 외접 `external_touch`, 두 점 교차 `intersect`, 내접 `internal_touch`, 접하지 않는 포함 `contain`, 일치 `coincident`를 구분한다. |
| `intersect(const _circle& ot)` | 두 원의 교점을 `vector<real>`로 반환한다. 접하면 한 점, 일치하면 빈 벡터다. |
| `intersect(const Line& line)` | `project_ld(p)`와 `direction().unit()`을 제공하는 직선과의 교점을 `vector<real>`로 반환한다. 접하면 한 점이다. `ld`로 직접 비교하므로 접선 근처에서 교점 수가 달라질 수 있다. |
| `overlap_area(const _circle& ot)` | 두 원이 겹치는 넓이를 `ld`로 반환한다. |
| `tangent(const point& p)` | `p`에서 그은 접선의 접점을 `vector<real>`로 반환한다. 내부면 빈 벡터, 원주 위면 `p`, 외부면 두 점이다. 반지름이 0이면 중심 한 점이다. |

### 사용 예시

```cpp
_circle<> a(0, 0, 5), b({6, 0}, 5);
assert(a.relation(b) == _circle<>::relation_type::intersect);
auto pts = a.intersect(b); // (3, 4), (3, -4)
assert(pts.size() == 2 && a.contains({3, 4}));
assert(a.tangent({10, 0}).size() == 2);
```

`_line`으로 직선과의 교점을 구하려면 `>>frac`과 `>>line`을 차례로 추가한다.

```cpp
_circle<> a(0, 0, 5);
_line<> line({5, 0}, {5, 1}); // x = 5
auto touch = a.intersect(line);
assert(touch.size() == 1 && touch[0] == _vec<ld>(5, 0));
```

## Segment

`_segment<T = i128>`은 양 끝점을 포함하는 선분이다. `>>frac`, `>>vec`, `>>segment` 순서로 추가한다. [소스](../Geometry.cpp#L738) · [VS Code 스니펫 `>>segment`](../snippets/segment.code-snippets)

`point`는 입력 좌표 `_vec<T>`, `exact`는 분수 좌표 `_vec<frac>`이다. 기본값 `_segment<>`는 `i128` 좌표를 쓴다. `T`가 부호 있는 정수면 `frac`은 `_frac<T>`이고, 분수 좌표 `_segment<_frac<>>`에서는 `point`와 `exact`가 같다.

좌표 차이, 외적, 분수 비교의 교차 곱 등 모든 중간값은 기반 정수 타입 범위에 들어야 한다. 표는 정수 좌표 기준이다. 분수 좌표에서는 약분이 필요한 연산에 `O(log M)`이 걸린다. `M`은 `gcd`에 넘기는 정수의 최대 크기다.

### Segment API

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_segment()`, `_segment(const point& a, const point& b)` | 기본값은 원점 하나다. `a == b`인 점 선분도 허용한다. | `O(1)` |
| `start()`, `end()` | 입력 순서대로 양 끝점을 `const point&`로 반환한다. | `O(1)` |
| `direction()` | 방향 벡터 `b - a`를 `point`로 반환한다. | `O(1)` |
| `midpoint()` | 중점을 `exact`로 반환한다. | `O(log M)` |
| `length2()`, `length()` | 길이의 제곱은 `T`, 길이는 `ld`로 반환한다. | `O(1)` |
| `contains(const point& p)` | 끝점을 포함해 선분 위에 있으면 `true`다. `exact`로 구한 교점도 검사할 수 있다. | `O(1)`, 분수 입력은 `O(log M)` |
| `project(const point& p)` | 선분에서 `p`에 가장 가까운 점을 `exact`로 반환한다. 수선의 발이 선분 밖이면 가까운 끝점을 반환한다. | `O(log M)` |
| `dist2(const point& p)`, `dist(const point& p)` | 점과 선분 사이의 최단 거리 제곱은 `frac`, 거리는 `ld`로 반환한다. | `O(log M)` |
| `dist2(const _segment& ot)`, `dist(const _segment& ot)` | 두 선분 사이의 최단 거리 제곱은 `frac`, 거리는 `ld`로 반환한다. 만나면 `0`이다. | `O(log M)` |
| `relation(const _segment& ot)` | 교점 좌표를 계산하지 않고 교차 유형 `kind`를 반환한다. | `O(1)` |
| `intersects(const _segment& ot)` | 공통점이 하나라도 있으면 `true`다. | `O(1)` |
| `intersect(const _segment& ot)` | 교차 유형과 좌표를 `result`로 반환한다. | `O(log M)` |

### Result API

`l`과 `r`은 `exact`다. `result::intersects()`는 공통점이 하나라도 있으면 `true`다. 모든 판정은 `O(1)`이다.

| `type` | 판정 | `l`, `r` |
| --- | --- | --- |
| `kind::none` | `!intersects()` | 공통점이 없어 두 좌표를 사용하지 않는다. |
| `kind::touch` | `touches()` | 한쪽 이상의 끝점에서 만나며 두 값 모두 그 점이다. |
| `kind::cross` | `proper()` | 두 선분 내부에서 교차하며 두 값 모두 교점이다. |
| `kind::overlap` | `overlaps()` | 겹치는 구간의 양 끝점을 `(x, y)` 사전순으로 저장한다. |

### 사용 예시

```cpp
using S = _segment<>;
using F = S::frac;
S s({0, 0}, {2, 1}), t({1, -1}, {1, 2});
assert(s.intersects(t) && s.relation(t) == S::kind::cross);
assert(s.project({3, 2}) == S::exact(s.end())); // 수선의 발이 선분 밖
assert(s.dist2({1, 0}) == F(1, 5));

auto hit = s.intersect(t);
assert(hit.proper() && hit.l == S::exact(1, F(1, 2)));
assert(s.contains(hit.l));

using Q = _segment<F>;
Q a({0, 0}, {2, 1}), b({4, 2}, {1, F(1, 2)});
auto part = a.intersect(b);
assert(part.overlaps() && part.l == a.midpoint() && part.r == a.end());
```

## Polygon

`_polygon<T = i128>`은 단순 다각형의 꼭짓점을 경계 순서로 저장한다. 첫 점이 끝에 반복된 입력은 `normalize()`로 정리할 수 있다. `>>frac`, `>>vec`, `>>polygon` 순서로 추가한다. [소스](../Geometry.cpp#L847) · [VS Code 스니펫 `>>polygon`](../snippets/polygon.code-snippets)

`point`는 `_vec<T>`다. `_polygon<>`은 `i128` 좌표를 사용한다. 분수 좌표나 분수 위치 질의에는 `_polygon<_frac<>>`를 쓴다. `T`가 부호 있는 정수면 `frac`은 `_frac<T>`이고, `T`가 분수면 `frac`은 `T`다.

외적과 무게중심 누적값 등 모든 중간값은 좌표의 기반 정수 타입 범위에 들어야 한다. 꼭짓점 `n`개에 `O(n)` 공간을 쓴다. 표는 분수 연산을 상수 시간으로 보고, `M`은 변의 좌표 차이 중 가장 큰 절댓값이다.

### Polygon API

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_polygon()`, `clear()` | 빈 다각형을 만들거나 모든 꼭짓점을 지운다. | `O(1)`, 삭제 `O(n)` |
| `_polygon(span<const point> arr)`, `_polygon(span<const pll> arr)` | `point` 또는 `pll` 배열로 생성한다. | `O(n)` |
| `make(span<const point> arr)`, `make(span<const pll> arr)` | 꼭짓점을 교체한다. 같은 객체의 `ret()`을 입력으로 넘기지 않는다. | `O(n)` |
| `add(const point& p)`, `add(const T& x, const T& y)` | 끝에 추가하고 0부터 시작하는 인덱스를 반환한다. | amortized `O(1)` |
| `size()`, `operator[](int idx)`, `ret()` | 꼭짓점 수, 한 점의 상수 참조, 전체 벡터의 상수 참조를 각각 반환한다. | `O(1)` |
| `begin()`, `end()` | 꼭짓점 반복자를 반환한다. 일반 객체는 수정과 정렬이 가능하고 `const` 객체는 읽기 전용이다. | `O(1)` |
| `it_edge(const F& f)` | 마지막 점에서 첫 점으로 이어지는 변까지 순서대로 `f(a, b)`를 호출한다. | `O(n)` |
| `signed_area2()`, `area2()` | 부호 있는 넓이의 두 배와 그 절댓값을 각각 `T`로 반환한다. | `O(n)` |
| `area()` | 정수 좌표에서도 넓이를 `frac`으로 반환한다. | `O(n)` |
| `area_ld()` | 좌표를 `ld`로 변환한 뒤 첫 꼭짓점을 기준으로 외적을 합산해 근사 넓이를 반환한다. 분모 누적을 피하며 꼭짓점이 3개 미만이면 `0`이다. | `O(n)` |
| `perimeter()` | 둘레를 `ld`로 반환한다. | `O(n)` |
| `orientation()` | 반시계 방향은 `1`, 시계 방향은 `-1`, 부호 있는 넓이가 0이면 `0`이다. | `O(n)` |
| `normalize()` | 연속 중복점과 끝에 반복된 첫 점을 제거하고, 이웃한 두 점을 잇는 선분 위의 중간점을 없앤다. 방향은 유지하며 임시 공간 `O(n)`을 쓴다. | `O(n)` |
| `is_convex(bool strict = false)` | 볼록성을 판정한다. `strict = true`이면 연속한 세 점이 일직선인 경우도 제외한다. 모두 일직선이면 항상 `false`다. | `O(n)` |
| `centroid()` | 면적 기준 무게중심을 `optional<_vec<frac>>`로 반환한다. 넓이가 0이면 `nullopt`다. | `O(n)` |
| `locate(const point& p)` | `location`으로 외부 `outside`, 경계 `boundary`, 내부 `inside`를 구분한다. 꼭짓점이 3개 미만이면 `outside`다. | `O(n)` |
| `contains(const point& p)` | 경계 또는 내부이면 `true`다. | `O(n)` |
| `locate_convex(const point& p)`, `contains_convex(const point& p)` | 반시계 방향의 엄격한 볼록 다각형에서 각각 `locate()`, `contains()`와 같은 결과를 구한다. | `O(log n)` |
| `boundary_count()`, `interior_count()` | `T`가 부호 있는 정수일 때만 호출할 수 있다. 넓이가 양수인 단순 다각형의 경계와 내부 격자점 수를 각각 `T`로 반환한다. | `O(n log M)` |

### 사용 예시

```cpp
using G = _polygon<>;
vector<pll> v{{0, 0}, {0, 3}, {4, 3}, {4, 0}, {2, 0}, {0, 0}};
G p(v);
p.normalize(); // 닫는 점과 변 위의 (2, 0) 제거
assert(p.size() == 4 && p.orientation() == -1);

i128 sum = 0;
for(const auto& pt : p) sum += pt.get_x();
assert(sum == 8);

assert(p.area2() == 24 && p.area() == 12 && p.perimeter() == 14);
pll query{2, 1};
assert(p.locate(G::point(query)) == G::location::inside);
assert(p.centroid() == _vec<G::frac>(2, G::frac(3, 2)));
assert(p.boundary_count() == 14 && p.interior_count() == 6);

if(p.orientation() < 0) ranges::reverse(p); // 볼록 다각형 위치 판정 준비
assert(p.is_convex(true));
assert(p.locate_convex({4, 1}) == G::location::boundary);
assert(p.contains_convex({4, 1})); // 경계 포함

using F = _frac<>;
_polygon<F> q;
q.add(0, 0);
q.add(F(1, 2), 0);
q.add(0, F(1, 2));
assert(q.area() == F(1, 8));
assert(q.area_ld() == 0.125L);
assert(q.contains({F(1, 4), F(1, 4)}));
```
