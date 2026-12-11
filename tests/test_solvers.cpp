/**
 * @file test_solvers.cpp
 * @brief Tests of the power, inverse power, QR and shifted QR methods.
 *
 * The QR methods are validated against Eigen::SelfAdjointEigenSolver and by
 * checking the residual @f$\|AV - V\Lambda\|@f$.
 */
#include "Exceptions.hpp"
#include "PowerMethods.hpp"
#include "QRMethods.hpp"
#include "Sources.hpp"

#include <algorithm>
#include <gtest/gtest.h>

using namespace std;

namespace{

/**
 * @brief Return a copy of a vector sorted in increasing order.
 * @param v Vector to sort.
 * @return The sorted vector.
 */
Eigen::VectorXd sorted(Eigen::VectorXd v) {
    sort(v.data(), v.data() + v.size());
    return v;
}

/**
 * @brief Reference eigenvalues computed with Eigen::SelfAdjointEigenSolver (increasing order).
 * @param A Symmetric matrix.
 * @return The eigenvalues of @p A.
 */
Eigen::VectorXd referenceEigenvalues(const Eigen::MatrixXd& A) {
    return Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd>(A).eigenvalues();
}

}

/** @brief The power method converges to the eigenvalue of largest modulus. */
TEST(PowerMethod, FindsLargestEigenvalue) {
    const Eigen::MatrixXd A = DiagonalGenerator({1.0, 5.0, 3.0}).load();
    const EigenResult result = PowerMethod(1e-10, 1000).solve(A);
    EXPECT_TRUE(result.converged);
    EXPECT_NEAR(result.eigenvalues(0), 5.0, 1e-8);
}

/** @brief The iteration stops at the maximum number of iterations and reports no convergence. */
TEST(PowerMethod, StopsAtMaxIterationsWithoutConverging) {
    const Eigen::MatrixXd A = DiagonalGenerator({1.0, 5.0, 3.0}).load();
    const EigenResult result = PowerMethod(1e-12, 1).solve(A);
    EXPECT_FALSE(result.converged);
    EXPECT_EQ(result.iterations, 1);
}

/** @brief A non-square matrix throws InputError. */
TEST(PowerMethod, NonSquareMatrixThrows) {
    const Eigen::MatrixXd A = Eigen::MatrixXd::Zero(2, 3);
    EXPECT_THROW(PowerMethod(1e-10, 10).solve(A), InputError);
}

/** @brief The inverse power method converges to the eigenvalue closest to the shift. */
TEST(InversePowerMethod, FindsEigenvalueClosestToShift) {
    const Eigen::MatrixXd A = DiagonalGenerator({1.0, 5.0, 3.0}).load();
    const EigenResult result = InversePowerMethod(1e-10, 1000, 2.9).solve(A);
    EXPECT_TRUE(result.converged);
    EXPECT_NEAR(result.eigenvalues(0), 3.0, 1e-8);
}

/** @brief The QR method gives the same eigenvalues as Eigen::SelfAdjointEigenSolver. */
TEST(QRMethod, MatchesReferenceEigenvalues) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(5, 1).load();
    const EigenResult result = QRMethod(1e-10, 100000).solve(A);
    EXPECT_TRUE(result.converged);
    EXPECT_TRUE(sorted(result.eigenvalues).isApprox(referenceEigenvalues(A), 1e-8));
}

/** @brief The QR eigenpairs satisfy @f$AV = V\Lambda@f$. */
TEST(QRMethod, EigenvectorsSatisfyDefinition) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(5, 1).load();
    const EigenResult result = QRMethod(1e-10, 100000).solve(A);
    const Eigen::MatrixXd residual =
        A * result.eigenvectors - result.eigenvectors * result.eigenvalues.asDiagonal();
    EXPECT_LT(residual.norm(), 1e-8);
}

/** @brief A non-symmetric matrix throws InputError. */
TEST(QRMethod, NonSymmetricMatrixThrows) {
    const Eigen::MatrixXd A = GaussianGenerator(4, 1).load();
    EXPECT_THROW(QRMethod(1e-10, 100).solve(A), InputError);
}

/** @brief The shifted QR method gives the same eigenvalues as Eigen::SelfAdjointEigenSolver. */
TEST(ShiftedQRMethod, MatchesReferenceEigenvalues) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(5, 1).load();
    const EigenResult result = ShiftedQRMethod(1e-10, 1000).solve(A);
    EXPECT_TRUE(result.converged);
    EXPECT_TRUE(sorted(result.eigenvalues).isApprox(referenceEigenvalues(A), 1e-8));
}

/** @brief The shifted QR eigenpairs satisfy @f$AV = V\Lambda@f$. */
TEST(ShiftedQRMethod, EigenvectorsSatisfyDefinition) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(8, 2).load();
    const EigenResult result = ShiftedQRMethod(1e-10, 1000).solve(A);
    const Eigen::MatrixXd residual =
        A * result.eigenvectors - result.eigenvectors * result.eigenvalues.asDiagonal();
    EXPECT_LT(residual.norm(), 1e-8);
}

/** @brief The shifted QR method needs fewer iterations than the unshifted QR method. */
TEST(ShiftedQRMethod, NeedsFewerIterationsThanQR) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(8, 2).load();
    const EigenResult plain = QRMethod(1e-10, 100000).solve(A);
    const EigenResult shifted = ShiftedQRMethod(1e-10, 100000).solve(A);
    EXPECT_TRUE(shifted.converged);
    EXPECT_LT(shifted.iterations, plain.iterations);
}

/**
 * @brief All four methods agree with the exact eigenvalues @f$3-\sqrt{3}@f$, @f$3@f$, @f$3+\sqrt{3}@f$
 * of a symmetric tridiagonal 3x3 matrix: the power method finds the largest, the inverse power
 * method with shift 0 the smallest, and both QR methods all three.
 */
TEST(Solvers, AllMethodsAgreeOnSymmetricMatrix){
    Eigen::MatrixXd A(3, 3);
    A<<4, 1, 0,
       1, 3, 1,
       0, 1, 2;
    const double low=3.0-std::sqrt(3.0);
    const double high=3.0+std::sqrt(3.0);

    EXPECT_NEAR(PowerMethod(1e-10, 1000).solve(A).eigenvalues(0), high, 1e-8);
    EXPECT_NEAR(InversePowerMethod(1e-10, 1000, 0.0).solve(A).eigenvalues(0), low, 1e-8);
    for(const Eigen::VectorXd& values : {QRMethod(1e-10, 1000).solve(A).eigenvalues,
                                         ShiftedQRMethod(1e-10, 1000).solve(A).eigenvalues}){
        const Eigen::VectorXd ordered=sorted(values);
        EXPECT_NEAR(ordered(0), low, 1e-8);
        EXPECT_NEAR(ordered(1), 3.0, 1e-8);
        EXPECT_NEAR(ordered(2), high, 1e-8);
    }
}