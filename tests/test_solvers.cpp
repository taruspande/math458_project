#include "Exceptions.hpp"
#include "PowerMethods.hpp"
#include "QRMethods.hpp"
#include "Sources.hpp"

#include <algorithm>
#include <gtest/gtest.h>

using namespace std;

namespace{

Eigen::VectorXd sorted(Eigen::VectorXd v) {
    sort(v.data(), v.data() + v.size());
    return v;
}

Eigen::VectorXd referenceEigenvalues(const Eigen::MatrixXd& A) {
    return Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd>(A).eigenvalues();
}

}

TEST(PowerMethod, FindsLargestEigenvalue) {
    const Eigen::MatrixXd A = DiagonalGenerator({1.0, 5.0, 3.0}).load();
    const EigenResult result = PowerMethod(1e-10, 1000).solve(A);
    EXPECT_TRUE(result.converged);
    EXPECT_NEAR(result.eigenvalues(0), 5.0, 1e-8);
}

TEST(PowerMethod, StopsAtMaxIterationsWithoutConverging) {
    const Eigen::MatrixXd A = DiagonalGenerator({1.0, 5.0, 3.0}).load();
    const EigenResult result = PowerMethod(1e-12, 1).solve(A);
    EXPECT_FALSE(result.converged);
    EXPECT_EQ(result.iterations, 1);
}

TEST(PowerMethod, NonSquareMatrixThrows) {
    const Eigen::MatrixXd A = Eigen::MatrixXd::Zero(2, 3);
    EXPECT_THROW(PowerMethod(1e-10, 10).solve(A), InputError);
}

TEST(InversePowerMethod, FindsEigenvalueClosestToShift) {
    const Eigen::MatrixXd A = DiagonalGenerator({1.0, 5.0, 3.0}).load();
    const EigenResult result = InversePowerMethod(1e-10, 1000, 2.9).solve(A);
    EXPECT_TRUE(result.converged);
    EXPECT_NEAR(result.eigenvalues(0), 3.0, 1e-8);
}

TEST(QRMethod, MatchesReferenceEigenvalues) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(5, 1).load();
    const EigenResult result = QRMethod(1e-10, 100000).solve(A);
    EXPECT_TRUE(result.converged);
    EXPECT_TRUE(sorted(result.eigenvalues).isApprox(referenceEigenvalues(A), 1e-8));
}

TEST(QRMethod, EigenvectorsSatisfyDefinition) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(5, 1).load();
    const EigenResult result = QRMethod(1e-10, 100000).solve(A);
    const Eigen::MatrixXd residual =
        A * result.eigenvectors - result.eigenvectors * result.eigenvalues.asDiagonal();
    EXPECT_LT(residual.norm(), 1e-8);
}

TEST(QRMethod, NonSymmetricMatrixThrows) {
    const Eigen::MatrixXd A = GaussianGenerator(4, 1).load();
    EXPECT_THROW(QRMethod(1e-10, 100).solve(A), InputError);
}

TEST(ShiftedQRMethod, MatchesReferenceEigenvalues) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(5, 1).load();
    const EigenResult result = ShiftedQRMethod(1e-10, 1000).solve(A);
    EXPECT_TRUE(result.converged);
    EXPECT_TRUE(sorted(result.eigenvalues).isApprox(referenceEigenvalues(A), 1e-8));
}

TEST(ShiftedQRMethod, EigenvectorsSatisfyDefinition) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(8, 2).load();
    const EigenResult result = ShiftedQRMethod(1e-10, 1000).solve(A);
    const Eigen::MatrixXd residual =
        A * result.eigenvectors - result.eigenvectors * result.eigenvalues.asDiagonal();
    EXPECT_LT(residual.norm(), 1e-8);
}

TEST(ShiftedQRMethod, NeedsFewerIterationsThanQR) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(8, 2).load();
    const EigenResult plain = QRMethod(1e-10, 100000).solve(A);
    const EigenResult shifted = ShiftedQRMethod(1e-10, 100000).solve(A);
    EXPECT_TRUE(shifted.converged);
    EXPECT_LT(shifted.iterations, plain.iterations);
}