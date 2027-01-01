#pragma once
#include "facegen/fantypes.hpp"
#include "facegen/matrixct.hpp"
#include "facegen/matrixvt.hpp"

class FutBinaryFileC;

enum FanRaceE {
    FANRACE_ALL,
    FANRACE_AFRO,
    FANRACE_ASIA,
    FANRACE_EIND,
    FANRACE_EURO,
    FANRACE_SIZE,
};

enum FanAttribE {
    FANATT_AGE,
    FANATT_GENDER,
    FANATT_SIZE,
};

struct FanRaceDistS {
    FR2MatrixVTC<float> mean[2];  // 0x0
    FR2MatrixVTC<float> eigBasis;  // 0x40
    FR2MatrixVTC<float> invEigBasis[2];  // 0x60
};

struct FanOffLinCtlS {
    FR2MatrixVTC<float> ctl[2];  // 0x0
    float scale;  // 0x40
    float off;  // 0x44
};

struct FanPrtOffLinCtlS {
    FR2MatrixVTC<float> ctl;  // 0x0
    float scale;  // 0x20
    float off;  // 0x24
};

struct FanGenCtlsGrpC {
    FanGenCtlsGrpC();
    bool readFromFile(FutBinaryFileC &, unsigned int (*)[2]);
    float getAttribute(FanRaceE, FanAttribE, FanTypeE, const FR2MatrixVTC<float> (*)[2]) const;
    void setAttribute(FanRaceE, FanAttribE, FanTypeE, const float, FR2MatrixVTC<float> (*)[2]) const;
    void setAttributes(FanRaceE, FanTypeE, const float *, FR2MatrixVTC<float> (*)[2]) const;
    float getCaricature(FanRaceE, FanTypeE, FanSymmE, const FR2MatrixVTC<float> (*)[2]) const;
    void setCaricature(FanRaceE, FanTypeE, FanSymmE, float, FR2MatrixVTC<float> (*)[2]) const;
    float getRace(FanRaceE, FanRaceE, const FR2MatrixVTC<float> (*)[2]) const;
    void setRace(FanRaceE, FanRaceE, float, FR2MatrixVTC<float> (*)[2]) const;
    void random(FanRaceE, FR2MatrixVTC<float> (*)[2]) const;
    void geneticRandom(float, const FR2MatrixVTC<float> (*)[2], FR2MatrixVTC<float> (*)[2]) const;
    void geneticRandomSymmetrical(float, const FR2MatrixVTC<float> (*)[2], FR2MatrixVTC<float> (*)[2]) const;
    void reflect(FanRaceE, FR2MatrixVTC<float> (*)[2]) const;
    void tween(FanTypeE, FanSymmE, float, const FR2MatrixVTC<float> (*)[2], const FR2MatrixVTC<float> (*)[2], FR2MatrixVTC<float> (*)[2]);
    void buildDistrib(const FR2MatrixVTC<float> (*)[2]);
    void buildOffLinCtls(const FR2MatrixVTC<float> (*)[2], const FR2MatrixVTC<float> (*)[2]);
    bool writeToFile(FutBinaryFileC &, const unsigned int (*)[2]) const;
private:
    bool initialized;  // 0x0
    FanRaceDistS distrib[5];  // 0x8
    FanPrtOffLinCtlS attr[5][2][2];  // 0x328
    FanOffLinCtlS race[5][5];  // 0x648
    FR2MatrixVTC<float> basis[5][2][2];  // 0xd50
    FR2MatrixCTC<float, 2, 2> invAttCov[5][2];  // 0xfd0
};
