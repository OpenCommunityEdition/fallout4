#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiTriIntersect;

class NiTriIntersect {
public:
    NiTriIntersect(NiPoint3 ** apkP, const NiPoint3 & rkV0, NiPoint3 ** apkQ, const NiPoint3 & rkV1);
    bool Test(float fTime);
    bool Find(float fTime, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 * pkNormal0, NiPoint3 * pkNormal1);
protected:
    void Sort(float fR0, float fR1, float fR2, float * rfMin, int * rfMax);
    void Sort(float fR0, float fR1, float fR2, float & rfMin, float & rfMax);
    void Sort(float fR0, float fR1, float & rfMin, float & rfMax);
    bool TestIntervals(float fPMin, float fPMax, float fQMin, float fQMax, float fW);
    bool FindIntervals(unsigned int uiAxis, float * afPSort, int * aiPIndex, float * afQSort, int * aiQIndex, float fW);
    bool TestN();
    bool TestM();
    bool TestE0xF0();
    bool TestE0xF1();
    bool TestE0xF2();
    bool TestE1xF0();
    bool TestE1xF1();
    bool TestE1xF2();
    bool TestE2xF0();
    bool TestE2xF1();
    bool TestE2xF2();
    bool TestMxF0();
    bool TestMxF1();
    bool TestMxF2();
    bool TestNxE0();
    bool TestNxE1();
    bool TestNxE2();
    bool FindN();
    bool FindM();
    bool FindE0xF0();
    bool FindE0xF1();
    bool FindE0xF2();
    bool FindE1xF0();
    bool FindE1xF1();
    bool FindE1xF2();
    bool FindE2xF0();
    bool FindE2xF1();
    bool FindE2xF2();
    bool FindMxF0();
    bool FindMxF1();
    bool FindMxF2();
    bool FindNxE0();
    bool FindNxE1();
    bool FindNxE2();
    void PEdgeQEdgeIntersect(const NiPoint3 & rkP0, const NiPoint3 & rkP1, const NiPoint3 & rkQ0, const NiPoint3 & rkQ1);
    void PEdgeQFaceIntersect(const NiPoint3 & rkP0, const NiPoint3 & rkP1);
    void PFaceQEdgeIntersect(const NiPoint3 & rkQ0, const NiPoint3 & rkQ1);
    void PFaceQFaceIntersect();
    void LocateIntersection();
private:
    NiTriIntersect & operator=(const NiTriIntersect &);
protected:
    static float ms_fEpsilon;
    const NiPoint3 * m_apkP[3];  // 0x0
    const NiPoint3 & m_rkV0;  // 0x18
    const NiPoint3 * m_apkQ[3];  // 0x20
    const NiPoint3 & m_rkV1;  // 0x38
    NiPoint3 m_kD;  // 0x40
    NiPoint3 m_kW;  // 0x4c
    NiPoint3 m_kNxM;  // 0x58
    float m_fNxMdNxM;  // 0x64
    NiPoint3 m_kE0xF0;  // 0x68
    NiPoint3 m_kE0xF1;  // 0x74
    NiPoint3 m_kE1xF0;  // 0x80
    NiPoint3 m_kE1xF1;  // 0x8c
    float m_fE0xF0dD;  // 0x98
    float m_fE0xF1dD;  // 0x9c
    float m_fE0xF2dD;  // 0xa0
    float m_fE1xF0dD;  // 0xa4
    float m_fE1xF1dD;  // 0xa8
    float m_fE1xF2dD;  // 0xac
    float m_fE2xF0dD;  // 0xb0
    float m_fE2xF1dD;  // 0xb4
    float m_fE2xF2dD;  // 0xb8
    float m_fE0xF0dW;  // 0xbc
    float m_fE0xF1dW;  // 0xc0
    float m_fE0xF2dW;  // 0xc4
    float m_fE1xF0dW;  // 0xc8
    float m_fE1xF1dW;  // 0xcc
    float m_fE1xF2dW;  // 0xd0
    float m_fE2xF0dW;  // 0xd4
    float m_fE2xF1dW;  // 0xd8
    float m_fE2xF2dW;  // 0xdc
    NiPoint3 m_kE0;  // 0xe0
    NiPoint3 m_kE1;  // 0xec
    NiPoint3 m_kN;  // 0xf8
    NiPoint3 m_kNxE0;  // 0x104
    NiPoint3 m_kNxE1;  // 0x110
    NiPoint3 m_kNxE2;  // 0x11c
    float m_fNdN;  // 0x128
    float m_fNdF0;  // 0x12c
    float m_fNdF1;  // 0x130
    float m_fNdF2;  // 0x134
    float m_fNdD;  // 0x138
    float m_fNdW;  // 0x13c
    float m_fNxE0dD;  // 0x140
    float m_fNxE1dD;  // 0x144
    float m_fNxE2dD;  // 0x148
    float m_fNxE0dW;  // 0x14c
    float m_fNxE1dW;  // 0x150
    float m_fNxE2dW;  // 0x154
    float m_fNxE0dF0;  // 0x158
    float m_fNxE0dF1;  // 0x15c
    float m_fNxE0dF2;  // 0x160
    float m_fNxE1dF0;  // 0x164
    float m_fNxE1dF1;  // 0x168
    float m_fNxE1dF2;  // 0x16c
    float m_fNxE2dF0;  // 0x170
    float m_fNxE2dF1;  // 0x174
    float m_fNxE2dF2;  // 0x178
    NiPoint3 m_kF0;  // 0x17c
    NiPoint3 m_kF1;  // 0x188
    NiPoint3 m_kM;  // 0x194
    NiPoint3 m_kMxF0;  // 0x1a0
    NiPoint3 m_kMxF1;  // 0x1ac
    NiPoint3 m_kMxF2;  // 0x1b8
    float m_fMdM;  // 0x1c4
    float m_fMdE0;  // 0x1c8
    float m_fMdE1;  // 0x1cc
    float m_fMdE2;  // 0x1d0
    float m_fMdD;  // 0x1d4
    float m_fMdW;  // 0x1d8
    float m_fMxF0dD;  // 0x1dc
    float m_fMxF1dD;  // 0x1e0
    float m_fMxF2dD;  // 0x1e4
    float m_fMxF0dW;  // 0x1e8
    float m_fMxF1dW;  // 0x1ec
    float m_fMxF2dW;  // 0x1f0
    float m_fMxF0dE0;  // 0x1f4
    float m_fMxF0dE1;  // 0x1f8
    float m_fMxF0dE2;  // 0x1fc
    float m_fMxF1dE0;  // 0x200
    float m_fMxF1dE1;  // 0x204
    float m_fMxF1dE2;  // 0x208
    float m_fMxF2dE0;  // 0x20c
    float m_fMxF2dE1;  // 0x210
    float m_fMxF2dE2;  // 0x214
    unsigned int m_uiAxis;  // 0x218
    float m_afPSort[3];  // 0x21c
    float m_afQSort[3];  // 0x228
    int m_aiPIndex[3];  // 0x234
    int m_aiQIndex[3];  // 0x240
    float m_fTime;  // 0x24c
    float m_fIntrTime;  // 0x250
    NiPoint3 m_kIntrPt;  // 0x254
};
