# Miscellaneous: how to use

A short guide and small working examples for the templates in this folder. The names in each heading are what to give to
[`grab.py`](../contest/grab.py), and `// ->` shows the result of that line. For a list of everything here with its complexity, see
[`cpp_templates/README.md`](../README.md#miscellaneous).

- [`sat.cpp`](#satcpp): `SAT`
- [`dlx.cpp`](#dlxcpp): `DLX`
- [`misc.cpp`](#misccpp): `find_cycle`, `lis`, `date_to_int`, `simulated_annealing`, `next_bit_perm`, `is_square`, `simpson`, `mex`, `grundy`, `grundy_line`, `nim_mul`, `Expr`, `KahanSum`, `sqrt_f128`, `read_int`

## [`sat.cpp`](sat.cpp)

You have true / false variables and rules of the form "at least one of these must hold". It finds values that satisfy all
the rules. If every rule has at most two parts, use `TwoSat` ([`graphs/scc.cpp`](../graphs/_graphs_docs.md#scccpp)), which is
much faster.

### `SAT`

(a or b or not c) and (not a) and (c):

```cpp
SAT s;
int a = s.var(), b = s.var(), c = s.var();
s.clause({{a, true}, {b, true}, {c, false}});  // {variable, the value it should have}
s.clause({{a, false}});
s.clause({{c, true}});
s.solve()  // -> true: false means impossible; call it once
s.get_value(b)  // -> true
```

## [`dlx.cpp`](dlx.cpp)

Exact cover: you have some boxes (columns) and some pieces (rows), and each piece fills certain boxes. Choose pieces so
that every box is filled exactly once. Sudoku, tilings and pentominoes all fit this.

### `DLX`

3 boxes; piece 0 fills {0, 1}, piece 1 fills {2}, piece 2 fills {0}, piece 3 fills {1, 2}:

```cpp
DLX d(3);
d.add_row(0, {0, 1});  // the piece's number, and what it fills
d.add_row(1, {2});
d.add_row(2, {0});
d.add_row(3, {1, 2});
d.count()  // -> 2: pieces {0, 1} or {2, 3}
vector<int> chosen;
d.solve(chosen)  // -> true: false means impossible
chosen.size()  // -> 2
// Sudoku has 324 boxes: "cell r,c is filled", "row r has v", "column c has v" and "block b has v"; every
// (r, c, v) is a piece that fills 4 of them; where a digit is given, add only the piece with that digit
```

## [`misc.cpp`](misc.cpp)

### `find_cycle`

Start at x and apply f again and again; when does it start to repeat?

```cpp
find_cycle(3, [](int x) { return (x * x + 1) % 11; })  // -> {4, 2}: 3, 10, 2, 5 and then 4, 6, 4, 6, ...
```

### `lis`

Longest strictly increasing subsequence, as positions:

```cpp
lis({3, 1, 2, 5, 4})  // -> {1, 2, 4}: the values 1, 2, 4; .size() is the length
```

### `date_to_int`, `int_to_date`, `int_to_day`

Dates as day numbers, so subtracting them gives the days in between:

```cpp
date_to_int(2024, 3, 1) - date_to_int(2024, 2, 28)  // -> 2: year, month, day
int_to_date(date_to_int(2024, 2, 28) + 1)  // -> {2024, 2, 29}
int_to_day(date_to_int(2024, 1, 1))  // -> 0: Monday
```

### `simulated_annealing`

Random search for a good (not surely the best) answer; edit it for your problem:

```cpp
simulated_annealing(4, 0.05)  // -> 7: arrange 1..4 so that neighbours differ a lot: 2 4 1 3
```

### `next_bit_perm`

Go through all masks with the same number of 1 bits:

```cpp
int count = 0;
for (ll mask = 0b11; mask < (1 << 4); mask = next_bit_perm(mask)) count++;
count  // -> 6: the pairs from 4 elements
```

### `is_square`

Exact for any ll:

```cpp
is_square(49)  // -> true
```

### `simpson`, `adaptive_simpson`, `gauss_legendre`

Area under f from a to b:

```cpp
auto f = [](ld x) { return x * x; };
simpson(f, 0, 3)  // -> 9: simple and usually good enough
adaptive_simpson(f, 0, 3)  // -> 9: works harder where f bends more
gauss_legendre(f, 0, 3)  // -> 9: very few calls of f, for smooth f
```

### `mex`

Smallest integer >= 0 that is missing:

```cpp
mex({0, 1, 3})  // -> 2
```

### `grundy`

Who wins? The player to move loses exactly when the value is 0; for several games at once, xor the values:

```cpp
grundy({{}, {0}, {0, 1}})  // -> {0, 1, 2}: adj[v] = the positions you can move to from v
```

### `grundy_line`

The same for a pile of n, where a move makes it smaller:

```cpp
// take 1, 2 or 3 stones; return the values of the piles you can move to
auto options = [](int x, const vector<int> &g) {
    vector<int> values;
    for (int take = 1; take <= min(3, x); take++) values.push_back(g[x - take]);
    return values;
};
grundy_line(5, options)  // -> {0, 1, 2, 3, 0, 1}
```

### `nim_mul`

Only for "product of games" problems:

```cpp
nim_mul(2, 2)  // -> 3
```

### `Expr`

Value of an expression in a string:

```cpp
Expr("2 * (3 + 4) - 2^3").parse()  // -> 6
```

### `KahanSum`

Add many real numbers without losing digits:

```cpp
KahanSum s;
for (int i = 0; i < 1000; i++) s.add(0.001L);
s.get()  // -> 1.0L
```

### `sqrt_f128`, `to_string_f128`, `f128`

More digits than long double:

```cpp
to_string_f128(sqrt_f128(2), 30)  // -> "1.414213562373095048801688724210"
```

### `read_int`

Very fast input:

```cpp
// ll x;
// while (read_int(x)) sum += x;
```
