# String.cpp

인덱스는 모두 0부터 시작한다. `string` 입력은 바이트 단위로 읽어 각 `unsigned char` 값을 `T`로 변환한다. `span<const T>`에는 같은 타입의 수열을 넘긴다. `_sa`, `_mnc`, `_z`는 전처리 중에만 입력을 읽으므로 같은 객체의 결과 배열을 다시 입력할 때는 먼저 복사한다. `T`의 기본값은 `ll`이다.

## KMP

`_kmp<T, policy>`는 패턴의 실패 배열을 전처리하고 텍스트에서 패턴이 나타나는 위치를 찾는다. 한 칸씩 상태를 옮기거나 패턴의 접두사와 접미사가 일치하는 길이를 순회할 수도 있다. [소스](../String.cpp#L27) · [VS Code 스니펫 `>>kmp`](../snippets/kmp.code-snippets)

### KMP API

`m`은 패턴 길이, `n`은 텍스트 길이다. 시간은 기본 정책 기준이며 콜백 비용은 제외한다. 패턴과 실패 배열에 `O(m)` 공간을 쓴다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_kmp()` | 빈 패턴으로 초기화한다. | `O(1)` |
| `_kmp(const string& s)` | 문자열을 패턴으로 전처리한다. | `O(m)` |
| `_kmp(span<const T> v)` | 수열을 패턴으로 전처리한다. | `O(m)` |
| `build(const string& s)` | 패턴을 문자열 `s`로 교체하고 전처리한다. | `O(m)` |
| `build(span<const T> v)` | 패턴을 수열 `v`로 교체하고 전처리한다. | `O(m)` |
| `clear()` | 패턴과 실패 배열을 비우고 정책을 빈 패턴으로 초기화한다. | `O(m)` |
| `fail()` | 실패 배열의 `const` 참조를 반환한다. `fail()[i]`는 `pat[0..i]`의 전체 길이보다 짧은 접두사 중 접미사이기도 한 가장 긴 길이다. | `O(1)` |
| `period()` | 패턴의 최소 주기를 반환한다. 마지막 반복이 중간에 끝나도 된다. 빈 패턴이면 `0`이다. | `O(1)` |
| `repeat()` | 같은 수열을 이어 붙여 패턴 전체를 만들 수 있는 최대 반복 횟수를 반환한다. 빈 패턴이면 `0`이다. | `O(1)` |
| `count_each()` | 길이 `m + 1`의 `vector<int>`에 길이별 접두사가 패턴 안에 나타난 횟수를 담는다. 겹치는 출현도 세며 0번 칸은 `0`이다. | `O(m)` |
| `it_match(const string& s, const F& f)` | 문자열에서 일치할 때마다 `f(시작 인덱스)`를 호출한다. 겹치는 일치도 포함하고, 빈 패턴이면 콜백을 호출하지 않는다. | `O(n)` |
| `it_match(span<const T> v, const F& f)` | 수열에서 일치할 때마다 `f(시작 인덱스)`를 호출한다. 겹치는 일치도 포함하고, 빈 패턴이면 콜백을 호출하지 않는다. | `O(n)` |
| `go(int state, span<const T> v, int idx)` | `v[idx]`를 처리하고 일치한 접두사 길이를 반환한다. `state`의 범위는 `[0, m]`이다. 패턴이 비어 있지 않을 때 반환값 `m`은 전체 일치를 뜻한다. 빈 패턴은 항상 `0`을 반환한다. | 최악 `O(m)` |
| `it_border(const F& f)` | 패턴 전체의 접두사이자 접미사인 길이 중 `0`보다 크고 `m`보다 작은 길이를 내림차순으로 `f(len)`에 넘긴다. | `O(호출 횟수)` |

`go()`는 `state = 0`으로 시작해 반환된 상태를 다음 호출에 넘긴다. `state == m`인 경우에도 그대로 넘기면 실패 배열에서 이어서 탐색한다. `idx`를 순서대로 늘리며 한 번 훑을 때 한 호출의 비용은 `O(1)` amortized다.

### KMP Policy

기본 `kmp_policy<T>`는 `==`로 비교한다. 사용자 정의 정책은 기본 생성 가능해야 하며 아래 함수를 제공한다. 비교 함수 두 개는 `const` 객체에서 호출할 수 있어야 한다.

| 항목 | 동작 |
| --- | --- |
| `build(span<const T> pat)` | 새 패턴에 대한 정책의 데이터를 준비한다. `clear()`에서도 빈 패턴으로 호출된다. |
| `build_chk(span<const T> pat, int cur, int state)` | 실패 배열을 만들 때 패턴의 `cur`번째 원소가 현재 접두사 일치를 연장하는지 확인한다. |
| `match_chk(span<const T> pat, span<const T> text, int idx, int state)` | 검색할 때 텍스트의 `idx`번째 원소가 현재 접두사 일치를 연장하는지 확인한다. |

실패 배열로 물러난 뒤에도 올바르게 비교할 수 있도록 두 비교 규칙을 맞춘다. 패턴에서 파생한 데이터를 보관할 때는 정책이 소유하는 값이나 인덱스로 저장한다.

### 사용 예시

```cpp
_kmp<> kmp("aba");
assert(kmp.period() == 2 && kmp.repeat() == 1); // "ab"가 끝까지 반복되지는 않는다
assert((kmp.count_each() == vector<int>{0, 2, 1, 1})); // "a", "ab", "aba"
vector<int> matches, borders;
kmp.it_match("ababa", [&](int idx){ matches.push_back(idx); });
kmp.it_border([&](int len){ borders.push_back(len); });
assert((matches == vector<int>{0, 2})); // 두 일치가 겹친다
assert((borders == vector<int>{1})); // 접두사와 접미사 모두 "a"
```

```cpp
_kmp<int> kmp(array{1, 2, 1});
array text{1, 2, 1, 2, 1};
vector<int> ends;
int state = 0;
for(int i = 0;i < (int)text.size();i++){
    state = kmp.go(state, text, i);
    if(state == 3) ends.push_back(i); // 패턴 전체가 맞은 끝 인덱스
}
assert((ends == vector<int>{2, 4}));
```

## Suffix Array

`_sa<T>`는 각 인덱스에서 시작하는 접미사를 사전순으로 정렬하고, 이웃한 접미사끼리의 공통 접두사 길이(LCP)를 구한다. [소스](../String.cpp#L107) · [VS Code 스니펫 `>>sa`](../snippets/sa.code-snippets)

### Suffix Array API

`n`은 입력 길이다. 공간은 `O(n)`이다. `T`의 순서 비교와 동등 비교가 일관되어야 한다. 빈 입력으로 `build()`하면 세 결과 모두 빈 벡터가 된다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_sa()` | 빈 상태로 초기화한다. | `O(1)` |
| `_sa(const string& s)` | 문자열의 접미사 배열과 LCP를 구한다. | `O(n log n)` |
| `_sa(span<const T> v)` | 수열의 접미사 배열과 LCP를 구한다. | `O(n log n)` |
| `build(const string& s)` | 기존 입력을 문자열 `s`로 교체해 전처리한다. | `O(n log n)` |
| `build(span<const T> v)` | 기존 입력을 수열 `v`로 교체해 전처리한다. | `O(n log n)` |
| `clear()` | 접미사 배열, 순위 배열, LCP 배열을 비우고 반복 구간과 개수를 초기화한다. | `O(n)` |
| `distinct_count()` | 서로 다른 비어 있지 않은 부분 문자열 수를 `ll`로 반환한다. | `O(1)` |
| `max_len()` | 두 번 이상 나타나는 가장 긴 부분 문자열의 길이를 반환한다. 겹쳐도 되며 반복이 없으면 `0`이다. | `O(1)` |
| `longest()` | 가장 긴 반복 부분 문자열의 양 끝 인덱스를 `pair<int, int>`로 반환한다. 동률이면 가장 왼쪽 구간, 반복이 없으면 `{0, -1}`이다. | `O(1)` |
| `get_sa()` | 접미사 시작 인덱스를 사전순으로 담은 벡터의 `const` 참조를 반환한다. | `O(1)` |
| `get_pos()` | 시작 인덱스별 접미사의 순위를 담은 벡터의 `const` 참조를 반환한다. `pos[sa[i]] == i`다. | `O(1)` |
| `get_lcp()` | 이웃한 접미사의 LCP를 담은 벡터의 `const` 참조를 반환한다. `lcp[i]`는 `sa[i]`와 `sa[i + 1]`에서 시작하는 두 접미사의 LCP이며, 마지막 칸은 `0`이다. | `O(1)` |

### 사용 예시

```cpp
_sa<> sa("banana");
assert(sa.distinct_count() == 15);
assert(sa.max_len() == 3 && sa.longest() == make_pair(1, 3)); // 첫 번째 "ana"
assert((sa.get_sa() == vector<int>{5, 3, 1, 0, 4, 2}));
assert(sa.get_pos()[1] == 2); // "anana"의 순위
assert(sa.get_lcp()[1] == 3); // "ana"와 "anana"의 공통 접두사는 "ana"
```

## Manacher

`_mnc<T>`는 각 중심에서 가장 긴 팰린드롬 구간과 전체 팰린드롬 부분 구간의 개수를 계산한다. 원소가 같은지는 `==`로 비교한다. [소스](../String.cpp#L190) · [VS Code 스니펫 `>>mnc`](../snippets/mnc.code-snippets)

### Manacher API

`n`은 입력 길이다. 공간은 `O(n + 1)`이다. 모든 구간은 양 끝을 포함한다. 팰린드롬 개수를 셀 때는 시작점과 끝점이 다른 구간을 각각 센다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_mnc()` | 빈 상태로 초기화한다. | `O(1)` |
| `_mnc(const string& s)` | 문자열의 팰린드롬 정보를 구한다. | `O(n)` |
| `_mnc(span<const T> v)` | 수열의 팰린드롬 정보를 구한다. | `O(n)` |
| `build(const string& s)` | 기존 입력을 문자열 `s`로 교체해 전처리한다. | `O(n)` |
| `build(span<const T> v)` | 기존 입력을 수열 `v`로 교체해 전처리한다. | `O(n)` |
| `clear()` | 중심별 길이 배열을 비우고 팰린드롬 개수와 최대 길이를 0으로 초기화한다. | `O(n)` |
| `get_rad()` | 중심별 최대 길이를 저장한 벡터의 `const` 참조를 반환한다. `build()` 후 크기는 `2n + 1`이다. `rad[2i + 1]`은 `i` 중심의 홀수 길이, `rad[2i]`는 `i - 1`과 `i` 사이 중심의 짝수 길이다. | `O(1)` |
| `cnt()` | 비어 있지 않은 팰린드롬 부분 구간의 전체 개수를 `ll`로 반환한다. | `O(1)` |
| `cnt_odd()` | 홀수 길이 팰린드롬 부분 구간의 개수를 `ll`로 반환한다. | `O(1)` |
| `cnt_even()` | 짝수 길이 팰린드롬 부분 구간의 개수를 `ll`로 반환한다. | `O(1)` |
| `max_len()` | 가장 긴 팰린드롬 길이를 반환한다. 빈 입력은 `0`이다. | `O(1)` |
| `longest() const` | 가장 긴 팰린드롬의 양 끝 인덱스를 `pair<int, int>`로 반환한다. 동률이면 가장 왼쪽 구간, 빈 입력이면 `{0, -1}`이다. | `O(1)` |
| `is_pal(int l, int r)` | `[l, r]`이 팰린드롬인지 확인한다. `0 <= l <= r < n`이어야 한다. | `O(1)` |
| `range_odd(int idx)` | 인덱스 `idx`를 중심으로 하는 최대 홀수 길이 구간의 양 끝을 반환한다. `0 <= idx < n`이어야 한다. | `O(1)` |
| `range_even(int idx)` | `idx - 1`과 `idx` 사이를 중심으로 하는 최대 짝수 길이 구간의 양 끝을 반환한다. 길이가 `0`이면 `{idx, idx - 1}`이다. `build()` 후 `0 <= idx <= n`에서 사용할 수 있다. | `O(1)` |

### 사용 예시

```cpp
_mnc<> mnc("abba");
assert(mnc.is_pal(0, 3) && mnc.max_len() == 4);
assert(mnc.longest() == make_pair(0, 3));
assert(mnc.range_even(2) == make_pair(0, 3)); // 두 b 사이가 중심
assert(mnc.range_odd(1) == make_pair(1, 1)); // 인덱스 1의 b가 중심
assert(mnc.cnt_odd() == 4 && mnc.cnt_even() == 2); // 짝수 길이는 "bb", "abba"
```

## Z Algorithm

`_z<T>`는 각 인덱스에서 시작하는 접미사와 전체 입력의 공통 접두사 길이를 구한다. 원소가 같은지는 `==`로 비교한다. [소스](../String.cpp#L251) · [VS Code 스니펫 `>>z`](../snippets/z.code-snippets)

### Z Algorithm API

`n`은 입력 길이다. 공간은 `O(n)`이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_z()` | 빈 상태로 초기화한다. | `O(1)` |
| `_z(const string& s)` | 문자열의 Z 배열을 계산한다. | `O(n)` |
| `_z(span<const T> v)` | 수열의 Z 배열을 계산한다. | `O(n)` |
| `build(const string& s)` | 기존 입력을 문자열 `s`로 교체해 계산한다. | `O(n)` |
| `build(span<const T> v)` | 기존 입력을 수열 `v`로 교체해 계산한다. | `O(n)` |
| `clear()` | Z 배열을 비운다. | `O(n)` |
| `result()` | Z 배열의 `const` 참조를 반환한다. `z[i]`는 입력과 `i`에서 시작하는 접미사의 공통 접두사 길이다. 입력이 비어 있으면 빈 벡터, 원소가 있으면 `z[0] == n`이다. | `O(1)` |

### 사용 예시

```cpp
_z<> z("ababa");
assert((z.result() == vector<int>{5, 0, 3, 0, 1}));
assert(z.result()[2] == 3); // 접미사 "aba"와 "ababa"의 공통 접두사 길이
```
