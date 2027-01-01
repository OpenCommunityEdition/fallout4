#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class BSBehaviorGraphExtraData;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSBehaviorGraphExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSBehaviorGraphExtraData *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
protected:
    BSBehaviorGraphExtraData() {}
public:
    BSBehaviorGraphExtraData(const BSFixedString &, bool);
    virtual ~BSBehaviorGraphExtraData();
    static const BSFixedString &QTag() { return TagS; }
    const bool QControlsBaseSkel() const { return bCtrlBaseSkel; }
    const BSFixedString &QGraphPath() const { return GraphPath; }
    virtual bool KeepForExport() const { return true; }
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSFixedString GraphPath;
    bool bCtrlBaseSkel;
};
