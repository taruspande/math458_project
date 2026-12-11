#pragma once
#include "EigenSolver.hpp"

class PowerMethod : public EigenSolver{
    public:
        using EigenSolver::EigenSolver;
        EigenResult solve(const Eigen::MatrixXd& A) override;

    protected:
        virtual Eigen::MatrixXd transform(const Eigen::MatrixXd& A) const;
        virtual double toEigenvalue(double mu) const;
};

class InversePowerMethod : public PowerMethod{
    public:
        InversePowerMethod(double tolerance, int maxIterations, double shift);

    protected:
        Eigen::MatrixXd transform(const Eigen::MatrixXd& A) const override;
        double toEigenvalue(double mu) const override;

    private:
        double shift_;
};