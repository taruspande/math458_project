#include "Exceptions.hpp"
#include "MatrixReaders.hpp"
#include "Sources.hpp"

#include <gtest/gtest.h>
#include <sstream>

using namespace std;

TEST(Readers, CsvTxtXmlGiveSameMatrix){
    istringstream csv("1,2\n3,4\n");
    istringstream txt("1 2\n3 4\n");
    istringstream xml("<matrix><row>1 2</row><row>3 4</row></matrix>");
    const Eigen::MatrixXd fromCsv=CsvMatrixReader("-").parse(csv);
    EXPECT_TRUE(fromCsv==TxtMatrixReader("-").parse(txt));
    EXPECT_TRUE(fromCsv==XmlMatrixReader("-").parse(xml));
}

TEST(Readers, DifferentRowLengthsThrow){
    istringstream in("1 2\n3\n");
    EXPECT_THROW(TxtMatrixReader("-").parse(in), InputError);
}

TEST(Readers, NotANumberThrows){
    istringstream in("1.5abc 2\n");
    EXPECT_THROW(TxtMatrixReader("-").parse(in), InputError);
}

TEST(Readers, MissingFileThrows){
    CsvMatrixReader source("missing.csv");
    EXPECT_THROW(source.load(), InputError);
}

TEST(Generators, DiagonalPutsValuesOnDiagonal){
    Eigen::MatrixXd expected=Eigen::MatrixXd::Zero(2, 2);
    expected(0, 0)=3.0;
    expected(1, 1)=5.0;
    EXPECT_TRUE(DiagonalGenerator({3.0, 5.0}).load()==expected);
}

TEST(Generators, SameSeedSameMatrix){
    EXPECT_TRUE(GaussianGenerator(4, 1).load()==GaussianGenerator(4, 1).load());
}

TEST(Generators, SymmetricGaussianIsSymmetric){
    const Eigen::MatrixXd A=SymmetricGaussianGenerator(4, 1).load();
    EXPECT_TRUE(A==A.transpose());
}

TEST(Generators, RademacherEntriesArePlusMinusOne){
    const Eigen::MatrixXd A=RademacherGenerator(4, 1).load();
    EXPECT_TRUE((A.cwiseAbs().array()==1.0).all());
}

TEST(Generators, SymmetricRademacherIsSymmetricWithUnitEntries){
    const Eigen::MatrixXd A=SymmetricRademacherGenerator(4, 1).load();
    EXPECT_TRUE(A==A.transpose());
    EXPECT_TRUE((A.cwiseAbs().array()==1.0).all());
}