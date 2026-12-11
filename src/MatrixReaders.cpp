/**
 * @file MatrixReaders.cpp
 * @brief Implementation of the TXT, CSV and XML matrix readers.
 */
#include "MatrixReaders.hpp"
#include "Exceptions.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <tinyxml2.h>
#include <utility>

using namespace std;

namespace{
    /**
     * @brief Convert a whole token to a double.
     * @param token Text to convert.
     * @return The number.
     * @throws InputError If the token is not entirely a number (e.g. @c "1.5abc").
     */
    double parseDouble(const string& token){
        try{
            size_t used=0;
            const double value=stod(token, &used);
            if(used==token.size()){
                return value;
            }
        }
        catch(const exception&){}
        throw InputError("not a number: '"+token+"'");
    }

    /**
     * @brief Split a line on whitespace and convert each token to a double.
     * @param line Line to split.
     * @return The numbers in the line.
     * @throws InputError If a token is not a number.
     */
    vector<double> splitOnWhitespace(const string& line){
        istringstream tokens(line);
        vector<double> row;
        string token;
        while (tokens>>token){
            row.push_back(parseDouble(token));
        }
        return row;
    }

    /**
     * @brief Build an Eigen matrix from a list of rows.
     * @param rows Rows of the matrix.
     * @return The matrix.
     * @throws InputError If there are no rows or the rows have different lengths.
     */
    Eigen::MatrixXd toMatrix(const vector<vector<double>>& rows){
        if(rows.empty()){
            throw InputError("no matrix data found");
        }
        const auto nRows=static_cast<Eigen::Index>(rows.size());
        const auto nCols=static_cast<Eigen::Index>(rows.front().size());
        Eigen::MatrixXd A(nRows, nCols);
        for(Eigen::Index i=0; i<nRows; i++){
            if(rows[i].size()!=rows.front().size()){
                throw InputError("rows have different lengths");
            }
            for(Eigen::Index j=0; j<nCols; j++){
                A(i, j)=rows[i][j];
            }
        }
        return A;
    }
}

MatrixReader::MatrixReader(string path) : path_(move(path)){}

Eigen::MatrixXd MatrixReader::load(){
    if(path_=="-"){
        return parse(cin);
    }
    ifstream file(path_);
    if(!file){
        throw InputError("cannot open file '"+path_+"'");
    }
    return parse(file);
}

Eigen::MatrixXd LineBasedMatrixReader::parse(istream& in) const{
    vector<vector<double>> rows;
    string line;
    while(getline(in, line)){
        if(line.find_first_not_of(" \t\r")==string::npos){
            continue;
        }
        rows.push_back(parseRow(line));
    }
    return toMatrix(rows);
}

vector<double> TxtMatrixReader::parseRow(const string& line) const{
    return splitOnWhitespace(line);
}

vector<double> CsvMatrixReader::parseRow(const string& line) const{
    string spaced=line;
    replace(spaced.begin(), spaced.end(), ',', ' ');
    return splitOnWhitespace(spaced);
}

Eigen::MatrixXd XmlMatrixReader::parse(istream& in) const{
    const string text((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    tinyxml2::XMLDocument doc;
    if(doc.Parse(text.c_str())!=tinyxml2::XML_SUCCESS){
        throw InputError(string("invalid XML: ")+doc.ErrorStr());
    }
    const tinyxml2::XMLElement* root=doc.FirstChildElement("matrix");
    if(root==nullptr){
        throw InputError("XML: missing <matrix> element");
    }
    vector<vector<double>> rows;
    for(const tinyxml2::XMLElement* row=root->FirstChildElement("row"); row!=nullptr; row=row->NextSiblingElement("row")){
        rows.push_back(splitOnWhitespace(row->GetText()!=nullptr?row->GetText():""));
    }
    return toMatrix(rows);
}