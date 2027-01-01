#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiNode;
class Sky;

class SkyObject {
public:
    virtual ~SkyObject();
    virtual NiNode * GetRoot() const;
    virtual void Update(Sky *, float);
    SkyObject();
    void InitSkyObj(NiNode * apSkyRoot);
    void SetDisplayObject(bool bDisplay);
protected:
    NiPointer<NiNode> spRoot;  // 0x8
};
