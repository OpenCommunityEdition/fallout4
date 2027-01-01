#pragma once
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sharedenums.h"

class BGSLOSGridArray;
class BGSLOSManager;
class BGSLOSQuadIndex;
class NiPoint3;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSLOSManager : public BSTSingletonSDM<BGSLOSManager, BSTSingletonSDMOpStaticBuffer> {
public:
    BGSLOSManager();
    ~BGSLOSManager();
    LOS_RESULT CheckLOS(const BGSLOSQuadIndex & arPoint1, const NiPoint3 & arPoint2) const;
    LOS_RESULT CheckLOS(const NiPoint3 & arPoint1, const NiPoint3 & arPoint2) const;
    bool GetQuadIndex(const NiPoint3 & arPoint, BGSLOSQuadIndex & arQuadIndex) const;
protected:
    static BGSLOSManager * pInstance;
    NiPointer<BGSLOSGridArray> spGridArray;  // 0x8
};
