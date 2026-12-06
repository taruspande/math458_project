#pragma once
#include <Eigen/Dense>
using namespace std;

class MatrixSource {
    public:
        virtual ~MatrixSource()=default;
        virtual Eigen::MatrixXd load()=0;
};