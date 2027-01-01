#include "f4_common.h"
#include <intrin.h>

// @f4 0x1427b6740
// BSPrecomputedVisibility::BSVisDB::InitSDM   bsvisdb.cpp:76
namespace f4m_1427b6750 {
extern __declspec(thread) uint32_t etMemContextS;

struct Scope1427b6750 {
    Scope1427b6750(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~Scope1427b6750() { etMemContextS = saved; }
    uint32_t saved;
};

struct EntryDB1427b6750 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB1427b6750* DAT_145975e20;
extern uint32_t DAT_14671ed74;
extern char DAT_14671ed80[];
EntryDB1427b6750* BSResource_EntryDB_ctor(void*);
void BSResource_GetLocationRoot(void** out, bool flag);
void BSResource_RegisterDBForExtension(uint32_t id, EntryDB1427b6750* db);

static inline void Help_1()
{
    if (!DAT_145975e20)
        DAT_145975e20 = BSResource_EntryDB_ctor(DAT_14671ed80);
}

void BSPrecomputedVisibility_BSVisDB_InitSDM()
{
    Scope1427b6750 scope(9);
    void* root = 0;
    Help_1();
    BSResource_GetLocationRoot(&root, false);
    DAT_145975e20->root = root;
    BSResource_RegisterDBForExtension(DAT_14671ed74, DAT_145975e20);
}
}   // namespace f4m_1427b6750

// @f4 0x1427b9400
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_1427b9410 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* p; };
namespace BSPrecomputedVisibility { class CellVisibilityData; namespace BSVisDB { struct DBTraits {}; } }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t unk00;
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>, 64> streamer;
    uint8_t unk101[9728 - 0x101];
    EntryBucketQueue<EntryT, 32> loadQueue;

    void EmptyLoadQueue_1427b9410();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>>::EmptyLoadQueue_1427b9410() {
    typedef EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1427b9410
