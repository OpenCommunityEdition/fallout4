#pragma once
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bshkbglobaltransitiondata.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/util/hkloader.h"

namespace BShkbHkxDB { struct DBTraits; }

namespace BSResource {

template <>
struct FactoryRequestQueueSize<BShkbHkxDB::DBTraits> {
    enum {
        Value = 1024,
    };
};

}  // namespace BSResource

class BSAnimationDBData;
class BSFixedString;
class BSTArrayHeapAllocator;
class BShkbGlobalTransitionData;
class QueuedFile;
class hkRootLevelContainer;
class hkStreamReader;
class hkbAnimationBindingSet;
class hkbCharacterSetup;
class hkbProjectData;
class hkbStateMachine;
class hkbSymbolIdMap;
struct LoadedBehavior;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerHavokRefCount;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace BShkbHkxDB { class NameContext; class ProjectDBData; class QueuedHandles; class hkxDBData; struct DBTraits; }

class BShkbAnimationGraph;

namespace BShkbHkxDB {

class hkxDBData : public hkLoader, public BSAnimationDBData {
public:
    virtual BShkbHkxDB::ProjectDBData * QProjectData();
private:
    hkxDBData(const BShkbHkxDB::hkxDBData &);
public:
    hkxDBData();
    virtual ~hkxDBData();
    hkRootLevelContainer * QContainer() const { return pContainer; }
protected:
    void Load(const void * apPackfileData, int aiDataSize);
    void Load(hkStreamReader & arReader);
    void ReleaseContainer();
    virtual const BSFixedString & GetDBDataTypeImpl() const;
    virtual bool LoadImpl(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &);
private:
    BShkbHkxDB::hkxDBData & operator=(const BShkbHkxDB::hkxDBData &);
    hkRootLevelContainer * pContainer;  // 0x28
#ifdef BETAVERSION
    unsigned int uiSize;
    bool bFromALooseFile;
#endif
#ifdef BETAVERSION
public:
    bool QFromLooseFile() const { return bFromALooseFile; }
    unsigned int QDataSize() const { return uiSize; }
#endif
};

}  // namespace BShkbHkxDB

namespace BShkbHkxDBUtils {

const BSFixedString &QhkxDBDataName();

}  // namespace BShkbHkxDBUtils

namespace BShkbHkxDB {

struct DBTraits {
    class ArgsType {
    public:
        ArgsType(bool * apLoadedToken, const BSFixedString & arDBDataType) :
            pLoadedToken(apLoadedToken),
            DBDataType(arDBDataType) {
            if (pLoadedToken)
                *pLoadedToken = false;
        }
        ArgsType() : pLoadedToken(0), DBDataType(BShkbHkxDBUtils::QhkxDBDataName()) {}
        ~ArgsType() {}
        const BShkbHkxDB::DBTraits::ArgsType & operator=(const BShkbHkxDB::DBTraits::ArgsType & aRhs) {
            pLoadedToken = aRhs.pLoadedToken;
            DBDataType = aRhs.DBDataType;
            return *this;
        }
        void SetLoaded() const;
        const bool * QToken() const;
        const BSFixedString & QDBDataType() const { return DBDataType; }
    private:
        bool * pLoadedToken;  // 0x0
        BSFixedString DBDataType;  // 0x8
    };
    typedef BSAnimationDBData * StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream, const char * apAssetName, const BShkbHkxDB::DBTraits::ArgsType & arArgs, BSAnimationDBData *& arpResult, unsigned int & aruiFlags);
    static void Destroy(BSAnimationDBData *& arpData);
    static bool IsReleasable(const BSResource::ID &, const BSAnimationDBData *);
};

enum PrepareState {
    PS_ROOT_GRAPH_UNPREPARED,
    PS_ROOT_GRAPH_PREPARING,
    PS_ROOT_GRAPH_PREPARED,
};

struct AnimFileInfo {
    AnimFileInfo();
    static const unsigned int uiLockFlagC;
    static const unsigned int uiCountMaskC;
    BSResource::ID AnimFileID;  // 0x0
    BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > hAnimFile;  // 0x10
    unsigned int iUseCount;  // 0x18
};

class ProjectDBData : public BShkbHkxDB::hkxDBData {
    friend class ::BShkbAnimationGraph;
public:
    struct InitData {
        BSTHashMap<unsigned short, hkbStateMachine *, BSTDefaultScatterTable> * pStateMachineTemplateMap;  // 0x0
        BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTArrayHeapAllocator> * pHandleA;  // 0x8
        BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> * pNameToVariableID;  // 0x10
        BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> * pNameToEventID;  // 0x18
        BSTArray<BSFixedString, BSTArrayHeapAllocator> * pEventNamesA;  // 0x20
        BSTArray<BSFixedString, BSTArrayHeapAllocator> * pPossibleStatesA;  // 0x28
        BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> * pSyncAnimEvents;  // 0x30
        SubgraphIdentifier * pIdentifier;  // 0x38
        hkRefPtr<hkbAnimationBindingSet> * pspAnimationBindingSet;  // 0x40
        hkRefPtr<hkbSymbolIdMap> * pspCharacterPropertyIdMap;  // 0x48
        hkRefPtr<const hkbCharacterSetup> * pspLockedSetup;  // 0x50
        hkRefPtr<const hkbCharacterSetup> * pspUnlockedSetup;  // 0x58
        BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> * pspGlobalTransitionData;  // 0x60
        BSTSmallArray<LoadedBehavior, 1> * pUniqueBehaviorA;  // 0x68
        bool * pbHasUserControlledClipGenerators;  // 0x70
    };
    ProjectDBData();
    virtual ~ProjectDBData();
    virtual BShkbHkxDB::ProjectDBData * QProjectData();
    hkbProjectData * QhkbProjectData() { return phkbProjectData; }
    const hkbProjectData * QhkbProjectData() const;
    bool BeginPopulateHandles(BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTArrayHeapAllocator> *& arpHandleA);
    void EndPopulateHandles();
    bool BeginInit(BShkbHkxDB::ProjectDBData::InitData & arInitData);
    void EndInit();
private:
    virtual const BSFixedString & GetDBDataTypeImpl() const;
    virtual bool LoadImpl(const char * apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream);
    BSTHashMap<unsigned short, hkbStateMachine *, BSTDefaultScatterTable> StateMachineTemplateMap;  // 0x30
    BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTArrayHeapAllocator> HandleA;  // 0x60
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToVariableID;  // 0x78
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToEventID;  // 0xa8
    BSTArray<BSFixedString, BSTArrayHeapAllocator> EventNamesA;  // 0xd8
    BSTArray<BSFixedString, BSTArrayHeapAllocator> PossibleStatesA;  // 0xf0
    BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> SyncAnimEvents;  // 0x108
    SubgraphIdentifier Identifier;  // 0x138
    hkRefPtr<hkbAnimationBindingSet> spAnimationBindingSet;  // 0x140
    hkRefPtr<hkbSymbolIdMap> spCharacterPropertyIdMap;  // 0x148
    hkbProjectData * phkbProjectData;  // 0x150
    volatile unsigned int uiLoadedState;  // 0x158
    hkRefPtr<const hkbCharacterSetup> spLockedSetup;  // 0x160
    hkRefPtr<const hkbCharacterSetup> spUnlockedSetup;  // 0x168
    BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> spGlobalTransitionData;  // 0x170
    BSTSmallArray<LoadedBehavior, 1> UniqueBehaviorA;  // 0x178
    bool bHasUserControlledClipGenerators;  // 0x190
};

class NameContext : public BSResource::NameContext {
    NameContext(const BShkbHkxDB::NameContext & apNameText);
public:
    NameContext(const char * apNameText);
    ~NameContext() {}
private:
    BShkbHkxDB::NameContext & operator=(const BShkbHkxDB::NameContext &);
};

class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2> {
public:
    typedef BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2> BaseType;
    typedef BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > HandleType;
private:
    QueuedHandles(const BShkbHkxDB::QueuedHandles &);
    QueuedHandles();
public:
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    virtual ~QueuedHandles();
    bool AddRequest(const char * arID, bool abAllowSearch, const BSFixedString & arDBDataType);
    bool AddRequest(const BSResource::ID & arID, bool abAllowSearch, const BSFixedString & arDBDataType);
    bool AddhkxRequestExtensionFixed(const char * apFilename);
    virtual void GenerateKey();
    void SetCallback(void * apArg, void (*apCallback)(void *));

    // Calls arFunctor(name, handle) for the requested files until it returns Stop.
    template <class Functor>
    void ForEachLoadedHandle(Functor &arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < QRequestedHandles().QSize() && eResult == BSContainer::Continue; ++i)
            eResult = arFunctor(QRequestedHandles()[i].Name, QRequestedHandles()[i].Handle);
    }

private:
    BShkbHkxDB::QueuedHandles & operator=(const BShkbHkxDB::QueuedHandles &);
    virtual void OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > &, const BSFixedString &, BSResource::ErrorCode);
    virtual void DoOnCollectionFinished();
    virtual bool TryCompleteTask();
    void * pArg;  // 0xd0
    void (*pCallback)(void *);  // 0xd8
};

}  // namespace BShkbHkxDB
