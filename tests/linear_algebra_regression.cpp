// SPDX-License-Identifier: Apache-2.0
// Dependency ABI checks; no GPView calculation implementations are changed.
#include <armadillo>
#include <complex>
#include <iostream>
#include <stdexcept>

#if defined(ARMA_USE_WRAPPER) && (defined(ARMA_BLAS_LONG_LONG) || defined(ARMA_BLAS_64BIT_INT))
#error Incompatible Armadillo wrapper and 64-bit BLAS integer configuration
#endif

namespace {
void require(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}
}

int main()
{
    arma::mat a(64, 48), b(48, 32), reference(64, 32, arma::fill::zeros);
    for (arma::uword row = 0; row < a.n_rows; ++row)
        for (arma::uword col = 0; col < a.n_cols; ++col)
            a(row, col) = (static_cast<int>((row + 3 * col) % 13) - 6) * 0.125;
    for (arma::uword row = 0; row < b.n_rows; ++row)
        for (arma::uword col = 0; col < b.n_cols; ++col)
            b(row, col) = (static_cast<int>((2 * row + col) % 11) - 5) * 0.25;
    for (arma::uword row = 0; row < reference.n_rows; ++row)
        for (arma::uword col = 0; col < reference.n_cols; ++col)
            for (arma::uword k = 0; k < a.n_cols; ++k)
                reference(row, col) += a(row, k) * b(k, col);
    require(arma::norm(a * b - reference, "fro") < 1e-11, "Real BLAS multiplication failed");
    arma::cx_mat ca(a, a * 0.5), cb(b, b * -0.25);
    arma::cx_mat expected(reference * 1.125, reference * 0.25);
    require(arma::norm(ca * cb - expected, "fro") < 1e-11, "Complex BLAS multiplication failed");

    arma::mat symmetric = {{2.0, 1.0, 0.0}, {1.0, 2.0, 0.0}, {0.0, 0.0, 4.0}};
    for (const char* method : {"std", "dc"}) {
        arma::vec values;
        arma::mat vectors;
        require(arma::eig_sym(values, vectors, symmetric, method), "Symmetric eigensolver failed");
        require(arma::norm(values - arma::vec({1.0, 3.0, 4.0})) < 1e-11, "Eigenvalues changed");
        require(arma::norm(symmetric * vectors - vectors * arma::diagmat(values), "fro") < 1e-11,
                "Eigenvector residual failed");
    }
    arma::vec rhs = {1.0, 2.0, 3.0};
    require(arma::norm(symmetric * arma::solve(symmetric, rhs) - rhs) < 1e-11, "Linear solve failed");
    arma::mat u, v;
    arma::vec singular_values;
    require(arma::svd_econ(u, singular_values, v, a), "SVD failed");
    require(arma::norm(u * arma::diagmat(singular_values) * v.t() - a, "fro") < 1e-10,
            "SVD reconstruction failed");
    arma::cx_mat hermitian = arma::conv_to<arma::cx_mat>::from(symmetric);
    hermitian(0, 1) = std::complex<double>(1.0, 0.5);
    hermitian(1, 0) = std::conj(hermitian(0, 1));
    arma::vec eigenvalues;
    arma::cx_mat eigenvectors;
    require(arma::eig_sym(eigenvalues, eigenvectors, hermitian, "std"), "Hermitian eigensolver failed");
    require(arma::norm(hermitian * eigenvectors - eigenvectors * arma::diagmat(eigenvalues), "fro") < 1e-11,
            "Hermitian eigenvector residual failed");
    std::cout << "BLAS/LAPACK real and complex ABI checks passed; Armadillo "
              << arma::arma_version::as_string() << '\n';
}
