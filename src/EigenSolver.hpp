/**
 * @file EigenSolver.hpp
 * @brief Abstract base class of all eigenvalue solvers.
 */
#pragma once
#include "EigenResult.hpp"

#include <Eigen/Dense>

/**
 * @brief Common interface for iterative eigenvalue solvers.
 *
 * Stores the stopping parameters shared by all methods (tolerance and maximum
 * number of iterations). Concrete methods (PowerMethod, InversePowerMethod,
 * QRMethod, ShiftedQRMethod) implement solve(). New methods are added by
 * deriving from this class and registering them in makeSolver().
 */
class EigenSolver {
public:
    /**
     * @brief Construct a solver with its stopping parameters.
     * @param tolerance Relative tolerance used in the convergence test.
     * @param maxIterations Maximum number of iterations before giving up.
     */
    EigenSolver(double tolerance, int maxIterations);
    /** @brief Virtual destructor for safe deletion through a base pointer. */
    virtual ~EigenSolver()=default;
    /**
     * @brief Compute eigenvalues (and eigenvectors) of a matrix.
     * @param A Square input matrix.
     * @return The computed eigenpairs, the number of iterations and whether the method converged.
     * @throws InputError If @p A does not satisfy the requirements of the method.
     */
    virtual EigenResult solve(const Eigen::MatrixXd& A)=0;

protected:
    /** @return The relative convergence tolerance. */
    double tolerance() const;
    /** @return The maximum number of iterations. */
    int maxIterations() const;
    /**
     * @brief Check that a matrix is square.
     * @param A Matrix to check.
     * @throws InputError If @p A is not square.
     */
    static void checkSquare(const Eigen::MatrixXd& A);

private:
    /** @brief Relative convergence tolerance. */
    double tolerance_;
    /** @brief Maximum number of iterations. */
    int maxIterations_;
};