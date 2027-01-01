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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSBehaviorGraphExtraData *, NiCloningProcess &);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
protected:
    BSBehaviorGraphExtraData();
public:
    BSBehaviorGraphExtraData(const BSFixedString &, bool);
    virtual ~BSBehaviorGraphExtraData();
    static const BSFixedString & QTag();
    const bool QControlsBaseSkel() const;
    const BSFixedString & QGraphPath() const;
    virtual bool KeepForExport() const;
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSFixedString GraphPath;  // 0x18
    bool bCtrlBaseSkel;  // 0x20
};
