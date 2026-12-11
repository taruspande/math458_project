/**
 * @file QRMethods.hpp
 * @brief QR iteration for symmetric matrices, with and without shift and deflation.
 */
#pragma once
#include "EigenSolver.hpp"

/**
 * @brief Unshifted QR method for symmetric matrices: computes all eigenpairs.
 *
 * Starting from @f$T_0 = A@f$, it iterates
 * @f[ T_k = Q_k R_k, \qquad T_{k+1} = R_k Q_k, \qquad V_{k+1} = V_k Q_k, @f]
 * until the Frobenius norm of the strictly lower part of @f$T_k@f$ is at most
 * @f$\mathrm{tol}\,\|A\|_F@f$ or the maximum number of iterations is reached.
 * The eigenvalues are the diagonal of @f$T_k@f$ and the eigenvectors are the columns of @f$V_k@f$.
 */
class QRMethod : public EigenSolver{
    public:
        using EigenSolver::EigenSolver;
        /**
         * @brief Run the unshifted QR iteration.
         * @param A Square symmetric input matrix.
         * @return All eigenvalues and the matrix of eigenvectors (column-wise).
         * @throws InputError If @p A is not square or not symmetric.
         */
        EigenResult solve(const Eigen::MatrixXd& A) override;

    protected:
        /**
         * @brief Householder QR factorisation @f$A = QR@f$.
         * @param A Square matrix to factorise.
         * @param[out] Q Orthogonal factor.
         * @param[out] R Upper triangular factor.
         */
        static void qrFactorize(const Eigen::MatrixXd& A, Eigen::MatrixXd& Q, Eigen::MatrixXd& R);
        /**
         * @brief Check that a matrix is symmetric (up to Eigen's isApprox() precision).
         * @param A Matrix to check.
         * @throws InputError If @p A is not symmetric.
         */
        static void checkSymmetric(const Eigen::MatrixXd& A);
};

/**
 * @brief Shifted QR method with deflation for symmetric matrices.
 *
 * Works on an active leading block @f$T_{1:m,1:m}@f$. At each step a Wilkinson
 * shift @f$s@f$ is computed from the trailing @f$2 \times 2@f$ block and
 * @f[ T - sI = QR, \qquad T \leftarrow RQ + sI @f]
 * is applied to the active block. When the off-diagonal part of row @f$m@f$
 * is at most @f$\mathrm{tol}\,\|A\|_F@f$, @f$T_{mm}@f$ is accepted as an
 * eigenvalue and the active block shrinks by one (deflation). The method has
 * converged when all eigenvalues are deflated.
 */
class ShiftedQRMethod : public QRMethod{
    public:
        using QRMethod::QRMethod;
        /**
         * @brief Run the shifted QR iteration with deflation.
         * @param A Square symmetric input matrix.
         * @return All eigenvalues and the matrix of eigenvectors (column-wise). If the
         * iteration limit is reached, the not yet deflated eigenvalues are taken from
         * the diagonal of the active block and @c converged is false.
         * @throws InputError If @p A is not square or not symmetric.
         */
        EigenResult solve(const Eigen::MatrixXd& A) override;
};