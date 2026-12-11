/**
 * @file PowerMethods.cpp
 * @brief Implementation of PowerMethod and InversePowerMethod.
 */
#include "PowerMethods.hpp"
#include <cmath>
#include <random>

using namespace std;

EigenResult PowerMethod::solve(const Eigen::MatrixXd& A){
    checkSquare(A);
    const Eigen::MatrixXd B=transform(A);
    mt19937 engine(0);
    normal_distribution<double> dist(0.0, 1.0);
    Eigen::VectorXd x(B.rows());
    for(Eigen::Index i=0; i<x.size(); i++){
        x(i)=dist(engine);
    }
    x.normalize();
    Eigen::VectorXd y=B*x;
    double mu=x.dot(y);
    int iterations=0;
    while(iterations<maxIterations() && (y-mu*x).norm()>tolerance()*abs(mu)){
        x=y.normalized();
        y=B*x;
        mu=x.dot(y);
        iterations++;
    }

    EigenResult result;
    result.eigenvalues=Eigen::VectorXd::Constant(1, toEigenvalue(mu));
    result.eigenvectors=x;
    result.iterations=iterations;
    result.converged=(y-mu*x).norm()<=tolerance()*abs(mu);
    return result;
}

Eigen::MatrixXd PowerMethod::transform(const Eigen::MatrixXd& A) const{
    return A;
}

double PowerMethod::toEigenvalue(double mu) const{
    return mu;
}

InversePowerMethod::InversePowerMethod(double tolerance, int maxIterations, double shift) : PowerMethod(tolerance, maxIterations), shift_(shift){}

Eigen::MatrixXd InversePowerMethod::transform(const Eigen::MatrixXd& A) const{
    const Eigen::MatrixXd shifted=A-shift_*Eigen::MatrixXd::Identity(A.rows(), A.cols());
    return Eigen::PartialPivLU<Eigen::MatrixXd>(shifted).inverse();
}

double InversePowerMethod::toEigenvalue(double mu) const{
    return shift_+1.0/mu;
}