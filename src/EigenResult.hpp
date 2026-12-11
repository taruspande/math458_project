/**
 * @file EigenResult.hpp
 * @brief Plain data structure returned by every eigenvalue solver.
 */
#pragma once
#include <Eigen/Dense>

/**
 * @brief Output of an EigenSolver: computed eigenpairs and convergence info.
 *
 * Eigenvalue @c eigenvalues(i) is paired with the eigenvector stored in
 * column @c i of @c eigenvectors.
 */
struct EigenResult{
    /** @brief Computed eigenvalues (one entry per eigenpair). */
    Eigen::VectorXd eigenvalues;
    /** @brief Eigenvectors stored column-wise; column i belongs to eigenvalues(i). */
    Eigen::MatrixXd eigenvectors;
    /** @brief Number of iterations performed by the solver. */
    int iterations=0;
    /** @brief True if the stopping criterion was met before the iteration limit. */
    bool converged=false;
};