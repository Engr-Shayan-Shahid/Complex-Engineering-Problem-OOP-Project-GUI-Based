#ifndef GUI_OUTPUTSILENCER_H
#define GUI_OUTPUTSILENCER_H

#include <iostream>

class OutputSilencer {
private:
    class NullBuffer : public std::streambuf {
    public:
        int overflow(int c) override { return c; }
    };

    NullBuffer sink;
    std::streambuf* saved;

public:
    OutputSilencer() : saved(std::cout.rdbuf(&sink)) {}
    ~OutputSilencer() { std::cout.rdbuf(saved); }
    OutputSilencer(const OutputSilencer&) = delete;
    OutputSilencer& operator=(const OutputSilencer&) = delete;
};

#endif
