#pragma once
#include "MatrixSource.hpp"
#include <istream>
#include <Eigen/Dense>
#include <string>
#include <vector>

using namespace std;

class MatrixReader : public MatrixSource{
    public:
        MatrixReader(string path);
        Eigen::MatrixXd load() override;
        virtual Eigen::MatrixXd parse(istream& in) const=0;

    private:
        string path_;
};

class LineBasedMatrixReader : public MatrixReader{
    public:
        using MatrixReader::MatrixReader;
        Eigen::MatrixXd parse(istream& in) const override;

    protected:
        virtual vector<double> parseRow(const string& line) const=0;
};

class TxtMatrixReader : public LineBasedMatrixReader{
    public:
        using LineBasedMatrixReader::LineBasedMatrixReader;

    protected:
        vector<double> parseRow(const string& line) const override;
};

class CsvMatrixReader : public LineBasedMatrixReader{
    public:
        using LineBasedMatrixReader::LineBasedMatrixReader;

    protected:
        vector<double> parseRow(const string& line) const override;
};

class XmlMatrixReader:public MatrixReader{
    public:
        using MatrixReader::MatrixReader;
        Eigen::MatrixXd parse(istream& in) const override;
};