#pragma once
#include "MatrixReaders.hpp"
#include "MatrixSource.hpp"

#include <istream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

class FileSource : public MatrixSource{
    public:
        FileSource(string path, unique_ptr<MatrixReader> reader);
        Eigen::MatrixXd load() override;

    private:
        string path_;
        unique_ptr<MatrixReader> reader_;
};

class StreamSource : public MatrixSource{
    public:
        StreamSource(istream& in, unique_ptr<MatrixReader> reader);
        Eigen::MatrixXd load() override;

    private:
        istream& in_;
        unique_ptr<MatrixReader> reader_;
};

class DiagonalGenerator : public MatrixSource{
    public:
        DiagonalGenerator(vector<double> values);
        Eigen::MatrixXd load() override;
    
    private:
        vector<double> values_;
};

class RandomMatrixGenerator : public MatrixSource{
    protected:
        RandomMatrixGenerator(Eigen::Index n, unsigned seed);
        Eigen::Index size() const;
        unsigned seed() const;

    private:
        Eigen::Index n_;
        unsigned seed_;
};

class GaussianGenerator : public RandomMatrixGenerator{
    public:
        GaussianGenerator(Eigen::Index n, unsigned seed) : RandomMatrixGenerator(n, seed){}
        Eigen::MatrixXd load() override;
};

class SymmetricGaussianGenerator : public GaussianGenerator{
public:
    using GaussianGenerator::GaussianGenerator;
    Eigen::MatrixXd load() override;
};

class RademacherGenerator : public RandomMatrixGenerator{
public:
    RademacherGenerator(Eigen::Index n, unsigned seed) : RandomMatrixGenerator(n, seed){}
    Eigen::MatrixXd load() override;
};

class SymmetricRademacherGenerator : public RademacherGenerator{
public:
    using RademacherGenerator::RademacherGenerator;
    Eigen::MatrixXd load() override;
};