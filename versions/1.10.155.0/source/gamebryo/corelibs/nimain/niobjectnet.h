#pragma once
#include "bscore/memorycontexttracker.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include <intrin.h>

class NiCloningProcess;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiTimeController;

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\NiObjectNET.h"

class NiObjectNET : public NiObject {
public:
    enum CopyType {
        COPY_NONE,
        COPY_EXACT,
        COPY_UNIQUE,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiObjectNET *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual ~NiObjectNET();
    void SetName(BSFixedString &&strName);
    void SetName(const BSFixedString &strName);
    const BSFixedString &GetName() const { return m_kName; }
    unsigned short GetExtraDataSize() const;
    bool AddExtraData(NiExtraData *pkExtra);
    bool AddExtraData(const BSFixedString &kKey, NiExtraData *pkExtra);
    NiExtraData *GetExtraData(const BSFixedString &kKey) const;
    NiExtraData *GetExtraDataAt(unsigned short usExtraDataIndex) const;

    // Calls the functor for each extra data until it returns Stop.
    template <class Functor>
    BSContainer::ForEachResult ForEachExtraData(const Functor &aFunctor) const;

    // The extra data with this name. If there is none, the functor makes it.
    template <class Functor>
    NiExtraData *GetOrCreateExtraData(const BSFixedString &arKey, const Functor &aCreate) {
        AutoMemContext memContext(MC_GB_EXTRADATA, true, BS_FILE, 108);
        if (!pExtra) {
            NiExtraDataContainer *pNew = new NiExtraDataContainer(1);
            if (_InterlockedCompareExchangePointer((void *volatile *)&pExtra, pNew, nullptr) != nullptr)
                delete pNew;
        }
        return pExtra->GetOrCreate(arKey, aCreate);
    }

    template <class T>
    T *GetOrCreateExtraDataType() {
        return static_cast<T *>(GetOrCreateExtraData(T::Tag(), []() { return new T; }));
    }

    template <class T>
    T *GetOrCreateExtraDataType(const BSFixedString &arKey) {
        return static_cast<T *>(GetOrCreateExtraData(arKey, []() { return new T; }));
    }

    bool RemoveExtraData(const BSFixedString &kKey);
    bool RemoveExtraDataAt(unsigned short usExtraDataIndex);
    void RemoveAllExtraData();
    bool SetExtraDataSize(unsigned short);
    void PrependController(NiTimeController *pkControl);
    void SetControllers(NiTimeController *pkControl);
    NiTimeController *GetControllers() const;
    void RemoveController(NiTimeController *pkControl);
    void RemoveAllControllers();
    static void SetDefaultCopyType(CopyType eCopyType) { ms_eCopyType = eCopyType; }
    static CopyType GetDefaultCopyType() { return ms_eCopyType; }
    static void SetDefaultAppendCharacter(char);
    static char GetDefaultAppendCharacter() { return ms_cAppendCharacter; }
    bool InsertExtraData(NiExtraData *pkExtra);
    void DeleteExtraData(unsigned short usExtraDataIndex);
    NiTimeController *GetController(const NiRTTI *pkRTTI) const;
    virtual void PostLinkObject(NiStream &kStream);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void MoveExtraDataFrom(NiObjectNET &arFrom);
protected:
    NiObjectNET();
public:
    static const NiRTTI ms_RTTI;
protected:
    static CopyType ms_eCopyType;
    static char ms_cAppendCharacter;
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer *pExtra;
};

#include "gamebryo/corelibs/nimain/niobjectnet.inl"
