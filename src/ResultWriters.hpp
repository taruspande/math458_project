#pragma once
#include "EigenResult.hpp"

#include <ostream>
#include <string>

using namespace std;

class ResultWriter{
    public:
        ResultWriter(string path);
        virtual ~ResultWriter()=default;
        void write(const EigenResult& result) const;
        virtual void format(const EigenResult& result, ostream& out) const=0;

    private:
        string path_;
};

class TxtResultWriter : public ResultWriter{
    public:
        using ResultWriter::ResultWriter;
        void format(const EigenResult& result, ostream& out) const override;
};

class CsvResultWriter : public ResultWriter{
    public:
        using ResultWriter::ResultWriter;
        void format(const EigenResult& result, ostream& out) const override;
};

class XmlResultWriter : public ResultWriter{
    public:
        using ResultWriter::ResultWriter;
        void format(const EigenResult& result, ostream& out) const override;
};