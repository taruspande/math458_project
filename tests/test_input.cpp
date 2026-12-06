#include "Exceptions.hpp"
#include "MatrixReaders.hpp"
#include "Sources.hpp"

#include <gtest/gtest.h>
#include <sstream>

TEST(Readers, CsvTxtXmlGiveSameMatrix) {
    std::istringstream csv("1,2\n3,4\n");
    std::istringstream txt("1 2\n3 4\n");
    std::istringstream xml("<matrix><row>1 2</row><row>3 4</row></matrix>");
    const Eigen::MatrixXd fromCsv = CsvMatrixReader().read(csv);
    EXPECT_TRUE(fromCsv == TxtMatrixReader().read(txt));
    EXPECT_TRUE(fromCsv == XmlMatrixReader().read(xml));
}

TEST(Readers, DifferentRowLengthsThrow) {
    std::istringstream in("1 2\n3\n");
    EXPECT_THROW(TxtMatrixReader().read(in), InputError);
}

TEST(Readers, NotANumberThrows) {
    std::istringstream in("1.5abc 2\n");
    EXPECT_THROW(TxtMatrixReader().read(in), InputError);
}

TEST(Sources, MissingFileThrows) {
    FileSource source("missing.csv", std::make_unique<CsvMatrixReader>());
    EXPECT_THROW(source.load(), InputError);
}

TEST(Generators, DiagonalPutsValuesOnDiagonal) {
    Eigen::MatrixXd expected = Eigen::MatrixXd::Zero(2, 2);
    expected(0, 0) = 3.0;
    expected(1, 1) = 5.0;
    EXPECT_TRUE(DiagonalGenerator({3.0, 5.0}).load() == expected);
}

TEST(Generators, SameSeedSameMatrix) {
    EXPECT_TRUE(GaussianGenerator(4, 1).load() == GaussianGenerator(4, 1).load());
}

TEST(Generators, SymmetricGaussianIsSymmetric) {
    const Eigen::MatrixXd A = SymmetricGaussianGenerator(4, 1).load();
    EXPECT_TRUE(A == A.transpose());
}

TEST(Generators, RademacherEntriesArePlusMinusOne) {
    const Eigen::MatrixXd A = RademacherGenerator(4, 1).load();
    EXPECT_TRUE((A.cwiseAbs().array() == 1.0).all());
}

TEST(Generators, SymmetricRademacherIsSymmetricWithUnitEntries) {
    const Eigen::MatrixXd A = SymmetricRademacherGenerator(4, 1).load();
    EXPECT_TRUE(A == A.transpose());
    EXPECT_TRUE((A.cwiseAbs().array() == 1.0).all());
}