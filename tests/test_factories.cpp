#include "Exceptions.hpp"
#include "Factories.hpp"
#include "Sources.hpp"

#include <algorithm>
#include <gtest/gtest.h>
#include <string>
#include <vector>

namespace{

Options makeOptions(std::vector<std::string> args){
    args.insert(args.begin(), "eigen");
    std::vector<char*> argv;
    for(std::string& arg : args){
        argv.push_back(arg.data());
    }
    return Options(static_cast<int>(argv.size()), argv.data());
}

}  // namespace

TEST(Options, ReturnsGivenValuesAndFallbacks){
    const Options options=makeOptions({"--solver", "qr", "--tol", "1e-8", "--max-iter", "50"});
    EXPECT_EQ(options.get("solver"), "qr");
    EXPECT_EQ(options.get("output", "txt"), "txt");
    EXPECT_EQ(options.getDouble("tol", 1e-10), 1e-8);
    EXPECT_EQ(options.getInt("max-iter", 1000), 50);
    EXPECT_EQ(options.getInt("seed", 0), 0);
}

TEST(Options, MissingOptionThrows){
    EXPECT_THROW(makeOptions({}).get("solver"), InputError);
}

TEST(Options, NotANumberThrows){
    EXPECT_THROW(makeOptions({"--tol", "abc"}).getDouble("tol", 1e-10), InputError);
    EXPECT_THROW(makeOptions({"--n", "4.5"}).getInt("n"), InputError);
}

TEST(Options, MalformedArgumentsThrow){
    EXPECT_THROW(makeOptions({"solver", "qr"}), InputError);
    EXPECT_THROW(makeOptions({"--solver"}), InputError);
}

TEST(Factories, DiagonalSource){
    const Eigen::MatrixXd A=makeSource(makeOptions({"--matrix", "diagonal", "--values", "1,5,3"}))->load();
    EXPECT_TRUE(A==DiagonalGenerator({1.0, 5.0, 3.0}).load());
}

TEST(Factories, RandomSourceUsesSizeAndSeed){
    const Eigen::MatrixXd A=makeSource(makeOptions({"--matrix", "rademacher", "--n", "4", "--seed", "7"}))->load();
    EXPECT_TRUE(A==RademacherGenerator(4, 7).load());
}

TEST(Factories, BadSourceOptionsThrow){
    EXPECT_THROW(makeSource(makeOptions({"--matrix", "foo"})), InputError);
    EXPECT_THROW(makeSource(makeOptions({"--matrix", "gaussian"})), InputError);
    EXPECT_THROW(makeSource(makeOptions({"--matrix", "gaussian", "--n", "0"})), InputError);
    EXPECT_THROW(makeSource(makeOptions({"--matrix", "diagonal", "--values", "1,x"})), InputError);
}

TEST(Factories, SolverFromNameFindsEigenvalue){
    const Eigen::MatrixXd A=DiagonalGenerator({1.0, 5.0, 3.0}).load();
    const EigenResult power=makeSolver(makeOptions({"--solver", "power"}))->solve(A);
    EXPECT_NEAR(power.eigenvalues(0), 5.0, 1e-8);
    const EigenResult inverse=makeSolver(makeOptions({"--solver", "inverse-power", "--shift", "2.9"}))->solve(A);
    EXPECT_NEAR(inverse.eigenvalues(0), 3.0, 1e-8);
}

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

TEST(Factories, BadSolverOptionsThrow){
    EXPECT_THROW(makeSolver(makeOptions({"--solver", "foo"})), InputError);
    EXPECT_THROW(makeSolver(makeOptions({"--solver", "inverse-power"})), InputError);
}

TEST(Factories, WriterDefaultsAndUnknownFormat){
    EXPECT_NO_THROW(makeWriter(makeOptions({})));
    EXPECT_THROW(makeWriter(makeOptions({"--output", "json"})), InputError);
}