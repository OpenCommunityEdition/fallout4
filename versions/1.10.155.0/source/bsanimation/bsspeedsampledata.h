#pragma once
#include <float.h>
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

class BSTArrayHeapAllocator;
class NiBinaryStream;
class NiPoint2;
struct BSSpeedSampleStateData;

struct BSSpeedSampleStateData {
    struct DirectionSampleData {
        BSSpeedSampleStateData::DirectionSampleData & operator=(const BSSpeedSampleStateData::DirectionSampleData & arCopyFrom);
        BSTArray<NiPoint2, BSTArrayHeapAllocator> SpeedSampleA;  // 0x0
        float fDirection;  // 0x18
    };
    BSSpeedSampleStateData(const BSSpeedSampleStateData & arCopyFrom);

    BSSpeedSampleStateData();

    BSSpeedSampleStateData & operator=(const BSSpeedSampleStateData & arCopyFrom);
    void LoadBinary(NiBinaryStream & arStream);
    BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator> DirSampleA;  // 0x0
    int iState;  // 0x18
    float fDirectionMin;  // 0x1c
    float fDirectionMax;  // 0x20
    float fInputSpeedMin;  // 0x24
    float fInputSpeedMax;  // 0x28
#ifdef BETAVERSION
public:
    void SaveBinary(NiBinaryStream &arStream) const;
#endif
};
