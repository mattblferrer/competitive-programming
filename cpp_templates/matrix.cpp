#include <bits/stdc++.h>

class Matrix {
    public:
    std::vector<std::vector<long long>> mat;

    Matrix(int n) {
        mat.resize(n, std::vector<long long>(n));
        for (int i = 0; i < n; i++) mat[i][i] = 1;
    }
    Matrix(int n, int m) {
        mat.resize(n, std::vector<long long>(m));
    }
    Matrix(std::vector<std::vector<long long>> in) {
        mat = in;
    }
    friend std::ostream& operator<<(std::ostream& out, const Matrix& a) {
        int n = a.mat.size(), m = a.mat[0].size();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) std::cout << a.mat[i][j] << " ";
            std::cout << "\n";
        }
        return std::cout;
    }
};

Matrix matrix_input(int n, int m) {
    Matrix a(n, m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) std::cin >> a.mat[i][j];
    }   
    return a;
}

Matrix multiply(Matrix a, Matrix b, long long mod) {
    int n1 = a.mat.size(), m1 = a.mat[0].size();
    int n2 = b.mat.size(), m2 = b.mat[0].size();
    Matrix c(n1, m2);
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < m2; j++) {
            for (int k = 0; k < m1; k++) {
                c.mat[i][j] = (c.mat[i][j] + a.mat[i][k] * b.mat[k][j]) % mod;
            }
        }
    }
    return c;
}

Matrix power(Matrix a, long long b, long long mod) {
    Matrix ans = Matrix(a.mat.size());
    while (b) {
        if (b % 2) {
            ans = multiply(ans, a, mod);
        }
        a = multiply(a, a, mod);
        b >>= 1;
    }
    return ans;
}