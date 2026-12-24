// debug printing for local runs; new_file.cpp includes it when LOCAL is defined, and there dbg(...) does nothing on a
// judge. Compile with -DLOCAL -I<path to this folder>. It is a .h so that grab.py and the notebook leave it out
//   dbg(a, b, ...)   prints the line number and "a = ..., b = ..." to stderr
// prints numbers (also __int128), strings, pairs, tuples, anything with begin() and end(), stacks, queues and types with
// their own operator<<, nested in any way; the rows of a nested container go on separate lines, with their index.
// Anything else prints as ?

#pragma once
#include <bits/stdc++.h>

namespace dbg_impl {
using namespace std;

template <class T, class = void> struct Streams: false_type {};
template <class T> struct Streams<T, void_t<decltype(declval<ostream &>() << declval<const T &>())>>: true_type {};
template <class T, class = void> struct Iterates: false_type {};
template <class T> struct Iterates<T, void_t<decltype(std::begin(declval<const T &>()))>>: true_type {};
template <class T, class = void> struct IsTuple: false_type {};
template <class T> struct IsTuple<T, void_t<decltype(tuple_size<T>::value)>>: true_type {};
template <class T, class = void> struct HasTop: false_type {};  // stack, priority_queue
template <class T> struct HasTop<T, void_t<decltype(declval<T &>().top(), declval<T &>().pop())>>: true_type {};
template <class T, class = void> struct HasFront: false_type {};  // queue
template <class T> struct HasFront<T, void_t<decltype(declval<T &>().front(), declval<T &>().pop())>>: true_type {};

template <class T>
void print(ostream &os, const T &x, int depth = 0) {
    if constexpr (is_same_v<T, char>) os << '\'' << x << '\'';
    else if constexpr (is_same_v<T, __int128> || is_same_v<T, unsigned __int128>) {
        unsigned __int128 y = x < 0 ? -(unsigned __int128)x : x;
        string s;
        do s += char('0' + int(y % 10)), y /= 10; while (y);
        if (x < 0) s += '-';
        os << string(s.rbegin(), s.rend());
    } else if constexpr (is_convertible_v<const T &, string_view>) os << '"' << string_view(x) << '"';
    else if constexpr (Streams<T>::value && !is_array_v<T>) os << x;
    else if constexpr (Iterates<T>::value) {
        constexpr bool rows = Iterates<decay_t<decltype(*std::begin(x))>>::value || is_array_v<remove_extent_t<T>>;
        int i = 0;
        os << '{';
        for (auto &&y : x) {
            if (rows) os << '\n' << string(2 * depth + 2, ' ') << i << ": ";
            else if (i) os << ", ";
            i++;
            print(os, y, depth + 1);
        }
        if (rows && i) os << '\n' << string(2 * depth, ' ');
        os << '}';
    } else if constexpr (IsTuple<T>::value) {
        int i = 0;
        os << '(';
        apply([&](const auto &...y) { ((os << (i++ ? ", " : ""), print(os, y, depth)), ...); }, x);
        os << ')';
    } else if constexpr (HasTop<T>::value || HasFront<T>::value) {  // in the order they would be popped
        T y = x;
        for (os << '{'; !y.empty(); y.pop()) {
            if constexpr (HasTop<T>::value) print(os, y.top(), depth);
            else print(os, y.front(), depth);
            if (y.size() > 1) os << ", ";
        }
        os << '}';
    } else os << '?';
}

// splits the text of the arguments at the commas outside of brackets and quotes
inline vector<string> split(const string &s) {
    vector<string> names(1);
    int depth = 0;
    char quote = 0;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (quote) {
            if (c == '\\') names.back() += s[i++];
            else if (c == quote) quote = 0;
        } else if (c == '"' || c == '\'') quote = c;
        else if (strchr("([{", c)) depth++;
        else if (strchr(")]}", c)) depth--;
        else if (c == ',' && depth == 0) {
            names.emplace_back();
            while (i + 1 < s.size() && s[i + 1] == ' ') i++;
            continue;
        }
        names.back() += s[i];
    }
    return names;
}

template <class... T>
void show(int line, const string &text, const T &...x) {
    vector<string> names = split(text);
    bool named = names.size() == sizeof...(x);  // false for something like f<a, b>(c): then the text comes first
    ostringstream os;  // one write, and the format of cerr stays as it is
    os << setprecision(10) << '[' << line << "] ";
    if (!named) os << text << " = ";
    size_t i = 0;
    ((os << (i ? ", " : "") << (named ? names[i] + " = " : ""), i++, print(os, x)), ...);
    cerr << os.str() << endl;
}
}  // namespace dbg_impl

#define dbg(...) dbg_impl::show(__LINE__, #__VA_ARGS__, __VA_ARGS__)
