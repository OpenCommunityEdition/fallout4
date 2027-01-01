#pragma once
#include "bsshader/bsfadenode.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFadeNode;
class BSFixedString;
class BSGeometry;
class NiNode;
class QueuedFile;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class BSTSmallArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BGSCombinedCellGeometryDB { class Data; class LoadTask; }
namespace BGSCombinedCellGeometryDB { namespace ModelDB { class QueuedHandles; struct DBTraits; }}
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

namespace BGSCombinedCellGeometryDB { struct DBTraits; }

// How much of each of the two databases is loaded and released at a time.
namespace BSResource {
template <> struct FactoryRequestQueueSize<BGSCombinedCellGeometryDB::DBTraits> {
    enum { Value = 2 };
};
template <> struct FactoryReleaseSteps<BGSCombinedCellGeometryDB::DBTraits> {
    enum { Value = 128 };
};
template <> struct FactoryRequestQueueSize<BGSCombinedCellGeometryDB::ModelDB::DBTraits> {
    enum { Value = 4096 };
};
template <> struct FactoryReleaseSteps<BGSCombinedCellGeometryDB::ModelDB::DBTraits> {
    enum { Value = 4 };
};
template <> struct FactorySkipDeadLoads<BGSCombinedCellGeometryDB::ModelDB::DBTraits> {
    enum { Value = 1 };
};
}

template <> struct BSResourceDBToIOFileIndex<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > {
    static const IO_FILE_INDEX Result = IO_FILE_INDEX_MESHES;
};

namespace BGSCombinedCellGeometryDB {

namespace ModelDB {

struct DBTraits {
    struct ArgsType : public BSModelDB::DBTraits::ArgsType {
        ArgsType(BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType &&arspOwner);
        ArgsType(const BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType &arspOwner);
        ArgsType(const NiPointer<BGSCombinedCellGeometryDB::LoadTask> &arspOwner);
        ArgsType();
        ~ArgsType();
        const BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType &operator=(const BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType &arRhs);
        NiPointer<BGSCombinedCellGeometryDB::LoadTask> spOwner;
    };
    struct StorageType {
        StorageType(BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &&arRhs);
        StorageType(const BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &arRhs);
        StorageType();
        ~StorageType();
        BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &operator=(BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &&arRhs);
        const BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &operator=(BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &arRhs);
        NiPointer<NiNode> spNode;
        NiPointer<BGSCombinedCellGeometryDB::LoadTask> spOwner;
    };
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, const char *apNameText, const BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType &aArgs, BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &arStorage);
    static void Destroy(BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &arStorage);
    static bool IsReleasable(const BSResource::ID &, const BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &);
};

class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2> {
public:
    struct ContainerAccess {
        static unsigned int QKeyHash(const BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>::HandleEntry, 2> &, unsigned int);
    };
    typedef BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>::HandleEntry, 2> ContainerType;
    typedef BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2> BaseType;
    typedef BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > HandleType;
private:
    QueuedHandles(const BGSCombinedCellGeometryDB::ModelDB::QueuedHandles &);
public:
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    virtual ~QueuedHandles();
    BSResource::ErrorCode AddRequest(const BSResource::ID &apNameText, const BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType &arArgs);
    BSResource::ErrorCode AddRequest(const char *apNameText, const BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType &arArgs);
    virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
protected:
    virtual void DoOnChildrenFinished();
private:
    BGSCombinedCellGeometryDB::ModelDB::QueuedHandles &operator=(const BGSCombinedCellGeometryDB::ModelDB::QueuedHandles &);
    virtual void OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > &, const BSFixedString &, BSResource::ErrorCode);
};

}  // namespace ModelDB

class Data {
public:
    ~Data();
    bool GetClone(BSGeometry *apGeom, NiPointer<BSFadeNode> &arspOutClone) const { return CloneMap.GetAt(apGeom, arspOutClone); }
    void GetPhysicsNode(NiPointer<NiNode> &arOutNode) const { arOutNode = PhysicsNode; }
    bool GetRootNode(unsigned int aKey, NiPointer<NiNode> &arOutNode) const { return KeyToRootNodeMap.GetAt(aKey, arOutNode); }
private:
    Data(unsigned int aKeyCount);
    BSTHashMap<BSGeometry *, NiPointer<BSFadeNode>, BSTDefaultScatterTable> CloneMap;
    BSTHashMap<unsigned int, NiPointer<NiNode>, BSTDefaultScatterTable> KeyToRootNodeMap;
    NiPointer<NiNode> PhysicsNode;
};

struct DBTraits {
    struct ArgsType {
    };
    typedef BGSCombinedCellGeometryDB::Data *StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const BGSCombinedCellGeometryDB::DBTraits::ArgsType &, BGSCombinedCellGeometryDB::Data *&);
    static void Destroy(BGSCombinedCellGeometryDB::Data *&arpData);
    static bool IsReleasable(const BSResource::ID &, BGSCombinedCellGeometryDB::Data *const &);
};

}  // namespace BGSCombinedCellGeometryDB
