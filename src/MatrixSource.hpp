/**
 * @file MatrixSource.hpp
 * @brief Abstract interface for anything that provides an input matrix.
 */
#pragma once
#include <Eigen/Dense>
using namespace std;

/**
 * @brief Interface for objects that produce the matrix to analyse.
 *
 * Implemented by file readers (MatrixReader and subclasses) and by matrix
 * generators (DiagonalGenerator, RandomMatrixGenerator and subclasses).
 */
class MatrixSource {
    public:
        /** @brief Virtual destructor for safe deletion through a base pointer. */
        virtual ~MatrixSource()=default;
        /**
         * @brief Produce the matrix.
         * @return The matrix.
         * @throws InputError If the matrix cannot be produced.
         */
        virtual Eigen::MatrixXd load()=0;
};