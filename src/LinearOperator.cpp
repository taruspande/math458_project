#include "LinearOperator.hpp"

MatrixOperator::MatrixOperator(const Eigen::MatrixXd& A) : A_(A){}

Eigen::VectorXd MatrixOperator::apply(const Eigen::VectorXd& x) const{
    return A_*x;
}

Eigen::Index MatrixOperator::size() const{
    return A_.rows();
}

ShiftedInverseOperator::ShiftedInverseOperator(const Eigen::MatrixXd& A, double shift) : lu_(A-shift*Eigen::MatrixXd::Identity(A.rows(), A.cols())){}

Eigen::VectorXd ShiftedInverseOperator::apply(const Eigen::VectorXd& x) const{
    return lu_.solve(x);
}

Eigen::Index ShiftedInverseOperator::size() const{
    return lu_.rows();
}