#pragma once
#include <vector>
#include <cstdint>
using namespace std;

class VM
{
public:
    int registers[256] = {};

    void execute(const vector<uint32_t>& code);
};