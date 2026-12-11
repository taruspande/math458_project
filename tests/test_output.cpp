/**
 * @file test_output.cpp
 * @brief Tests of the TXT, CSV and XML result writers.
 */
#include "Exceptions.hpp"
#include "ResultWriters.hpp"

#include <gtest/gtest.h>
#include <sstream>

namespace{

/**
 * @brief Small fixed result (one eigenpair) used to check the output formats.
 * @return The sample result.
 */
EigenResult sampleResult(){
    EigenResult result;
    result.eigenvalues=Eigen::VectorXd::Constant(1, 2.5);
    result.eigenvectors=Eigen::MatrixXd::Constant(2, 1, 0.5);
    result.iterations=3;
    result.converged=true;
    return result;
}

}

/** @brief Exact plain text output for a sample result. */
TEST(Writers, TxtFormat){
    std::ostringstream out;
    TxtResultWriter("-").format(sampleResult(), out);
    EXPECT_EQ(out.str(), "converged: 1\niterations: 3\n2.5, [0.5 0.5]\n");
}

/** @brief Exact CSV output for a sample result. */
TEST(Writers, CsvFormat){
    std::ostringstream out;
    CsvResultWriter("-").format(sampleResult(), out);
    EXPECT_EQ(out.str(), "converged,1\niterations,3\n2.5,[0.5 0.5]\n");
}

/** @brief Exact XML output for a sample result. */
TEST(Writers, XmlFormat){
    std::ostringstream out;
    XmlResultWriter("-").format(sampleResult(), out);
    EXPECT_EQ(out.str(),
              "<result>\n"
              "  <converged>1</converged>\n"
              "  <iterations>3</iterations>\n"
              "  <eigenpair>\n"
              "    <eigenvalue>2.5</eigenvalue>\n"
              "    <eigenvector>0.5 0.5</eigenvector>\n"
              "  </eigenpair>\n"
              "</result>\n");
}

/** @brief Each eigenpair is written on its own line, with column i of the eigenvectors. */
TEST(Writers, OneLinePerEigenpair){
    EigenResult result=sampleResult();
    result.eigenvalues=Eigen::VectorXd::Constant(2, 1.0);
    result.eigenvectors=Eigen::MatrixXd::Identity(2, 2);
    std::ostringstream out;
    CsvResultWriter("-").format(result, out);
    EXPECT_EQ(out.str(), "converged,1\niterations,3\n1,[1 0]\n1,[0 1]\n");
}

/** @brief Writing to a path that cannot be opened throws OutputError. */
TEST(Writers, UnwritablePathThrows){
    EXPECT_THROW(TxtResultWriter("/nonexistent_dir/out.txt").write(sampleResult()), OutputError);
}