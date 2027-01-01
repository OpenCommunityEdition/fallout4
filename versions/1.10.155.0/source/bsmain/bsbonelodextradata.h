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
    BSBoneLODTuple(const BSBoneLODTuple &aBoneLOD) : uiDistance(aBoneLOD.uiDistance), BoneName(aBoneLOD.BoneName) {}
    BSBoneLODTuple(const unsigned int auiDistance, const BSFixedString &aBoneName);
    BSBoneLODTuple() : uiDistance(0), BoneName("") {}
    ~BSBoneLODTuple() {}
    const BSBoneLODTuple & operator=(const BSBoneLODTuple & arBoneLOD) {
        uiDistance = arBoneLOD.uiDistance;
        BoneName = arBoneLOD.BoneName;
        return *this;
    }
    bool operator>(const BSBoneLODTuple &arBoneLOD) const { return uiDistance > arBoneLOD.uiDistance; }
    void SetDistance(unsigned int);
    void SetBoneName(const BSFixedString &);
    const unsigned int QDistance() const { return uiDistance; }
    const BSFixedString &QBoneName() const { return BoneName; }
    bool RegisterStreamables(NiStream &arStream) const;
    void SaveBinary(NiStream &arStream);
    void LoadBinary(NiStream &arStream);
protected:
    unsigned int uiDistance;
    BSFixedString BoneName;
#ifdef BETAVERSION
public:
    void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) const;
#endif
};

class BSBoneLODExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSBoneLODExtraData *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSBoneLODExtraData();
    virtual ~BSBoneLODExtraData();
    static const BSFixedString &QTag() { return TagS; }
    const unsigned int QNumBoneLOD() const { return BoneLODA.QSize(); }
    const BSBoneLODTuple &QBoneLOD(unsigned int auiIndex) const { return BoneLODA[auiIndex]; }
    void AddBoneLODData(const unsigned int auiDistance, const BSFixedString &aBoneName);
    void AddBoneLODData(const BSBoneLODTuple &arBoneLOD);
    virtual bool KeepForExport() const { return true; }
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> BoneLODA;
};
