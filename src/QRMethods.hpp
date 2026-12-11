#pragma once
#include "EigenSolver.hpp"

class QRMethod : public EigenSolver{
    public:
        using EigenSolver::EigenSolver;
        EigenResult solve(const Eigen::MatrixXd& A) override;

    protected:
        static void qrFactorize(const Eigen::MatrixXd& A, Eigen::MatrixXd& Q, Eigen::MatrixXd& R);
        static void checkSymmetric(const Eigen::MatrixXd& A);
};

class ShiftedQRMethod : public QRMethod{
    public:
        using QRMethod::QRMethod;
        EigenResult solve(const Eigen::MatrixXd& A) override;
};