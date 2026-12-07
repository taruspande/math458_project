#pragma once
#include "EigenResult.hpp"

#include <Eigen/Dense>

class EigenSolver {
public:
    EigenSolver(double tolerance, int maxIterations);
    virtual ~EigenSolver()=default;
    virtual EigenResult solve(const Eigen::MatrixXd& A)=0;

protected:
    double tolerance() const;
    int maxIterations() const;
    static void checkSquare(const Eigen::MatrixXd& A);

private:
    double tolerance_;
    int maxIterations_;
};