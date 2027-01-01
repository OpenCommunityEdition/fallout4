#pragma once
#include "shared/los/bgslosgenparalleltaskmanager.h"

class BGSLOSGenGridConstructor;
class HammingWeightComputer;

class BGSLOSGenRLEReader {
public:
    BGSLOSGenRLEReader(unsigned char *apInput, unsigned int auiInputBits, bool abZero);
    bool Read(unsigned int &aruiRunLength);
    bool QZero() const;
protected:
    unsigned char *pInput;
    unsigned int uiInputBits;
    unsigned int uiPosition;
    bool bZero;
};

class BGSLOSGenBitWriter {
public:
    BGSLOSGenBitWriter(unsigned char *apOutput, unsigned int auiOutputSize);
    void AddBit(bool abValue);
    void AddBits(unsigned int auiValue, unsigned int auiBitCount);
    unsigned int QPosition() const;
protected:
    unsigned char *pOutput;
    unsigned int uiPosition;
    unsigned int uiSize;
};

class HammingWeightComputer : public BGSLOSGenParallelTaskDispatcher<HammingWeightComputer> {
public:
    HammingWeightComputer(const BGSLOSGenGridConstructor *apConstructor, unsigned char ** apLOSData, unsigned int auiLOSDataSize, unsigned int auiCount, unsigned int ** apWeightArray);
    void ComputeWeightsParallel();
protected:
    const BGSLOSGenGridConstructor *pConstructor;
    unsigned char ** pLOSData;
    unsigned int ** pWeightArray;
    unsigned int uiCount;
    unsigned int uiLOSDataSize;
};
