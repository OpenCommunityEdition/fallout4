#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class BSBoneLODExtraData;
class BSBoneLODTuple;
class BSFixedString;
class BSTArrayHeapAllocator;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSBoneLODTuple {
public:
    BSBoneLODTuple(const BSBoneLODTuple & aBoneLOD);
    BSBoneLODTuple(const unsigned int auiDistance, const BSFixedString & aBoneName);
    BSBoneLODTuple();
    ~BSBoneLODTuple();
    const BSBoneLODTuple & operator=(const BSBoneLODTuple & arBoneLOD);
    bool operator>(const BSBoneLODTuple & arBoneLOD) const;
    void SetDistance(unsigned int);
    void SetBoneName(const BSFixedString &);
    const unsigned int QDistance() const;
    const BSFixedString & QBoneName() const;
    bool RegisterStreamables(NiStream & arStream) const;
    void SaveBinary(NiStream & arStream);
    void LoadBinary(NiStream & arStream);
protected:
    unsigned int uiDistance;  // 0x0
    BSFixedString BoneName;  // 0x8
};

class BSBoneLODExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSBoneLODExtraData * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSBoneLODExtraData();
    virtual ~BSBoneLODExtraData();
    static const BSFixedString & QTag();
    const unsigned int QNumBoneLOD() const;
    const BSBoneLODTuple & QBoneLOD(unsigned int auiIndex) const;
    void AddBoneLODData(const unsigned int auiDistance, const BSFixedString & aBoneName);
    void AddBoneLODData(const BSBoneLODTuple & arBoneLOD);
    virtual bool KeepForExport() const;
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> BoneLODA;  // 0x18
};
