/**
 * @file test_input.cpp
 * @brief Tests of the matrix readers (TXT, CSV, XML) and of the matrix generators.
 */
#include "Exceptions.hpp"
#include "MatrixReaders.hpp"
#include "Sources.hpp"

#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <iostream>

using namespace std;

/** @brief The CSV, TXT and XML readers give the same matrix for the same data. */
TEST(Readers, CsvTxtXmlGiveSameMatrix){
    istringstream csv("1,2\n3,4\n");
    istringstream txt("1 2\n3 4\n");
    istringstream xml("<matrix><row>1 2</row><row>3 4</row></matrix>");
    const Eigen::MatrixXd fromCsv=CsvMatrixReader("-").parse(csv);
    EXPECT_TRUE(fromCsv==TxtMatrixReader("-").parse(txt));
    EXPECT_TRUE(fromCsv==XmlMatrixReader("-").parse(xml));
}

/** @brief Rows of different lengths throw InputError. */
TEST(Readers, DifferentRowLengthsThrow){
    istringstream in("1 2\n3\n");
    EXPECT_THROW(TxtMatrixReader("-").parse(in), InputError);
}

/** @brief An entry that is not a number throws InputError. */
TEST(Readers, NotANumberThrows){
    istringstream in("1.5abc 2\n");
    EXPECT_THROW(TxtMatrixReader("-").parse(in), InputError);
}

/** @brief A file that does not exist throws InputError. */
TEST(Readers, MissingFileThrows){
    CsvMatrixReader source("missing.csv");
    EXPECT_THROW(source.load(), InputError);
}

/** @brief DiagonalGenerator puts the values on the diagonal and zeros elsewhere. */
TEST(Generators, DiagonalPutsValuesOnDiagonal){
    Eigen::MatrixXd expected=Eigen::MatrixXd::Zero(2, 2);
    expected(0, 0)=3.0;
    expected(1, 1)=5.0;
    EXPECT_TRUE(DiagonalGenerator({3.0, 5.0}).load()==expected);
}

/** @brief The same seed gives the same random matrix. */
TEST(Generators, SameSeedSameMatrix){
    EXPECT_TRUE(GaussianGenerator(4, 1).load()==GaussianGenerator(4, 1).load());
}

/** @brief SymmetricGaussianGenerator gives a symmetric matrix. */
TEST(Generators, SymmetricGaussianIsSymmetric){
    const Eigen::MatrixXd A=SymmetricGaussianGenerator(4, 1).load();
    EXPECT_TRUE(A==A.transpose());
}

/** @brief RademacherGenerator gives entries equal to +1 or -1. */
TEST(Generators, RademacherEntriesArePlusMinusOne){
    const Eigen::MatrixXd A=RademacherGenerator(4, 1).load();
    EXPECT_TRUE((A.cwiseAbs().array()==1.0).all());
}

/** @brief SymmetricRademacherGenerator gives a symmetric matrix with entries +1 or -1. */
TEST(Generators, SymmetricRademacherIsSymmetricWithUnitEntries){
    const Eigen::MatrixXd A=SymmetricRademacherGenerator(4, 1).load();
    EXPECT_TRUE(A==A.transpose());
    EXPECT_TRUE((A.cwiseAbs().array()==1.0).all());
}

/** @brief load() reads a matrix from a CSV file written to disk (removed afterwards). */
TEST(Readers, LoadReadsARealFile){
    const filesystem::path path=filesystem::temp_directory_path()/"eigen_test_matrix.csv";
    {
        ofstream file(path);
        file<<"1,2\n3,4\n";
    }
    const Eigen::MatrixXd A=CsvMatrixReader(path.string()).load();
    filesystem::remove(path);
    Eigen::MatrixXd expected(2, 2);
    expected<<1, 2, 3, 4;
    EXPECT_TRUE(A==expected);
}