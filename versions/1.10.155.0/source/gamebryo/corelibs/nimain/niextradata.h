#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class NiCloningProcess;
class NiExtraData;
class NiExtraDataContainer;
class NiRTTI;
class NiStream;

class NiExtraData : public NiObject {
public:
    virtual bool KeepForExport() const { return false; }
    virtual bool KeepForExporterOnly() const { return false; }
    virtual bool IsStreamable() const;
    virtual bool IsCloneable() const;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    NiExtraData(const BSFixedString &kName);
    NiExtraData();
    virtual ~NiExtraData();
    const BSFixedString &GetName() const;
    void SetName(const BSFixedString &kName);
    void ClearName();
    static const NiRTTI ms_RTTI;
protected:
    BSFixedString m_kName;
};

class NiExtraDataContainer {
protected:
    NiExtraDataContainer(unsigned int auiCount);
    ~NiExtraDataContainer() {}
    NiExtraDataContainer *Clone(NiCloningProcess &arCloning);
    void ProcessClone(NiCloningProcess &arCloning);
    bool Remove(unsigned int auiIndex);
    unsigned int GetSize() const;
    void Add(NiExtraData *apExtra);
    NiExtraData *GetAt(unsigned int auiIndex) const;
    NiExtraData *FindExtra(const BSFixedString &arKey) const;
    int FindIndex(const BSFixedString &arKey) const;
    bool RemoveExtra(const BSFixedString &arKey);
    void MoveExtras(NiExtraDataContainer &arFrom);
    void RegisterStreamables(NiStream &arStream);
    void LinkObject(NiStream &arStream, unsigned int auiNumLinks);
    void SaveBinary(NiStream &arStream);
    void ReadLock();
    void ReadUnlock();
    void WriteLock();
    void WriteUnlock();
private:
    void CheckLargeSize() const;
    BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> ExtraA;
    BSReadWriteLock Lock;
};
