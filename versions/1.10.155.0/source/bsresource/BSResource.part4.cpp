#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <ctype.h>
#include <string.h>
#include <wctype.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141b7cd30
// BSResource::PrepareName   bsresource.cpp:1619
namespace f4m_141b7cd40 {
inline bool IsPathSeparator(char character)
{
    return character == '/' || character == '\\';
}

const char* BSResource_PrepareName(char* buffer, uint32_t bufferSize,
                        const char* path, const char* prefix)
{
    const char* relative = 0;
    const char* cursor = path;
    const size_t prefixLength = strlen(prefix);

    if (tolower(path[0]) == towlower(prefix[0]))
    {
        if (_strnicmp(path, prefix, prefixLength) == 0)
            relative = path;
    }
    else
    {
        int character = *cursor;
        while (character)
        {
            ++cursor;
            if (relative)
                return relative;
            if ((character == '/' || character == '\\') && prefixLength
                && _strnicmp(cursor, prefix, prefixLength - 1) == 0
                && IsPathSeparator(cursor[prefixLength - 1]))
            {
                relative = cursor;
            }
            character = *cursor;
        }
    }

    if (relative)
        return relative;

    strcpy_s(buffer, bufferSize, prefix);
    strcat_s(buffer, bufferSize, path);
    return buffer;
}
}   // namespace f4m_141b7cd40

// @f4 0x141b7ce80
// BSResource::ArchiveRegisteredEvent::ArchiveRegisteredEvent   bsresource.cpp:85
namespace f4m_141b7ce90 {
struct Node
{
    uint8_t unknown000[0xc];
    long refCount;
};

struct Wrapper
{
    Node* node;
    void* value;
};

Wrapper* BSResource_ArchiveRegisteredEvent_ctor(Wrapper* result, void* value, Node** source)
{
    result->node = *source;
    Node* node = *source;
    if (node != NULL)
    {
        long count = node->refCount;
        long expected;
        long newRef;
        long previous;
        do
        {
            expected = count;
            newRef = expected + 0x1000;
            previous = _InterlockedCompareExchange(&node->refCount, newRef, expected);
            count = previous;
        } while (previous != expected);
        result->value = value;
        return result;
    }
    result->value = value;
    return result;
}
}   // namespace f4m_141b7ce90

// @f4 0x141b7d040
// BSResource::KillSDM   bsresource.cpp:1113
namespace f4m_141b7d050 {
extern "C" void BSResource_SDirectory2_KillSDM();
extern "C" void BSResource_Archive2_KillSDM();
extern "C" void BSResource_ReadBuffer_KillSDM();
extern "C" void BSResource_Private_UnregisterDefaultLocations();
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void* DAT_145c07ed8;
extern "C" void* DAT_145c07ec8;
extern "C" void* DAT_145c07ec0;
extern "C" void* DAT_145c07ed0;
extern "C" void* DAT_145c07eb8;

extern "C" void BSResource_KillSDM()
{
    BSResource_SDirectory2_KillSDM();
    BSResource_Archive2_KillSDM();

    void* p = DAT_145c07ed8;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        DAT_145c07ed8 = nullptr;
    }

    p = DAT_145c07ec8;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        DAT_145c07ec8 = nullptr;
    }

    p = DAT_145c07ec0;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        DAT_145c07ec0 = nullptr;
    }

    BSResource_ReadBuffer_KillSDM();
    BSResource_Private_UnregisterDefaultLocations();

    p = DAT_145c07ed0;
    if (p != nullptr) {
        BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(p) + 0x18);
        DAT_145c07ed0 = nullptr;
    }

    p = DAT_145c07eb8;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        DAT_145c07eb8 = nullptr;
    }
}
}   // namespace f4m_141b7d050

// @f4 0x141b7d100
// BSResource::RegisterLocation   bsresource.cpp:1148
namespace f4m_141b7d110 {
namespace BSResource {

class Location;
struct GlobalLocations;

}

extern BSResource::GlobalLocations* DAT_145c07eb8;

void BSResource_GlobalLocations_FlushPendingMounts(BSResource::GlobalLocations* locations);
void BSResource_GlobalLocations_Insert(BSResource::GlobalLocations* locations, BSResource::Location* location, uint32_t priority);

namespace BSResource {

// Adds a resource location (a folder or archive set) to the global search list at a priority.  src: modding community (CommonLibF4 + Address Library)
void RegisterLocation(Location* location, uint32_t priority)
{
    GlobalLocations* locations = DAT_145c07eb8;
    BSResource_GlobalLocations_FlushPendingMounts(locations);
    BSResource_GlobalLocations_Insert(locations, location, priority);
}

}
}   // namespace f4m_141b7d110

// @f4 0x141b7d150
// BSResource::GetLocationRoot   bsresource.cpp:1175
namespace f4m_141b7d160 {
namespace BSResource
{
    class Location;

    extern unsigned char DAT_145c07e98;
    extern void* globalWithDevNull_f;
    extern void* DAT_145c07ea0;
    extern void* DAT_145c07ea8;
    extern unsigned int DAT_145c07eb0;
    extern void* DAT_145c07ec0;
    extern void* DAT_145c07ec8;
    extern unsigned char GetLocationRoot_2_destroy_globalWithDevNull;
    extern unsigned char DAT_142e138c8[];

    extern "C" void __cdecl atexit_f(void (__cdecl*)());

    // src: PC_PDB_2019 0x141b7d160
    void GetLocationRoot(Location* const& arpLocation, bool abIncludeDevNull)
    {
        unsigned int state = DAT_145c07eb0;
        if ((state & 1) == 0)
        {
            DAT_145c07e98 = 0;
            DAT_145c07eb0 = state | 1;
            globalWithDevNull_f = (void*)&DAT_142e138c8;
            DAT_145c07ea0 = DAT_145c07ec0;
            DAT_145c07ea8 = DAT_145c07ec8;
            atexit_f((void (__cdecl*)())&GetLocationRoot_2_destroy_globalWithDevNull);
        }
        Location* p = (Location*)&globalWithDevNull_f;
        if (!abIncludeDevNull)
            p = (Location*)DAT_145c07ec0;
        const_cast<Location*&>(arpLocation) = p;
    }
}
}   // namespace f4m_141b7d160

// @f4 0x141b7d200
// BSResource::UnmountGlobalLocations   bsresource.cpp:1163
namespace f4m_141b7d210 {
// src: reasoned; the global at 0x145c07eb8 (an enable flag at +8, vtable slot 2 runs it)
class Runner_145c07eb8 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    bool enabled;  // 08
};

extern Runner_145c07eb8* DAT_145c07eb8;

// src: reasoned; runs the global runner (slot 2) when it is enabled. Name unknown.
void BSResource_UnmountGlobalLocations()
{
    Runner_145c07eb8* runner = DAT_145c07eb8;
    if (runner->enabled) {
        runner->Slot02();
    }
}
}   // namespace f4m_141b7d210

// @f4 0x141b7d220
// BSResource::RegisterGlobalPath   bsresource.cpp:1193
namespace f4m_141b7d230 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct NameTable {
    uint8_t state[0x10];
};

struct NameRegistry {
    uint8_t unk00[0x18];
    NameTable table;        // +0x18
};

extern NameRegistry* DAT_145c07ec0;

void BSFixedString_ctor(BSFixedString* name);
void BSResource_GlobalPaths_MakeName(NameRegistry* registry, BSFixedString* name, void* arg);
bool IsInSortedArray_f(NameTable* table, BSFixedString* name);
void SortedInsert_f(NameTable* table, BSFixedString* name);

void BSResource_RegisterGlobalPath(void* arg)
{
    ContextSave save(9);
    NameRegistry* registry = DAT_145c07ec0;
    void* storage[1];
    BSFixedString* name = (BSFixedString*)storage;
    BSFixedString_ctor(name);
    BSResource_GlobalPaths_MakeName(registry, name, arg);
    if (!IsInSortedArray_f(&registry->table, name))
        SortedInsert_f(&registry->table, name);
    name->~BSFixedString();
    save.Restore();
}
}   // namespace f4m_141b7d230

// @f4 0x141b7d2d0
// BSResource::UnregisterGlobalPath   bsresource.cpp:1203
namespace f4m_141b7d2e0 {
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSResource_GlobalPaths_MakeName(void* self, void* a, void* b);
extern "C" int SortedFind_f(void* self, void* a);
extern "C" void BSTArray_Remove(void* self, uint32_t a, uint32_t b);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_145c07ec0;

struct Cls_141b7d2e0 {
    uint8_t unk00[0x18];
};

extern "C" void BSResource_UnregisterGlobalPath(Cls_141b7d2e0* self)
{
    void* rdi = DAT_145c07ec0;
    uint8_t buf[8];
    BSFixedString_ctor(buf);
    BSResource_GlobalPaths_MakeName(rdi, buf, self);
    int idx = SortedFind_f(reinterpret_cast<uint8_t*>(rdi) + 0x18, buf);
    if (idx != -1) {
        BSTArray_Remove(reinterpret_cast<uint8_t*>(rdi) + 0x18, static_cast<uint32_t>(idx), 1);
    }
    BSFixedString_dtor(buf);
}
}   // namespace f4m_141b7d2e0

// @f4 0x141b7d440
// BSResource::GetAsyncStream   bsresource.cpp:1324
namespace f4m_141b7d450 {
struct TableOwner;

void** BSResource_SDirectory2_GetReader(TableOwner** outOwner);
bool BSResource_SDirectory2_Retrieve(void* item, TableOwner* owner, void* arg);
void ClearTables(TableOwner* owner);

int BSResource_GetAsyncStream(TableOwner* owner, void* arg)
{
    TableOwner* table;
    void** entry = BSResource_SDirectory2_GetReader(&table);
    int found = !BSResource_SDirectory2_Retrieve(*entry, owner, arg);
    ClearTables(table);
    return found;
}
}   // namespace f4m_141b7d450

// @f4 0x141b7d640
// BSResource::Exists   bsresource.cpp:1448
namespace f4m_141b7d650 {
namespace BSResource { class Location; class LocationTree; struct Info; }

extern "C" unsigned char DAT_142e138c8[];
extern "C" unsigned char DAT_142c5bb68[];
extern "C" BSResource::Location* DAT_145c07ec0;
typedef int (*LocationTreeGetInfoFn)(BSResource::LocationTree*, const char*, BSResource::Info*, void*);
extern "C" LocationTreeGetInfoFn DAT_142e13900;
typedef void (*LocationUnmountFn)(BSResource::Location*);
extern "C" LocationUnmountFn DAT_142c5bb78;

namespace BSResource
{

class ID
{
public:
    unsigned __int64 uiFile;
    unsigned __int64 uiExtension;
};

struct Info
{
    unsigned __int64 uiCreateTime;
    unsigned __int64 uiModifyTime;
    unsigned __int64 uiFileSize;
};

class Location
{
public:
    Location() : bMounted(false) {}

    void* pVtable;
    bool bMounted;
};

class LocationTree : public Location
{
public:
    LocationTree() : pLhs(nullptr), pRhs(nullptr)
    {
        pVtable = DAT_142e138c8;
    }

    Location* pLhs;
    Location* pRhs;
};

struct Cursor;

struct ReaderPointer
{
    Cursor* pPtr;
};

}

void BSResource_ID_ctor(BSResource::ID* apId, const char* apNameText);
BSResource::ReaderPointer* BSResource_SDirectory2_GetReader(BSResource::ReaderPointer* apOut);
bool BSResource_SDirectory2_Exists(BSResource::Cursor* apCursor, const BSResource::ID* apId);
void SDirectory2_HandlePolicy_ReleaseReader(BSResource::Cursor* apCursor);

namespace BSResource
{

// src: PC_PDB_2019 0x141b7d650
bool Exists(const char* apNameText, Location* apOptionalStart)
{
    ID id;
    BSResource_ID_ctor(&id, apNameText);

    ReaderPointer reader;
    bool bFound = BSResource_SDirectory2_Exists(BSResource_SDirectory2_GetReader(&reader)->pPtr, &id);
    SDirectory2_HandlePolicy_ReleaseReader(reader.pPtr);
    if (!bFound)
    {
        Info scratch;
        // The two timestamps come back from the lookup; the size field is cleared on its own.
        memset(&scratch, 0, 16);
        LocationTree tree;
        scratch.uiFileSize = 0;
        tree.pLhs = apOptionalStart;
        tree.pRhs = DAT_145c07ec0;

        int iError = DAT_142e13900(&tree, apNameText, &scratch, nullptr);

        tree.pVtable = DAT_142c5bb68;
        if (tree.bMounted)
            DAT_142c5bb78(&tree);

        // Q14: the conditional expression keeps the success test as the plain comparison it is.
        return iError == 0 ? true : false;
    }
    return bFound;
}

}
}   // namespace f4m_141b7d650

// @f4 0x141b7d890
// BSResource::RegisterStreamAt   bsresource.cpp:1429
namespace f4m_141b7d8a0 {
struct ResourceId
{
    uint32_t directoryHash;
    uint32_t fileHash;
    uint32_t extensionHash;
};

struct RegistryContext;
struct ResourceProvider;

struct RegistryLock
{
    RegistryContext* context;
};

ResourceId* BSResource_ID_ctor(ResourceId* id, const char* path);
RegistryLock* BSResource_SDirectory2_GetWriter(RegistryLock* lock);
void BSResource_SDirectory2_Register(RegistryLock* lock, const ResourceId* id, const char* path, ResourceProvider* provider);
void SDirectory2_HandlePolicy_ReleaseWriter(RegistryContext* context);

void BSResource_RegisterStreamAt(const char* path, ResourceProvider* provider)
{
    ResourceId id;
    ResourceId* key = BSResource_ID_ctor(&id, path);
    RegistryLock lock;
    RegistryLock* acquired = BSResource_SDirectory2_GetWriter(&lock);
    BSResource_SDirectory2_Register(acquired, key, path, provider);
    SDirectory2_HandlePolicy_ReleaseWriter(lock.context);
}
}   // namespace f4m_141b7d8a0

// @f4 0x141b7dd30
// BSResource::GetInfo   bsresource.cpp:1437
namespace f4m_141b7dd40 {
struct Location {
    const void* vftable; // 0x00
    bool bMounted;       // 0x08
    void* pLhs;          // 0x10
    void* pRhs;          // 0x18
};

typedef unsigned int (__fastcall *DoGetInfoFn)(void* self, const char* name, void* result, void* extra);
typedef void (__fastcall *DoUnmountFn)(void* self);

extern "C" const unsigned char DAT_142e138c8[];
extern "C" const unsigned char DAT_142c5bb68[];
extern "C" DoGetInfoFn DAT_142e13900;
extern "C" DoUnmountFn DAT_142c5bb78;
extern "C" void* DAT_145c07ec0;

// BSResource::GetInfo  // src: PDB 1.10.155
unsigned int GetInfo(const char* apNameText, void* arResult, void* apOptionalStart)
{
    Location locs;
    locs.pLhs = apOptionalStart;
    locs.vftable = DAT_142e138c8;
    locs.bMounted = false;
    locs.pRhs = DAT_145c07ec0;

    unsigned int info = DAT_142e13900(&locs, apNameText, arResult, nullptr);

    locs.vftable = DAT_142c5bb68;
    if (locs.bMounted)
        DAT_142c5bb78(&locs);

    return info;
}
}   // namespace f4m_141b7dd40

// @f4 0x141b7dec0
// `BSResource::RegisterPrefix'::`2'::Traverser::Traverser   bsresource.cpp:1547
namespace f4m_141b7ded0 {
extern void* DAT_142e13ae8[]; // the vtable

struct FUN_141b7ded0_Member
{
    void BSResource_SDirectory2_GetWriter(); // constructor
    uint64_t data;
};

void* BSTSingletonImplicit_QInstance();

// Reasoned: an object holding an owner pointer and a value fetched at construction.
struct FUN_141b7ded0_Object
{
    FUN_141b7ded0_Object* f_2_Traverser_ctor(void* owner);

    void**               vtable; // 0x00
    FUN_141b7ded0_Member member; // 0x08
    void*                owner;  // 0x10
    void*                value;  // 0x18
};

// Constructor.
FUN_141b7ded0_Object* FUN_141b7ded0_Object::f_2_Traverser_ctor(void* o)
{
    vtable = DAT_142e13ae8;
    member.BSResource_SDirectory2_GetWriter();
    owner = o;
    value = BSTSingletonImplicit_QInstance();
    return this;
}
}   // namespace f4m_141b7ded0

// @f4 0x141b7df10
// `BSResource::RegisterPrefix'::`2'::Traverser::~Traverser   bsresource.cpp:1548
namespace f4m_141b7df20 {
uint64_t SDirectory2_HandlePolicy_ReleaseWriter(uint64_t);

extern unsigned char DAT_142e13ae8[];
extern unsigned char DAT_142e13828[];

uint64_t f_2_Traverser_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e13ae8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    SDirectory2_HandlePolicy_ReleaseWriter(value2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e13828);
    return reinterpret_cast<uintptr_t>(DAT_142e13828);
}
}   // namespace f4m_141b7df20

// @f4 0x141b7df70
// `BSResource::RegisterPrefix'::`2'::Traverser::Traverser   bsresource.cpp:1561
namespace f4m_141b7df80 {
extern "C" uint8_t DAT_142e13ae8[];
extern "C" void*   BSTSingletonImplicit_QInstance(void* self);

// src: reasoned name
struct Self
{
    void*   m_pVtable;   // 0x00
    void*   m_pField8;   // 0x08
    uint8_t m_auGap10[8];
    void*   m_pField18;  // 0x18
};

// src: reasoned name — installs the vtable and the two members.
Self* f_2_Traverser_ctor_2(Self* self)
{
    void** slot = &self->m_pVtable;
    *slot = DAT_142e13ae8;
    self->m_pField8 = NULL;
    self->m_pField18 = BSTSingletonImplicit_QInstance(self);
    return self;
}
}   // namespace f4m_141b7df80

// @f4 0x141b7edd0
// BSResource::TGetStream<BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount> >   bsresource.cpp:1258
namespace f4m_141b7ede0 {
struct TableOwner;

void** BSResource_SDirectory2_GetReader(TableOwner** outOwner);
bool BSResource_SDirectory2_Retrieve(void* item, TableOwner* owner, void* arg);
void ClearTables(TableOwner* owner);

int BSResource_TGetStream(TableOwner* owner, void* arg)
{
    TableOwner* table;
    void** entry = BSResource_SDirectory2_GetReader(&table);
    int found = !BSResource_SDirectory2_Retrieve(*entry, owner, arg);
    ClearTables(table);
    return found;
}
}   // namespace f4m_141b7ede0

// @f4 0x141b7ee20
// BSResource::TGetStream<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> >   bsresource.cpp:1258
namespace f4m_141b7ee30 {
struct TableOwner;

void** BSResource_SDirectory2_GetReader(TableOwner** outOwner);
bool BSResource_SDirectory2_Retrieve_2(void* item, TableOwner* owner, void* arg);
void ClearTables(TableOwner* owner);

int BSResource_TGetStream_2(TableOwner* owner, void* arg)
{
    TableOwner* table;
    void** entry = BSResource_SDirectory2_GetReader(&table);
    int found = !BSResource_SDirectory2_Retrieve_2(*entry, owner, arg);
    ClearTables(table);
    return found;
}
}   // namespace f4m_141b7ee30

// @f4 0x141b7f020
// BSResource::`anonymous namespace'::LocationTree::Traverse<BSResource::`anonymous namespace'::TCreateStreamFunctor<BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount> > >   bsresource.cpp:589
namespace f4m_141b7f030 {
// The arguments passed on to each handler.
struct FUN_141b7f030_Args
{
    void* a;     // 0x00
    void* b;     // 0x08
    void* c;     // 0x10
    bool  flag;  // 0x18
};

// A handler (Handle is virtual 0x20; 0 means handled).
class FUN_141b7f030_Handler
{
public:
    virtual void    Unk00();
    virtual void    Unk01();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual int32_t Handle(void* target, void* a, void* b, bool flag, void* c); // 0x20
};

// Reasoned: tries the primary handler, then the fallback; 2 means there was no target.
struct FUN_141b7f030_Dispatcher
{
    int32_t BSResource_LocationTree_Traverse(void* target, const FUN_141b7f030_Args& args);

    uint8_t                unk00[0x10];
    FUN_141b7f030_Handler* primary;  // 0x10
    FUN_141b7f030_Handler* fallback; // 0x18
};

int32_t FUN_141b7f030_Dispatcher::BSResource_LocationTree_Traverse(void* target, const FUN_141b7f030_Args& args)
{
    int32_t result = 0;
    if (primary)
    {
        void* c = args.c;
        bool  flag = args.flag;
        void* b = args.b;
        void* a = args.a;
        if (target)
        {
            result = primary->Handle(target, a, b, flag, c);
            if (result == 0)
                return 0;
        }
        else
            result = 2;
    }
    if (fallback)
    {
        void* c = args.c;
        bool  flag = args.flag;
        void* b = args.b;
        void* a = args.a;
        if (target)
            return fallback->Handle(target, a, b, flag, c);
        return 2;
    }
    return result;
}
}   // namespace f4m_141b7f030

// @f4 0x141b7f290
// BSResource::`anonymous namespace'::LocationTree::Traverse<BSResource::`anonymous namespace'::TCreateStreamFunctor<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> > >   bsresource.cpp:589
namespace f4m_141b7f2a0 {
struct Target_141b7f2a0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual int Handle(void* item, uint64_t a, uint64_t b, uint8_t flag, uint64_t c);
};

struct Request_141b7f2a0
{
    uint64_t first;     // 0x00
    uint64_t second;    // 0x08
    uint64_t third;     // 0x10
    uint8_t flag;       // 0x18
};

class Router_141b7f2a0
{
public:
    int BSResource_LocationTree_Traverse_2(void* item, Request_141b7f2a0* request);

    char pad00[0x10];
    Target_141b7f2a0* primary;      // 0x10
    Target_141b7f2a0* secondary;    // 0x18
};

int Router_141b7f2a0::BSResource_LocationTree_Traverse_2(void* item, Request_141b7f2a0* request)
{
    int result = 0;
    if (primary)
    {
        uint64_t c = request->third;
        uint8_t flag = request->flag;
        uint64_t b = request->second;
        uint64_t a = request->first;
        if (item)
        {
            result = primary->Handle(item, a, b, flag, c);
            if (!result)
                return result;
        }
        else
            result = 2;
    }
    if (secondary)
    {
        uint64_t c = request->third;
        uint8_t flag = request->flag;
        uint64_t b = request->second;
        uint64_t a = request->first;
        if (item)
            return secondary->Handle(item, a, b, flag, c);
        result = 2;
    }
    return result;
}
}   // namespace f4m_141b7f2a0

// @f4 0x141b7f350
// BSResource::`anonymous namespace'::GlobalLocations::Traverse<BSResource::`anonymous namespace'::DeleteFunctor>   bsresource.cpp:237
namespace f4m_141b7f360 {
// Acquires the spin lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    if (lock != NULL) {
        uint32_t oldCount = lock->lockCount;
        uint32_t newCount = oldCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// The lock scope, released at the end of the function.  src: reasoned name
struct Guard
{
    BSSpinLock* lock;   // 0x00
};

// The handler the list nodes point at; Invoke is slot 0x40.  src: reasoned name
struct ListHandler
{
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void unused20();
    virtual void unused28();
    virtual void unused30();
    virtual void unused38();
    virtual int32_t Invoke(void* arg);  // 0x40
};

// One node of the handler list.  src: reasoned name
struct ListNode
{
    ListNode* next;       // 0x00
    ListHandler* handler; // 0x08
};

// The object that owns the lock and the list head.  src: reasoned name
struct ListOwner
{
    uint8_t pad000[0x14];  // 0x000
    BSSpinLock lock;       // 0x014
    uint8_t pad01c[0x04];  // 0x01c
    ListNode* head;        // 0x020
};

// Runs every handler in the list under the lock until one reports failure.
// src: reasoned name
int32_t BSResource_GlobalLocations_Traverse(ListOwner* self, void* arg)
{
    Guard guard;
    guard.lock = &self->lock;
    BSSpinLock_Lock(guard.lock, 0);

    int32_t result = 1;
    for (ListNode* node = self->head; node != NULL && result != 0; node = node->next)
        result = node->handler->Invoke(arg);

    if (guard.lock != NULL)
        Unlock(guard.lock);
    return result;
}
}   // namespace f4m_141b7f360

// @f4 0x141b7f3f0
// BSResource::`anonymous namespace'::GlobalPaths::Traverse<BSResource::`anonymous namespace'::DeleteFunctor>   bsresource.cpp:816
namespace f4m_141b7f400 {
namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1
    };

    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode vf1();
        virtual ErrorCode vf2();
        virtual ErrorCode vf3();
        virtual ErrorCode vf4();
        virtual ErrorCode vf5();
        virtual ErrorCode vf6();
        virtual ErrorCode vf7();
        virtual ErrorCode DoDelete(const char* apPath);
    };

    struct DeleteFunctor
    {
        ErrorCode operator()(Location* apLocation, const char* apPath)
        {
            return apLocation->DoDelete(apPath);
        }
    };

    class GlobalPaths
    {
    public:
        void* vtable;
        int64_t unk08;
        int64_t unk10;
        void* namesData;
        uint32_t namesCapacity;
        uint32_t namesPad24;
        uint32_t namesSize;
        uint32_t namesPad2C;
        Location* pRootLocation;

        BSFixedString* getNamesData() const { return static_cast<BSFixedString*>(namesData); }

        ErrorCode BSResource_GlobalPaths_Traverse_2(const char* apPath, DeleteFunctor& arFunctor);
    };

    ErrorCode GlobalPaths::BSResource_GlobalPaths_Traverse_2(const char* apPath, DeleteFunctor& arFunctor)
    {
        ErrorCode result = kNotExist;
        char cbuffer[260];
        for (uint32_t i = 0; i < namesSize && result != kNone; ++i)
        {
            strcpy_s(cbuffer, (getNamesData() + i)->QString());
            strcat_s(cbuffer, apPath);
            result = arFunctor(pRootLocation, cbuffer);
        }

        if (result != kNone)
        {
            result = arFunctor(pRootLocation, apPath);
        }

        return result;
    }
}
}   // namespace f4m_141b7f400

// @f4 0x141b7f490
// BSResource::`anonymous namespace'::LocationTree::Traverse<BSResource::`anonymous namespace'::DeleteFunctor>   bsresource.cpp:589
namespace f4m_141b7f4a0 {
class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual int unknown040(void* target);
};

struct Object
{
    uint8_t unknown000[0x10];
    Interface* first;
    Interface* second;
};

int BSResource_LocationTree_Traverse_3(Object* object, void* target)
{
    Interface* first = object->first;
    int result = 0;
    if (!first || (result = first->unknown040(target)) != 0)
    {
        Interface* second = object->second;
        if (second)
            result = second->unknown040(target);
    }
    return result;
}
}   // namespace f4m_141b7f4a0

// @f4 0x141b7f580
// BSResource::`anonymous namespace'::GlobalPaths::Traverse<BSResource::`anonymous namespace'::GetInfoFunctor>   bsresource.cpp:816
namespace f4m_141b7f590 {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char*, size_t, const char*);

struct CallbackObject_141b7f590 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual int unk38(const char* path, void* arg3, void* arg4);
};

struct Source_141b7f590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSFixedString* elements;
    uint64_t unk20;
    uint32_t count;
    uint32_t unk2c;
    CallbackObject_141b7f590* callback;
};

struct ExtraArgs_141b7f590 {
    void* arg3;
    void* arg4;
};

extern "C" const char* BSFixedString_QString(BSFixedString* element);

void BSResource_GlobalPaths_Traverse_3(Source_141b7f590* source, const char* suffix, ExtraArgs_141b7f590* extra)
{
    int result = 1;
    for (uint32_t index = 0; index < source->count; ++index) {
        if (!result)
            return;
        char path[0x104];
        BSFixedString* arr = source->elements;
        strcpy_s(path, 0x104, BSFixedString_QString(&arr[index]));
        strcat_s(path, 0x104, suffix);
        result = source->callback->unk38(path, extra->arg3, extra->arg4);
    }
    if (result)
        source->callback->unk38(suffix, extra->arg3, extra->arg4);
}
}   // namespace f4m_141b7f590

// @f4 0x141b7f640
// BSResource::`anonymous namespace'::LocationTree::Traverse<BSResource::`anonymous namespace'::GetInfoFunctor>   bsresource.cpp:589
namespace f4m_141b7f650 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual __int64 Unk_07(__int64, __int64, __int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual __int64 Unk_07(__int64, __int64, __int64);
};

__int64 BSResource_LocationTree_Traverse_4(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 ptr;
    __int64 result;
    __int64 ptr2;
    __int64 value2;
    ptr = *(__int64*)((char*)obj + 0x10);
    result = 0;
    if (ptr != 0) {
        result = ((VObject*)ptr)->Unk_07(value, *(__int64*)obj2, *(__int64*)((char*)obj2 + 8));
        if ((unsigned int)result == 0) goto done;
    }
    ptr2 = *(__int64*)((char*)obj + 0x18);
    if (ptr2 != 0) {
        value2 = *(__int64*)((char*)obj2 + 8);
        result = ((VObject2*)ptr2)->Unk_07(value, *(__int64*)obj2, value2);
    }
    done:
    return result;
}
}   // namespace f4m_141b7f650

// @f4 0x141b7f6a0
// BSResource::`anonymous namespace'::GlobalLocations::Traverse<BSResource::`anonymous namespace'::GetInfoLocationFunctor>   bsresource.cpp:237
namespace f4m_141b7f6b0 {
struct VisitRequest;

struct SpinLockState
{
    uint32_t owningThread;
    uint32_t lockCount;
};

struct VisitArguments
{
    void* value;
    void* context;
};

struct RegisteredVisitor
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual uint32_t Visit(const VisitRequest* request, void* value, void* context);
};

struct VisitorNode
{
    VisitorNode* next;
    RegisteredVisitor* visitor;
};

struct VisitorRegistry
{
    void* dispatch;
    void* allocator;
    uint32_t flags;
    SpinLockState lock;
    VisitorNode* head;

    uint32_t BSResource_GlobalLocations_Traverse_2(const VisitRequest* request, const VisitArguments& arguments);
};

void BSSpinLock_Lock(SpinLockState* lock, int32_t spinCount);

inline void ReleaseLock(SpinLockState* lock)
{
    if (lock)
    {
        uint32_t count = lock->lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(reinterpret_cast<long*>(&lock->lockCount), remaining, count);
        }
        else
        {
            _InterlockedDecrement(reinterpret_cast<long*>(&lock->lockCount));
        }
    }
}

struct VisitorLockScope
{
    SpinLockState* lock;

    void Enter(SpinLockState* source)
    {
        lock = source;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        ReleaseLock(lock);
    }
};

uint32_t VisitorRegistry::BSResource_GlobalLocations_Traverse_2(const VisitRequest* request, const VisitArguments& arguments)
{
    VisitorLockScope scope;
    scope.Enter(&lock);
    VisitorNode* node = head;
    uint32_t result = 1;
    for (; node; node = node->next)
    {
        if (!result)
            break;
        result = node->visitor->Visit(request, arguments.value, arguments.context);
    }
    scope.Leave();
    return result;
}
}   // namespace f4m_141b7f6b0

// @f4 0x141b7f740
// BSResource::`anonymous namespace'::GlobalPaths::Traverse<BSResource::`anonymous namespace'::GetInfoLocationFunctor>   bsresource.cpp:816
namespace f4m_141b7f750 {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);

struct Str_141b7f750
{
	const char* value;
};

struct Handler_141b7f750
{
	virtual void v00();
	virtual void v08();
	virtual void v10();
	virtual void v18();
	virtual void v20();
	virtual void v28();
	virtual int Handle(const char* path, int64_t a, int64_t b);
};

struct Args_141b7f750
{
	int64_t a;
	int64_t b;
};

struct Roots_141b7f750
{
	char pad00[0x18];
	Str_141b7f750* roots;		// 0x18
	char pad20[8];
	uint32_t count;				// 0x28
	char pad2c[4];
	Handler_141b7f750* handler;	// 0x30
};

const char* BSFixedString_QString(Str_141b7f750* s);

int BSResource_GlobalPaths_Traverse_4(Roots_141b7f750* self, const char* name, Args_141b7f750* args)
{
	int result = 1;
	uint32_t i = 0;
	while (i < self->count && result) {
		char path[0x104];
		Str_141b7f750* root = self->roots;
		strcpy_s(path, sizeof(path), BSFixedString_QString(&root[i]));
		strcat_s(path, sizeof(path), name);
		result = self->handler->Handle(path, args->a, args->b);
		++i;
	}
	if (result)
		result = self->handler->Handle(name, args->a, args->b);
	return result;
}
}   // namespace f4m_141b7f750

// @f4 0x141b7f800
// BSResource::`anonymous namespace'::LocationTree::Traverse<BSResource::`anonymous namespace'::GetInfoLocationFunctor>   bsresource.cpp:589
namespace f4m_141b7f810 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual __int64 Unk_06(__int64, __int64, __int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual __int64 Unk_06(__int64, __int64, __int64);
};

__int64 BSResource_LocationTree_Traverse_5(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 ptr;
    __int64 result;
    __int64 ptr2;
    __int64 value2;
    ptr = *(__int64*)((char*)obj + 0x10);
    result = 0;
    if (ptr != 0) {
        result = ((VObject*)ptr)->Unk_06(value, *(__int64*)obj2, *(__int64*)((char*)obj2 + 8));
        if ((unsigned int)result == 0) goto done;
    }
    ptr2 = *(__int64*)((char*)obj + 0x18);
    if (ptr2 != 0) {
        value2 = *(__int64*)((char*)obj2 + 8);
        result = ((VObject2*)ptr2)->Unk_06(value, *(__int64*)obj2, value2);
    }
    done:
    return result;
}
}   // namespace f4m_141b7f810

// @f4 0x141b7f900
// BSResource::`anonymous namespace'::GlobalPaths::Traverse<BSResource::`anonymous namespace'::TraversePrefixFunctor>   bsresource.cpp:816
namespace f4m_141b7f910 {
const char* BSFixedString_QString(void* p);

class Sink_141b7f910
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Handle(const char* path, void* arg);
};

struct Searcher_141b7f910
{
    char pad0[0x18];
    void* prefixes;            // 0x18
    uint32_t capacity;          // 0x20
    uint32_t pad24;
    uint32_t count;             // 0x28
    uint32_t pad2c;
    Sink_141b7f910* sink;       // 0x30

    void BSResource_GlobalPaths_Traverse_5(const char* path, void** arg);
};

void Searcher_141b7f910::BSResource_GlobalPaths_Traverse_5(const char* path, void** arg)
{
    char buffer[0x104];
    int result = 1;
    for (uint32_t i = 0; i < count && result; ++i) {
        uint64_t* base = (uint64_t*)prefixes;
        strcpy_s(buffer, 0x104, BSFixedString_QString(&base[i]));
        strcat_s(buffer, 0x104, path);
        result = sink->Handle(buffer, *arg);
    }
    if (result)
        sink->Handle(path, *arg);
}
}   // namespace f4m_141b7f910

// @f4 0x141b7f9b0
// BSResource::`anonymous namespace'::LocationTree::Traverse<BSResource::`anonymous namespace'::TraversePrefixFunctor>   bsresource.cpp:589
namespace f4m_141b7f9c0 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);

uint64_t BSResource_LocationTree_Traverse_6(int64_t argument1,uint64_t argument2,uint64_t *argument3)



{

  int64_t *value1;

  uint64_t value2;

  

  value1 = *(int64_t **)(argument1 + 0x10);

  value2 = 0;

  if ((value1 != (int64_t *)0x0) &&

     (value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*argument3)), (int)value2 == 0)) {

    return value2;

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*argument3));

  }

  return value2;

}
}   // namespace f4m_141b7f9c0

// @f4 0x141b80aa0
// BSResource::`anonymous namespace'::GlobalLocations::~GlobalLocations   bsresource.cpp:260
namespace f4m_141b80ab0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142e13858;
extern "C" void* DAT_142c5bb68;
extern "C" void* DAT_142c5bb78;
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" uint64_t DAT_145c07eb8;

struct Cls_141b80ab0 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[0x17];
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" void BSResource_GlobalLocations_dtor(Cls_141b80ab0* self)
{
    void* node = self->unk20;
    self->vtable = &DAT_142e13858;
    while (node != nullptr) {
        void* cur = node;
        node = *reinterpret_cast<void**>(node);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
    }
    node = self->unk28;
    while (node != nullptr) {
        void* cur = node;
        node = *reinterpret_cast<void**>(node);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
    }
    node = self->unk30;
    while (node != nullptr) {
        void* cur = node;
        node = *reinterpret_cast<void**>(node);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
    }
    DAT_145c07eb8 = 0;
    self->vtable = &DAT_142c5bb68;
    if (self->unk08 != 0) {
        reinterpret_cast<void(*)(void*)>(DAT_142c5bb78)(self);
    }
}
}   // namespace f4m_141b80ab0

// @f4 0x141b81050
// BSResource::`anonymous namespace'::ExtensionToDB::`scalar deleting destructor'
namespace f4m_141b81060 {
// src: PC_PDB_2019 0x141b81060
// BSResource::`anonymous namespace'::ExtensionToDB::`scalar deleting destructor'

extern "C" {
    void BSTScatterTableBase_dtor(void* table);
    void MemoryManager_Deallocate(char* mgr, void* pData, bool align);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern void* DAT_145c07ed0;   // BSResource::pinstanceS
}

typedef struct {
    unsigned char pad0[0x18];
    void* table;   // +0x18 (scatter-table subobject)
} ExtensionToDB;

void* BSResource_scalar_deleting_destructor(ExtensionToDB* this_, unsigned int flags)
{
    BSTScatterTableBase_dtor(&this_->table);
    DAT_145c07ed0 = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, this_, false);
    }
    return this_;
}
}   // namespace f4m_141b81060

// @f4 0x141b81450
// BSResource::`anonymous namespace'::GlobalPaths::AddPath   bsresource.cpp:776
namespace f4m_141b81460 {
void BSFixedString_ctor(uint64_t);
void BSResource_GlobalPaths_MakeName(uint64_t, uint64_t, uint64_t);
uint64_t IsInSortedArray_f(uint64_t, uint64_t);
void SortedInsert_f(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BSResource_GlobalPaths_AddPath(int64_t argument1,uint64_t argument2)

{
  char value1;
  uint8_t auStackX_8 [8];
  
  BSFixedString_ctor((uint64_t)(auStackX_8));
  BSResource_GlobalPaths_MakeName((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(argument2));
  value1 = (char)(IsInSortedArray_f((uint64_t)(argument1 + 0x18),(uint64_t)(auStackX_8)));
  if (value1 == '\0') {
    SortedInsert_f((uint64_t)(argument1 + 0x18),(uint64_t)(auStackX_8));
  }
  BSFixedString_dtor((uint64_t)(auStackX_8));
  return;
}
}   // namespace f4m_141b81460

// @f4 0x141b81530
// BSResource::`anonymous namespace'::GlobalLocations::ClearList   bsresource.cpp:217
namespace f4m_141b81540 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_141b81540 {
    Node_141b81540* next;
};

extern "C" void BSResource_GlobalLocations_ClearList(void* self, Node_141b81540** head)
{
    Node_141b81540* node = *head;
    if (node != nullptr) {
        do {
            Node_141b81540* cur = node;
            node = node->next;
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
        } while (node != nullptr);
    }
}
}   // namespace f4m_141b81540

// @f4 0x141b816f0
// BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::ExtensionToDB>::Destroy   bstsingleton.h:225
namespace f4m_141b81700 {
extern "C" {
    void BSTScatterTableBase_dtor(void* param_rcx);
}

extern "C" uint64_t DAT_145c07ed0;

void BSTSingletonSDMOpStaticBuffer_Destroy(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x18);
    BSTScatterTableBase_dtor(param_rcx_adj);
    DAT_145c07ed0 = 0;
}
}   // namespace f4m_141b81700

// @f4 0x141b81750
// BSResource::`anonymous namespace'::DevNull::NullStream::DoClone   bsresource.cpp:963
namespace f4m_141b81760 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e134d8[];
extern void* DAT_142e139a8[];
void MemoryManager_UpdateInitState(void*, void*);
void BSTSmartPointer_op_assign(unsigned __int64, Result1*);

void DevNull_NullStream_DoClone(Object* apThis, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = DAT_142e134d8;
	r1->u8 = apThis->u8;
	r1->uc = apThis->uc & 1;
	r1->pVtable = DAT_142e139a8;
	}
	BSTSmartPointer_op_assign(auiArg1, r1);
}
}   // namespace f4m_141b81760

// @f4 0x141b81870
// BSResource::`anonymous namespace'::DevNull::DoCreateStream   bsresource.cpp:994
namespace f4m_141b81880 {
// A reference-counted pointer slot.  src: reasoned name
struct SmartPtr {
    void* ptr;  // +0x00
};

// The null resource of the BSResource stream layer.  src: RTTI (BSResource::`anonymous namespace'::DevNull)
struct DevNull {
    char pad00[0x18];
    SmartPtr stream18;  // +0x18
    SmartPtr stream20;  // +0x20
};

void* BSTSmartPointer_op_assign_2(void* dst, const void* src);

// Copies the selected stream pointer into the destination slot and reports the object.  src: reasoned name
int BSResource_DevNull_DoCreateStream(DevNull* self, void* unused, SmartPtr* dst, DevNull** out, bool upper)
{
    SmartPtr* src = upper ? &self->stream20 : &self->stream18;
    BSTSmartPointer_op_assign_2(dst, src);
    *out = self;
    return 0;
}
}   // namespace f4m_141b81880

// @f4 0x141b819e0
// BSResource::`anonymous namespace'::GlobalPaths::DoDelete   bsresource.cpp:922
namespace f4m_141b819f0 {
extern char* BSFixedString_QString(void* slot);

struct FileSystem {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int Method(char* path);
};

void BSResource_GlobalPaths_DoDelete(void* self, char* suffix) {
    char buffer[260];
    int ok = 1;
    uint32_t i = 0;
    while (i < *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x28) && ok) {
        void** entries = *reinterpret_cast<void***>(static_cast<char*>(self) + 0x18);
        char* path = BSFixedString_QString(entries + i);
        strcpy_s(buffer, 260, path);
        strcat_s(buffer, 260, suffix);
        ok = reinterpret_cast<FileSystem*>(*reinterpret_cast<void**>(static_cast<char*>(self) + 0x30))->Method(buffer);
        ++i;
    }
    if (ok) {
        reinterpret_cast<FileSystem*>(*reinterpret_cast<void**>(static_cast<char*>(self) + 0x30))->Method(suffix);
    }
}
}   // namespace f4m_141b819f0

// @f4 0x141b81a80
// BSResource::`anonymous namespace'::LocationTree::DoDelete   bsresource.cpp:651
namespace f4m_141b81a90 {
class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual int unknown040(void* target);
};

struct Object
{
    uint8_t unknown000[0x10];
    Interface* first;
    Interface* second;
};

int BSResource_LocationTree_DoDelete(Object* object, void* target)
{
    Interface* first = object->first;
    int result = 0;
    if (!first || (result = first->unknown040(target)) != 0)
    {
        Interface* second = object->second;
        if (second)
            result = second->unknown040(target);
    }
    return result;
}
}   // namespace f4m_141b81a90

// @f4 0x141b81c30
// BSResource::`anonymous namespace'::GlobalPaths::DoGetInfo   bsresource.cpp:914
namespace f4m_141b81c40 {
// src: reasoned; a two-word value passed by value
struct Pair_141b81c40 {
    void* first;
    void* second;
    Pair_141b81c40(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_GlobalPaths_Traverse_4(void* object, void* key, const Pair_141b81c40& pair);

// src: reasoned; BSResource_GlobalPaths_Traverse_4 with the last two values packed into a pair. Name unknown.
void* BSResource_GlobalPaths_DoGetInfo(void* object, void* key, void* first, void* second)
{
    return BSResource_GlobalPaths_Traverse_4(object, key, Pair_141b81c40(first, second));
}
}   // namespace f4m_141b81c40

// @f4 0x141b81c50
// BSResource::`anonymous namespace'::GlobalPaths::DoGetInfo   bsresource.cpp:900
namespace f4m_141b81c60 {
// src: reasoned; a two-word value passed by value
struct Pair_141b81c60 {
    void* first;
    void* second;
    Pair_141b81c60(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_GlobalPaths_Traverse_3(void* object, void* key, const Pair_141b81c60& pair);

// src: reasoned; BSResource_GlobalPaths_Traverse_3 with the last two values packed into a pair. Name unknown.
void* BSResource_GlobalPaths_DoGetInfo_2(void* object, void* key, void* first, void* second)
{
    return BSResource_GlobalPaths_Traverse_3(object, key, Pair_141b81c60(first, second));
}
}   // namespace f4m_141b81c60

// @f4 0x141b81c70
// BSResource::`anonymous namespace'::LocationTree::DoGetInfo   bsresource.cpp:681
namespace f4m_141b81c80 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSResource_LocationTree_DoGetInfo(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)



{

  int64_t *value1;

  uint64_t value2;

  

  value2 = 0;

  if ((*(int64_t **)(argument1 + 0x10) != (int64_t *)0x0) &&

     (value2 = (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x30)))(), (int)value2 == 0)) {

    return value2;

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));

  }

  return value2;

}
}   // namespace f4m_141b81c80

// @f4 0x141b81ce0
// BSResource::`anonymous namespace'::LocationTree::DoGetInfo   bsresource.cpp:667
namespace f4m_141b81cf0 {
namespace BSResource {

enum ErrorCode
{
    kErrorSuccess = 0,
};

struct Info;
struct LocationTraverser;
struct Location;

struct LocationVTable
{
    void* reserved[7];
    ErrorCode (*DoGetInfo_2)(Location* aThis, const char* apPath, Info* arResult, LocationTraverser* apTraverser);
};

struct Location
{
    LocationVTable* vtable; // src: PDB 1.10.155
};

struct LocationTree : Location
{
    void* basePadding;
    Location* pLhs; // src: PDB 1.10.155
    Location* pRhs; // src: PDB 1.10.155
};

} // namespace BSResource

// BSResource::`anonymous namespace'::LocationTree::DoGetInfo_2  // src: PDB 1.10.155
BSResource::ErrorCode BSResource_LocationTree_DoGetInfo_2(BSResource::LocationTree* pThis, const char* apPath, BSResource::Info* arResult, BSResource::LocationTraverser* apTraverser)
{
    BSResource::Location* pLhs = pThis->pLhs;
    BSResource::ErrorCode result = BSResource::kErrorSuccess;
    if (!pLhs || (result = pLhs->vtable->DoGetInfo_2(pLhs, apPath, arResult, apTraverser)) != 0)
    {
        BSResource::Location* pRhs = pThis->pRhs;
        if (pRhs)
            return pRhs->vtable->DoGetInfo_2(pRhs, apPath, arResult, apTraverser);
    }
    return result;
}
}   // namespace f4m_141b81cf0

// @f4 0x141b81f20
// BSResource::`anonymous namespace'::GlobalPaths::DoTraversePrefix   bsresource.cpp:933
namespace f4m_141b81f30 {
void* BSResource_GlobalPaths_Traverse_5(void* object, void* key, void** value);

// src: reasoned; BSResource_GlobalPaths_Traverse_5 with the address of the third argument. Name unknown.
void* BSResource_GlobalPaths_DoTraversePrefix(void* object, void* key, void* value)
{
    void* local = value;
    return BSResource_GlobalPaths_Traverse_5(object, key, &local);
}
}   // namespace f4m_141b81f30

// @f4 0x141b81f40
// BSResource::`anonymous namespace'::LocationTree::DoTraversePrefix   bsresource.cpp:692
namespace f4m_141b81f50 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);

uint64_t BSResource_LocationTree_DoTraversePrefix(int64_t argument1,uint64_t argument2,uint64_t argument3)



{

  int64_t *value1;

  uint64_t value2;

  

  value2 = 0;

  if ((*(int64_t **)(argument1 + 0x10) != (int64_t *)0x0) &&

     (value2 = (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x28)))(), (int)value2 == 0)) {

    return value2;

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3));

  }

  return value2;

}
}   // namespace f4m_141b81f50

// @f4 0x141b82200
// BSResource::`anonymous namespace'::ExtensionToDB::GetDB   bsresource.cpp:1042
namespace f4m_141b82210 {
// The lock's acquire and release entry points.  src: traced callees
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// One hash bucket: a key, the stored value and the chain link.  src: reasoned name
struct HashNode {
    int32_t key;      // +0x00
    uint32_t pad04;   // +0x04
    void* value;      // +0x08
    HashNode* next;   // +0x10
};

// The hashed table and the lock that guards it.  src: reasoned name
struct HashTable {
    uint32_t field00;      // +0x00
    BSSpinLock lock;       // +0x04
    char pad00c[0x10];
    uint32_t bucketCount;  // +0x1c
    char pad020[8];
    HashNode* chainEnd;    // +0x28
    char pad030[0xc00];
    HashNode* buckets;     // +0xc30
};

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    // Acquires the lock through the reference; the member keeps it for release.
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// Looks a key up under the table's lock and reports the stored value.
// src: reasoned name
bool BSResource_ExtensionToDB_GetDB(HashTable* self, int32_t key, void** out)
{
    LockGuard guard(self->lock);

    HashNode* found = NULL;
    HashNode* buckets = self->buckets;
    if (buckets != NULL) {
        HashNode* node = &buckets[key & (self->bucketCount - 1)];
        if (node != NULL) {
            if (node->next != NULL) {
                do {
                    if (node->key == key) {
                        found = node;
                        break;
                    }
                    node = node->next;
                } while (node != NULL && node != self->chainEnd);
            }
        }
    }

    bool ok = found != NULL;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_141b82210

// @f4 0x141b828c0
// BSTSingletonSDM<BSResource::`anonymous namespace'::ExtensionToDB,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b828d0 {
extern void* DAT_145c07ed0;

void BSTScatterTableBase_dtor(void* object);

void BSTSingletonSDM_KillSDM_2()
{
    void* object = DAT_145c07ed0;
    if (object != 0)
    {
        BSTScatterTableBase_dtor((char*)object + 0x18);
        DAT_145c07ed0 = 0;
    }
}
}   // namespace f4m_141b828d0

// @f4 0x141b829b0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::ExtensionToDB,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::ExtensionToDB> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b829c0 {
extern void* DAT_145c07ed0;

void BSTScatterTableBase_dtor(void* object);

void BSTSingletonSDMBase_KillSDM()
{
    void* object = DAT_145c07ed0;
    if (object != 0)
    {
        BSTScatterTableBase_dtor((char*)object + 0x18);
        DAT_145c07ed0 = 0;
    }
}
}   // namespace f4m_141b829c0

// @f4 0x141b82a40
// BSResource::`anonymous namespace'::GlobalPaths::MakeName   bsresource.cpp:729
namespace f4m_141b82a50 {
// src: PC_PDB_2019 0x141b82a50
// BSResource::`anonymous namespace'::GlobalPaths::MakeName (BSResource/BSResource.cpp): copies a path with its separators
// normalised and makes sure it ends in a separator.

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pData;   // 00 BSStringPool::Entry*
};

namespace BSResource
{
    unsigned int QPathSeparator();

    namespace
    {
        // src: PC_PDB_2019
        class GlobalPaths
        {
        public:
            void MakeName(BSFixedString& aResult, const char* apPath);
        };

        void GlobalPaths::MakeName(BSFixedString& aResult, const char* apPath)
        {
            char buffer[260];
            const char* pSrc = apPath;
            char* pDest = buffer;
            unsigned int uiLeft = 258;
            for (int c = *pSrc; c && uiLeft--; c = *++pSrc)
            {
                if (c == '/' || c == '\\')
                    *pDest = char(QPathSeparator());
                else
                    *pDest = char(c);
                ++pDest;
            }
            if (pSrc > apPath)
            {
                if (pDest[-1] == '/' || pDest[-1] == '\\')
                {
                    pDest[-1] = char(QPathSeparator());
                }
                else
                {
                    *pDest++ = char(QPathSeparator());
                    *pDest = 0;
                }
            }
            aResult = buffer;
        }
    }
}
}   // namespace f4m_141b82a50

// @f4 0x141b82ea0
// BSResource::`anonymous namespace'::RegisterFoundStreamTraverser::ProcessName   bsresource.cpp:171
namespace f4m_141b82eb0 {
extern "C" void* BSResource_SDirectory2_GetWriter(void* self);
extern "C" void BSResource_SDirectory2_Register(void* self, void* a, void* b, void* c);
extern "C" void SDirectory2_HandlePolicy_ReleaseWriter(void* self);

extern "C" void BSResource_RegisterFoundStreamTraverser_ProcessName(void* self, void* a, void* b)
{
    void* local;
    void* result = BSResource_SDirectory2_GetWriter(&local);
    BSResource_SDirectory2_Register(result, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8), a, b);
    SDirectory2_HandlePolicy_ReleaseWriter(local);
}
}   // namespace f4m_141b82eb0

// @f4 0x141b83080
// BSResource::`anonymous namespace'::ExtensionToDB::Register   bsresource.cpp:1033
namespace f4m_141b83090 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_141b83090
{
    explicit BSAutoWriteLock_141b83090(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_141b83090() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Table_141b83090
{
    char data[0x20];
};

bool BSTScatterTableBase_SetAtImpl(Table_141b83090* table, int* key, void** value, void** extra) throw();

struct Owner_141b83090
{
    char pad00[4];
    BSReadWriteLock lock;           // 4
    char pad0c[0x18 - 0xc];
    Table_141b83090 table;          // 0x18

    bool BSResource_ExtensionToDB_Register(int key, void* value);
};

bool Owner_141b83090::BSResource_ExtensionToDB_Register(int key, void* value)
{
    BSAutoWriteLock_141b83090 guard(&lock);
    void* extra;
    bool result = BSTScatterTableBase_SetAtImpl(&table, &key, &value, &extra);
    return result;
}
}   // namespace f4m_141b83090

// @f4 0x141b83520
// BSResource::`anonymous namespace'::GlobalPaths::RemovePath   bsresource.cpp:787
namespace f4m_141b83530 {
struct FixedString
{
    const char* text;
};

struct NameList;
struct Registry;
struct RegistryEntry;

void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);
void BSResource_GlobalPaths_MakeName(Registry* registry, FixedString* name, RegistryEntry* entry);
uint32_t SortedFind_f(NameList* names, const FixedString* name);
void BSTArray_Remove(NameList* names, uint32_t index, uint32_t count);

struct Registry
{
    NameList* Names()
    {
        const size_t namesOffset = 0x18;
        return reinterpret_cast<NameList*>(reinterpret_cast<char*>(this) + namesOffset);
    }

    void BSResource_GlobalPaths_RemovePath(RegistryEntry* entry);
};

void Registry::BSResource_GlobalPaths_RemovePath(RegistryEntry* entry)
{
    FixedString name;
    BSFixedString_ctor(&name);
    BSResource_GlobalPaths_MakeName(this, &name, entry);
    const uint32_t index = SortedFind_f(Names(), &name);
    if (index != static_cast<uint32_t>(-1))
        BSTArray_Remove(Names(), index, 1);
    BSFixedString_dtor(&name);
}
}   // namespace f4m_141b83530

// @f4 0x141b83760
// BSResource::`anonymous namespace'::ExtensionToDB::Unregister   bsresource.cpp:1054
namespace f4m_141b83770 {
struct BSReadWriteLock
{
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    int32_t lockCount;
};

struct BSWriteLockScope
{
    void Enter(BSReadWriteLock* writeLock) { lock = writeLock; writeLock->LockForWrite(); }
    void Leave() { if (lock) lock->UnlockWrite(); }

    BSReadWriteLock* lock;
};

namespace BSResource
{
    struct IEntryDB;

    struct ExtensionEntry
    {
        uint32_t extension;
        IEntryDB* database;
        ExtensionEntry* next;
    };

    struct ExtensionToDB
    {
        bool BSResource_ExtensionToDB_Unregister(unsigned int auiExt, IEntryDB*& arpDB);

        uint32_t flags;
        BSReadWriteLock lock;
        uint32_t pad0C;
        uint64_t pad10;
        uint32_t pad18;
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t freeOffset;
        ExtensionEntry* sentinel;
        uint8_t buckets[0xc30 - 0x30];
        ExtensionEntry* entries;
    };

    bool ExtensionToDB::BSResource_ExtensionToDB_Unregister(unsigned int auiExt, IEntryDB*& arpDB)
    {
        BSWriteLockScope writeScope;
        writeScope.Enter(&lock);
        bool removed = false;
        if (entries)
        {
            ExtensionEntry* entry = &entries[auiExt & (capacity - 1)];
            if (entry->next)
            {
                ExtensionEntry* previous = 0;
                do
                {
                    if (entry->extension == auiExt)
                    {
                        arpDB = entry->database;
                        removed = true;
                        ExtensionEntry* next = entry->next;
                        if (next == sentinel)
                        {
                            if (previous)
                                previous->next = sentinel;
                            entry->next = 0;
                        }
                        else
                        {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ExtensionEntry), next, sizeof(ExtensionEntry));
                            next->next = 0;
                        }
                        ++freeCount;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                }
                while (entry != sentinel);
            }
        }
        writeScope.Leave();
        return removed;
    }
}
}   // namespace f4m_141b83770

// @f4 0x142bfdf20
// `BSResource::GetLocationRoot'::`2'::`dynamic atexit destructor for 'globalWithDevNull''
namespace f4m_142bfdf30 {
namespace BSResource {

// A place that resource files are read from.
class Location
{
public:
    virtual ~Location()
    {
        if (mounted)
            Unmount();
    }
    virtual unsigned int DoMount();
    virtual void DoUnmount();
    // nine more slots follow

    void Unmount() { DoUnmount(); }

    bool mounted;               // 0x8
};

namespace {
// The root location: hands requests on to the registered locations.
class LocationTree : public Location
{
public:
    virtual ~LocationTree() {}

    Location* pFirst;           // 0x10
    Location* pLast;            // 0x18
};
}

}
extern BSResource::LocationTree globalWithDevNull_f;

// Exit-time destructor of the root location in BSResource::GetLocationRoot.
void GetLocationRoot_2_destroy_globalWithDevNull_2()
{
    globalWithDevNull_f.LocationTree::~LocationTree();
}
}   // namespace f4m_142bfdf30
