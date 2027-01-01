#pragma once
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSPrecomputedVisibility { class CellVisibilityData; }
namespace BSPrecomputedVisibility { namespace BSVisDB { class NameContext; struct DBTraits; }}
namespace BSResource { class Stream; struct ID; }

namespace BSResource {
template <> struct FactoryRequestQueueSize<BSPrecomputedVisibility::BSVisDB::DBTraits> {
    enum { Value = 64 };
};
}

namespace BSPrecomputedVisibility {

namespace BSVisDB {

class NameContext : public BSResource::NameContext {
    NameContext(const BSPrecomputedVisibility::BSVisDB::NameContext & apNameText);
public:
    NameContext(const char * apNameText);
    ~NameContext();
private:
    BSPrecomputedVisibility::BSVisDB::NameContext & operator=(const BSPrecomputedVisibility::BSVisDB::NameContext &);
};

struct DBTraits {
    struct ArgsType {
        ArgsType() {}
    };
    typedef BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const BSPrecomputedVisibility::BSVisDB::DBTraits::ArgsType &, BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> &);
    static void Destroy(BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> & arpVisData);
    static bool IsReleasable(const BSResource::ID &, const BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> &);
};

extern const BSResource::ID VisID;

typedef BSResource::RHandleType<
        BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
                          BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
        BSResource::EntryDB<DBTraits> > VisDataHandle;

BSResource::ErrorCode Demand(const BSResource::ID &arNameID, VisDataHandle &arResult);
BSResource::ErrorCode Demand(const char *apNameText, VisDataHandle &arResult);
BSResource::ErrorCode Request(const BSResource::ID &arNameID, VisDataHandle &arResult, unsigned int auiPriority);
BSResource::ErrorCode Request(const char *apNameText, VisDataHandle &arResult, unsigned int auiPriority);

}  // namespace BSVisDB

}  // namespace BSPrecomputedVisibility
