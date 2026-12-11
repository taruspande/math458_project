/**
 * @file ResultWriters.cpp
 * @brief Implementation of the TXT, CSV and XML result writers.
 */
#include "ResultWriters.hpp"
#include "Exceptions.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <utility>

using namespace std;

namespace{

/**
 * @brief Write the components of a vector separated by single spaces.
 * @param out Destination stream.
 * @param v Vector to write.
 */
void writeComponents(ostream& out, const Eigen::VectorXd& v){
    for(Eigen::Index i=0; i<v.size(); i++){
        out<<(i>0?" ":"")<<v(i);
    }
}

}

ResultWriter::ResultWriter(string path) : path_(move(path)){}

void ResultWriter::write(const EigenResult& result) const{
    if(path_=="-"){
        format(result, cout);
        return;
    }
    ofstream file(path_);
    if(!file){
        throw OutputError("cannot open file '"+path_+"'");
    }
    format(result, file);
}

void TxtResultWriter::format(const EigenResult& result, ostream& out) const{
    out<<setprecision(15);
    out<<"converged: "<<result.converged<<'\n';
    out<<"iterations: "<<result.iterations<<'\n';
    for(Eigen::Index i=0; i<result.eigenvalues.size(); i++){
        out<<result.eigenvalues(i)<<", [";
        writeComponents(out, result.eigenvectors.col(i));
        out<<"]\n";
    }
}

void CsvResultWriter::format(const EigenResult& result, ostream& out) const{
    out<<setprecision(15);
    out<<"converged,"<<result.converged<<'\n';
    out<<"iterations,"<<result.iterations<<'\n';
    for(Eigen::Index i=0; i<result.eigenvalues.size(); i++){
        out<<result.eigenvalues(i)<<",[";
        writeComponents(out, result.eigenvectors.col(i));
        out<<"]\n";
    }
}

void XmlResultWriter::format(const EigenResult& result, ostream& out) const{
    out<<setprecision(15);
    out<<"<result>\n";
    out<<"  <converged>"<<result.converged<<"</converged>\n";
    out<<"  <iterations>"<<result.iterations<<"</iterations>\n";
    for(Eigen::Index i=0; i<result.eigenvalues.size(); i++){
        out<<"  <eigenpair>\n";
        out<<"    <eigenvalue>"<<result.eigenvalues(i)<<"</eigenvalue>\n";
        out<<"    <eigenvector>";
        writeComponents(out, result.eigenvectors.col(i));
        out<<"</eigenvector>\n";
        out<<"  </eigenpair>\n";
    }
    out<<"</result>\n";
}