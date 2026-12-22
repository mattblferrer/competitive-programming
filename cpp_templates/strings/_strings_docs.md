# Strings: how to use

A short guide and small working examples for the templates in this folder. The names in each heading are what to give to
[`grab.py`](../contest/grab.py), and `// ->` shows the result of that line. For a list of everything here with its complexity, see
[`cpp_templates/README.md`](../README.md#strings).

- [`strings.cpp`](#stringscpp): `prefix_function`, `kmp`, `min_rotation`, `z_function`, `Trie`, `XorTrie`, `PersistentXorTrie`, `SuffixArray`, `SuffixLcp`, `longest_common_substring`, `lcs`, `lcs_length`, `SubseqAutomaton`, `AhoCorasick`, `Eertree`, `RollingHash`, `RollingHash2D`, `manacher`, `SuffixAutomaton`, `lyndon_factorization`, `runs`

## [`strings.cpp`](strings.cpp)

| You need to ... | Use |
| --- | --- |
| find a word in a text | `kmp` |
| find many words at once | `AhoCorasick` |
| check if two substrings are equal | `RollingHash` (easiest) |
| find the common prefix of two substrings | `SuffixLcp`, or binary search on the length with `RollingHash` |
| know anything about **all** substrings of one string (how many, how often) | `SuffixAutomaton` or `SuffixArray` |
| find palindromes | `manacher` (longest around each center) or `Eertree` (the distinct ones) |
| keep a dictionary with prefixes | `Trie` |
| find the largest or smallest xor | `XorTrie` |

### `prefix_function`

Also finds periods: n - pi[n - 1] is the smallest period of the string:

```cpp
prefix_function("abcabc")  // -> {0, 0, 0, 1, 2, 3}
```

### `kmp`

Where does "aba" start in "ababa"?

```cpp
kmp("ababa", "aba")  // -> {0, 2}
```

### `min_rotation`

Smallest rotation:

```cpp
min_rotation("cab")  // -> 1: "abc" starts at index 1
```

### `z_function`

z[i] = how much of the start of s is repeated at position i:

```cpp
z_function("aabaa")  // -> {5, 1, 0, 2, 1}
```

### `Trie`

Dictionary of words:

```cpp
Trie<string> t;
t.insert("car");
t.insert("cat");
t.count_prefixes("ca")  // -> 2
t.count_matches("ca")  // -> 0: no word is exactly "ca"
```

### `XorTrie`

A set of numbers; largest x ^ a over the numbers a in it:

```cpp
XorTrie<30> t;  // numbers must be below 2^30
t.insert(5);
t.insert(2);
t.max_xor(1)  // -> 4: 1 ^ 5
t.min_xor(1)  // -> 3: 1 ^ 2
t.erase(5);
t.max_xor(1)  // -> 3
```

### `PersistentXorTrie`

The same for a range of an array:

```cpp
PersistentXorTrie<30> t;
for (int x : {5, 2, 8}) t.insert(x);
t.max_xor(0, 2, 1)  // -> 4: only a[0], a[1]
```

### `SuffixArray`

All suffixes in sorted order:

```cpp
SuffixArray a("banana");
a.sa  // -> {5, 3, 1, 0, 4, 2}: "a", "ana", "anana", "banana", "na", "nana"
a.lcp  // -> {1, 3, 0, 0, 2}: common prefix of each suffix with the next one
a.count("ana")  // -> 2
// number of different substrings: n (n + 1) / 2 minus the sum of lcp
```

### `SuffixLcp`

Common prefix of any two suffixes:

```cpp
SuffixArray a("banana");
SuffixLcp<> l(a);  // keep a alive: l only points to it
l.lcp(1, 3)  // -> 3: "anana" and "ana"
```

### `longest_common_substring`

Longest block that is in both strings:

```cpp
longest_common_substring("xabcy", "zabc")  // -> {1, 1, 3}: start in s, start in t, length
```

### `lcs`

Longest common subsequence (letters may be skipped):

```cpp
lcs(string("abcde"), string("ace"))  // -> {{0, 0}, {2, 1}, {4, 2}}: matched positions; .size() is the length
```

### `lcs_length`

Only its length, but about 64 times faster:

```cpp
lcs_length(string("abcde"), string("ace"))  // -> 3
```

### `SubseqAutomaton`

Subsequences of one string:

```cpp
SubseqAutomaton<> a("aba");  // lowercase; SubseqAutomaton<10, '0'> for digits
a.match("aa")  // -> 3: not -1, so "aa" is a subsequence
a.count()  // -> 7: "", a, aa, ab, aba, b, ba
a.kth(3)  // -> "ab": sorted, 0-indexed
```

### `AhoCorasick`

Many patterns in one text:

```cpp
AhoCorasick<> a;
int she = a.add("she"), he = a.add("he");  // add returns the pattern's node
a.build();  // once, after all the adds
a.count("shehe")  // -> 3: all patterns together
auto times = a.matches("shehe");
times[he]  // -> 2
```

### `Eertree`

Distinct palindromes:

```cpp
Eertree<> t;
for (char c : string("abaab")) t.add(c);
t.unique()  // -> 5: a, b, aba, aa, baab
t.longest()  // -> {1, 4}: start and length of "baab"
```

### `RollingHash`

Are two substrings equal?

```cpp
RollingHash h("abcabc");
h.get(0, 3) == h.get(3, 6)  // -> true: [0, 3) and [3, 6); works between different strings too
```

### `RollingHash2D`

Are two rectangles of a grid equal?

```cpp
RollingHash2D h({"abab", "cdcd"});
h.get(0, 0, 2, 2) == h.get(0, 2, 2, 4)  // -> true: rows [0, 2), columns [0, 2) and [2, 4)
```

### `manacher`

Longest palindrome around each center:

```cpp
auto [d1, d2] = manacher("abaab");
d1  // -> {1, 2, 1, 1, 1}: the longest odd one centered at i has length 2 * d1[i] - 1
d2  // -> {0, 0, 0, 2, 0}: the longest even one centered between i - 1 and i has length 2 * d2[i]
```

### `SuffixAutomaton`

All substrings of one string:

```cpp
SuffixAutomaton<> a("banana");
a.occurrences("ana")  // -> 2
a.first_occurrence("na")  // -> 2
a.distinct()  // -> 15
a.lcs("xnanx")  // -> 3: longest common substring
```

### `lyndon_factorization`

Cut into pieces, each smaller than all its rotations; a piece is s[a[i], a[i + 1]):

```cpp
lyndon_factorization(string("banana"))  // -> {0, 1, 3, 5, 6}: b, an, an, a
```

### `runs`

Maximal repetitions as {period, start, end}:

```cpp
runs("aabab")  // -> {{1, 0, 2}, {2, 1, 5}}: "aa" and "abab"
```
