/**
 * @file PowerMethods.hpp
 * @brief Power method and inverse power method with shift.
 */
#pragma once
#include "EigenSolver.hpp"

/**
 * @brief Power method: computes the eigenvalue of largest modulus and its eigenvector.
 *
 * Starting from a normalised random vector @f$x_0@f$ (fixed seed), it iterates
 * @f[ x_{k+1} = \frac{B x_k}{\|B x_k\|}, \qquad \mu_k = x_k^T B x_k, @f]
 * where @f$B@f$ is the operator returned by transform(). It stops when
 * @f$\|B x_k - \mu_k x_k\| \le \mathrm{tol}\,|\mu_k|@f$ or after
 * the maximum number of iterations. The eigenvalue of @f$A@f$ is recovered with toEigenvalue().
 *
 * Variants of the method only need to override transform() and toEigenvalue()
 * (template method pattern), see InversePowerMethod.
 */
class PowerMethod : public EigenSolver{
    public:
        using EigenSolver::EigenSolver;
        /**
         * @brief Run the power iteration on transform(A).
         * @param A Square input matrix.
         * @return One eigenvalue and the corresponding unit eigenvector (a single column).
         * @throws InputError If @p A is not square.
         */
        EigenResult solve(const Eigen::MatrixXd& A) override;

    protected:
        /**
         * @brief Operator on which the power iteration is applied.
         * @param A Input matrix.
         * @return @p A itself for the plain power method.
         */
        virtual Eigen::MatrixXd transform(const Eigen::MatrixXd& A) const;
        /**
         * @brief Map the dominant eigenvalue of the transformed operator back to an eigenvalue of A.
         * @param mu Dominant eigenvalue of transform(A).
         * @return @p mu itself for the plain power method.
         */
        virtual double toEigenvalue(double mu) const;
};

/**
 * @brief Inverse power method with shift: computes the eigenvalue of A closest to a given shift @f$\sigma@f$.
 *
 * Applies the power method to @f$B = (A - \sigma I)^{-1}@f$, whose dominant
 * eigenvalue is @f$\mu = 1/(\lambda - \sigma)@f$, so that @f$\lambda = \sigma + 1/\mu@f$.
 * The inverse is computed with Eigen's LU decomposition with partial pivoting.
 *
 * @warning If @f$\sigma@f$ is exactly an eigenvalue of A, @f$A - \sigma I@f$ is singular.
 */
class InversePowerMethod : public PowerMethod{
    public:
        /**
         * @brief Construct the solver.
         * @param tolerance Relative convergence tolerance.
         * @param maxIterations Maximum number of iterations.
         * @param shift Shift @f$\sigma@f$; the eigenvalue closest to it is computed.
         */
        InversePowerMethod(double tolerance, int maxIterations, double shift);

    protected:
        /**
         * @brief Build the shifted inverse operator.
         * @param A Input matrix.
         * @return @f$(A - \sigma I)^{-1}@f$.
         */
        Eigen::MatrixXd transform(const Eigen::MatrixXd& A) const override;
        /**
         * @brief Recover the eigenvalue of A.
         * @param mu Dominant eigenvalue of @f$(A - \sigma I)^{-1}@f$.
         * @return @f$\sigma + 1/\mu@f$.
         */
        double toEigenvalue(double mu) const override;

    private:
        /** @brief Shift @f$\sigma@f$. */
        double shift_;
};