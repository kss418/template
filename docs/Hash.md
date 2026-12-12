# Hash.cpp

## Hash

`_hash<mod1 = 1000000007, mod2 = 1000000009>`는 문자열과 정수열의 구간 해시를 두 모듈러로 계산한다. 스니펫은 `>>mint` 다음에 `>>hash`를 넣는다. [소스](../Hash.cpp#L14) · [VS Code 스니펫 `>>hash`](../snippets/hash.code-snippets)

### Hash API

구간은 0 기반이며 양 끝을 포함한다. 비어 있지 않은 구간은 `0 <= l <= r < size()`여야 한다. `same()`에서 빈 구간을 넘길 때는 `r = l - 1`로 표현한다. 두 값의 해시를 비교할 때는 같은 길이와 같은 모듈러·키를 사용한다. 해시가 같아도 충돌할 수 있다.

두 모듈러는 각각 `1`보다 커야 하며 각 키는 대응하는 모듈러와 서로소여야 한다. `M`은 두 모듈러 중 큰 값이다. `K`를 마지막 `clear()` 후 가장 길었던 입력 길이라고 하면 공간은 `O(1 + K)`다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_hash(pair<int, int> key = {911382323, 972663749})` | 두 키로 빈 해시를 생성한다. | `O(log M)` |
| `clear(pair<int, int> key = {911382323, 972663749})` | 입력과 거듭제곱 테이블을 지우고 키를 다시 설정한다. 인자를 생략하면 기본 키로 돌아간다. | `O(log M)` |
| `reset()` | 현재 입력을 비우고 키와 거듭제곱 테이블을 재사용한다. | `O(1)` |
| `build(string_view s)` | 전체 입력을 `s`의 바이트 값으로 교체한다. 각 바이트는 `unsigned char`의 값으로 해시한다. | `O(s.size())` |
| `build(span<const int> v)` | 전체 입력을 정수열 `v`로 교체한다. 각 정수는 두 모듈러로 정규화된다. | `O(v.size())` |
| `push_back(int v)` | 뒤에 원소 하나를 추가한다. 문자열에 이어 붙일 때는 바이트 값을 넘긴다. | `O(1)` amortized |
| `pop_back()` | 마지막 원소를 지운다. 원소가 하나 이상 있어야 한다. | `O(1)` |
| `size()` | 현재 원소 수를 `int`로 반환한다. | `O(1)` |
| `ret(int l, int r)` | 시작 위치에 관계없이 비교할 수 있는 구간 해시를 반환한다. 두 나머지를 `ll`의 상위·하위 32비트에 담는다. `l > r`이면 `0`이다. | `O(1)` |
| `same(int l1, int r1, int l2, int r2)` | 두 구간의 길이와 두 모듈러의 해시가 모두 같으면 `true`다. 두 빈 구간도 `true`다. | `O(1)` |
| `lcp(int i, int j) const` | `i`, `j`에서 시작하는 두 접미사의 최장 공통 접두사 길이를 반환한다. `0 <= i, j <= size()`이며 `size()`는 빈 접미사다. | `O(log n)` |

### 사용 예시

```cpp
_hash<> h;
h.build("abab");
assert(h.lcp(0, 2) == 2); // "abab"와 "ab"의 공통 접두사
assert(h.same(0, 1, 2, 3)); // 두 "ab"는 시작 위치가 달라도 같은 해시
assert(h.ret(0, 1) == h.ret(2, 3));

h.push_back('a');
assert(h.size() == 5 && h.same(0, 0, 4, 4));
h.pop_back();

const int values[]{-1, 7, -1, 7};
h.build(values); // 정수열로 전체 교체
assert(h.size() == 4 && h.same(0, 1, 2, 3));
assert(h.ret(0, -1) == 0);
```

## Deque Hash

`_deque_hash<mod1 = 1000000007, mod2 = 1000000009>`는 양끝을 수정할 수 있는 정수열의 구간 해시를 계산한다. `_hash`와 모듈러·키가 같으면 같은 구간의 `ret()`도 같다. 스니펫은 `>>mint` 다음에 `>>deque_hash`를 넣는다. [소스](../Hash.cpp#L99) · [VS Code 스니펫 `>>deque_hash`](../snippets/deque_hash.code-snippets) · [Hash](#hash)

### Deque Hash API

구간은 현재 맨 앞을 `0`으로 하며 양 끝을 포함한다. 비어 있지 않은 구간은 `0 <= l <= r < size()`여야 하고, 비교용 빈 구간은 `r = l - 1`로 표현한다. 해시를 비교할 때는 같은 길이와 같은 모듈러·키를 사용하며 충돌할 수 있다.

두 모듈러는 `1`보다 커야 하고 각 키는 양수이며 대응하는 모듈러와 서로소여야 한다. `pi`는 `pair<int, int>`다. `M`은 두 모듈러 중 큰 값이다.

버퍼 크기 `C`는 생성·`clear(n)` 직후 `2 * n + 5`다. `build()`는 길이 `k`의 입력에 맞춰 `C = max(C, 2 * k + 5)`로 늘린다. 삽입하려면 `size() < C`여야 한다. 공간은 `O(C)`다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_deque_hash(int n = 0, pi key = {911382323, 972663749})` | `n >= 0`과 키를 받아 빈 덱을 초기화한다. | `O(C + log M)` |
| `clear(int n, pi key = {911382323, 972663749})` | `n >= 0`을 받아 입력을 비우고 버퍼와 키를 설정한다. 키를 생략하면 기본 키로 돌아간다. | `O(C + log M)` |
| `build(string_view s)` | 키를 유지하고 전체 입력을 `s`의 바이트 값으로 교체한다. | `O(C)` |
| `build(span<const int> v)` | 키를 유지하고 전체 입력을 정수열 `v`로 교체한다. | `O(C)` |
| `push_back(int v)` | 뒤에 원소 하나를 추가한다. | `O(log C)` |
| `push_front(int v)` | 앞에 원소 하나를 추가한다. 추가한 원소가 `0`번이다. | `O(log C)` |
| `pop_back()` | 마지막 원소를 지운다. 원소가 하나 이상 있어야 한다. | `O(log C)` |
| `pop_front()` | 첫 원소를 지운다. 원소가 하나 이상 있어야 한다. | `O(log C)` |
| `size()` | 현재 원소 수를 `int`로 반환한다. | `O(1)` |
| `ret(int l, int r)` | 구간 해시의 두 나머지를 `ll`의 상위·하위 32비트에 담아 반환한다. `l > r`이면 `0`이다. | `O(log C)` |
| `same(int l1, int r1, int l2, int r2)` | 두 구간의 길이와 두 해시가 모두 같으면 `true`다. | `O(log C)` |

### 사용 예시

```cpp
_deque_hash<> h;
h.build("aba");
h.push_front('b'); // baba
h.push_back('b');  // babab
assert(h.same(0, 1, 2, 3));
assert(h.same(1, 2, 3, 4));

h.pop_front(); // abab
h.pop_back();  // aba
assert(h.size() == 3 && h.same(0, 0, 2, 2));

const int values[]{-5, 7, -5, 7};
h.build(values); // 키를 유지하고 정수열로 교체
assert(h.same(0, 1, 2, 3) && h.ret(0, -1) == 0);
```
