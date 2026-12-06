// github.com/mattblferrer/competitive-programming
// run with: g++ "-Wl,--stack,268435456" 5.cpp -o 5.exe

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using ull = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
const ld PI = acosl(-1);
const ld EPS = 1e-9;
const ll INF = 2e18;
const ll MOD = 1'000'000'007;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << '\n'
#else
#define dbg(x)
#endif

vector<string> line_to_inst_str(string &line) {
    vector<string> inst_str;
    string curr = "";
    for (char c : line) {
        if (c == '[') curr = "";
        else if (c == ']') inst_str.push_back(curr);
        else if (c == ' ') continue;
        else curr += c;
    }
    return inst_str;
}

vector<vector<ll>> inst_str_to_inst_set(vector<string> &inst_str) {
    vector<vector<ll>> inst;
    for (string s : inst_str) {
        ll type = 0;
        for (char c : s) {
            if (c == '*') type = 1;
            if (c == '/') type = 2;
            if (c == '-') type = 3;
            if (c == 'o') type = 4;
            if (c == 'b') type = 5;
        }

        string tok = "";
        ll a = -1;
        for (char c : s) {
            if (type == 0) tok += c;
            if ((type == 1) && (c != '*')) tok += c;
            if ((type == 2) && (c != '/')) tok += c;
            if (type == 3) {
                if (c == '>') {
                    a = stoll(tok);
                    tok = "";
                }
                else if (c == '-') continue;
                else tok += c;
            }
        }
        if (type == 0) inst.push_back({0, stoll(tok)});
        if (type == 1) inst.push_back({1, stoll(tok)});
        if (type == 2) inst.push_back({2, stoll(tok)});
        if (type == 3) inst.push_back({3, a, stoll(tok)});
        if (type == 4) inst.push_back({4});
        if (type == 5) inst.push_back({5});
    }
    return inst;
}

set<ll> p1;
vector<bool> p2(10'000);

void search_p1(vector<vector<ll>> &inst_set, ll cnt, ll n) {
    p1.insert(n);
    if (cnt == 3) return;

    for (auto &inst : inst_set) {
        ll type = inst[0];
        if (type == 0) search_p1(inst_set, cnt + 1, n * 10 + inst[1]);
        if (type == 1) search_p1(inst_set, cnt + 1, n * inst[1]);
        if (type == 2) search_p1(inst_set, cnt + 1, n / inst[1]);
        if (type == 3) {
            string curr = to_string(n), next = "";
            for (char c : curr) {
                if (c == ('0' + inst[1])) next += ('0' + inst[2]);
                else next += c;
            }
            search_p1(inst_set, cnt + 1, stoll(next));
        }
        if (type == 4) {
            stringstream ss;
            ss << oct << n;
            search_p1(inst_set, cnt + 1, stoll(ss.str()));
        }
        if (type == 5) search_p1(inst_set, cnt + 1, n / 10);
    }
}

void search_p2(vector<vector<ll>> &inst_set, ll n) {
    if (n >= 10'000) return;
    if (p2[n]) return;
    p2[n] = true;

    for (auto &inst : inst_set) {
        ll type = inst[0];
        if (type == 0) search_p2(inst_set, n * 10 + inst[1]);
        if (type == 1) search_p2(inst_set, n * inst[1]);
        if (type == 2) search_p2(inst_set, n / inst[1]);
        if (type == 3) {
            string curr = to_string(n), next = "";
            for (char c : curr) {
                if (c == ('0' + inst[1])) next += ('0' + inst[2]);
                else next += c;
            }
            search_p2(inst_set, stoll(next));
        }
        if (type == 4) {
            stringstream ss;
            ss << oct << n;
            search_p2(inst_set, stoll(ss.str()));
        }
        if (type == 5) search_p2(inst_set, n / 10);
    }
}

void solve() {
    ifstream file("5.txt");
    string line;
    getline(file, line);

    vector<string> inst_str = line_to_inst_str(line);
    vector<vector<ll>> inst_set = inst_str_to_inst_set(inst_str);

    // part 1
    ll ans = 0;
    search_p1(inst_set, 0, 0);
    for (ll pi : p1) {
        ans += pi;
    }
    cout << ans << "\n";

    // part 2
    ll ans2 = 0;
    search_p2(inst_set, 0);
    for (ll i = 0; i < 10'000; i++) {
        if (p2[i]) ans2 += i;
    }

    cout << ans2 << "\n";
}

int main() {
    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}
