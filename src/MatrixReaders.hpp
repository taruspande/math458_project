#pragma once
#include <istream>
#include <Eigen/Dense>
#include <string>
#include <vector>

using namespace std;

class MatrixReader{
    public:
        virtual ~MatrixReader()=default;
        virtual Eigen::MatrixXd read(istream& in) const=0;
};

class LineBasedMatrixReader : public MatrixReader{
    public:
        Eigen::MatrixXd read(istream& in) const override;
    protected:
        virtual vector<double> parseRow(const string& line) const=0;
};

class TxtMatrixReader : public LineBasedMatrixReader {
    protected:
        vector<double> parseRow(const string& line) const override;
};

class CsvMatrixReader : public LineBasedMatrixReader{
    protected:
        vector<double> parseRow(const string& line) const override;
};

class XmlMatrixReader : public MatrixReader{
    public:
        Eigen::MatrixXd read(istream& in) const override;
};