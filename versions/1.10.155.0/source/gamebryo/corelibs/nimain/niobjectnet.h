#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiCloningProcess;
class NiExtraData;
class NiExtraDataContainer;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiTimeController;

class NiObjectNET : public NiObject {
public:
    enum CopyType {
        COPY_NONE,
        COPY_EXACT,
        COPY_UNIQUE,
    };
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(NiObjectNET * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    virtual ~NiObjectNET();
    void SetName(BSFixedString && strName);
    void SetName(const BSFixedString & strName);
    const BSFixedString & GetName() const;
    unsigned short GetExtraDataSize() const;
    bool AddExtraData(NiExtraData * pkExtra);
    bool AddExtraData(const BSFixedString & kKey, NiExtraData * pkExtra);
    NiExtraData * GetExtraData(const BSFixedString & kKey) const;
    NiExtraData * GetExtraDataAt(unsigned short usExtraDataIndex) const;
    bool RemoveExtraData(const BSFixedString & kKey);
    bool RemoveExtraDataAt(unsigned short usExtraDataIndex);
    void RemoveAllExtraData();
    bool SetExtraDataSize(unsigned short);
    void PrependController(NiTimeController * pkControl);
    void SetControllers(NiTimeController * pkControl);
    NiTimeController * GetControllers() const;
    void RemoveController(NiTimeController * pkControl);
    void RemoveAllControllers();
    static void SetDefaultCopyType(NiObjectNET::CopyType eCopyType);
    static NiObjectNET::CopyType GetDefaultCopyType();
    static void SetDefaultAppendCharacter(char);
    static char GetDefaultAppendCharacter();
    bool InsertExtraData(NiExtraData * pkExtra);
    void DeleteExtraData(unsigned short usExtraDataIndex);
    NiTimeController * GetController(const NiRTTI * pkRTTI) const;
    virtual void PostLinkObject(NiStream & kStream);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    void MoveExtraDataFrom(NiObjectNET & arFrom);
protected:
    NiObjectNET();
public:
    static const NiRTTI ms_RTTI;
protected:
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;
    BSFixedString m_kName;  // 0x10
    NiPointer<NiTimeController> m_spControllers;  // 0x18
    NiExtraDataContainer * pExtra;  // 0x20
};
