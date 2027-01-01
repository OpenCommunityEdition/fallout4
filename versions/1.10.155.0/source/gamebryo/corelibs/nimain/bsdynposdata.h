#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"

class BSDynPosData;
class BSFixedString;
class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;

class BSDynPosData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiExtraData *, NiCloningProcess &);
    BSDynPosData(char *apData) : NiExtraData(TagS), pBuffer(apData) {}
    virtual ~BSDynPosData() {
        delete[] pBuffer;
        pBuffer = nullptr;
    }
    char *QData() const { return pBuffer; }
    static BSDynPosData *Find(const NiObjectNET *apObject) { return apObject ? (BSDynPosData *)apObject->GetExtraData(TagS) : 0; }
    void RemoveFrom(NiObjectNET &arObject) { arObject.RemoveExtraData(TagS); }
    const BSFixedString &Tag();
    static const NiRTTI ms_RTTI;
private:
    static const BSFixedString TagS;
    char *pBuffer;
};
