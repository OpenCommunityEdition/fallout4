#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class BSFixedString;
class NiAVObject;
class NiAVObjectPalette;
class NiCloningProcess;
class NiRTTI;
class NiStream;

class NiAVObjectPalette : public NiObject {
public:
    virtual NiAVObject *GetAVObject(const BSFixedString &) = 0;
    virtual void SetAVObject(const BSFixedString &, NiAVObject *) = 0;
    virtual void ResetAndFillFromScenegraph() {}
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiAVObjectPalette *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    NiAVObjectPalette() {}
    virtual ~NiAVObjectPalette() {}
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
};
