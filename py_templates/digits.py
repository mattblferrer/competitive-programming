# Contents
#   digits          digits of n >= 0 in base b, most significant first ([0] for 0)
#   from_digits     the number with these digits in base b, most significant first
#   digit_sum       sum of the digits of n >= 0 in base b
#   reverse_digits  n with its base-b digits reversed (trailing zeros of n are dropped)
#   to_base         n as a string in base 2..36 (digits 0-9 then a-z), with a minus sign if n < 0
#   is_palindrome   whether the base-b digits of n >= 0 read the same both ways
#   is_pandigital   whether n uses each digit lo..hi exactly once and no others (1..9 by default)
#   digit_dp        sum of acc(state) over every x in [0, n], state = x's digits fed through step (memoized)

from functools import cache

_SYMBOLS = "0123456789abcdefghijklmnopqrstuvwxyz"


# digits of n >= 0 in base b, most significant first, [0] for 0, O(number of digits)
def digits(n: int, b: int = 10) -> list[int]:
    if b == 10:
        return [int(c) for c in str(n)]
    res = []
    while True:
        n, r = divmod(n, b)
        res.append(r)
        if n == 0:
            return res[::-1]


# the number with these digits in base b, most significant first
def from_digits(ds: list[int], b: int = 10) -> int:
    n = 0
    for d in ds:
        n = n * b + d
    return n


# sum of the digits of n >= 0 in base b
def digit_sum(n: int, b: int = 10) -> int:
    if b == 10:
        return sum(map(int, str(n)))
    s = 0
    while n:
        n, r = divmod(n, b)
        s += r
    return s


# n >= 0 with its base-b digits reversed, so trailing zeros of n are dropped (reverse_digits(120) = 21)
def reverse_digits(n: int, b: int = 10) -> int:
    if b == 10:
        return int(str(n)[::-1])
    return from_digits(digits(n, b)[::-1], b)


# n as a string in base 2..36, digits 0-9 then a-z, with a minus sign if n < 0; int(s, b) converts back
def to_base(n: int, b: int) -> str:
    if n < 0:
        return "-" + to_base(-n, b)
    return "".join(_SYMBOLS[d] for d in digits(n, b))


# whether the base-b digits of n >= 0 read the same both ways
def is_palindrome(n: int, b: int = 10) -> bool:
    s = str(n) if b == 10 else digits(n, b)
    return s == s[::-1]


# whether n uses each digit lo..hi exactly once and no other digit: 1..9 pandigital by default, (0, 9) for 0..9;
# also takes a string, so concatenated products can be checked as is_pandigital(f"{a}{b}{a * b}")
def is_pandigital(n: int | str, lo: int = 1, hi: int = 9) -> bool:
    s = str(n)
    return len(s) == hi - lo + 1 and sorted(s) == [str(d) for d in range(lo, hi + 1)]


# digit DP: sum of acc(s) over every x in [0, n], where s is the state after feeding the base-b digits of x to step,
# most significant first, starting from init; leading zeros are not fed (x = 0 feeds nothing, so it gets acc(init));
# step(s, d) returns the next state, or None to drop every x with this prefix; states must be hashable; acc(s) is
# the weight of x (1 to count, or a value read off s); a range [l, r] is digit_dp(r) - digit_dp(l - 1)
# suffixes(r, s) = the sum over all r-digit suffixes from state s is memoized, so each (length, state) is solved
# once, O(len * b * states)
def digit_dp(n: int, init, step, acc, b: int = 10):
    if n < 0:
        return 0
    dig = digits(n, b) if n else []
    L = len(dig)

    @cache
    def suffixes(r, s):
        if r == 0:
            return acc(s)
        return sum(suffixes(r - 1, t) for d in range(b) if (t := step(s, d)) is not None)

    ans = acc(init)  # x = 0
    for l in range(1, L):  # fewer digits than n
        ans += sum(suffixes(l - 1, t) for d in range(1, b) if (t := step(init, d)) is not None)
    cur = init  # L digits: follow n's prefix, branching below it at each position
    for i in range(L):
        ans += sum(suffixes(L - 1 - i, t) for d in range(i == 0, dig[i]) if (t := step(cur, d)) is not None)
        cur = step(cur, dig[i])
        if cur is None:
            break
    else:
        if L:
            ans += acc(cur)  # x = n
    return ans
