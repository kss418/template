## 알고리즘 위치 안내

- `Automata.cpp`
  - Alphabet Policies ([`alphabet`](docs/Automata.md#alphabet))
  - Trie ([`_trie`](docs/Automata.md#trie), [`_sparse_trie`](docs/Automata.md#sparse-trie))
  - XOR Trie ([`_xor_trie`](docs/Automata.md#xor-trie))
  - Aho–Corasick ([`_ac`](docs/Automata.md#aho-corasick), [`_sparse_ac`](docs/Automata.md#sparse-aho-corasick))
- `Combinatorics.cpp`
  - Combination Table ([`_comb`](docs/Combinatorics.md#comb))
  - Lucas's Theorem ([`_lucas`](docs/Combinatorics.md#lucas))
  - CRT-based Combination ([`_comb_crt`](docs/Combinatorics.md#comb-crt))
- `DSU.cpp`
  - Union-Find / Component Values ([`_uf`](docs/DSU.md#uf), [`uf_policy`](docs/DSU.md#uf-policy), [`_uf_value`](docs/DSU.md#uf-value))
  - Weighted UF ([`_wuf`](docs/DSU.md#weighted-uf))
  - Union-Find Set ([`_ufset`](docs/DSU.md#uf-set))
- `FFT.cpp`
  - FFT ([`_fft`](docs/FFT.md#fft))
- `Flow.cpp`
  - Dinic ([`_flow`](docs/Flow.md#flow))
  - MCMF ([`_mcmf`](docs/Flow.md#mcmf))
- `Geometry.cpp`
  - CCW ([`_ccw`](docs/Geometry.md#ccw))
  - Angle Sort ([`_angle_sort`](docs/Geometry.md#angle-sort))
  - Segment Intersection ([`_li`](docs/Geometry.md#linear-intersection))
  - Line Equation/Intersection ([`_line`](docs/Geometry.md#line))
  - Convex Hull ([`_ch`](docs/Geometry.md#convex-hull))
  - Rotating Calipers ([`_rc`](docs/Geometry.md#rotating-calipers))
  - Modular Matrix Operations ([`_mod_matrix`](docs/Geometry.md#mod-matrix))
  - GF(2) Linear Algebra ([`_gf2`](docs/Geometry.md#gf2))
  - XOR Basis ([`_xor_basis`](docs/Geometry.md#xor-basis))
  - 2D Vector ([`_vec`](docs/Geometry.md#vec))
  - Circle ([`_circle`](docs/Geometry.md#circle))
  - Segment ([`_segment`](docs/Geometry.md#segment))
  - Polygon ([`_polygon`](docs/Geometry.md#polygon))
- `Graph.cpp`
  - LCA / Path Aggregation ([`_lca`](docs/Graph.md#lca), [`lca_policy`](docs/Graph.md#lca-policy), [`_lca_path`](docs/Graph.md#lca-path))
  - Virtual Tree ([`_vtree`](docs/Graph.md#virtual-tree))
  - Binary Lifting Table ([`_st`](docs/Graph.md#binary-lifting-table))
  - MST ([`_mst`](docs/Graph.md#mst))
  - SCC / Condensation DAG ([`_scc`](docs/Graph.md#scc), [`_scc_dag`](docs/Graph.md#scc-dag))
  - 2-SAT ([`_2sat`](docs/Graph.md#2-sat))
  - Bipartite Matching ([`_bm`](docs/Graph.md#bipartite-matching))
  - Hungarian Algorithm ([`_hungarian`](docs/Graph.md#hungarian-algorithm))
  - BCC ([`_bcc`](docs/Graph.md#bcc))
  - 3/4-cycle Search ([`_3cycle`](docs/Graph.md#3-cycle), [`_4cycle`](docs/Graph.md#4-cycle))
  - Compressed Edge List ([`_clist`](docs/Graph.md#compressed-edge-list))
  - Grid ([`_grid`](docs/Graph.md#grid))
- `Hash.cpp`
  - Rolling Hash (Prefix) ([`_hash`](docs/Hash.md#hash))
  - Deque Rolling Hash ([`_deque_hash`](docs/Hash.md#deque-hash))
- `Number_Theory.cpp`
  - Modint ([`_mint`](docs/Number_Theory.md#modint))
  - Dynamic Modint ([`_dynamic_mint`](docs/Number_Theory.md#dynamic-modint))
  - Sieve of Eratosthenes / Segmented Sieve ([`_es`](docs/Number_Theory.md#sieve-of-eratosthenes), [`_es_segment`](docs/Number_Theory.md#segmented-sieve))
  - Extended Euclidean ([`_gcd`](docs/Number_Theory.md#gcd))
  - CRT ([`_crt`](docs/Number_Theory.md#crt))
  - Discrete Logarithm ([`_dlog`](docs/Number_Theory.md#discrete-logarithm))
  - Pollard Rho ([`_pr`](docs/Number_Theory.md#pollard-rho))
  - Linear Sieve/φ, μ ([`_ls`](docs/Number_Theory.md#linear-sieve))
  - Prime Tower ([`_pt`](docs/Number_Theory.md#prime-tower))
  - Floor Sum ([`floor_sum::ret`](docs/Number_Theory.md#floor-sum))
  - Quotient ([`_quotient`](docs/Number_Theory.md#quotient))
  - Fraction ([`_frac`](docs/Number_Theory.md#frac))
- `Others.cpp`
  - Binary Search ([`_bs`](docs/Others.md#binary-search), [`_fbs`](docs/Others.md#real-binary-search))
  - LCS ([`_lcs`](docs/Others.md#longest-common-subsequence))
  - Mo’s Algorithm ([`_mos`](docs/Others.md#mos-algorithm))
  - Ternary Search ([`_ts`](docs/Others.md#ternary-search), [`_fts`](docs/Others.md#real-ternary-search))
  - Convex Hull Trick ([`_cht`](docs/Others.md#convex-hull-trick))
  - Parallel Binary Search ([`_pbs`](docs/Others.md#parallel-binary-search))
  - Matrix ([`_matrix`](docs/Others.md#matrix))
  - Gauss-Jordan Elimination ([`_gauss`](docs/Others.md#gauss-jordan-elimination))
- `Segtree.cpp`
  - Segment Tree ([`_seg`](docs/Segtree.md#segment-tree))
  - Lazy Propagation ([`_prop`](docs/Segtree.md#lazy-segment-tree))
  - HLD / Path Operations ([`_hld`](docs/Segtree.md#heavy-light-decomposition), [`_hld_path`](docs/Segtree.md#heavy-light-path-operations))
  - Merge Sort Tree ([`_mt`](docs/Segtree.md#merge-sort-tree))
  - Fenwick Tree ([`_fw`](docs/Segtree.md#fenwick-tree))
  - 2D Fenwick Tree ([`_fw2d`](docs/Segtree.md#2d-fenwick-tree))
  - Persistent Segment Tree / Version Difference ([`_pst`](docs/Segtree.md#persistent-segment-tree), [`_pst_diff`](docs/Segtree.md#persistent-segment-tree-difference))
  - Bidirectional Adapters ([`bidirectional`](docs/Segtree.md#bidirectional-monoid), [`bidirectional_action`](docs/Segtree.md#bidirectional-action))
- `Shortest_Path.cpp`
  - SP Policy ([`sp_policy`](docs/Shortest_Path.md#sp-policy))
  - Dijkstra ([`_dij`](docs/Shortest_Path.md#dijkstra))
  - Floyd–Warshall ([`_floyd`](docs/Shortest_Path.md#floyd-warshall))
  - SPFA ([`_spfa`](docs/Shortest_Path.md#spfa))
- `String.cpp`
  - KMP ([`_kmp`](docs/String.md#kmp))
  - Suffix Array + LCP ([`_sa`](docs/String.md#suffix-array))
  - Manacher ([`_mnc`](docs/String.md#manacher))
  - Z Algorithm ([`_z`](docs/String.md#z-algorithm))

## Snippets

`snippets/`에는 VS Code용 code snippets이 들어있습니다. 각 알고리즘명에 대응하는
`.code-snippets` 파일이 존재하며 위 템플릿 파일들과 1:1로 매칭됩니다.

[동기화 스크립트](sync_snippets.py)만 내려받아 Git과 Python 3.9 이상이 설치된 환경에서 실행하면
GitHub `master`의 최신 스니펫을 VS Code 기본 프로필에 설치합니다.
Windows 기본 위치는 `%APPDATA%\Code\User\snippets`입니다.

```powershell
py sync_snippets.py --dry-run
py sync_snippets.py
py sync_snippets.py --dir "D:\VS Code\User\snippets"
```

macOS와 Linux에서는 `py` 대신 `python3`을 사용합니다. 다른 프로필은 `--dir`로 해당 프로필의
`snippets` 폴더를 지정합니다. `--dry-run`은 대상 경로와 변경 목록만 보여 줍니다.
같은 이름의 파일은 내용이 다르면 상위 폴더의 `snippets-backup-*`에 백업한 뒤 교체합니다.
저장소에 없는 파일은 삭제하지 않습니다.
