#pragma once
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/sharedenums.h"

class BGSLOSQuadIndex;
class NiPoint3;

class BGSLOSGridArray : public NiRefObject {
public:
    virtual LOS_RESULT CheckLOS(const NiPoint3 &, const NiPoint3 &) const = 0;
    virtual LOS_RESULT CheckLOS(const BGSLOSQuadIndex &, const NiPoint3 &) const = 0;
    virtual bool GetQuadIndex(const NiPoint3 &, BGSLOSQuadIndex &) const = 0;
};
