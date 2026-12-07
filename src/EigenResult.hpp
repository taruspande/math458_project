#pragma once
#include <Eigen/Dense>

struct EigenResult{
    Eigen::VectorXd eigenvalues;
    Eigen::MatrixXd eigenvectors;
    int iterations=0;
    bool converged=false;
};