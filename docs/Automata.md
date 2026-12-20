# Automata.cpp

## Alphabet

`alphabet`은 문자열의 각 바이트를 정수 라벨로 바꾸는 정책 모음이다. [소스](../Automata.cpp#L13) · [VS Code 스니펫 `>>alphabet`](../snippets/alphabet.code-snippets)

### 제공 정책

| 정책 | `size` | 허용 문자와 라벨 |
| --- | ---: | --- |
| `alphabet::lowercase` | 26 | `a`–`z` → `0`–`25` |
| `alphabet::uppercase` | 26 | `A`–`Z` → `0`–`25` |
| `alphabet::digits` | 10 | `0`–`9` → `0`–`9` |
| `alphabet::alnum` | 62 | `0`–`9` → `0`–`9`, `A`–`Z` → `10`–`35`, `a`–`z` → `36`–`61` |
| `alphabet::bytes` | 256 | 바이트 값 `0`–`255` → 같은 값 |

### 계약과 복잡도

| API | 동작 | 시간 |
| --- | --- | --- |
| `Alphabet::size` | 라벨의 개수인 `static constexpr int` 상수. 유효한 라벨은 `[0, size)`다. | `O(1)` |
| `Alphabet::encode(unsigned char c)` | 허용 문자 `c`의 라벨을 `int`로 반환한다. | `O(1)` |
| `Alphabet::decode(int i)` | 유효한 라벨 `i`에 대응하는 문자를 `unsigned char`로 반환한다. | `O(1)` |
| `alphabet::tf<Alphabet, T = int>(const std::string& s)` | `s`의 `n`개 바이트를 순서대로 라벨로 바꿔 `std::vector<T>`로 반환한다. 반환 벡터는 `O(n)` 공간을 쓰며 `T`는 라벨 값을 표현할 수 있어야 한다. | `O(n)` |

시간은 내장 정책 기준이다.

### 사용 예시

```cpp
using A = alphabet::alnum;
auto labels = alphabet::tf<A>("0Az"); // 문자별 라벨 {0, 10, 61}

std::string word;
for(int c : labels) word += static_cast<char>(A::decode(c));
assert(word == "0Az");

// 길이를 지정하면 NUL 바이트도 변환한다.
auto bytes = alphabet::tf<alphabet::bytes>(std::string("\0\xff", 2));
assert((bytes == std::vector<int>{0, 255}));
```

### 사용자 정의 정책

dense 클래스에 사용할 정책은 컴파일 타임 정수 상수 `size`를 제공한다. 문자열 API, `go()`, `tf()`를 쓴다면 허용 문자를 `[0, size)` 라벨로 바꾸는 `encode(unsigned char)`도 구현한다. 정수 수열 API만 쓸 때는 `size`만 있으면 된다. `decode()`는 라벨을 문자로 복원할 때 필요하다.

`A`, `C`, `G`, `T`를 순서대로 라벨 `0`부터 `3`에 대응시키는 정책을 함수 밖에 선언한다.

```cpp
class dna_alphabet{
    static constexpr std::string_view chars = "ACGT";
public:
    static constexpr int size = 4;
    static constexpr int encode(unsigned char c){ return static_cast<int>(chars.find(c)); }
    static constexpr unsigned char decode(int i){ return chars[i]; }
};
```

```cpp
auto labels = alphabet::tf<dna_alphabet>("ACGT");
assert((labels == std::vector<int>{0, 1, 2, 3}));
static_assert(dna_alphabet::decode(2) == 'G');
```

## Trie

`_trie<Alphabet>`은 문자열을 중복 허용으로 저장한다. `_trie<>`의 기본 정책은 `alphabet::lowercase`다. 스니펫을 쓸 때는 `>>alphabet`을 먼저 넣는다. [소스](../Automata.cpp#L81) · [VS Code 스니펫 `>>trie`](../snippets/trie.code-snippets)

### Trie API

`s`는 `std::span<const int>` 또는 `std::string_view`로 받는다. 문자열은 임시 벡터 없이 순회한다. 문자열과 `go()`에 넘긴 문자는 `Alphabet::encode()`로 변환한다. 정수 수열은 `[0, Alphabet::size)` 범위의 라벨을 받는다.

`L`은 입력 또는 결과 길이, `Σ`는 `Alphabet::size`다. 사전순은 라벨의 오름차순이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `insert(s)` | 한 개를 추가하고 끝 상태를 반환한다. | `O(LΣ)` amortized |
| `erase(s)` | 한 개를 지운다. 해당 문자열이 없으면 `false`다. | `O(L)` |
| `get_state(s)` | 경로의 끝 상태를 반환한다. 경로가 없으면 무효 상태다. | `O(L)` |
| `root()` | 빈 문자열에 해당하는 루트 상태를 반환한다. `id()`는 `0`이다. | `O(1)` |
| `size()` | 중복을 포함한 문자열 개수를 반환한다. | `O(1)` |
| `rank(s)` | `s`보다 사전순으로 앞선 문자열 개수를 중복까지 포함해 반환한다. | `O(LΣ)` |
| `kth(int k)` | 중복을 포함해 `1`부터 세는 `k`번째 문자열을 `vector<int>` 라벨로 반환한다. 빈 벡터는 범위 밖의 `k` 또는 저장된 빈 문자열을 뜻한다. `1 <= k <= size()`로 구분한다. | `O(LΣ)` |
| `clear()` | 빈 트라이로 초기화한다. 호출 후에는 상태를 다시 얻어야 한다. | `O(Σ)` |

### State API

상태는 원본 트라이의 현재 개수를 읽는다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `id()` | 상태 번호를 반환한다. 경로가 없으면 `-1`이다. | `O(1)` |
| `valid()` | 경로가 있으면 `true`다. 마지막 문자열을 지워도 경로는 남는다. | `O(1)` |
| `parent()` | 부모 상태를 반환한다. 루트와 유효하지 않은 상태에서는 유효하지 않은 상태를 반환한다. | `O(1)` |
| `restore()` | 루트부터 현재 상태까지의 라벨을 `vector<int>`로 반환한다. 루트와 유효하지 않은 상태에서는 빈 벡터를 반환한다. | `O(L)` |
| `count()` | 이 경로와 정확히 같은 문자열의 개수를 반환한다. 무효 상태에서는 `0`이다. | `O(1)` |
| `end()` | 이 경로에서 끝나는 문자열이 있으면 `true`다. | `O(1)` |
| `prefix_count()` | 이 경로를 접두사로 갖는 문자열의 개수를 반환한다. 무효 상태에서는 `0`이다. | `O(1)` |
| `has_child()` | 이 경로를 접두사로 갖는 더 긴 문자열이 있으면 `true`다. | `O(1)` |
| `go(unsigned char c)` | 문자 `c`를 인코딩해 자식 상태로 이동한다. 간선이 없으면 무효 상태다. | `O(1)` |
| `it_child(const F& f)` | 유효한 문자열이 남아 있는 직계 자식을 라벨 순으로 순회하며 `f(int label, state child)`를 호출한다. | `O(Σ)` |
| `it_subtree(const F& f)` | 유효한 문자열이 남아 있는 상태를 자기 자신부터 깊이 우선으로 순회하며 `f(state node)`를 호출한다. | `O(KΣ)`, `K`는 방문 상태 수 |

### 사용 예시

```cpp
_trie<> trie;
auto ab = trie.insert("ab"); // 삽입한 문자열의 끝 상태
trie.insert("ab");           // 중복도 개수에 포함
trie.insert("abc");

auto a = trie.root().go('a'); // 루트에서 'a'로 이동
assert(a.prefix_count() == 3);

assert(ab.count() == 2 && ab.prefix_count() == 3); // 정확히 일치 2개, 접두사 일치 3개
assert(trie.rank("abc") == 2);                     // "abc"보다 앞선 문자열 개수
assert((trie.kth(3) == std::vector<int>{0, 1, 2}));

ab.it_child([](int label, auto child){
    assert(label == 2 && child.end()); // 직계 자식 "abc"
});

bool erased = trie.erase("ab"); // 한 개만 삭제
assert(erased && ab.count() == 1);

int words = 0;
ab.it_subtree([&](auto node){ words += node.count(); }); // "ab" 상태부터 순회
assert(words == 2); // "ab", "abc" 각 1개
```

```cpp
_trie<> trie;
std::string_view word = "ab";
trie.insert(word);
trie.erase(word);
auto ab = trie.get_state("ab");
assert(ab.valid() && !ab.end()); // 경로는 남고 문자열은 지워졌다
assert(ab.parent().id() == trie.get_state("a").id());
assert((ab.restore() == std::vector<int>{0, 1})); // "ab"의 라벨
```

## Sparse Trie

`_sparse_trie<T>`는 `T` 타입의 라벨 수열을 중복 허용으로 저장한다. 기본 `T`는 `ll`이고, 라벨은 복사하고 `std::less<T>`로 비교할 수 있어야 한다. [소스](../Automata.cpp#L224) · [VS Code 스니펫 `>>sparse_trie`](../snippets/sparse_trie.code-snippets)

### Sparse Trie API

`s`는 `std::span<const T>` 또는 `std::string_view`로 받는다. 문자열은 임시 벡터 없이 순회한다. 문자열은 각 바이트의 `unsigned char` 값을 `T`로 변환해 라벨로 쓴다.

`L`은 입력 또는 결과 길이, `D`는 상태의 최대 자식 수다. `N`은 삭제 후 남은 경로까지 포함한 전체 상태 수다. 사전순은 `std::less<T>`를 따르고, 복잡도는 라벨 연산이 `O(1)`일 때 기준이다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `insert(s)` | 한 개를 추가하고 끝 상태를 반환한다. | `O(L log D)` amortized |
| `erase(s)` | 한 개를 지운다. 수열이 없으면 `false`다. | `O(L log D)` |
| `get_state(s)` | 경로의 끝 상태를 반환한다. 경로가 없으면 무효 상태다. | `O(L log D)` |
| `root()` | 빈 수열에 해당하는 루트 상태를 반환한다. `id()`는 `0`이다. | `O(1)` |
| `size()` | 중복을 포함한 수열 개수를 반환한다. | `O(1)` |
| `rank(s)` | `s`보다 사전순으로 앞선 수열 개수를 중복까지 포함해 반환한다. | `O(LD)` |
| `kth(int k)` | 중복을 포함해 `1`부터 세는 `k`번째 수열을 `vector<T>`로 반환한다. 빈 벡터는 범위 밖의 `k` 또는 저장된 빈 수열을 뜻한다. `1 <= k <= size()`로 구분한다. | `O(LD)` |
| `clear()` | 빈 트라이로 초기화한다. 호출 후에는 상태를 다시 얻어야 한다. | `O(N)` |

### State API

`d`는 현재 상태의 자식 수다. `D`와 `d`에는 삭제 후 남은 경로도 포함한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `id()` | 상태 번호를 반환한다. 경로가 없으면 `-1`이다. | `O(1)` |
| `valid()` | 경로가 있으면 `true`다. 마지막 수열을 지워도 경로는 남는다. | `O(1)` |
| `parent()` | 부모 상태를 반환한다. 루트와 유효하지 않은 상태에서는 유효하지 않은 상태를 반환한다. | `O(1)` |
| `restore()` | 루트부터 현재 상태까지의 라벨을 `vector<T>`로 반환한다. 루트와 유효하지 않은 상태에서는 빈 벡터를 반환한다. | `O(L)` |
| `count()` | 이 경로와 정확히 같은 수열의 개수를 반환한다. 무효 상태에서는 `0`이다. | `O(1)` |
| `end()` | 이 경로에서 끝나는 수열이 있으면 `true`다. | `O(1)` |
| `prefix_count()` | 이 경로를 접두사로 갖는 수열의 개수를 반환한다. 무효 상태에서는 `0`이다. | `O(1)` |
| `has_child()` | 이 경로를 접두사로 갖는 더 긴 수열이 있으면 `true`다. | `O(1)` |
| `go(const T& c)` | 라벨 `c`의 자식 상태로 이동한다. 간선이 없으면 무효 상태다. | `O(log d)` |
| `it_child(const F& f)` | 수열이 남아 있는 직계 자식을 라벨 순으로 순회하며 `f(const T& label, state child)`를 호출한다. | `O(d)` |
| `it_subtree(const F& f)` | 수열이 남아 있는 상태를 자기 자신부터 깊이 우선으로 순회하며 `f(state node)`를 호출한다. | `O(K + E)` |

`K`는 방문 상태 수, `E`는 그 상태에서 검사하는 간선 수다. 저장된 수열이 없는 가지의 간선도 `E`에 포함한다.

### 사용 예시

```cpp
_sparse_trie<> trie;
const std::vector<ll> word{-5, 1'000'000'000};
trie.insert(word); // 정수 라벨을 그대로 저장
trie.insert("A");  // 바이트 라벨 {65}

auto root = trie.root();
auto prefix = root.go(-5);
assert(prefix.prefix_count() == 1);
assert(prefix.parent().id() == root.id());
assert(prefix.restore() == std::vector<ll>{-5});
assert(root.go(65).end()); // "A"가 저장된 상태

prefix.it_child([](const ll& label, auto child){
    assert(label == 1'000'000'000 && child.end());
});

assert(trie.rank("A") == 1); // -5로 시작하는 수열이 앞선다.
assert(trie.kth(1) == word);
```

`T = std::string`이면 문자열 하나가 라벨 하나다. 라벨이 하나여도 수열에 담아 넘긴다.

```cpp
_sparse_trie<std::string> trie;
const std::vector<std::string> path{"usr", "bin"};
trie.insert(path);
assert(trie.root().go("usr").go("bin").end());
assert(trie.kth(1) == path); // std::vector<std::string>으로 반환

trie.insert(std::array{std::string("tmp")}); // 라벨 하나를 담은 수열
assert(trie.root().go("tmp").end());
```

## XOR Trie

`_xor_trie`는 `u64` 값을 중복 허용으로 저장하고, `x ^ y`의 최솟값·최댓값·순위·개수를 조회한다. `y`는 현재 저장된 값이다. [소스](../Automata.cpp#L369) · [VS Code 스니펫 `>>xor_trie`](../snippets/xor_trie.code-snippets)

### XOR Trie API

`max_bit`는 가장 높은 비트 번호이며 범위는 `0`–`63`이다. `insert()`, `erase()`, `get_state()`에 넘기는 값과 `xor_all()`의 마스크는 `B = max_bit + 1`비트에 들어야 한다. XOR 조회의 기준값 `x`와 비교 함수의 임계값 `k`는 전체 `u64`를 쓸 수 있다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `_xor_trie(int max_bit = 63)` | 빈 트라이를 만든다. | `O(1)` |
| `clear(int max_bit)` | 값을 모두 지우고 비트 범위와 누적 XOR을 초기화한다. 호출 후에는 상태를 다시 얻어야 한다. | `O(1)` |
| `root()` | 루트 상태를 반환한다. 비어 있어도 `id()`는 `0`이다. | `O(1)` |
| `size()` | 중복을 포함한 값의 개수를 반환한다. | `O(1)` |
| `insert(u64 x)` | `x` 한 개를 추가하고 끝 상태를 반환한다. | `O(B)` amortized |
| `erase(u64 x)` | `x` 한 개를 지운다. 없으면 `false`다. | `O(B)` |
| `get_state(u64 x)` | `x`의 끝 상태를 반환한다. 경로가 없으면 무효 상태다. | `O(B)` |
| `xor_all(u64 mask)` | 현재 저장된 모든 값에 `mask`를 XOR한다. 이후 삽입·삭제·상태 조회는 현재 값 기준이다. | `O(1)` |
| `min(u64 x)` | `x ^ y`의 최솟값을 반환한다. 빈 트라이에서는 `x`다. | `O(B)` |
| `argmin(u64 x)` | `x ^ y`를 최소로 만드는 `y`를 반환한다. 빈 트라이에서는 `0`이다. | `O(B)` |
| `max(u64 x)` | `x ^ y`의 최댓값을 반환한다. 빈 트라이에서는 `x`다. | `O(B)` |
| `argmax(u64 x)` | `x ^ y`를 최대로 만드는 `y`를 반환한다. 빈 트라이에서는 `0`이다. | `O(B)` |
| `kth(u64 x, int k)` | `x ^ y`를 오름차순으로 정렬했을 때 중복을 포함한 `k`번째 결과를 반환한다. `1 <= k <= size()`여야 한다. | `O(B)` |
| `argkth(u64 x, int k)` | `k`번째 XOR 결과를 만드는 `y`를 반환한다. `1 <= k <= size()`여야 한다. | `O(B)` |
| `less(u64 x, u64 k)` | `x ^ y < k`인 `y`의 개수를 반환한다. | `O(B)` |
| `equal(u64 x, u64 k)` | `x ^ y == k`인 `y`의 개수를 반환한다. | `O(B)` |
| `greater(u64 x, u64 k)` | `x ^ y > k`인 `y`의 개수를 반환한다. | `O(B)` |

### State API

`xor_all(mask)`를 호출해도 기존 상태는 유지된다. 값 `y`의 끝 상태는 호출 후 `y ^ mask`에 해당한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `id()` | 상태 번호를 반환한다. 무효 상태에서는 `-1`이다. | `O(1)` |
| `valid()` | 경로가 있으면 `true`다. 마지막 값을 지워도 경로는 남는다. | `O(1)` |
| `count()` | 끝 상태에서 해당 값의 개수를 반환한다. 그 외에는 `0`이다. | `O(1)` |
| `end()` | 이 끝 상태에 값이 있으면 `true`다. | `O(1)` |
| `prefix_count()` | 현재 비트 접두사로 시작하는 값의 개수를 반환한다. 무효 상태에서는 `0`이다. | `O(1)` |
| `has_child()` | 이 접두사에서 더 이어지는 값이 있으면 `true`다. | `O(1)` |
| `go(bool c)` | 현재 값 기준 비트 `c`로 이동한다. 루트에서 시작하면 높은 자리부터 넘긴다. 다음 경로가 없으면 무효 상태다. | `O(1)` |
| `it_child(const F& f)` | 값이 남은 직계 자식에 대해 비트 `0`, `1` 순으로 `f(int bit, state child)`를 호출한다. | `O(1)` |
| `it_subtree(const F& f)` | 값이 남은 상태를 자기 자신부터 깊이 우선으로 순회하며 `f(state node)`를 호출한다. | `O(K)`, `K`는 방문 상태 수 |

### 사용 예시

```cpp
_xor_trie trie(2); // 2번 비트까지, 값의 범위는 0~7
trie.insert(1);
trie.insert(6);
trie.insert(6);

assert(trie.max(3) == 5);       // XOR 결과는 {2, 5, 5}
assert(trie.argmax(3) == 6);    // 결과 5를 만드는 저장값
assert(trie.kth(3, 2) == 5);
assert(trie.equal(3, 5) == 2);  // 중복도 센다.

auto six = trie.get_state(6);
trie.xor_all(3); // 현재 값은 {2, 5, 5}
trie.insert(7);  // 전체 XOR 이후에도 현재 값으로 삽입
bool erased = trie.erase(5);
assert(erased && trie.size() == 3);

auto five = trie.get_state(5); // 현재 값 5의 끝 상태
assert(five.id() == six.id()); // XOR 적용 전 값 6의 상태
assert(five.count() == 1);
```

## Aho-Corasick

`_ac<Alphabet>`은 텍스트에서 여러 패턴의 출현을 찾는다. `_ac<>`의 기본 정책은 `alphabet::lowercase`다. 스니펫을 쓸 때는 `>>alphabet`을 먼저 넣는다. [소스](../Automata.cpp#L524) · [VS Code 스니펫 `>>ac`](../snippets/ac.code-snippets)

`insert()`로 패턴을 등록한 뒤 `build()`를 호출하고 매칭을 조회한다. 패턴을 더 등록하면 다시 `build()`를 호출한다.

### Aho-Corasick API

`s`는 `std::span<const int>` 또는 `std::string_view`로 받는다. 문자열은 임시 벡터 없이 순회한다. 문자열과 `go()`에 넘긴 문자는 `Alphabet::encode()`로 변환한다. 정수 수열은 `[0, Alphabet::size)` 범위의 라벨을 받는다.

`L`은 입력 길이, `N`은 상태 수, `Σ`는 `Alphabet::size`다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `insert(s)` | 패턴 한 개를 등록하고 끝 상태를 반환한다. 중복 등록이 가능하며 패턴은 비어 있지 않아야 한다. | `O(LΣ)` amortized |
| `build()` | 등록된 패턴으로 매칭을 준비한다. 같은 패턴 목록으로 다시 호출할 수 있다. | `O(NΣ)` |
| `clear()` | 패턴을 모두 지운다. 이전 상태는 다시 얻어야 한다. | `O(Σ)` |
| `root()` | `id()`가 `0`인 루트를 반환한다. | `O(1)` |
| `get_state(s)` | `build()` 후 `s`의 끝부분과 일치하는 가장 긴 패턴 접두사의 상태를 반환한다. 일치하는 접두사가 없으면 루트다. 예를 들어 `"he"`, `"she"`를 등록하면 `"xshe"`는 `"she"`의 상태, `"x"`는 루트다. | `O(L)` |
| `size()` | 루트를 포함한 상태 수를 반환한다. | `O(1)` |
| `depth()` | 상태 번호로 접근하는 깊이 배열을 참조로 반환한다. | `O(1)` |
| `terminal()` | 상태 번호로 접근하는 패턴 끝 여부 배열을 참조로 반환한다. | `O(1)` |
| `count(s)` | 겹치는 출현과 중복 등록을 모두 포함한 총 매칭 수를 반환한다. | `O(L)` |
| `count_each(s)` | 길이 `size()`의 `vector<ll>`을 반환한다. 패턴과 비어 있지 않은 패턴 접두사의 출현 횟수를 상태 번호로 조회한다. 같은 패턴을 중복 등록해도 출현 횟수는 그대로다. | `O(L + N)` |
| `it_order(const F& f, bool rev = 0)` | `build()` 후 루트부터 BFS 순서로 모든 상태에 `f(state node)`를 호출한다. `rev = 1`이면 역순이다. | `O(N)` |
| `it_state(s, const F& f)` | 루트에서 시작해 각 라벨을 읽은 뒤 `f(state node)`를 한 번 호출한다. | `O(L)` |

### State API

`M`은 현재 위치에서 끝나는 서로 다른 패턴 수다. `it_match()`와 `it_match_lens()`는 중복 등록된 패턴에도 콜백을 한 번만 호출한다. 표의 시간은 콜백 비용을 제외한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `id()` | 상태 번호를 반환한다. | `O(1)` |
| `depth()` | 루트에서 이 상태까지의 패턴 접두사 길이를 반환한다. | `O(1)` |
| `fail()` | 현재 접두사보다 짧은 접미사 중 가장 긴 패턴 접두사 상태를 반환한다. 없거나 현재 상태가 루트면 루트를 반환한다. | `O(1)` |
| `terminal_count()` | 이 상태에 직접 등록된 패턴의 등록 횟수를 반환한다. | `O(1)` |
| `match_count()` | 현재 위치에서 매칭된 패턴 수를 중복 등록까지 포함해 반환한다. | `O(1)` |
| `go(unsigned char c)` | 문자 `c`를 인코딩해 읽은 뒤의 상태를 반환한다. | `O(1)` |
| `max_match_len()` | 현재 위치에서 매칭된 가장 긴 패턴 길이를 반환한다. 매칭이 없으면 `0`이다. | `O(1)` |
| `it_match(const F& f)` | 매칭된 패턴마다 긴 것부터 `f(state matched)`를 호출한다. | `O(M)` |
| `it_match(int k, const F& f)` | 긴 패턴부터 최대 `k`개에 대해 `f(state matched)`를 호출한다. `k <= 0`이면 호출하지 않는다. | `O(min(k, M))` |
| `it_match_lens(const F& f)` | 매칭된 패턴마다 긴 것부터 `f(int len)`을 호출한다. | `O(M)` |
| `it_match_lens(int k, const F& f)` | 긴 패턴부터 최대 `k`개에 대해 `f(int len)`을 호출한다. `k <= 0`이면 호출하지 않는다. | `O(min(k, M))` |

### 기본 사용

```cpp
_ac<> ac;
auto he = ac.insert("he");
auto she = ac.insert("she");
ac.build();

assert(she.depth() == 3 && she.fail().id() == he.id()); // "she" → "he"
assert(ac.count("she") == 2); // "she"와 "he"가 한 번씩 나온다.
auto each = ac.count_each("she");
assert(each[he.id()] == 1 && each[she.id()] == 1); // 패턴별 출현 횟수

// 긴 접두사부터 실패 링크를 따라 출현 횟수를 누적한다.
vector<ll> freq(ac.size());
ac.it_state("she", [&](auto st){ freq[st.id()]++; });
ac.it_order([&](auto st){
    if(st.id()) freq[st.fail().id()] += freq[st.id()];
}, true);
assert(freq == each);

auto sh = ac.get_state("sh");
assert(ac.count_each("shxsh")[sh.id()] == 2); // 패턴 접두사의 출현 횟수
```

### 위치별 매칭

```text
s h e  ← "she" 끝
  h e  ← "he"도 같은 자리에서 끝
```

```cpp
auto last = ac.root().go('s').go('h').go('e'); // 마지막 e를 읽은 상태
assert(last.terminal_count() == 1); // "she"만
assert(last.match_count() == 2);    // "she"와 "he"

std::vector<int> ids;
last.it_match([&](auto matched){ ids.push_back(matched.id()); });
assert((ids == std::vector<int>{she.id(), he.id()})); // 긴 패턴부터
```

같은 `ac`에서 텍스트 전체의 매칭 범위를 0 기반 구간 `[l, r]`로 구한다.

```cpp
std::vector<std::pair<int, int>> ranges;
int r = 0;
ac.it_state("xshe", [&](auto st){
    st.it_match_lens([&](int len){ ranges.push_back({r - len + 1, r}); });
    ++r;
});
assert((ranges == std::vector<std::pair<int, int>>{{1, 3}, {2, 3}})); // "she", "he"
```

`"he"`를 한 번 더 등록하고 `build()`하면 `"she"`의 마지막 위치에서 `match_count()`는 `3`이고 `count_each("she")[he.id()]`는 `1`이다.

## Sparse Aho-Corasick

`_sparse_ac<T>`는 `T` 타입의 라벨 수열에서 여러 패턴의 출현을 찾는다. 기본 `T`는 `ll`이다. `T`는 기본 생성, 복사, `==` 비교가 가능해야 한다. [소스](../Automata.cpp#L680) · [VS Code 스니펫 `>>sparse_ac`](../snippets/sparse_ac.code-snippets)

패턴 등록이나 추가 후에는 `build()`를 호출한다. 중복 등록과 매칭 구간 순회는 [Aho-Corasick 예시](#위치별-매칭)를 참고한다.

### Sparse Aho-Corasick API

`s`는 `std::span<const T>` 또는 `std::string_view`로 받는다. 문자열은 임시 벡터 없이 순회한다. 문자열은 각 바이트의 `unsigned char` 값을 `T`로 변환해 라벨로 쓴다.

`L`은 입력 길이, `N`은 상태 수, `H`는 가장 긴 패턴 길이, `D`는 상태당 최대 자식 수다. 라벨 연산 비용은 `O(1)`로 본다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `insert(s)` | 패턴 한 개를 등록하고 끝 상태를 반환한다. 중복 등록이 가능하며 패턴은 비어 있지 않아야 한다. | `O(LD)` amortized |
| `build()` | 등록된 패턴으로 매칭을 준비한다. 같은 목록으로 다시 호출할 수 있다. | `O(NHD)` |
| `clear()` | 패턴을 모두 지운다. 이전 상태는 다시 얻어야 한다. | `O(N)` |
| `root()` | `id()`가 `0`인 루트를 반환한다. | `O(1)` |
| `get_state(s)` | `build()` 후 `s`의 끝부분과 일치하는 가장 긴 패턴 접두사의 상태를 반환한다. 일치하는 접두사가 없으면 루트다. | `O(LD)` |
| `size()` | 루트를 포함한 상태 수를 반환한다. | `O(1)` |
| `depth()` | 상태 번호로 접근하는 깊이 배열을 참조로 반환한다. | `O(1)` |
| `terminal()` | 상태 번호로 접근하는 패턴 끝 여부 배열을 참조로 반환한다. | `O(1)` |
| `count(s)` | 겹치는 출현과 중복 등록을 모두 포함한 총 매칭 수를 반환한다. | `O(LD)` |
| `count_each(s)` | 길이 `size()`의 `vector<ll>`을 반환한다. 패턴과 비어 있지 않은 패턴 접두사의 출현 횟수를 상태 번호로 조회한다. 같은 패턴을 중복 등록해도 출현 횟수는 그대로다. | `O(N + LD)` |
| `it_order(const F& f, bool rev = 0)` | `build()` 후 루트부터 BFS 순서로 모든 상태에 `f(state node)`를 호출한다. `rev = 1`이면 역순이다. | `O(N)` |
| `it_state(s, const F& f)` | 루트에서 시작해 각 라벨을 읽은 뒤 `f(state node)`를 한 번 호출한다. | `O(LD)` |

루트부터 `L`개의 라벨을 이어서 읽으면 `go()`에 걸리는 총 시간은 `O(LD)`이다.

### State API

`M`은 현재 위치에서 끝나는 서로 다른 패턴 수다. `it_match()`와 `it_match_lens()`는 중복 등록된 패턴에도 콜백을 한 번만 호출한다. 표의 시간은 콜백 비용을 제외한다.

| 함수 | 동작 | 시간 |
| --- | --- | --- |
| `id()` | 상태 번호를 반환한다. | `O(1)` |
| `depth()` | 루트에서 이 상태까지의 패턴 접두사 길이를 반환한다. | `O(1)` |
| `fail()` | 현재 접두사보다 짧은 접미사 중 가장 긴 패턴 접두사 상태를 반환한다. 없거나 현재 상태가 루트면 루트를 반환한다. | `O(1)` |
| `terminal_count()` | 이 상태에 직접 등록된 패턴의 등록 횟수를 반환한다. | `O(1)` |
| `match_count()` | 현재 위치에서 끝나는 패턴 수를 중복 등록까지 포함해 반환한다. | `O(1)` |
| `go(const T& c)` | 라벨 `c` 하나를 읽은 뒤의 상태를 반환한다. | 최악 `O(HD)` |
| `max_match_len()` | 현재 위치에서 끝나는 가장 긴 패턴 길이를 반환한다. 매칭이 없으면 `0`이다. | `O(1)` |
| `it_match(const F& f)` | 매칭된 패턴마다 긴 것부터 `f(state matched)`를 호출한다. | `O(M)` |
| `it_match(int k, const F& f)` | 긴 패턴부터 최대 `k`개에 대해 `f(state matched)`를 호출한다. `k <= 0`이면 호출하지 않는다. | `O(min(k, M))` |
| `it_match_lens(const F& f)` | 매칭된 패턴마다 긴 것부터 `f(int len)`을 호출한다. | `O(M)` |
| `it_match_lens(int k, const F& f)` | 긴 패턴부터 최대 `k`개에 대해 `f(int len)`을 호출한다. `k <= 0`이면 호출하지 않는다. | `O(min(k, M))` |

### 사용 예시

```cpp
_sparse_ac<> ac;
const std::vector<ll> word{-5, 1'000'000'000};
auto word_state = ac.insert(word); // 정수 라벨을 그대로 등록
ac.insert("A"); // 바이트 라벨 {65}
ac.build();

const std::vector<ll> text{-5, 1'000'000'000, 65, -5, 1'000'000'000};
assert(ac.count(text) == 3); // 정수 수열 2회, "A" 1회
assert(ac.count_each(text)[word_state.id()] == 2);

auto last = ac.get_state(text); // 텍스트 끝에서 word와 일치
assert(last.id() == word_state.id());
assert(last.depth() == 2 && last.fail().id() == ac.root().id());
```
