#include "Sources.hpp"
#include "Exceptions.hpp"

#include <fstream>
#include <random>
#include <utility>

using namespace std;

FileSource::FileSource(string path, unique_ptr<MatrixReader> reader) : path_(move(path)), reader_(move(reader)){}

Eigen::MatrixXd FileSource::load(){
    ifstream file(path_);
    if(!file){
        throw InputError("cannot open file '"+path_+"'");
    }
    return reader_->read(file);
}

StreamSource::StreamSource(istream& in, unique_ptr<MatrixReader> reader) : in_(in), reader_(move(reader)){}

Eigen::MatrixXd StreamSource::load() {
    return reader_->read(in_);
}

DiagonalGenerator::DiagonalGenerator(vector<double> values) : values_(move(values)){}

Eigen::MatrixXd DiagonalGenerator::load() {
    const auto n = static_cast<Eigen::Index>(values_.size());
    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(n, n);
    for(Eigen::Index i=0; i<n; i++){
        A(i, i)=values_[i];
    }
    return A;
}

RandomMatrixGenerator::RandomMatrixGenerator(Eigen::Index n, unsigned seed) : n_(n), seed_(seed){}

Eigen::Index RandomMatrixGenerator::size() const{
    return n_;
}

unsigned RandomMatrixGenerator::seed() const{
    return seed_;
}

Eigen::MatrixXd GaussianGenerator::load(){
    mt19937 engine(seed());
    normal_distribution<double> dist(0.0, 1.0);
    Eigen::MatrixXd A(size(), size());
    for(Eigen::Index j=0; j<size(); j++){
        for(Eigen::Index i=0; i<size(); i++){
            A(i, j)=dist(engine);
        }
    }
    return A;
}

Eigen::MatrixXd SymmetricGaussianGenerator::load(){
    const Eigen::MatrixXd G=GaussianGenerator::load();
    return 0.5*(G + G.transpose());
}

Eigen::MatrixXd RademacherGenerator::load(){
    mt19937 engine(seed());
    bernoulli_distribution coin(0.5);
    Eigen::MatrixXd A(size(), size());
    for(Eigen::Index j=0; j<size(); j++){
        for(Eigen::Index i=0; i<size(); i++){
            A(i, j)=coin(engine)?1.0:-1.0;
        }
    }
    return A;
}

Eigen::MatrixXd SymmetricRademacherGenerator::load(){
    Eigen::MatrixXd A = RademacherGenerator::load();
    for(Eigen::Index j=0; j<size(); j++){
        for(Eigen::Index i=j+1; i<size(); i++){
            A(i, j)=A(j, i);
        }
    }
    return A;
}