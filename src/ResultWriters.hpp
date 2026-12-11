/**
 * @file ResultWriters.hpp
 * @brief Writers that output an EigenResult in TXT, CSV or XML format.
 */
#pragma once
#include "EigenResult.hpp"

#include <ostream>
#include <string>

using namespace std;

/**
 * @brief Base class of the result writers.
 *
 * write() opens the destination (file or standard output) and delegates the
 * format-specific work to format(). Numbers are written with 15 significant digits.
 */
class ResultWriter{
    public:
        /**
         * @brief Construct a writer for a given destination.
         * @param path Output file path, or @c "-" to write to standard output.
         */
        ResultWriter(string path);
        /** @brief Virtual destructor for safe deletion through a base pointer. */
        virtual ~ResultWriter()=default;
        /**
         * @brief Write the result to the destination given in the constructor.
         * @param result Result to write.
         * @throws OutputError If the output file cannot be opened.
         */
        void write(const EigenResult& result) const;
        /**
         * @brief Write the result to a stream in the writer's format.
         * @param result Result to write.
         * @param out Destination stream.
         */
        virtual void format(const EigenResult& result, ostream& out) const=0;

    private:
        /** @brief Output file path (@c "-" means standard output). */
        string path_;
};

/**
 * @brief Plain text output, e.g.
 * @code
 * converged: 1
 * iterations: 3
 * 2.5, [0.5 0.5]
 * @endcode
 * with one line @c "eigenvalue, [eigenvector]" per eigenpair.
 */
class TxtResultWriter : public ResultWriter{
    public:
        using ResultWriter::ResultWriter;
        /**
         * @brief Write the result as plain text.
         * @param result Result to write.
         * @param out Destination stream.
         */
        void format(const EigenResult& result, ostream& out) const override;
};

/**
 * @brief CSV output, e.g.
 * @code
 * converged,1
 * iterations,3
 * 2.5,[0.5 0.5]
 * @endcode
 * with one line @c "eigenvalue,[eigenvector]" per eigenpair.
 */
class CsvResultWriter : public ResultWriter{
    public:
        using ResultWriter::ResultWriter;
        /**
         * @brief Write the result as CSV.
         * @param result Result to write.
         * @param out Destination stream.
         */
        void format(const EigenResult& result, ostream& out) const override;
};

/**
 * @brief XML output, e.g.
 * @code{.xml}
 * <result>
 *   <converged>1</converged>
 *   <iterations>3</iterations>
 *   <eigenpair>
 *     <eigenvalue>2.5</eigenvalue>
 *     <eigenvector>0.5 0.5</eigenvector>
 *   </eigenpair>
 * </result>
 * @endcode
 */
class XmlResultWriter : public ResultWriter{
    public:
        using ResultWriter::ResultWriter;
        /**
         * @brief Write the result as XML.
         * @param result Result to write.
         * @param out Destination stream.
         */
        void format(const EigenResult& result, ostream& out) const override;
};