#pragma once
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/nibslodnodeenums.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSModelDB { struct DBTraits; }

namespace BSResource {
template <> struct FactorySkipDeadLoads<BSModelDB::DBTraits> {
    enum { Value = 1 };
};
template <> struct FactoryRequestQueueSize<BSModelDB::DBTraits> {
    enum { Value = 4096 };
};
template <> struct FactoryReleaseSteps<BSModelDB::DBTraits> {
    enum { Value = 512 };
};
}

template <> struct BSResourceDBToIOFileIndex<BSResource::EntryDB<BSModelDB::DBTraits> > {
    static const IO_FILE_INDEX Result = IO_FILE_INDEX_MESHES;
};

template <class T> class BSSimpleList;

namespace BSModelDB {

class NameContext : public BSResource::NameContext {
public:
    NameContext(const char *apNameText);
    ~NameContext();

private:
    NameContext();
    NameContext(const NameContext &);
    NameContext &operator=(const NameContext &);
};

// How far a model is prepared for rendering: in the user flags of its entry.
enum PrepareState {
    PS_UNPREPARED,
    PS_PREPARING,
    PS_PREPARED
};

struct DBTraits {
public:
    struct ArgsType {
    public:
        ArgsType() :
            eLODFadeMult(static_cast<ENUM_LOD_MULT>(0)),
            uiLoadLevel(0),
#ifdef BETAVERSION
            ucBetaVersionFlags(0),
#endif
            bPrepareAfterLoad(true),
            bFaceGenModel(false),
            bUseErrorMarker(true),
            bPerformProcess(true),
            bCreateFadeNode(false),
            bLoadTextures(true) {}
        ArgsType(ENUM_LOD_MULT aeLODFadeMult, bool abPrepareAfterLoad, bool abFaceGenModel, unsigned int auiTextureLoadLevel,
                 bool abUseErrorMarker, bool abPerformProcess, bool abCreateFadeNode, bool abLoadTextures) :
            eLODFadeMult(aeLODFadeMult),
            uiLoadLevel(auiTextureLoadLevel),
#ifdef BETAVERSION
            ucBetaVersionFlags(0),
#endif
            bPrepareAfterLoad(abPrepareAfterLoad),
            bFaceGenModel(abFaceGenModel),
            bUseErrorMarker(abUseErrorMarker),
            bPerformProcess(abPerformProcess),
            bCreateFadeNode(abCreateFadeNode),
            bLoadTextures(abLoadTextures) {}
        ArgsType(const ArgsType &aRhs) :
            eLODFadeMult(aRhs.eLODFadeMult),
            uiLoadLevel(aRhs.uiLoadLevel),
#ifdef BETAVERSION
            ucBetaVersionFlags(aRhs.ucBetaVersionFlags),
#endif
            bPrepareAfterLoad(aRhs.bPrepareAfterLoad),
            bFaceGenModel(aRhs.bFaceGenModel),
            bUseErrorMarker(aRhs.bUseErrorMarker),
            bPerformProcess(aRhs.bPerformProcess),
            bCreateFadeNode(aRhs.bCreateFadeNode),
            bLoadTextures(aRhs.bLoadTextures) {}
        ~ArgsType() {}

        const ArgsType &operator=(const ArgsType &aRhs) {
            eLODFadeMult = aRhs.eLODFadeMult;
            uiLoadLevel = aRhs.uiLoadLevel;
#ifdef BETAVERSION
            ucBetaVersionFlags = aRhs.ucBetaVersionFlags;
#endif
            bPrepareAfterLoad = aRhs.bPrepareAfterLoad;
            bFaceGenModel = aRhs.bFaceGenModel;
            bUseErrorMarker = aRhs.bUseErrorMarker;
            bPerformProcess = aRhs.bPerformProcess;
            bCreateFadeNode = aRhs.bCreateFadeNode;
            bLoadTextures = aRhs.bLoadTextures;
            return *this;
        }

#ifdef BETAVERSION
        void SetBVFlags(unsigned char aucFlags) { ucBetaVersionFlags = aucFlags; }
        unsigned char QBVFlags() const { return ucBetaVersionFlags; }

#endif
        ENUM_LOD_MULT eLODFadeMult;
        unsigned int uiLoadLevel;
#ifdef BETAVERSION
        unsigned char ucBetaVersionFlags : 4;
#endif
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
    typedef NiPointer<NiNode> StorageType;

    static void Create(BSTSmartPointer<BSResource::Stream> &arpStream, const char *apNameText, const ArgsType &aArgs,
                       NiPointer<NiNode> &arpNode, unsigned int &aruiFlags);
    static void Destroy(NiPointer<NiNode> &arpNode);
    static bool IsReleasable(const BSResource::ID &, const NiPointer<NiNode> &);
};

// The game can change each model after it was loaded.
class BSModelProcessor : public BSTSingletonExplicit<BSModelProcessor> {
public:
    virtual ~BSModelProcessor();

protected:
    virtual void PostCreate(const DBTraits::ArgsType &arArgs, const char *apNameText, NiPointer<NiNode> &arNode, unsigned int &aruiFlags);
};

class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2> {
public:
    typedef BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2> BaseType;
    typedef BaseType::HandleType HandleType;

    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abPausable) : BaseType(aePriority, apParent, abPausable) {}
    virtual ~QueuedHandles();

    BSResource::ErrorCode AddRequest(const char *apNameText, const DBTraits::ArgsType &arArgs);
    void AddRequestList(const BSSimpleList<const char *> &arModelList, const char *apBasePath, const DBTraits::ArgsType &arArgs);

private:
    QueuedHandles(const QueuedHandles &);
    QueuedHandles &operator=(const QueuedHandles &);

    virtual void OnErrorImpl(const HandleType &, const BSFixedString &, BSResource::ErrorCode);
    virtual bool TryCompleteTask();
};

// A list of models that are kept in memory.
class HandleListHead {
public:
    typedef BSResource::EntryDB<DBTraits>::HandleType HandleType;

    class HandleList {
    public:
        HandleList(const HandleType &&aHandle) : hHandle(aHandle), pNext(0) {}

        static HandleList *AddTo(HandleList *apHead, const HandleType &&aHandle) {
            HandleList *pentry = new HandleList(std::move(aHandle));
            if (apHead) {
                HandleList *pold = apHead->pNext;
                apHead->pNext = pentry;
                pentry->pNext = pold;
            } else {
                apHead = pentry;
            }
            return apHead;
        }

        void Add(HandleList *apEntry);
        void Insert(HandleList *apEntry);
        HandleList *Remove(HandleList *apEntry, bool &arbRemoved);

        const HandleList *QNext() const { return pNext; }
        const HandleType &QHandle() const { return hHandle; }

        const HandleList *Find(const HandleType &arHandle) {
            const HandleList *pres = 0;
            auto compare = [&arHandle, &pres](const HandleList &arEntry) -> bool {
                if (arEntry.hHandle == arHandle)
                    pres = &arEntry;
                return !pres;
            };
            const HandleList *pcurr = this;
            while (pcurr && compare(*pcurr))
                pcurr = pcurr->pNext;
            return pres;
        }

        HandleType hHandle;
        HandleList *pNext;
    };

    HandleListHead() : pHead(0) {}
    ~HandleListHead() { Clear(); }

    void Add(const HandleType &&aHandle) { pHead = HandleList::AddTo(pHead, std::move(aHandle)); }

    void Clear() {
        while (pHead) {
            HandleList *pdel = pHead;
            pHead = pdel->pNext;
            delete pdel;
        }
    }

    void Remove(HandleType &arHandle);

    bool IsSet() const { return pHead != 0; }

    void Swap(HandleListHead &arWith) {
        HandleList *ptemp = arWith.pHead;
        arWith.pHead = pHead;
        pHead = ptemp;
    }

    const HandleType &GetHandle() const { return pHead->hHandle; }

private:
    HandleList *pHead;
};

}  // namespace BSModelDB
