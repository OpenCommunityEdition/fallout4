#pragma once
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BGSLOSData : public NiRefObject {
public:
    BGSLOSData();
    virtual ~BGSLOSData();
    bool CheckLOS(unsigned int auiOffset, unsigned short ausIndex) const;
    void GetFullLOSData(unsigned int auiOffset, unsigned char * apFullLOSData, unsigned int auiStartBit, unsigned int auiCount) const;
    unsigned short QQuadOffset(unsigned int auiIndex) const { return pQuadGridOffsetArray[auiIndex]; }
    bool QHasOffsets() const { return pQuadGridOffsetArray ? true : false; }
    unsigned short QIndexCount() const { return usIndexCount; }
protected:
    void SetLOSData(unsigned char * apLOSData, unsigned int auiLOSDataSize, unsigned short ausIndexCount);
    void SetQuadGridOffsetArray(unsigned short * apOffsetArray);
public:
    static const unsigned int MAX_OFFSET_BITS;
    static const unsigned int MAX_SIZE;
    static const unsigned int GRID_OFFSET_ARRAY_SIZE;
protected:
    unsigned char * pLOSData;  // 0x10
    unsigned short * pQuadGridOffsetArray;  // 0x18
    unsigned int uiLOSDataSize;  // 0x20
    unsigned short usIndexCount;  // 0x24
};
