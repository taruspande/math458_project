/**
 * @file EigenSolver.cpp
 * @brief Implementation of the EigenSolver base class.
 */
#include "EigenSolver.hpp"
#include "Exceptions.hpp"

EigenSolver::EigenSolver(double tolerance, int maxIterations) : tolerance_(tolerance), maxIterations_(maxIterations){}

double EigenSolver::tolerance() const{
    return tolerance_;
}

int EigenSolver::maxIterations() const{
    return maxIterations_;
}

void EigenSolver::checkSquare(const Eigen::MatrixXd& A){
    if(A.rows()!=A.cols()){
        throw InputError("matrix must be square");
    }
}