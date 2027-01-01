#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "bscore/bsautolock.h"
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
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    const BSFixedString &GetName() const;
    void SetName(const BSFixedString &kName);
    void ClearName();
    static const NiRTTI ms_RTTI;
protected:
    BSFixedString m_kName;
};

// The extra data of an object, sorted by name once there is a lot.
class NiExtraDataContainer {
    friend class NiObjectNET;
    typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> AutoReadLock;
    typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> AutoWriteLock;

protected:
    NiExtraDataContainer(unsigned int auiCount) : ExtraA(auiCount) {}
    // Waits for those who still read.
    ~NiExtraDataContainer() { AutoWriteLock lock(Lock); }

    NiExtraDataContainer *Clone(NiCloningProcess &arCloning);
    void ProcessClone(NiCloningProcess &arCloning);
    bool Remove(unsigned int auiIndex);
    unsigned int GetSize() const {
        AutoReadLock lock(Lock);
        return ExtraA.QSize();
    }
    void Add(NiExtraData *apExtra) {
        AutoWriteLock lock(Lock);
        ExtraA.Add(apExtra);
        CheckLargeSize();
    }
    NiExtraData *GetAt(unsigned int auiIndex) const {
        AutoReadLock lock(Lock);
        return ExtraA.GetAt(auiIndex);
    }
    NiExtraData *FindExtra(const BSFixedString &arKey) const {
        AutoReadLock lock(Lock);
        int iIndex = FindIndex(arKey);
        return iIndex >= 0 ? ExtraA[iIndex] : NiPointer<NiExtraData>();
    }

    // The extra data with this name. If there is none, the functor makes it.
    template <class Functor>
    NiExtraData *GetOrCreate(const BSFixedString &arKey, const Functor &aCreate) {
        AutoWriteLock lock(Lock);
        NiExtraData *pExtra;
        int iIndex = FindIndex(arKey);
        if (iIndex >= 0) {
            pExtra = ExtraA[iIndex];
        } else {
            pExtra = aCreate();
            if (pExtra) {
                ExtraA.Add(pExtra);
                CheckLargeSize();
            }
        }
        return pExtra;
    }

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
    mutable BSReadWriteLock Lock;
};
