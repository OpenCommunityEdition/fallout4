#pragma once
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"

namespace BSMaterialDB { struct DBTraits; }

namespace BSResource {
template <> struct FactoryRequestQueueSize<BSMaterialDB::DBTraits> {
    enum { Value = 8192 };
};
}

template <> struct BSResourceDBToIOFileIndex<BSResource::EntryDB<BSMaterialDB::DBTraits> > {
    static const IO_FILE_INDEX Result = IO_FILE_INDEX_TEXTURES;
};

class BSFixedString;
class BSShaderData;
class QueuedFile;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSMaterialDB { class NameContext; class QueuedHandles; struct DBTraits; }
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

namespace BSMaterialDB {

struct DBTraits {
    struct ArgsType {
        ArgsType(bool aIsEffectMaterial) : IsEffectMaterial(aIsEffectMaterial) {}
        ArgsType() : IsEffectMaterial(false) {}
        bool QIsEffectMaterial() const { return IsEffectMaterial; }
        bool IsEffectMaterial;
    };
    typedef BSShaderData *StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const BSMaterialDB::DBTraits::ArgsType &, BSShaderData *&);
    static void Destroy(BSShaderData *&arpMaterialData);
    static bool IsReleasable(const BSResource::ID &, BSShaderData *const &);
};

class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2> {
public:
    typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2> BaseType;
    typedef BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits> > HandleType;
private:
    QueuedHandles();
    QueuedHandles(const BSMaterialDB::QueuedHandles &);
public:
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    virtual ~QueuedHandles();
    void AddRequest(const char *arID, bool aAllowSearch);
    void AddRequest(const BSResource::ID &arID, bool aAllowSearch);
private:
    BSMaterialDB::QueuedHandles & operator=(const BSMaterialDB::QueuedHandles &);
    virtual void OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits> > &, const BSFixedString &, BSResource::ErrorCode);
    virtual bool TryCompleteTask();
};

class NameContext : public BSResource::NameContext {
    NameContext(const BSMaterialDB::NameContext &apNameText);
    NameContext();
public:
    NameContext(const char *apNameText);
    ~NameContext();
private:
    BSMaterialDB::NameContext & operator=(const BSMaterialDB::NameContext &);
};

}  // namespace BSMaterialDB
