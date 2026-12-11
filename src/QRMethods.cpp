/**
 * @file QRMethods.cpp
 * @brief Implementation of QRMethod and ShiftedQRMethod.
 */
#include "QRMethods.hpp"
#include "Exceptions.hpp"

#include <cmath>

using namespace std;

namespace{

/**
 * @brief Frobenius norm of the strictly lower triangular part of a matrix.
 *
 * Used as the convergence measure of the QR iteration (the iterates are
 * symmetric, so the upper part has the same norm).
 * @param T Current iterate.
 * @return Norm of the entries below the diagonal.
 */
double offDiagonalNorm(const Eigen::MatrixXd& T){
    return Eigen::MatrixXd(T.triangularView<Eigen::StrictlyLower>()).norm();
}

/**
 * @brief Wilkinson shift of the active block @f$T_{1:m,1:m}@f$.
 *
 * Returns the eigenvalue of the trailing @f$2 \times 2@f$ block
 * @f$\begin{pmatrix} a & b \\ b & c \end{pmatrix}@f$ that is closest to @f$c@f$.
 * @param T Current (symmetric) iterate.
 * @param m Size of the active block, must be at least 2.
 * @return The shift.
 */
double wilkinsonShift(const Eigen::MatrixXd& T, Eigen::Index m){
    const double a=T(m-2, m-2);
    const double b=T(m-1, m-2);
    const double c=T(m-1, m-1);
    if(b==0.0){
        return c;
    }
    const double d=0.5*(a-c);
    const double sign=(d>=0.0)?1.0:-1.0;
    return c-sign*b*b/(abs(d)+sqrt(d*d+b*b));
}
}

void QRMethod::checkSymmetric(const Eigen::MatrixXd& A){
    if(!A.isApprox(A.transpose())){
        throw InputError("matrix must be symmetric for the QR method");
    }
}

void QRMethod::qrFactorize(const Eigen::MatrixXd& A, Eigen::MatrixXd& Q, Eigen::MatrixXd& R){
    const Eigen::Index n=A.rows();
    R=A;
    Q=Eigen::MatrixXd::Identity(n, n);
    for(Eigen::Index k=0; k<n-1; k++){
        Eigen::VectorXd v=R.col(k).tail(n - k);
        const double alpha=((v(0)>=0.0)?-1.0:1.0)*v.norm();
        v(0)-=alpha;
        const double length=v.norm();
        if(length==0.0){
            continue;
        }
        v/=length;
        const Eigen::RowVectorXd w=v.transpose()*R.bottomRows(n-k);
        R.bottomRows(n-k)-=2.0*v*w;
        const Eigen::VectorXd u=Q.rightCols(n-k)*v;
        Q.rightCols(n-k)-=2.0*u*v.transpose();
    }
}

EigenResult QRMethod::solve(const Eigen::MatrixXd& A){
    checkSquare(A);
    checkSymmetric(A);

    const double scale=A.norm();
    Eigen::MatrixXd T=A;
    Eigen::MatrixXd V=Eigen::MatrixXd::Identity(A.rows(), A.cols());
    Eigen::MatrixXd Q;
    Eigen::MatrixXd R;
    int iterations=0;
    while(iterations<maxIterations() && offDiagonalNorm(T)>tolerance()*scale){
        qrFactorize(T, Q, R);
        T=R*Q;
        V=V*Q;
        iterations++;
    }

    EigenResult result;
    result.eigenvalues=T.diagonal();
    result.eigenvectors=V;
    result.iterations=iterations;
    result.converged=offDiagonalNorm(T)<=tolerance()*scale;
    return result;
}

EigenResult ShiftedQRMethod::solve(const Eigen::MatrixXd& A){
    checkSquare(A);
    checkSymmetric(A);

    const Eigen::Index n=A.rows();
    const double scale=A.norm();
    Eigen::MatrixXd T=A;
    Eigen::MatrixXd V=Eigen::MatrixXd::Identity(n, n);
    Eigen::MatrixXd Q;
    Eigen::MatrixXd R;
    Eigen::VectorXd eigenvalues(n);
    Eigen::Index m=n;
    int iterations=0;
    while(m>0){
        if(T.row(m-1).head(m-1).norm()<=tolerance()*scale){
            eigenvalues(m-1)=T(m-1, m-1);
            m--;
            continue;
        }
        if(iterations==maxIterations()){
            break;
        }
        const double shift=wilkinsonShift(T, m);
        const Eigen::MatrixXd I=Eigen::MatrixXd::Identity(m, m);
        const Eigen::MatrixXd B=T.topLeftCorner(m, m)-shift*I;
        qrFactorize(B, Q, R);
        T.topLeftCorner(m, m)=R*Q+shift*I;
        V.leftCols(m)=V.leftCols(m)*Q;
        iterations++;
    }
    eigenvalues.head(m)=T.diagonal().head(m);

    EigenResult result;
    result.eigenvalues=eigenvalues;
    result.eigenvectors=V;
    result.iterations=iterations;
    result.converged=(m==0);
    return result;
}