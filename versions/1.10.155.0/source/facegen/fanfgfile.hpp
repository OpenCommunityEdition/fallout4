#pragma once
#include <vector>
#include <xmemory0>
#include "facegen/matrixvt.hpp"

struct FanFgResidualS;

struct FanFgResidualS {
    float resOffset;  // 0x0
    float resScale;  // 0x4
    FR2MatrixVTC<float> resMode[2][2];  // 0x8
};

struct FanFgFileDataS {
    void setResiduals(const FR2MatrixVTC<float> & mat);
    unsigned int egmKey;  // 0x0
    unsigned int egtKey;  // 0x4
    FR2MatrixVTC<float> coord[2][2];  // 0x8
    std::vector<FanFgResidualS, std::allocator<FanFgResidualS> > residualCtrls;  // 0x88
    std::vector<unsigned char, std::allocator<unsigned char> > detailTexJpeg;  // 0xa0
};
