#include <iosfwd>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <xmemory0>
#include <xstring>
#include "facegen/binaryfile.hpp"
#include "facegen/fanfgfile.hpp"
#include "facegen/matrixvt.hpp"

bool fanReadFgFile(FutBinaryFileC &file, FanFgFileDataS &fgData);
bool writeCoordData(FutBinaryFileC &bfile, unsigned int egmKey, unsigned int egtKey, unsigned int numResiduals, unsigned int detailTexture, const FR2MatrixVTC<float> &coordGs, const FR2MatrixVTC<float> &coordGa, const FR2MatrixVTC<float> &coordTs, const FR2MatrixVTC<float> &coordTa);

bool fanIsFgFile(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &fname) {
    FutBinaryFileC bfile(std::basic_string<char, std::char_traits<char>, std::allocator<char> >("FRFG0001"));
    return bfile.isCorrectFileId(fname);
}

bool fanReadFgFile(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &fname, FanFgFileDataS &fgData) {
    FutBinaryFileC file(std::basic_string<char, std::char_traits<char>, std::allocator<char> >("FRFG0001"));
    bool bresult = file.openForRead(fname);
    if (bresult)
        fanReadFgFile(file, fgData);
    return bresult;
}

bool fanWriteFgFile(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &fname, unsigned int egmKey,
    unsigned int egtKey, const FR2MatrixVTC<float> &coordGs, const FR2MatrixVTC<float> &coordGa, const FR2MatrixVTC<float> &coordTs,
    const FR2MatrixVTC<float> &coordTa) {
    FutBinaryFileC bfile(std::basic_string<char, std::char_traits<char>, std::allocator<char> >("FRFG0001"));
    if (!bfile.openForOverwrite(fname))
        return false;
    return writeCoordData(bfile, egmKey, egtKey, 0, 0, coordGs, coordGa, coordTs, coordTa);
}

namespace std {



}  // namespace std
