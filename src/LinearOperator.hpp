#pragma once
#include <Eigen/Dense>

class LinearOperator{
    public:
        virtual ~LinearOperator()=default;
        virtual Eigen::VectorXd apply(const Eigen::VectorXd& x) const=0;
        virtual Eigen::Index size() const=0;
};

class MatrixOperator : public LinearOperator{
    public:
        MatrixOperator(const Eigen::MatrixXd& A);
        Eigen::VectorXd apply(const Eigen::VectorXd& x) const override;
        Eigen::Index size() const override;

    private:
        const Eigen::MatrixXd& A_;
};

class ShiftedInverseOperator : public LinearOperator{
    public:
        ShiftedInverseOperator(const Eigen::MatrixXd& A, double shift);
        Eigen::VectorXd apply(const Eigen::VectorXd& x) const override;
        Eigen::Index size() const override;
    
    private:
        Eigen::PartialPivLU<Eigen::MatrixXd> lu_;
};