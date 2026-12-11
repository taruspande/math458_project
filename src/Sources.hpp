/**
 * @file Sources.hpp
 * @brief Matrix sources that generate a matrix instead of reading it (diagonal and random matrices).
 */
#pragma once
#include "MatrixReaders.hpp"
#include "MatrixSource.hpp"

#include <vector>

using namespace std;

/**
 * @brief Generates the diagonal matrix @f$\mathrm{diag}(d_1, \dots, d_n)@f$.
 *
 * Useful for testing, since the eigenvalues are known exactly.
 */
class DiagonalGenerator : public MatrixSource{
    public:
        /**
         * @brief Construct the generator.
         * @param values Diagonal entries @f$d_1, \dots, d_n@f$.
         */
        DiagonalGenerator(vector<double> values);
        /**
         * @brief Build the diagonal matrix.
         * @return An @f$n \times n@f$ matrix with the given values on the diagonal and zeros elsewhere.
         */
        Eigen::MatrixXd load() override;
    
    private:
        /** @brief Diagonal entries. */
        vector<double> values_;
};

/**
 * @brief Base class of the random square matrix generators.
 *
 * Stores the matrix size and the seed of the std::mt19937 engine, so the same
 * seed always gives the same matrix. Subclasses implement load().
 */
class RandomMatrixGenerator : public MatrixSource{
    protected:
        /**
         * @brief Construct the generator.
         * @param n Matrix size (the matrix is @f$n \times n@f$).
         * @param seed Seed of the random engine.
         */
        RandomMatrixGenerator(Eigen::Index n, unsigned seed);
        /** @return The matrix size n. */
        Eigen::Index size() const;
        /** @return The seed of the random engine. */
        unsigned seed() const;

    private:
        /** @brief Matrix size. */
        Eigen::Index n_;
        /** @brief Seed of the random engine. */
        unsigned seed_;
};

/**
 * @brief Generates a matrix with independent standard normal entries @f$\mathcal{N}(0,1)@f$.
 */
class GaussianGenerator : public RandomMatrixGenerator{
    public:
        /**
         * @brief Construct the generator.
         * @param n Matrix size.
         * @param seed Seed of the random engine.
         */
        GaussianGenerator(Eigen::Index n, unsigned seed) : RandomMatrixGenerator(n, seed){}
        /**
         * @brief Draw the Gaussian matrix.
         * @return An @f$n \times n@f$ matrix with i.i.d. @f$\mathcal{N}(0,1)@f$ entries.
         */
        Eigen::MatrixXd load() override;
};

/**
 * @brief Generates a symmetric Gaussian matrix @f$(G + G^T)/2@f$, with @f$G@f$ from GaussianGenerator.
 */
class SymmetricGaussianGenerator : public GaussianGenerator{
public:
    using GaussianGenerator::GaussianGenerator;
    /**
     * @brief Draw the symmetric Gaussian matrix.
     * @return @f$(G + G^T)/2@f$.
     */
    Eigen::MatrixXd load() override;
};

/**
 * @brief Generates a matrix with independent Rademacher entries (+1 or -1 with probability 1/2 each).
 */
class RademacherGenerator : public RandomMatrixGenerator{
public:
    /**
     * @brief Construct the generator.
     * @param n Matrix size.
     * @param seed Seed of the random engine.
     */
    RademacherGenerator(Eigen::Index n, unsigned seed) : RandomMatrixGenerator(n, seed){}
    /**
     * @brief Draw the Rademacher matrix.
     * @return An @f$n \times n@f$ matrix with i.i.d. @f$\pm 1@f$ entries.
     */
    Eigen::MatrixXd load() override;
};

/**
 * @brief Generates a symmetric Rademacher matrix by copying the upper triangle of a Rademacher matrix into the lower triangle.
 */
class SymmetricRademacherGenerator : public RademacherGenerator{
public:
    using RademacherGenerator::RademacherGenerator;
    /**
     * @brief Draw the symmetric Rademacher matrix.
     * @return A symmetric @f$n \times n@f$ matrix with @f$\pm 1@f$ entries.
     */
    Eigen::MatrixXd load() override;
};