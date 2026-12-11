/**
 * @file test_factories.cpp
 * @brief Tests of the command-line Options and of the factory functions.
 */
#include "Exceptions.hpp"
#include "Factories.hpp"
#include "Sources.hpp"

#include <algorithm>
#include <gtest/gtest.h>
#include <string>
#include <vector>

namespace{

/**
 * @brief Build Options as if the given arguments were passed on the command line.
 * @param args Arguments without the program name.
 * @return The parsed options.
 */
Options makeOptions(std::vector<std::string> args){
    args.insert(args.begin(), "eigen");
    std::vector<char*> argv;
    for(std::string& arg : args){
        argv.push_back(arg.data());
    }
    return Options(static_cast<int>(argv.size()), argv.data());
}

}  // namespace

/** @brief Given options are returned, missing ones fall back to the default value. */
TEST(Options, ReturnsGivenValuesAndFallbacks){
    const Options options=makeOptions({"--solver", "qr", "--tol", "1e-8", "--max-iter", "50"});
    EXPECT_EQ(options.get("solver"), "qr");
    EXPECT_EQ(options.get("output", "txt"), "txt");
    EXPECT_EQ(options.getDouble("tol", 1e-10), 1e-8);
    EXPECT_EQ(options.getInt("max-iter", 1000), 50);
    EXPECT_EQ(options.getInt("seed", 0), 0);
}

/** @brief Asking for a required option that was not given throws InputError. */
TEST(Options, MissingOptionThrows){
    EXPECT_THROW(makeOptions({}).get("solver"), InputError);
}

/** @brief Non-numeric values for numeric options throw InputError. */
TEST(Options, NotANumberThrows){
    EXPECT_THROW(makeOptions({"--tol", "abc"}).getDouble("tol", 1e-10), InputError);
    EXPECT_THROW(makeOptions({"--n", "4.5"}).getInt("n"), InputError);
}

/** @brief An argument without @c -- or an option without a value throws InputError. */
TEST(Options, MalformedArgumentsThrow){
    EXPECT_THROW(makeOptions({"solver", "qr"}), InputError);
    EXPECT_THROW(makeOptions({"--solver"}), InputError);
}

/** @brief @c --matrix @c diagonal builds the same matrix as DiagonalGenerator. */
TEST(Factories, DiagonalSource){
    const Eigen::MatrixXd A=makeSource(makeOptions({"--matrix", "diagonal", "--values", "1,5,3"}))->load();
    EXPECT_TRUE(A==DiagonalGenerator({1.0, 5.0, 3.0}).load());
}

/** @brief The random source uses the @c --n and @c --seed options. */
TEST(Factories, RandomSourceUsesSizeAndSeed){
    const Eigen::MatrixXd A=makeSource(makeOptions({"--matrix", "rademacher", "--n", "4", "--seed", "7"}))->load();
    EXPECT_TRUE(A==RademacherGenerator(4, 7).load());
}

/** @brief Unknown matrix kind, missing or non-positive @c --n, and bad @c --values throw InputError. */
TEST(Factories, BadSourceOptionsThrow){
    EXPECT_THROW(makeSource(makeOptions({"--matrix", "foo"})), InputError);
    EXPECT_THROW(makeSource(makeOptions({"--matrix", "gaussian"})), InputError);
    EXPECT_THROW(makeSource(makeOptions({"--matrix", "gaussian", "--n", "0"})), InputError);
    EXPECT_THROW(makeSource(makeOptions({"--matrix", "diagonal", "--values", "1,x"})), InputError);
}

/** @brief The power and inverse power solvers built by makeSolver() find the expected eigenvalue. */
TEST(Factories, SolverFromNameFindsEigenvalue){
    const Eigen::MatrixXd A=DiagonalGenerator({1.0, 5.0, 3.0}).load();
    const EigenResult power=makeSolver(makeOptions({"--solver", "power"}))->solve(A);
    EXPECT_NEAR(power.eigenvalues(0), 5.0, 1e-8);
    const EigenResult inverse=makeSolver(makeOptions({"--solver", "inverse-power", "--shift", "2.9"}))->solve(A);
    EXPECT_NEAR(inverse.eigenvalues(0), 3.0, 1e-8);
}

/** @brief The QR solvers built by makeSolver() find all eigenvalues of a diagonal matrix. */
TEST(Factories, QrSolversFindAllEigenvalues){
    const Eigen::MatrixXd A=DiagonalGenerator({1.0, 5.0, 3.0}).load();
    for(const std::string name : {"qr", "shifted-qr"}){
        Eigen::VectorXd values=makeSolver(makeOptions({"--solver", name}))->solve(A).eigenvalues;
        std::sort(values.data(), values.data()+values.size());
        EXPECT_NEAR(values(0), 1.0, 1e-8);
        EXPECT_NEAR(values(1), 3.0, 1e-8);
        EXPECT_NEAR(values(2), 5.0, 1e-8);
    }
}

/** @brief An unknown solver name or a missing @c --shift throws InputError. */
TEST(Factories, BadSolverOptionsThrow){
    EXPECT_THROW(makeSolver(makeOptions({"--solver", "foo"})), InputError);
    EXPECT_THROW(makeSolver(makeOptions({"--solver", "inverse-power"})), InputError);
}

/** @brief makeWriter() works with default options and rejects an unknown format. */
TEST(Factories, WriterDefaultsAndUnknownFormat){
    EXPECT_NO_THROW(makeWriter(makeOptions({})));
    EXPECT_THROW(makeWriter(makeOptions({"--output", "json"})), InputError);
}