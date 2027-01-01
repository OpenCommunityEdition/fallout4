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

// @f4 0x141b7ce40
// BSResource::SkipPrefix   bsresource.cpp:1669
namespace f4m_141b7ce50 {
void* BSTSingletonImplicit_QInstance(void*);
void BSResource_SkipPrefix(void*, void*, void*);

void BSResource_SkipPrefix_2(void* object, void* object2)
{
    BSResource_SkipPrefix(object, object2, BSTSingletonImplicit_QInstance(object));
}
}   // namespace f4m_141b7ce50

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

// @f4 0x141b7ced0
// BSResource::ArchiveRegisteredEvent::~ArchiveRegisteredEvent   bsresource.cpp:89
namespace f4m_141b7cee0 {
struct Cls_141b7cee0 {
    void** vtable;
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" void BSResource_ArchiveRegisteredEvent_dtor(Cls_141b7cee0** self)
{
    Cls_141b7cee0* obj = *self;
    if (obj == nullptr) {
        return;
    }
    long eax = obj->refCount;
    long r8d;
    long edx;
    do {
        edx = eax;
        r8d = eax - 0x1000;
        eax = _InterlockedCompareExchange(&obj->refCount, r8d, edx);
    } while (eax != edx);
    if ((r8d & 0xFFFFF000) != 0) {
        return;
    }
    void** vtbl = obj->vtable;
    typedef void (*Fn)(Cls_141b7cee0*, int);
    Fn fn = reinterpret_cast<Fn>(vtbl[0]);
    fn(obj, 1);
}
}   // namespace f4m_141b7cee0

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

// @f4 0x141b7d0f0
// BSResource::SetAllowRuntimeStreamCreation   bsresource.cpp:1131
namespace f4m_141b7d100 {
// mov byte ptr [rip -> BSResource_AllowRuntimeStreamCreation], cl. // src: reasoned name

extern "C" { extern unsigned char BSResource_AllowRuntimeStreamCreation; }

void BSResource_SetAllowRuntimeStreamCreation(char v)
{
    BSResource_AllowRuntimeStreamCreation = v;
}
}   // namespace f4m_141b7d100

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

// @f4 0x141b7d1e0
// BSResource::UnregisterLocation   bsresource.cpp:1156
namespace f4m_141b7d1f0 {
extern void* DAT_145c07eb8;
void BSResource_GlobalLocations_Unregister(void*, void*);

void BSResource_UnregisterLocation(void* apArg1)
{
    BSResource_GlobalLocations_Unregister(DAT_145c07eb8, apArg1);
}
}   // namespace f4m_141b7d1f0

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

// @f4 0x141b7d3c0
// BSResource::UnregisterDBExtension   bsresource.cpp:1250
namespace f4m_141b7d3d0 {
extern void* DAT_145c07ed0;
void BSResource_ExtensionToDB_Unregister(void*, int, void*);

void BSResource_UnregisterDBExtension(int apArg1, void* apArg2)
{
    BSResource_ExtensionToDB_Unregister(DAT_145c07ed0, apArg1, apArg2);
}
}   // namespace f4m_141b7d3d0

// @f4 0x141b7d430
// BSResource::GetOrCreateStream   bsresource.cpp:1313
namespace f4m_141b7d440 {
void BSResource_TGetOrCreateStream();

void BSResource_GetOrCreateStream(void)
{
    BSResource_TGetOrCreateStream();
    return;
}
}   // namespace f4m_141b7d440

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

// @f4 0x141b7d8f0
// BSResource::RegisterArchive   bsresource.cpp:1466
namespace f4m_141b7d900 {
// The two vtables below belong to BSResource::LocationTree and BSResource::Location;
// their identities come from the RTTI vtable symbols in the executable.
extern "C" {
    extern char DAT_142e138c8[];        // LocationTree vftable
    extern char DAT_142c5bb68[];        // Location vftable
    extern void* DAT_145c07ec0;
    extern void (*DAT_142c5bb78)(void*);
    void BSResource_Archive2_Register(void* a1, void* a2);
}

struct LocationNode {
    char* vtable;      // 0x00
    bool flag;         // 0x08
    void* arg2;        // 0x10
    void* global;      // 0x18
};

void BSResource_RegisterArchive(char* a1, void* a2)
{
    if (a1 && *a1) {
        LocationNode node;
        node.arg2 = a2;
        node.vtable = DAT_142e138c8;
        node.flag = false;
        node.global = DAT_145c07ec0;
        BSResource_Archive2_Register(a1, &node);
        node.vtable = DAT_142c5bb68;
        if (node.flag)
            DAT_142c5bb78(&node);
    }
}
}   // namespace f4m_141b7d900

// @f4 0x141b7d960
// BSResource::RegisterArchive2   bsresource.cpp:1496
namespace f4m_141b7d970 {
uint64_t BSResource_Archive2_Register(uint64_t, uint64_t);
extern uint64_t (*DAT_142c5bb78)(uint64_t);

extern unsigned char DAT_142e138c8[];
extern uint64_t DAT_145c07ec0;
extern unsigned char DAT_142c5bb68[];

uint64_t BSResource_RegisterArchive2(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint8_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e138c8);
    const uint64_t value3 = DAT_145c07ec0;
    localState1.value2 = 0;
    localState1.value4 = value3;
    BSResource_Archive2_Register(arg1, reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value7 = localState1.value2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c5bb68);
    if (value7 == 0) {
        return reinterpret_cast<uintptr_t>(DAT_142c5bb68);
    }
    const uint64_t callResult2 = DAT_142c5bb78(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_141b7d970

// @f4 0x141b7d9c0
// BSResource::RegisterArchiveList   bsresource.cpp:1484
namespace f4m_141b7d9d0 {
// src: reasoned; a two-word value passed by value
struct Pair_141b7d9d0 {
    void* first;
    void* second;
    Pair_141b7d9d0(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_TraverseNameTextList(void* object, const Pair_141b7d9d0& pair);

// src: reasoned; BSResource_TraverseNameTextList with the two values packed into a pair. Name unknown.
void* BSResource_RegisterArchiveList(void* object, void* first, void* second)
{
    return BSResource_TraverseNameTextList(object, Pair_141b7d9d0(first, second));
}
}   // namespace f4m_141b7d9d0

// @f4 0x141b7d9f0
// BSResource::RegisterArchive2List   bsresource.cpp:1511
namespace f4m_141b7da00 {
// src: reasoned; a two-word value passed by value
struct Pair_141b7da00 {
    void* first;
    void* second;
    Pair_141b7da00(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_TraverseNameTextList_2(void* object, const Pair_141b7da00& pair);

// src: reasoned; BSResource_TraverseNameTextList_2 with the two values packed into a pair. Name unknown.
void* BSResource_RegisterArchive2List(void* object, void* first, void* second)
{
    return BSResource_TraverseNameTextList_2(object, Pair_141b7da00(first, second));
}
}   // namespace f4m_141b7da00

// @f4 0x141b7da20
// BSResource::RegisterNameFoundEventSink   bsresource.cpp:1518
namespace f4m_141b7da30 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Object* DAT_145c07ed8;

void BSTEventSource_RegisterSink(uint8_t* field, void* object);

void BSResource_RegisterNameFoundEventSink(void* object)
{
    BSTEventSource_RegisterSink(&DAT_145c07ed8->unknown010, object);
}
}   // namespace f4m_141b7da30

// @f4 0x141b7da40
// BSResource::UnregisterNameFoundEventSink   bsresource.cpp:1524
namespace f4m_141b7da50 {
extern void *DAT_145c07ed8;
void BSTEventSource_UnregisterSink(void *adjusted, void *object);

void BSResource_UnregisterNameFoundEventSink(void *object) {
  char *adjusted = static_cast<char *>(DAT_145c07ed8) + 0x10;
  BSTEventSource_UnregisterSink(adjusted, object);
}
}   // namespace f4m_141b7da50

// @f4 0x141b7da60
// BSResource::RegisterPrefix   bsresource.cpp:1536
namespace f4m_141b7da70 {
extern "C" {
    extern void* DAT_145c07ec0;
    extern uint8_t DAT_142e13ae8;
    extern uint8_t DAT_142e138c8;
    extern uint8_t DAT_142e13828;
    extern uint8_t DAT_142c5bb68;
    extern void (*DAT_142c5bb78)(void* context);
}

void BSResource_SDirectory2_GetWriter(void** child);
uint64_t BSTSingletonImplicit_QInstance();
void SDirectory2_HandlePolicy_ReleaseWriter(void* child);

struct Context_141b7da70 {
    void* vptr;            
    bool flag;             
    void* unk10;           
    void* unk18;           
    void* unk20;           
    void* child;           
    void* unk30;           
    uint64_t unk38;        
};

struct VisitorView_141b7da70 {
    virtual void unk00_141b7da70();                            
    virtual void unk08_141b7da70();                            
    virtual void unk10_141b7da70();                            
    virtual void unk18_141b7da70();                            
    virtual void unk20_141b7da70();                            
    virtual void visit_141b7da70(void* value, void* out);      
};

void BSResource_RegisterPrefix(void* value, void* arg2, void* arg3)
{
    Context_141b7da70 context;
    context.flag = false;
    context.vptr = &DAT_142e138c8;
    context.unk10 = arg3;
    context.unk18 = DAT_145c07ec0;
    context.unk20 = &DAT_142e13ae8;
    BSResource_SDirectory2_GetWriter(&context.child);
    context.unk30 = arg2;
    context.unk38 = BSTSingletonImplicit_QInstance();
    ((VisitorView_141b7da70*)&context)->visit_141b7da70(value, &context.unk20);
    context.unk20 = &DAT_142e13ae8;
    SDirectory2_HandlePolicy_ReleaseWriter(context.child);
    context.unk20 = &DAT_142e13828;
    context.vptr = &DAT_142c5bb68;
    if (context.flag)
        DAT_142c5bb78(&context);
}
}   // namespace f4m_141b7da70

// @f4 0x141b7db20
// BSResource::RegisterPrefixList   bsresource.cpp:1595
namespace f4m_141b7db30 {
// src: reasoned; a two-word value passed by value
struct Pair_141b7db30 {
    void* first;
    void* second;
    Pair_141b7db30(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_TraverseNameTextList_3(void* object, const Pair_141b7db30& pair);

// src: reasoned; BSResource_TraverseNameTextList_3 with the two values packed into a pair. Name unknown.
void* BSResource_RegisterPrefixList(void* object, void* first, void* second)
{
    return BSResource_TraverseNameTextList_3(object, Pair_141b7db30(first, second));
}
}   // namespace f4m_141b7db30

// @f4 0x141b7db50
// BSResource::Update   bsresource.cpp:1600
namespace f4m_141b7db60 {
extern void* DAT_145c07eb8;
void BSResource_GlobalLocations_FlushPendingMounts(void*);

void BSResource_Update()
{
    BSResource_GlobalLocations_FlushPendingMounts(DAT_145c07eb8);
}
}   // namespace f4m_141b7db60

// @f4 0x141b7db70
// UnitTestBSResource   bsresource.cpp:1680
namespace f4m_141b7db80 {
// Does nothing (an empty override or callback).
void UnitTestBSResource()
{
}
}   // namespace f4m_141b7db80

// @f4 0x141b7db80
// BSResource::DAP::Allocate   bsresource.cpp:1674
namespace f4m_141b7db90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSResource_DAP_Allocate(uint32_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_141b7db90

// @f4 0x141b7dbd0
// BSResource::DAP::Deallocate   bsresource.cpp:1676
namespace f4m_141b7dbe0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSResource_DAP_Deallocate(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b7dbe0

// @f4 0x141b7dc20
// BSResource::SkipPrefix   bsresource.cpp:49
namespace f4m_141b7dc30 {
namespace BSResource
{
    class RemapTable
    {
    public:
        char TableA[256];
    };

    // src: PC_PDB_2019 0x141b7dc30
    const char* SkipPrefix(const char* apNameText, const char* apPrefix, const RemapTable& arTable);
}

// src: PC_PDB_2019 0x141b7dc30
const char* BSResource::SkipPrefix(const char* apNameText, const char* apPrefix, const RemapTable& arTable)
{
    const char* pResult = apNameText;
    const char* pName = apNameText;
    const char* pPrefix = apPrefix;
    int eState = 0;

    while (eState != 2)
    {
        int c = *pName++;
        if (c == 0)
        {
            break;
        }
        if (arTable.TableA[c & 0xFF] == arTable.TableA[*pPrefix & 0xFF])
        {
            ++pPrefix;
            if (*pPrefix == '\0')
            {
                pResult = pName;
                eState = 2;
            }
            else if (eState == 0)
            {
                eState = 1;
            }
        }
        else if (eState == 1)
        {
            pPrefix = apPrefix;
            eState = 0;
        }
    }

    return pResult;
}
}   // namespace f4m_141b7dc30

// @f4 0x141b7dcf0
// `BSResource::ReplicateAt'::`9'::ReplicateFoundFunctor::ProcessName   bsresource.cpp:1407
namespace f4m_141b7dd00 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void BSResource_SDirectory2_Register(void*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSResource_SDirectory2_ReplicateTo(void*, unsigned __int64);

void f_9_ReplicateFoundFunctor_ProcessName(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	BSResource_SDirectory2_Register(&apThis->k18, apThis->u8, auiArg1, auiArg2);
	BSResource_SDirectory2_ReplicateTo(&apThis->k18, apThis->u10);
}
}   // namespace f4m_141b7dd00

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

// @f4 0x141b7ddc0
// <lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62>::operator()   bsresource.cpp:1486
namespace f4m_141b7ddd0 {
namespace BSResource
{
class ArchiveFoundStreamCB;
class Location;

namespace Archive2
{
class Manager;

// src: PC_PDB_2019 0x141b6f6c0
void Register(const char* apPath, Location* location, ArchiveFoundStreamCB* callback) throw(); // Q14: Preserves the cleanup layout.
}

extern Archive2::Manager* DAT_145c07ec0; // src: PC_PDB_2019, pinstanceS

// src: RTTI
class Location
{
public:
    Location() : mounted(false) {}

    virtual ~Location()
    {
        Unmount();
    }

    void Unmount()
    {
        if (mounted)
            DoUnmount();
    }

    virtual void DoMount(); // src: reasoned from the location lifecycle
    virtual void DoUnmount(); // src: reasoned from the location lifecycle

private:
    bool mounted; // src: reasoned from conditional cleanup
};

namespace
{
// src: RTTI
struct LocationTree : Location
{
    LocationTree(Location* root, Archive2::Manager* archiveManager)
        : root(root), archiveManager(archiveManager)
    {
    }

    Location* root; // src: reasoned from the tree location
    Archive2::Manager* archiveManager; // src: reasoned from archive registration
};
}
}

// src: reasoned from the closure's captures and archive registration
struct RegisterArchivePath
{
    BSResource::Location* root;
    BSResource::ArchiveFoundStreamCB* callback;

    void operator()(const char* apPath) const;
};

// src: PC_PDB_2019 0x141b7ddd0
void RegisterArchivePath::operator()(const char* apPath) const
{
    const RegisterArchivePath registration = *this;
    if (apPath && *apPath)
    {
        BSResource::LocationTree tree(registration.root, BSResource::DAT_145c07ec0);
        BSResource::Archive2::Register(apPath, &tree, registration.callback);
    }
}
}   // namespace f4m_141b7ddd0

// @f4 0x141b7de50
// <lambda_b53adc3627b1b03517965ef1a2189f62>::operator()   bsresource.cpp:1513
namespace f4m_141b7de60 {
// src: PC_PDB_2019 0x141b7de60 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145c07ec0;
extern uint8_t DAT_142c5bb68[];
extern uint8_t DAT_142e138c8[];
extern uint8_t* DAT_142c5bb78;
void BSResource_Archive2_Register(uint8_t*, uint8_t*, uint8_t*);

void lambda_b53adc36_op_call(uint8_t* a0, uint64_t a1)
{
    uint64_t l28[4];
    uint64_t t0;
    uint8_t t1;
    t0 = *(uint64_t*)(a0 + 0x8);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)DAT_142e138c8;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = *(uint64_t*)(a0);
    *(uint64_t*)((uint8_t*)l28 + 0x18) = DAT_145c07ec0;
    *(uint8_t*)((uint8_t*)l28 + 0x8) = (uint8_t)0x0;
    BSResource_Archive2_Register((uint8_t*)a1, ((uint8_t*)l28), (uint8_t*)t0);
    t1 = *(uint8_t*)((uint8_t*)l28 + 0x8);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)DAT_142c5bb68;
    if ((t1 != (uint8_t)0x0)) {
        ((void (*)(uint8_t*))DAT_142c5bb78)(((uint8_t*)l28));
    }
}
}   // namespace f4m_141b7de60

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

// @f4 0x141b7dfc0
// `BSResource::RegisterPrefix'::`2'::Traverser::ProcessName   bsresource.cpp:1572
namespace f4m_141b7dfd0 {
extern "C" void* BSResource_SkipPrefix(void* self, void* a, void* b);
extern "C" void BSResource_ID_ctor(void* self, const char* name);
extern "C" void BSResource_SDirectory2_Register(void* self, void* id, void* a, void* b);
extern "C" void BSTEventSource_Notify(void* self, void* a);
extern "C" void* DAT_145c07ed8;

struct Cls_141b7dfd0 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    void* unk10;
    void* unk18;
};

struct ID_141b7dfd0 {
    uint8_t unk00[0x10];
};

extern "C" void f_2_Traverser_ProcessName(Cls_141b7dfd0* self, void* a, void* b)
{
    void* r = BSResource_SkipPrefix(a, self->unk10, self->unk18);
    ID_141b7dfd0 id;
    BSResource_ID_ctor(&id, static_cast<const char*>(r));
    BSResource_SDirectory2_Register(self->unk08, &id, a, b);
    void* base = DAT_145c07ed8;
    void* args[3];
    args[0] = a;
    args[1] = &id;
    args[2] = b;
    BSTEventSource_Notify(static_cast<uint8_t*>(base) + 0x10, args);
}
}   // namespace f4m_141b7dfd0

// @f4 0x141b7e0c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSResource::IEntryDB *,BSTScatterTableDefaultKVStorage,BSResource::Hash::HPol<unsigned int>,BSTStaticHashMapBase<unsigned int,BSResource::IEntr   bstscattertable.h:606
namespace f4m_141b7e0d0 {
struct ScatterTableEntry141b7e0d0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141b7e0d0* next;
};

struct ScatterTable141b7e0d0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141b7e0d0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141b7e0d0(ScatterTable141b7e0d0* table, ScatterTableEntry141b7e0d0* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141b7e0d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141b7e0d0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141b7e0d0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141b7e0d0

// @f4 0x141b7e660
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSResource::IEntryDB *,BSTScatterTableDefaultKVStorage,BSResource::Hash::HPol<unsigned int>,BSTStaticHashMapBase<unsigned int,BSResource::IEntr   bstscattertable.h:438
namespace f4m_141b7e670 {
struct ScatterEntry_141b7e670 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_141b7e670* next;
};

struct ScatterTable_141b7e670;
extern ScatterEntry_141b7e670* BSTScatterTableKernel_GetNewEntry(ScatterTable_141b7e670* table, ScatterEntry_141b7e670* entries);

struct ScatterTable_141b7e670 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141b7e670* sentinel;

    static void SetEntry(ScatterEntry_141b7e670* entry, const uint32_t* key, const uint64_t* value, ScatterEntry_141b7e670* next) {
        entry->key = *key;
        entry->value = *value;
        entry->next = next;
    }

    bool InsertEntry(ScatterEntry_141b7e670* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable_141b7e670::InsertEntry(ScatterEntry_141b7e670* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141b7e670* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            SetEntry(entry, key, value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141b7e670* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141b7e670* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    ScatterEntry_141b7e670* home = &entries[entry->key & (capacity - 1)];
                    if (entry == home) {
                        SetEntry(freeEntry, key, value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        ScatterEntry_141b7e670* prev = home;
                        while (prev->next != entry) {
                            prev = prev->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141b7e670), entry, sizeof(ScatterEntry_141b7e670));
                        prev->next = freeEntry;
                        SetEntry(entry, key, value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141b7e670

// @f4 0x141b7e7d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSResource::IEntryDB *,BSTScatterTableDefaultKVStorage,BSResource::Hash::HPol<unsigned int>,BSTStaticHashMapBase<unsigned int,BSResource::IEntryD   bstscattertable.h:1058
namespace f4m_141b7e7e0 {
// Scatter-table entry: 32-bit key, 64-bit value, chain link (null when the slot is free).
struct ScatterEntry
{
    uint32_t key;
    uint32_t unk04;
    uint64_t value;
    ScatterEntry* next;
};

// Scatter table whose entries live in a fixed inline buffer.
struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry* sentinel;
    ScatterEntry storage[128];
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt(ScatterEntry* table, uint32_t hash, const uint32_t& key, const uint64_t& value, void* hint);
    void BSTScatterTableKernel_SetAt_2(ScatterEntry* table, uint32_t hash, ScatterEntry* entry);

    ScatterEntry* Allocate() { return storage; }

    // Doubles the capacity (128 when empty), clears the new slots and re-inserts the old entries.
    void Grow()
    {
        uint32_t oldCapacity = capacity;
        ScatterEntry* oldEntries = entries;
        uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 0x80;
        ScatterEntry* newEntries = Allocate();
        entries = newEntries;
        capacity = newCapacity;
        freeCount = newCapacity;
        freeOffset = newCapacity;
        if (newEntries && newCapacity)
        {
            ScatterEntry* entry = newEntries;
            for (uint32_t count = newCapacity; count != 0; --count)
            {
                entry->next = 0;
                ++entry;
            }
        }
        if (oldEntries && oldCapacity)
        {
            ScatterEntry* entry = oldEntries;
            uint32_t remaining = oldCapacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                    BSTScatterTableKernel_SetAt_2(entries, entry->key, entry);
                ++entry;
            }
        }
    }

    void BSTScatterTableBase_SetAtImpl(const uint32_t& key, const uint64_t& value, void* hint);
};

// Inserts key/value, growing the table and retrying until the insert succeeds.
void FixedScatterTable::BSTScatterTableBase_SetAtImpl(const uint32_t& key, const uint64_t& value, void* hint)
{
    uint32_t hash = key;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, hint))
        Grow();
}
}   // namespace f4m_141b7e7e0

// @f4 0x141b7eb30
// BSResource::TGetOrCreateStream<BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount> >   bsresource.cpp:1272
namespace f4m_141b7eb40 {
extern unsigned char DAT_142c5bb68[];
extern unsigned char DAT_142c5bb78[];
extern unsigned char DAT_142e13828[];
extern unsigned char DAT_142e13840[];
extern unsigned char DAT_142e138c8[];
extern unsigned char DAT_142e138e8[];
extern unsigned char BSResource_AllowRuntimeStreamCreation[];
extern unsigned char DAT_145c07ec0[];
void BSResource_ID_ctor(__int64, __int64);
void SDirectory2_HandlePolicy_ReleaseReader(__int64);
__int64 BSResource_SDirectory2_GetReader(__int64);
unsigned char BSResource_SDirectory2_Retrieve(__int64, __int64, __int64);

int BSResource_TGetOrCreateStream_2(__int64 a0, __int64 a1, unsigned char a2, __int64 a3)
{
    struct { __int64 q[9]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1025;
    __int64 v1026;
    __int64 v1031;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1056;
    __int64 v1070;
    unsigned char v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    unsigned int v1084;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1110;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe + (__int64)8);
    v1010 = (__int64)((__int64)(a3));
    v1011 = (unsigned int)((unsigned char)(a2));
    BSResource_ID_ctor((__int64)(v1009), (__int64)(v1008));
    v1025 = (unsigned int)((int)1);
    if ((unsigned char)(v1011) == (unsigned char)0) {
        v1026 = (__int64)((__int64)&lframe);
        v1031 = (__int64)BSResource_SDirectory2_GetReader((__int64)(v1026));
        v1040 = (__int64)((__int64)&lframe + (__int64)8);
        v1041 = (__int64)(v1006);
        v1042 = (__int64)(*(__int64*)((char*)(v1031)));
        v1047 = (unsigned char)BSResource_SDirectory2_Retrieve((__int64)(v1042), (__int64)(v1040), (__int64)(v1041));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1025 = (unsigned char)(v1047 == (unsigned char)0);
        SDirectory2_HandlePolicy_ReleaseReader((__int64)(v1056));
        if (v1025 == (unsigned int)0) goto L141b7ec67;
    }
    if ((unsigned char)(*(unsigned char*)BSResource_AllowRuntimeStreamCreation) == (unsigned char)0) {
        if ((unsigned char)(v1011) == (unsigned char)0) goto L141b7ec67;
    }
    v1070 = (__int64)((__int64)DAT_142e138c8);
    v1071 = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1070);
    v1072 = (__int64)((__int64)(*(__int64*)DAT_145c07ec0));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1072);
    v1073 = (__int64)((__int64)DAT_142e13840);
    *(unsigned char*)((char*)((__int64)&lframe) + 48) = (unsigned char)((unsigned char)(v1071));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1073);
    v1074 = (__int64)((__int64)&lframe + (__int64)8);
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1074);
    if (v1007 != (__int64)0) {
        v1075 = (__int64)((__int64)&lframe + (__int64)24);
        v1076 = (__int64)((__int64)&lframe);
        v1077 = (__int64)((__int64)&lframe + (__int64)40);
        v1078 = (__int64)(v1006);
        v1079 = (__int64)(v1007);
        v1084 = (int)((int (*)(__int64, __int64, __int64, __int64, unsigned char, __int64))((__int64)(*(__int64*)DAT_142e138e8)))((__int64)(v1077), (__int64)(v1079), (__int64)(v1078), (__int64)(v1076), (unsigned char)((unsigned char)(v1011)), (__int64)(v1075));
        v1071 = (unsigned int)(*(unsigned char*)((char*)((__int64)&lframe) + 48));
        v1025 = (unsigned int)(v1084);
    } else {
        v1025 = (unsigned int)((int)2);
    }
    v1093 = (__int64)((__int64)DAT_142e13828);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1093);
    v1094 = (__int64)((__int64)DAT_142c5bb68);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1094);
    if ((unsigned char)(v1071) != (unsigned char)0) {
        v1095 = (__int64)((__int64)&lframe + (__int64)40);
        ((void (*)(__int64))((__int64)(*(__int64*)DAT_142c5bb78)))((__int64)(v1095));
    }
    L141b7ec67:;
    v1109 = (__int64)((__int64)&v_l8);
    v1110 = (unsigned int)(v1025);
    (*(__int64*)((char*)(v1109) + 16));
    (*(__int64*)((char*)(v1109) + 24));
    (*(__int64*)((char*)(v1109) + 32));
    (*(__int64*)((char*)(v1109) + 40));
    v_w_rsp = (__int64)(v1109);
    return (int)((int)(v1110));
}
}   // namespace f4m_141b7eb40

// @f4 0x141b7ec80
// BSResource::TGetOrCreateStream<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> >   bsresource.cpp:1272
namespace f4m_141b7ec90 {
extern unsigned char DAT_142c5bb68[];
extern unsigned char DAT_142c5bb78[];
extern unsigned char DAT_142e13828[];
extern unsigned char DAT_142e13840[];
extern unsigned char DAT_142e138c8[];
extern unsigned char DAT_142e138e0[];
extern unsigned char BSResource_AllowRuntimeStreamCreation[];
extern unsigned char DAT_145c07ec0[];
void BSResource_ID_ctor(__int64, __int64);
void SDirectory2_HandlePolicy_ReleaseReader(__int64);
__int64 BSResource_SDirectory2_GetReader(__int64);
unsigned char BSResource_SDirectory2_Retrieve_2(__int64, __int64, __int64);

int BSResource_TGetOrCreateStream(__int64 a0, __int64 a1, unsigned char a2, __int64 a3)
{
    struct { __int64 q[9]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1025;
    __int64 v1026;
    __int64 v1031;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1056;
    __int64 v1070;
    unsigned char v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    unsigned int v1084;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1110;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe + (__int64)8);
    v1010 = (__int64)((__int64)(a3));
    v1011 = (unsigned int)((unsigned char)(a2));
    BSResource_ID_ctor((__int64)(v1009), (__int64)(v1008));
    v1025 = (unsigned int)((int)1);
    if ((unsigned char)(v1011) == (unsigned char)0) {
        v1026 = (__int64)((__int64)&lframe);
        v1031 = (__int64)BSResource_SDirectory2_GetReader((__int64)(v1026));
        v1040 = (__int64)((__int64)&lframe + (__int64)8);
        v1041 = (__int64)(v1006);
        v1042 = (__int64)(*(__int64*)((char*)(v1031)));
        v1047 = (unsigned char)BSResource_SDirectory2_Retrieve_2((__int64)(v1042), (__int64)(v1040), (__int64)(v1041));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1025 = (unsigned char)(v1047 == (unsigned char)0);
        SDirectory2_HandlePolicy_ReleaseReader((__int64)(v1056));
        if (v1025 == (unsigned int)0) goto L141b7edb7;
    }
    if ((unsigned char)(*(unsigned char*)BSResource_AllowRuntimeStreamCreation) == (unsigned char)0) {
        if ((unsigned char)(v1011) == (unsigned char)0) goto L141b7edb7;
    }
    v1070 = (__int64)((__int64)DAT_142e138c8);
    v1071 = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1070);
    v1072 = (__int64)((__int64)(*(__int64*)DAT_145c07ec0));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1072);
    v1073 = (__int64)((__int64)DAT_142e13840);
    *(unsigned char*)((char*)((__int64)&lframe) + 48) = (unsigned char)((unsigned char)(v1071));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1073);
    v1074 = (__int64)((__int64)&lframe + (__int64)8);
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1074);
    if (v1007 != (__int64)0) {
        v1075 = (__int64)((__int64)&lframe + (__int64)24);
        v1076 = (__int64)((__int64)&lframe);
        v1077 = (__int64)((__int64)&lframe + (__int64)40);
        v1078 = (__int64)(v1006);
        v1079 = (__int64)(v1007);
        v1084 = (int)((int (*)(__int64, __int64, __int64, __int64, unsigned char, __int64))((__int64)(*(__int64*)DAT_142e138e0)))((__int64)(v1077), (__int64)(v1079), (__int64)(v1078), (__int64)(v1076), (unsigned char)((unsigned char)(v1011)), (__int64)(v1075));
        v1071 = (unsigned int)(*(unsigned char*)((char*)((__int64)&lframe) + 48));
        v1025 = (unsigned int)(v1084);
    } else {
        v1025 = (unsigned int)((int)2);
    }
    v1093 = (__int64)((__int64)DAT_142e13828);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1093);
    v1094 = (__int64)((__int64)DAT_142c5bb68);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1094);
    if ((unsigned char)(v1071) != (unsigned char)0) {
        v1095 = (__int64)((__int64)&lframe + (__int64)40);
        ((void (*)(__int64))((__int64)(*(__int64*)DAT_142c5bb78)))((__int64)(v1095));
    }
    L141b7edb7:;
    v1109 = (__int64)((__int64)&v_l8);
    v1110 = (unsigned int)(v1025);
    (*(__int64*)((char*)(v1109) + 16));
    (*(__int64*)((char*)(v1109) + 24));
    (*(__int64*)((char*)(v1109) + 32));
    (*(__int64*)((char*)(v1109) + 40));
    v_w_rsp = (__int64)(v1109);
    return (int)((int)(v1110));
}
}   // namespace f4m_141b7ec90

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

// @f4 0x141b7ef30
// BSResource::`anonymous namespace'::GlobalPaths::Traverse<BSResource::`anonymous namespace'::TCreateStreamFunctor<BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount> > >   bsresource.cpp:816
namespace f4m_141b7ef40 {
// src: PC_PDB_2019 0x141b7ef40
// BSResource::`anonymous namespace'::GlobalPaths::Traverse<TCreateStreamFunctor<BSTSmartPointer<AsyncStream>>>
// (BSResource/BSResource.cpp): tries the path under every global search path, then as given.

// src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;

    void* pData;   // 00 BSStringPool::Entry*
};

class BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
};

namespace BSResource
{
    // src: modding community
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2
    };

    class AsyncStream;
    class LocationTraverser;

    // src: PC_PDB_2019 (Location; slot order from its vtable)
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream();
        virtual ErrorCode DoCreateAsyncStream(const char* apName, BSTSmartPointer<AsyncStream>& aStream,
            Location*& apLocation, bool abWritable, LocationTraverser* apTraverser);
    };

    // src: PC_PDB_2019 (BSResource::DoCreateAsyncStream)
    inline ErrorCode DoCreateAsyncStream(Location* apLoc, const char* apName, BSTSmartPointer<AsyncStream>& aStream,
        Location*& apLocation, bool abWritable, LocationTraverser* apTraverser)
    {
        if (apName)
            return apLoc->DoCreateAsyncStream(apName, aStream, apLocation, abWritable, apTraverser);
        return kInvalidPath;
    }

    namespace
    {
        // src: PC_PDB_2019
        template <class T>
        struct TCreateStreamFunctor
        {
            ErrorCode operator()(Location* apLocation, const char* apName)
            {
                return DoCreateAsyncStream(apLocation, apName, *pStream, *ppLocation, bWritable, pTraverser);
            }

            T* pStream;                       // 00
            Location** ppLocation;            // 08
            LocationTraverser* pTraverser;    // 10
            bool bWritable;                   // 18
        };

        // src: PC_PDB_2019
        class GlobalPaths
        {
        public:
            template <class Functor>
            ErrorCode Traverse(const char* apPath, Functor& arFunctor);

            void* pUnused00[3];                                        // 00
            BSTArray<BSFixedString, BSTArrayHeapAllocator> Paths;      // 18
            Location* pLocation;                                       // 30
        };

        template <class Functor>
        ErrorCode GlobalPaths::Traverse(const char* apPath, Functor& arFunctor)
        {
            ErrorCode eResult = kNotExist;
            for (uint32_t i = 0; i < Paths.size && eResult != kNone; i++)
            {
                char cbuffer[260];
                strcpy_s(cbuffer, sizeof(cbuffer), Paths.GetData()[i].QString());
                strcat_s(cbuffer, apPath);
                eResult = arFunctor(pLocation, cbuffer);
            }
            if (eResult != kNone)
                eResult = arFunctor(pLocation, apPath);
            return eResult;
        }

        template ErrorCode GlobalPaths::Traverse<TCreateStreamFunctor<BSTSmartPointer<AsyncStream> > >(
            const char*, TCreateStreamFunctor<BSTSmartPointer<AsyncStream> >&);
    }
}
}   // namespace f4m_141b7ef40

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

// @f4 0x141b7f1a0
// BSResource::`anonymous namespace'::GlobalPaths::Traverse<BSResource::`anonymous namespace'::TCreateStreamFunctor<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> > >   bsresource.cpp:816
namespace f4m_141b7f1b0 {
const char* BSFixedString_QString(void*);

struct BSFixedString
{
    void* data;

    const char* QString() const
    {
        return BSFixedString_QString((void*)this);
    }
};

template <class T>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    T& operator[](uint32_t i)
    {
        return ((T*)data)[i];
    }
};

struct Location
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual uint32_t vf3(const char*, void*, void*, uint8_t, uint64_t);

    uint32_t CreateStream(const char* apPath, void* a2, void* a3, uint8_t a4, uint64_t a5)
    {
        if (apPath)
        {
            return vf3(apPath, a2, a3, a4, a5);
        }
        return 2;
    }
};

struct Functor
{
    void* m0;
    void* m8;
    uint64_t m10;
    uint8_t m18;
};

struct GlobalPaths : public Location
{
    uint64_t m8;
    uint64_t m10;
    BSTArray<BSFixedString> m18;
    Location* m30;

    uint32_t BSResource_GlobalPaths_Traverse(const char* apPath, Functor& arFunctor);
};

uint32_t GlobalPaths::BSResource_GlobalPaths_Traverse(const char* apPath, Functor& arFunctor)
{
    char cbuffer[260];
    uint32_t result = 1;
    for (uint32_t i = 0; i < m18.size && result != 0; ++i)
    {
        BSFixedString* arr = (BSFixedString*)m18.data;
        strcpy_s(cbuffer, 0x104, BSFixedString_QString(&arr[i]));
        strcat_s(cbuffer, 0x104, apPath);
        result = m30->CreateStream(cbuffer, arFunctor.m0, arFunctor.m8, arFunctor.m18, arFunctor.m10);
    }
    if (result != 0)
    {
        Location* loc = (&m30)[0];
        result = loc->CreateStream(apPath, arFunctor.m0, arFunctor.m8, arFunctor.m18, arFunctor.m10);
    }
    return result;
}
}   // namespace f4m_141b7f1b0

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

// @f4 0x141b80260
// BSResource::`anonymous namespace'::DevNull::DevNull   bsresource.cpp:982
namespace f4m_141b80270 {
// src: PC_PDB_2019
class MemoryManager;
extern MemoryManager DAT_1438cc980; // src: PC_PDB_2019 cbuffer
extern unsigned int DAT_1438cce00; // src: PC_PDB_2019 uiinitFence

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

public:
    static void* AllocateUnaligned(size_t size)
    {
        return Instance().Allocate(size, 0, false);
    }
};

namespace BSResource
{
// src: reasoned names for the engine's dispatch tables
struct LocationVTable;
struct StreamVTable;

extern const LocationVTable DAT_142c5bb68; // src: RTTI Location
extern const LocationVTable DAT_142e13a58; // src: RTTI DevNull
extern const StreamVTable DAT_142e139a8; // src: RTTI NullStream

// src: RTTI
class Location
{
protected:
    Location() : dispatchTable(&DAT_142c5bb68), mounted(false) {}

    const LocationVTable* dispatchTable;

    bool mounted; // src: reasoned name for the location state
};

// src: RTTI
class Stream
{
public:
    void AddRef()
    {
        const long refCountIncrement = 0x1000;
        long previous = flags;
        long expected;
        do {
            expected = previous;
            previous = _InterlockedCompareExchange(&flags, expected + refCountIncrement, expected);
        } while (previous != expected);
    }

protected:
    explicit Stream(long initialFlags) : totalSize(0), flags(initialFlags) {}

    const StreamVTable* dispatchTable;

    unsigned int totalSize; // src: reasoned name for the empty stream size
    long flags; // src: reasoned name for the packed stream state and reference count
};

// src: reasoned name for the stream ownership wrapper
class StreamPtr
{
public:
    explicit StreamPtr(Stream* stream) : stream(stream)
    {
        if (stream)
            stream->AddRef();
    }

private:
    Stream* stream;
};

namespace
{
// src: RTTI
class DevNull;
}

} // namespace BSResource

extern BSResource::DevNull* DAT_145c07ec8; // src: PC_PDB_2019 pinstanceS

// src: RTTI
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{};

// src: RTTI
template <class T, class Operation>
struct BSTSDMTraits
{
    typedef T Singleton;
    typedef Operation SingletonOperation;
};

// src: RTTI
template <class Traits>
struct BSTSingletonSDMBase : Traits, Traits::SingletonOperation
{
    BSTSingletonSDMBase()
    {
        DAT_145c07ec8 = static_cast<typename Traits::Singleton*>(this);
    }
};

// src: RTTI
template <class T>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>>
{};

namespace BSResource
{
namespace
{
// src: RTTI
class DevNull : public Location, public BSTSingletonSDM<DevNull>
{
public:
    DevNull();

private:
    // src: RTTI
    struct NullStream : Stream
    {
        explicit NullStream(long initialFlags) : Stream(initialFlags)
        {
            dispatchTable = &DAT_142e139a8;
        }

        static void* operator new(size_t size)
        {
            return MemoryManager::AllocateUnaligned(size);
        }
    };

    StreamPtr readStream; // src: reasoned name for the default null stream
    StreamPtr writeStream; // src: reasoned name for the writable null stream
};

// src: PC_PDB_2019 0x141b80270
DevNull::DevNull()
    : readStream((dispatchTable = &DAT_142e13a58, new NullStream(0))), writeStream(new NullStream(1))
{}
}
}
}   // namespace f4m_141b80270

// @f4 0x141b803c0
// BSResource::`anonymous namespace'::EventSources::EventSources   bsresource.cpp:1071
namespace f4m_141b803d0 {
extern "C" char DAT_142e13ac0[];

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }

    uint64_t unknown00;
};

struct VtblStore {
    VtblStore(void* self) { *(void**)self = DAT_142e13ac0; }
};

class BSResource_EventSources_ctor;
// The one BSTGlobalEvent.  src: reasoned (.data)
extern BSResource_EventSources_ctor* DAT_145c07ed8;
extern "C" char DAT_142e13ac0[];

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTEventSourceData : VtblStore {
    BSTEventSourceData(void* self) : VtblStore(self), notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// Keeps the event sources that anyone can reach.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class __declspec(novtable) BSResource_EventSources_ctor : public BSTSingletonSDM<BSResource_EventSources_ctor, &DAT_145c07ed8>,
                                          public BSTEventSourceData {
public:
    BSResource_EventSources_ctor();

    virtual ~BSResource_EventSources_ctor();
};

BSResource_EventSources_ctor::BSResource_EventSources_ctor() : BSTEventSourceData(this)
{
}
}   // namespace f4m_141b803d0

// @f4 0x141b80450
// BSResource::`anonymous namespace'::ExtensionToDB::ExtensionToDB   bsresource.cpp:1016
namespace f4m_141b80460 {
struct RegisteredTable;

extern RegisteredTable* DAT_145c07ed0;
extern const void* DAT_143847680[];

// Publishes the instance as soon as it is constructed.
template <class T>
struct RegisteredInstance {
    RegisteredInstance() { DAT_145c07ed0 = static_cast<T*>(this); }
};

// The engine's spin lock, constructed out of line (both words zeroed).
struct SpinLock_FUN_141b10910 : BSSpinLock {
    SpinLock_FUN_141b10910();
};

struct RegisteredTable : RegisteredInstance<RegisteredTable> {
    uint32_t unk00;
    SpinLock_FUN_141b10910 lock;     // 0x04
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    const void* const* table;   // 0x28

    RegisteredTable();
};

RegisteredTable::RegisteredTable()
{
    unk1C = 0;
    unk20 = 0;
    table = DAT_143847680;
    unk24 = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(this) + 0xC30) = 0;
}
}   // namespace f4m_141b80460

// @f4 0x141b80510
// BSResource::`anonymous namespace'::GlobalPaths::GlobalPaths   bsresource.cpp:719
namespace f4m_141b80520 {
extern unsigned char DAT_142c5bb68[];
extern unsigned char DAT_142e13938[];
extern void* DAT_145c07ec0;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

struct BSResource_GlobalPaths_ctor {
    void* vt;
    uint8_t flag;
    BSResource_GlobalPaths_ctor();
};

BSResource_GlobalPaths_ctor::BSResource_GlobalPaths_ctor()
{
    (&this->flag)[0] = 0;
    ((void**)this)[0] = (void*)DAT_142c5bb68;
    void* node = (uint8_t*)this + 0x10;
    if (node != nullptr)
        DAT_145c07ec0 = (uint8_t*)node - 0x10;
    else
        DAT_145c07ec0 = nullptr;
    void* array = (uint8_t*)this + 0x18;
    ((void**)this)[0] = (void*)DAT_142e13938;
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((uint8_t*)array + 0x10);
    *((uint64_t*)((uint8_t*)this + 0x30)) = 0;
}
}   // namespace f4m_141b80520

// @f4 0x141b806a0
// BSTEventSource<BSResource::NameFoundEvent>::~BSTEventSource<BSResource::NameFoundEvent>
namespace f4m_141b806b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141b806b0

// @f4 0x141b80a30
// BSResource::`anonymous namespace'::EventSources::~EventSources   bsresource.cpp:1073
namespace f4m_141b80a40 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145c07ed8;
extern void* DAT_142e13ac0[];
unsigned __int64 BSTEventSource_dtor(void*);

void BSResource_EventSources_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e13ac0;
	unsigned __int64 r0 = BSTEventSource_dtor(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145c07ed8 = 0;
}
}   // namespace f4m_141b80a40

// @f4 0x141b80a60
// BSResource::`anonymous namespace'::ExtensionToDB::~ExtensionToDB   bsresource.cpp:1017
namespace f4m_141b80a70 {
extern "C" {
    void BSTScatterTableBase_dtor(void* param_rcx);
}

extern "C" uint64_t DAT_145c07ed0;

void BSResource_ExtensionToDB_dtor(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x18);
    BSTScatterTableBase_dtor(param_rcx_adj);
    DAT_145c07ed0 = 0;
}
}   // namespace f4m_141b80a70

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

// @f4 0x141b80d00
// `BSResource::ReplicateAt'::`9'::ReplicateFoundFunctor::~ReplicateFoundFunctor
namespace f4m_141b80d10 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern void* DAT_142e13828[];
void SDirectory2_HandlePolicy_ReleaseWriter(unsigned __int64);

void f_9_ReplicateFoundFunctor_dtor(Object* apThis)
{
	SDirectory2_HandlePolicy_ReleaseWriter(apThis->u18);
	apThis->pVtable = DAT_142e13828;
}
}   // namespace f4m_141b80d10

// @f4 0x141b80e10
// BSResource::`anonymous namespace'::TCreateStreamFunctor<BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount> >::operator()   bsresource.cpp:105
namespace f4m_141b80e20 {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2
    };

    class Stream;
    class AsyncStream;
    class Location;
    struct Info;

    // src: modding community (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        T* ptr;
    };

    // src: PC_PDB_2019 (BSResource::Location; slot 3 opens a stream on a path)
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation,
            bool abWritable, Info* apInfo);
        virtual ErrorCode DoCreateAsyncStream(const char* apPath, BSTSmartPointer<AsyncStream>& arStream,
            Location*& arpLocation, bool abWritable, Info* apInfo);

        bool bMounted;  // 08
    };

    namespace
    {
        // Opens an asynchronous stream on one location; a null path is invalid.
        inline ErrorCode CreateStreamOn(Location* apLocation, const char* apPath, BSTSmartPointer<AsyncStream>& arStream,
            Location*& arpLocation, bool abWritable, Info* apInfo)
        {
            if (apPath)
                return apLocation->DoCreateAsyncStream(apPath, arStream, arpLocation, abWritable, apInfo);
            return kInvalidPath;
        }

        // Opens a stream on the first location that has the path.  src: PC_PDB_2019
        template <class T>
        class TCreateStreamFunctor
        {
        public:
            ErrorCode operator()(Location* apLocation, const char* apPath);

            T& rStream;                // 00
            Location*& rpLocation;     // 08
            Info* pInfo;               // 10
            bool bWritable;            // 18
        };

        // src: PC_PDB_2019 0x141b80e20
        template <class T>
        ErrorCode TCreateStreamFunctor<T>::operator()(Location* apLocation, const char* apPath)
        {
            return CreateStreamOn(apLocation, apPath, rStream, rpLocation, bWritable, pInfo);
        }

        template class TCreateStreamFunctor<BSTSmartPointer<AsyncStream> >;
    }
}
}   // namespace f4m_141b80e20

// @f4 0x141b80e60
// BSResource::`anonymous namespace'::TCreateStreamFunctor<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> >::operator()   bsresource.cpp:105
namespace f4m_141b80e70 {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2
    };

    class Stream;
    class Location;
    struct Info;

    // src: modding community (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        T* ptr;
    };

    // src: PC_PDB_2019 (BSResource::Location; slot 3 opens a stream on a path)
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation,
            bool abWritable, Info* apInfo);

        bool bMounted;  // 08
    };

    namespace
    {
        // Opens a stream on one location; a null path is invalid.
        template <class T>
        inline ErrorCode CreateStreamOn(Location* apLocation, const char* apPath, T& arStream, Location*& arpLocation,
            bool abWritable, Info* apInfo)
        {
            if (apPath)
                return apLocation->DoCreateStream(apPath, arStream, arpLocation, abWritable, apInfo);
            return kInvalidPath;
        }

        // Opens a stream on the first location that has the path.  src: PC_PDB_2019
        template <class T>
        class TCreateStreamFunctor
        {
        public:
            ErrorCode operator()(Location* apLocation, const char* apPath);

            T& rStream;                // 00
            Location*& rpLocation;     // 08
            Info* pInfo;               // 10
            bool bWritable;            // 18
        };

        // src: PC_PDB_2019 0x141b80e70
        template <class T>
        ErrorCode TCreateStreamFunctor<T>::operator()(Location* apLocation, const char* apPath)
        {
            return CreateStreamOn(apLocation, apPath, rStream, rpLocation, bWritable, pInfo);
        }

        template class TCreateStreamFunctor<BSTSmartPointer<Stream> >;
    }
}
}   // namespace f4m_141b80e70

// @f4 0x141b80f80
// BSResource::`anonymous namespace'::DevNull::`scalar deleting destructor'
namespace f4m_141b80f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_DevNull_dtor(void*, int);

void* BSResource_DevNull_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResource_DevNull_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b80f90

// @f4 0x141b80fe0
// BSResource::`anonymous namespace'::EventSources::`scalar deleting destructor'
namespace f4m_141b80ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e13ac0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145c07ed8;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTEventSource_dtor(void*, int);

void* BSResource_EventSources_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e13ac0;
    BSTEventSource_dtor(&apArg1->m10, apArg2);
    DAT_145c07ed8 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b80ff0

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

// @f4 0x141b810c0
// BSResource::`anonymous namespace'::GlobalLocations::`scalar deleting destructor'
namespace f4m_141b810d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_GlobalLocations_dtor(void*, int);

void* BSResource_GlobalLocations_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResource_GlobalLocations_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b810d0

// @f4 0x141b81120
// BSResource::`anonymous namespace'::GlobalPaths::`scalar deleting destructor'
namespace f4m_141b81130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_GlobalPaths_dtor(void*, int);

void* BSResource_GlobalPaths_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResource_GlobalPaths_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b81130

// @f4 0x141b81180
// BSResource::LocationTraverser::`scalar deleting destructor'
namespace f4m_141b81190 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVLocationTraverser@BSResource@@)
namespace BSResource {
    class LocationTraverser {
    public:
        virtual ~LocationTraverser() {}
    };
}

// src: RTTI (slot 0 of BSResource::LocationTraverser's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::LocationTraverser* object, unsigned int flags)
{
    object->BSResource::LocationTraverser::~LocationTraverser();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b81190

// @f4 0x141b811d0
// BSResource::`anonymous namespace'::LocationTree::`scalar deleting destructor'
namespace f4m_141b811e0 {
// Table BSResource::Location's subobjects are entered on. Only the entry at +0x10 is reached here.
struct LocationVftable
{
    void* entry0;
    void* entry1;
    void (*entry10)(void);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const LocationVftable DAT_142c5bb68;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

namespace BSResource
{
    namespace
    {
        // src: RTTI ".?AULocationTree@?A0xf274e698@BSResource@@"
        struct LocationTree
        {
            void* Destroy(unsigned int flags);

            const LocationVftable* vftable;   // +0x00
            unsigned char state;              // +0x08
        };

        // Slot 0 of LocationTree's table. Lets go of the subobject: it puts the object back on
        // BSResource::Location's table, runs the table's routine while the state byte is set and,
        // when asked, hands the block back to the allocator. The object pointer comes back.
        void* LocationTree::Destroy(unsigned int flags)
        {
            this->vftable = &DAT_142c5bb68;

            if (this->state != 0)
            {
                this->vftable->entry10();
            }

            if ((flags & 1) != 0)
            {
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }

                DAT_1438cc980.Deallocate(this, false);
            }

            return this;
        }
    }
}
}   // namespace f4m_141b811e0

// @f4 0x141b81240
// BSResource::`anonymous namespace'::DevNull::NullStream::`scalar deleting destructor'
namespace f4m_141b81250 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSResource
{
    // src: RTTI
    class StreamBase
    {
    public:
        // Only installs the vtable.
        StreamBase() {}
        virtual void unk00();

        void* DevNull_NullStream_scalar_deleting_destructor(uint32_t flags);
    };
}

// The deleting destructor of the null stream, written out by hand.
void* BSResource::StreamBase::DevNull_NullStream_scalar_deleting_destructor(uint32_t flags)
{
    this->StreamBase::StreamBase();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_141b81250

// @f4 0x141b81290
// BSResource::`anonymous namespace'::RegisterFoundStreamTraverser::`scalar deleting destructor'
namespace f4m_141b812a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e13828[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSResource_RegisterFoundStreamTraverser_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e13828;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b812a0

// @f4 0x141b812e0
// `BSResource::ReplicateAt'::`9'::ReplicateFoundFunctor::`scalar deleting destructor'
namespace f4m_141b812f0 {
extern void* DAT_142e13828[];extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;void SDirectory2_HandlePolicy_ReleaseWriter(void*);struct Object{void* vtable;void* field08;void* field10;void* data;Object* f_9_ReplicateFoundFunctor_scalar_deleting_destructor(unsigned);};Object* Object::f_9_ReplicateFoundFunctor_scalar_deleting_destructor(unsigned flags){SDirectory2_HandlePolicy_ReleaseWriter(data);vtable=DAT_142e13828;if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace f4m_141b812f0

// @f4 0x141b81350
// `BSResource::RegisterPrefix'::`2'::Traverser::`scalar deleting destructor'
namespace f4m_141b81360 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e13828[];
extern unsigned char DAT_142e13ae8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* SDirectory2_HandlePolicy_ReleaseWriter(void*, int);

void* f_2_Traverser_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e13ae8;
    SDirectory2_HandlePolicy_ReleaseWriter(apArg1->m8, apArg2);
    apArg1->m0 = DAT_142e13828;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b81360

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

// @f4 0x141b815e0
// BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::ExtensionToDB>::Create   bstsingleton.h:217
namespace f4m_141b815f0 {
extern unsigned char DAT_143847680[];
extern unsigned char DAT_145c07ed0[];
extern unsigned char DAT_145c07f90[];
extern unsigned char DAT_145c07f94[];
extern unsigned char DAT_145c07fac[];
extern unsigned char DAT_145c07fb4[];
extern unsigned char DAT_145c07fb8[];
extern unsigned char DAT_145c08bc0[];

struct LockState {
    volatile uint64_t owner; // +0x0
};

LockState* BSReadWriteLock_ctor(void* storage);

void* BSTSingletonSDMOpStaticBuffer_Create()
{
    uint8_t* buffer = (uint8_t*)DAT_145c07f90;
    void* storage = DAT_145c07f94;
    *(void**)DAT_145c07ed0 = buffer;
    *BSReadWriteLock_ctor(storage);
    uint64_t zero = 0;
    uint64_t dataAddress = (uint64_t)(uintptr_t)DAT_143847680;
    *(uint64_t*)DAT_145c07fac = zero;
    *(uint64_t*)DAT_145c07fb8 = dataAddress;
    *(uint32_t*)DAT_145c07fb4 = (uint32_t)zero;
    *(uint64_t*)DAT_145c08bc0 = zero;
    return buffer;
}
}   // namespace f4m_141b815f0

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

// @f4 0x141b817d0
// BSResource::`anonymous namespace'::DevNull::NullStream::DoClose   bsresource.cpp:974
namespace f4m_141b817e0 {
// Does nothing (an empty override or callback).
void DevNull_NullStream_DoClose()
{
}
}   // namespace f4m_141b817e0

// @f4 0x141b817e0
// BSResource::`anonymous namespace'::GlobalLocations::DoCreateAsyncStream   bsresource.cpp:343
namespace f4m_141b817f0 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_GlobalLocations_Traverse_3(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_GlobalLocations_DoCreateAsyncStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_GlobalLocations_Traverse_3(object, source, &block);
}
}   // namespace f4m_141b817f0

// @f4 0x141b81810
// BSResource::`anonymous namespace'::GlobalPaths::DoCreateAsyncStream   bsresource.cpp:883
namespace f4m_141b81820 {
// Arguments forwarded to every search path's location.
struct LocationStreamArgs
{
    void* stream;
    void* location;
    void* unk10;
    bool readOnly;
};

class GlobalPaths
{
public:
    int BSResource_GlobalPaths_DoCreateAsyncStream(const char* path, void* stream, void* location, bool readOnly, void* unk10);
    int BSResource_GlobalPaths_Traverse_6(const char* path, const LocationStreamArgs& args);
};

int GlobalPaths::BSResource_GlobalPaths_DoCreateAsyncStream(const char* path, void* stream, void* location, bool readOnly, void* unk10)
{
    LocationStreamArgs args = { stream, location, unk10, readOnly };
    return BSResource_GlobalPaths_Traverse_6(path, args);
}
}   // namespace f4m_141b81820

// @f4 0x141b81840
// BSResource::`anonymous namespace'::LocationTree::DoCreateAsyncStream   bsresource.cpp:641
namespace f4m_141b81850 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_LocationTree_Traverse(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_LocationTree_DoCreateAsyncStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_LocationTree_Traverse(object, source, &block);
}
}   // namespace f4m_141b81850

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

// @f4 0x141b818b0
// BSResource::`anonymous namespace'::GlobalLocations::DoCreateStream   bsresource.cpp:318
namespace f4m_141b818c0 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_GlobalLocations_Traverse_4(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_GlobalLocations_DoCreateStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_GlobalLocations_Traverse_4(object, source, &block);
}
}   // namespace f4m_141b818c0

// @f4 0x141b818e0
// BSResource::`anonymous namespace'::GlobalPaths::DoCreateStream   bsresource.cpp:857
namespace f4m_141b818f0 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_GlobalPaths_Traverse(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_GlobalPaths_DoCreateStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_GlobalPaths_Traverse(object, source, &block);
}
}   // namespace f4m_141b818f0

// @f4 0x141b81910
// BSResource::`anonymous namespace'::LocationTree::DoCreateStream   bsresource.cpp:617
namespace f4m_141b81920 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_LocationTree_Traverse_2(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_LocationTree_DoCreateStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_LocationTree_Traverse_2(object, source, &block);
}
}   // namespace f4m_141b81920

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

// @f4 0x141b81d50
// BSResource::`anonymous namespace'::DevNull::DoMount   bsresource.cpp:989
namespace f4m_141b81d60 {
namespace BSResource {
namespace {

// Null-object resource standing in where a real resource would be. (src: RTTI)
class DevNull {
public:
    virtual int BSResource_DevNull_DoMount();
};

} // namespace
} // namespace BSResource

int BSResource::DevNull::BSResource_DevNull_DoMount()
{
    return 0;
}
}   // namespace f4m_141b81d60

// @f4 0x141b81e40
// BSResource::`anonymous namespace'::DevNull::NullStream::DoOpen   bsresource.cpp:967
namespace f4m_141b81e50 {
int DevNull_NullStream_DoOpen()
{
    return 0;
}
}   // namespace f4m_141b81e50

// @f4 0x141b81e50
// BSResource::`anonymous namespace'::DevNull::NullStream::DoRead   bsresource.cpp:969
namespace f4m_141b81e60 {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int DevNull_NullStream_DoRead(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace f4m_141b81e60

// @f4 0x141b81e60
// BSResource::`anonymous namespace'::DevNull::NullStream::DoSeek   bsresource.cpp:971
namespace f4m_141b81e70 {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int DevNull_NullStream_DoSeek(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace f4m_141b81e70

// @f4 0x141b81e70
// BSResource::`anonymous namespace'::DevNull::DoTraversePrefix   bsresource.cpp:1004
namespace f4m_141b81e80 {
namespace BSResource {
namespace { class DevNull; }
class LocationTraverser;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoTraversePrefix(DevNull*, const char*, LocationTraverser&)
{
    return ErrorCode::kNotExist;
}
}
}   // namespace f4m_141b81e80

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

// @f4 0x141b81fa0
// BSResource::`anonymous namespace'::DevNull::DoUnmount   bsresource.cpp:991
namespace f4m_141b81fb0 {
// Does nothing (an empty override or callback).
void BSResource_DevNull_DoUnmount()
{
}
}   // namespace f4m_141b81fb0

// @f4 0x141b82020
// BSResource::`anonymous namespace'::DevNull::NullStream::DoWrite   bsresource.cpp:973
namespace f4m_141b82030 {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int DevNull_NullStream_DoWrite(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace f4m_141b82030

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

// @f4 0x141b82380
// BSTSingletonSDM<BSResource::`anonymous namespace'::DevNull,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b82390 {
extern unsigned char DAT_145c07f60[];
extern void* DAT_145c07ec8;
void* BSResource_DevNull_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145c07ec8 == 0)
    {
        DAT_145c07ec8 = BSResource_DevNull_ctor(DAT_145c07f60);
    }
}
}   // namespace f4m_141b82390

// @f4 0x141b823b0
// BSTSingletonSDM<BSResource::`anonymous namespace'::EventSources,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b823c0 {
extern unsigned char DAT_145c08bd0[];
extern void* DAT_145c07ed8;
void* BSResource_EventSources_ctor(void*);

void BSTSingletonSDM_InitSDM_2()
{
    if (DAT_145c07ed8 == 0)
    {
        DAT_145c07ed8 = BSResource_EventSources_ctor(DAT_145c08bd0);
    }
}
}   // namespace f4m_141b823c0

// @f4 0x141b82460
// BSTSingletonSDM<BSResource::`anonymous namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b82470 {
extern unsigned char DAT_145c07f20[];
extern void* DAT_145c07ec0;
void* BSResource_GlobalPaths_ctor(void*);

void BSTSingletonSDM_InitSDM_3()
{
    if (DAT_145c07ec0 == 0)
    {
        DAT_145c07ec0 = BSResource_GlobalPaths_ctor(DAT_145c07f20);
    }
}
}   // namespace f4m_141b82470

// @f4 0x141b82490
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::DevNull,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::DevNull> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b824a0 {
extern unsigned char DAT_145c07f60[];
extern void* DAT_145c07ec8;
void* BSResource_DevNull_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145c07ec8 == 0)
    {
        DAT_145c07ec8 = BSResource_DevNull_ctor(DAT_145c07f60);
    }
}
}   // namespace f4m_141b824a0

// @f4 0x141b824c0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::EventSources,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::EventSources> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b824d0 {
extern unsigned char DAT_145c08bd0[];
extern void* DAT_145c07ed8;
void* BSResource_EventSources_ctor(void*);

void BSTSingletonSDMBase_InitSDM_2()
{
    if (DAT_145c07ed8 == 0)
    {
        DAT_145c07ed8 = BSResource_EventSources_ctor(DAT_145c08bd0);
    }
}
}   // namespace f4m_141b824d0

// @f4 0x141b824f0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::ExtensionToDB,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::ExtensionToDB> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b82500 {
struct BSSpinLock_FUN_141b10910 : BSSpinLock {
    BSSpinLock_FUN_141b10910() throw();
};

extern void* DAT_145c07ed0;
extern char DAT_145c07f90[];
extern BSSpinLock_FUN_141b10910 DAT_145c07f94;
extern const char DAT_143847680[];
extern const void* DAT_145c07fb8;
extern uint64_t DAT_145c07fac;
extern uint32_t DAT_145c07fb4;
extern uint64_t DAT_145c08bc0;


void BSTSingletonSDMBase_InitSDM_3()
{
	if (!DAT_145c07ed0) {
		DAT_145c07ed0 = DAT_145c07f90;
		DAT_145c07f94.BSSpinLock_FUN_141b10910::BSSpinLock_FUN_141b10910();
		DAT_145c07ed0 = DAT_145c07f90;
		DAT_145c07fac = 0;
		DAT_145c07fb8 = DAT_143847680;
		DAT_145c07fb4 = 0;
		DAT_145c08bc0 = 0;
	}
}
}   // namespace f4m_141b82500

// @f4 0x141b825d0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::GlobalPaths> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b825e0 {
extern unsigned char DAT_145c07f20[];
extern void* DAT_145c07ec0;
void* BSResource_GlobalPaths_ctor(void*);

void BSTSingletonSDMBase_InitSDM_4()
{
    if (DAT_145c07ec0 == 0)
    {
        DAT_145c07ec0 = BSResource_GlobalPaths_ctor(DAT_145c07f20);
    }
}
}   // namespace f4m_141b825e0

// @f4 0x141b82860
// BSTSingletonSDM<BSResource::`anonymous namespace'::DevNull,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b82870 {
struct GlobalService
{
    virtual void Destroy(unsigned flags);
};

extern GlobalService* DAT_145c07ec8;

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145c07ec8)
    {
        DAT_145c07ec8->Destroy(0);
        DAT_145c07ec8 = 0;
    }
}
}   // namespace f4m_141b82870

// @f4 0x141b82890
// BSTSingletonSDM<BSResource::`anonymous namespace'::EventSources,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b828a0 {
// BSResource::`anonymous_namespace'::EventSources: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_EventSources {
public:
    virtual ~BSResource_Anonymous_namespace_EventSources();
};

extern BSResource_Anonymous_namespace_EventSources* g_145c07ed8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::`anonymous_namespace'::EventSources,BSTSingletonSDMOpStaticBuffer>
struct BSResource_Anonymous_namespace_EventSourcesSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_EventSourcesSDM::KillSDM()
{
    if (g_145c07ed8) {
        g_145c07ed8->~BSResource_Anonymous_namespace_EventSources();
        g_145c07ed8 = nullptr;
    }
}
}   // namespace f4m_141b828a0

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

// @f4 0x141b828f0
// BSTSingletonSDM<BSResource::`anonymous namespace'::GlobalLocations,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b82900 {
// Polymorphic singleton owned by a global pointer.
class GlobalSingletonObject {
public:
    virtual ~GlobalSingletonObject();
};

extern GlobalSingletonObject* DAT_145c07eb8;

// src: reasoned name; destroys the global singleton in place and clears the pointer.
void ShutdownGlobalSingleton()
{
    if (DAT_145c07eb8) {
        DAT_145c07eb8->~GlobalSingletonObject();
        DAT_145c07eb8 = 0;
    }
}
}   // namespace f4m_141b82900

// @f4 0x141b82920
// BSTSingletonSDM<BSResource::`anonymous namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b82930 {
// BSResource::`anonymous_namespace'::GlobalPaths: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_GlobalPaths {
public:
    virtual ~BSResource_Anonymous_namespace_GlobalPaths();
};

extern BSResource_Anonymous_namespace_GlobalPaths* g_145c07ec0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::`anonymous_namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer>
struct BSResource_Anonymous_namespace_GlobalPathsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_GlobalPathsSDM::KillSDM()
{
    if (g_145c07ec0) {
        g_145c07ec0->~BSResource_Anonymous_namespace_GlobalPaths();
        g_145c07ec0 = nullptr;
    }
}
}   // namespace f4m_141b82930

// @f4 0x141b82950
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::DevNull,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::DevNull> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b82960 {
// BSResource::`anonymous_namespace'::DevNull: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_DevNull {
public:
    virtual ~BSResource_Anonymous_namespace_DevNull();
};

extern BSResource_Anonymous_namespace_DevNull* g_145c07ec8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::DevNull,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::DevNull>>>
struct BSResource_Anonymous_namespace_DevNullSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_DevNullSDMBase::KillSDM()
{
    if (g_145c07ec8) {
        g_145c07ec8->~BSResource_Anonymous_namespace_DevNull();
        g_145c07ec8 = nullptr;
    }
}
}   // namespace f4m_141b82960

// @f4 0x141b82980
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::EventSources,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::EventSources> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b82990 {
// BSResource::`anonymous_namespace'::EventSources: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_EventSources {
public:
    virtual ~BSResource_Anonymous_namespace_EventSources();
};

extern BSResource_Anonymous_namespace_EventSources* g_145c07ed8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::EventSources,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::EventSources>>>
struct BSResource_Anonymous_namespace_EventSourcesSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_EventSourcesSDMBase::KillSDM()
{
    if (g_145c07ed8) {
        g_145c07ed8->~BSResource_Anonymous_namespace_EventSources();
        g_145c07ed8 = nullptr;
    }
}
}   // namespace f4m_141b82990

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

// @f4 0x141b829e0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::GlobalLocations,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::GlobalLocations> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b829f0 {
// BSResource::`anonymous_namespace'::GlobalLocations: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_GlobalLocations {
public:
    virtual ~BSResource_Anonymous_namespace_GlobalLocations();
};

extern BSResource_Anonymous_namespace_GlobalLocations* g_145c07eb8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::GlobalLocations,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::GlobalLocations>>>
struct BSResource_Anonymous_namespace_GlobalLocationsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_GlobalLocationsSDMBase::KillSDM()
{
    if (g_145c07eb8) {
        g_145c07eb8->~BSResource_Anonymous_namespace_GlobalLocations();
        g_145c07eb8 = nullptr;
    }
}
}   // namespace f4m_141b829f0

// @f4 0x141b82a10
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::GlobalPaths> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b82a20 {
// BSResource::`anonymous_namespace'::GlobalPaths: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_GlobalPaths {
public:
    virtual ~BSResource_Anonymous_namespace_GlobalPaths();
};

extern BSResource_Anonymous_namespace_GlobalPaths* g_145c07ec0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::GlobalPaths>>>
struct BSResource_Anonymous_namespace_GlobalPathsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_GlobalPathsSDMBase::KillSDM()
{
    if (g_145c07ec0) {
        g_145c07ec0->~BSResource_Anonymous_namespace_GlobalPaths();
        g_145c07ec0 = nullptr;
    }
}
}   // namespace f4m_141b82a20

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

// @f4 0x141b82b00
// BSResource::Location::Mount   bsresourcelocation.h:73
namespace f4m_141b82b10 {
class Job_141b82b10 {
public:
    virtual void Slot00();
    virtual int Slot01();
    bool done;  // 08
};

// src: reasoned; runs the job once (slot 1) and marks it done on success; returns the job result. Name unknown.
int BSResource_Location_Mount(Job_141b82b10* job)
{
    if (!job->done) {
        int result = job->Slot01();
        if (result == 0) {
            job->done = true;
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_141b82b10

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

// @f4 0x141b82ef0
// BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::DevNull>::QBuffer   bstsingleton.h:212
namespace f4m_141b82f00 {
extern char DAT_145c07f60;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_145c07f60;
}
}   // namespace f4m_141b82f00

// @f4 0x141b82f00
// BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::EventSources>::QBuffer   bstsingleton.h:212
namespace f4m_141b82f10 {
extern char DAT_145c08bd0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_2() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_2() const
{
    return &DAT_145c08bd0;
}
}   // namespace f4m_141b82f10

// @f4 0x141b82f10
// BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::ExtensionToDB>::QBuffer   bstsingleton.h:212
namespace f4m_141b82f20 {
extern char DAT_145c07f90;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_3() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_3() const
{
    return &DAT_145c07f90;
}
}   // namespace f4m_141b82f20

// @f4 0x141b82f20
// BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::GlobalLocations>::QBuffer   bstsingleton.h:212
namespace f4m_141b82f30 {
extern char DAT_145c07ee0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_4() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_4() const
{
    return &DAT_145c07ee0;
}
}   // namespace f4m_141b82f30

// @f4 0x141b82f30
// BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::GlobalPaths>::QBuffer   bstsingleton.h:212
namespace f4m_141b82f40 {
extern char DAT_145c07f20;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_5() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_5() const
{
    return &DAT_145c07f20;
}
}   // namespace f4m_141b82f40

// @f4 0x141b82f40
// BSTSingletonSDM<BSResource::`anonymous namespace'::DevNull,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141b82f50 {
extern void* DAT_145c07ec8;

void* BSTSingletonSDM_QInstance()
{
    return DAT_145c07ec8;
}
}   // namespace f4m_141b82f50

// @f4 0x141b82f50
// BSTSingletonSDM<BSResource::`anonymous namespace'::EventSources,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141b82f60 {
extern void* DAT_145c07ed8;

void* BSTSingletonSDM_QInstance_2()
{
    return DAT_145c07ed8;
}
}   // namespace f4m_141b82f60

// @f4 0x141b82f60
// BSTSingletonSDM<BSResource::`anonymous namespace'::ExtensionToDB,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141b82f70 {
extern void* DAT_145c07ed0;

void* BSTSingletonSDM_QInstance_3()
{
    return DAT_145c07ed0;
}
}   // namespace f4m_141b82f70

// @f4 0x141b82f70
// BSTSingletonSDM<BSResource::`anonymous namespace'::GlobalLocations,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141b82f80 {
extern void* DAT_145c07eb8;

void* BSTSingletonSDM_QInstance_4()
{
    return DAT_145c07eb8;
}
}   // namespace f4m_141b82f80

// @f4 0x141b82f80
// BSTSingletonSDM<BSResource::`anonymous namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141b82f90 {
extern void* DAT_145c07ec0;

void* BSTSingletonSDM_QInstance_5()
{
    return DAT_145c07ec0;
}
}   // namespace f4m_141b82f90

// @f4 0x141b82f90
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::DevNull,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::DevNull> > >::QInstance   bstsingleton.h:138
namespace f4m_141b82fa0 {
extern void* DAT_145c07ec8;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_145c07ec8;
}
}   // namespace f4m_141b82fa0

// @f4 0x141b82fa0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::EventSources,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::EventSources> > >::QInstance   bstsingleton.h:138
namespace f4m_141b82fb0 {
extern void* DAT_145c07ed8;

void* BSTSingletonSDMBase_QInstance_2()
{
    return DAT_145c07ed8;
}
}   // namespace f4m_141b82fb0

// @f4 0x141b82fb0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::ExtensionToDB,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::ExtensionToDB> > >::QInstance   bstsingleton.h:138
namespace f4m_141b82fc0 {
extern void* DAT_145c07ed0;

void* BSTSingletonSDMBase_QInstance_3()
{
    return DAT_145c07ed0;
}
}   // namespace f4m_141b82fc0

// @f4 0x141b82fc0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::GlobalLocations,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::GlobalLocations> > >::QInstance   bstsingleton.h:138
namespace f4m_141b82fd0 {
extern void* DAT_145c07eb8;

void* BSTSingletonSDMBase_QInstance_4()
{
    return DAT_145c07eb8;
}
}   // namespace f4m_141b82fd0

// @f4 0x141b82fd0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::GlobalPaths> > >::QInstance   bstsingleton.h:138
namespace f4m_141b82fe0 {
extern void* DAT_145c07ec0;

void* BSTSingletonSDMBase_QInstance_5()
{
    return DAT_145c07ec0;
}
}   // namespace f4m_141b82fe0

// @f4 0x141b82fe0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::DevNull,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::DevNull> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141b82ff0 {
extern char DAT_145c07ec8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145c07ec8;
}
}   // namespace f4m_141b82ff0

// @f4 0x141b82ff0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::EventSources,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::EventSources> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141b83000 {
extern char DAT_145c07ed8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_2() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_2() const
{
    return &DAT_145c07ed8;
}
}   // namespace f4m_141b83000

// @f4 0x141b83000
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::ExtensionToDB,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::ExtensionToDB> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141b83010 {
extern char DAT_145c07ed0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_3() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_3() const
{
    return &DAT_145c07ed0;
}
}   // namespace f4m_141b83010

// @f4 0x141b83010
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::GlobalLocations,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::GlobalLocations> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141b83020 {
extern char DAT_145c07eb8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_4() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_4() const
{
    return &DAT_145c07eb8;
}
}   // namespace f4m_141b83020

// @f4 0x141b83020
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::GlobalPaths> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141b83030 {
extern char DAT_145c07ec0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_5() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_5() const
{
    return &DAT_145c07ec0;
}
}   // namespace f4m_141b83030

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

// @f4 0x141b830e0
// BSResource::`anonymous namespace'::GlobalLocations::Register   bsresource.cpp:523
namespace f4m_141b830f0 {
void BSResource_GlobalLocations_FlushPendingMounts(void*, void*, int);
void BSResource_GlobalLocations_Insert(void*, void*, int);

void BSResource_GlobalLocations_Register(void* apArg1, void* apArg2, int apArg3)
{
    BSResource_GlobalLocations_FlushPendingMounts(apArg1, apArg2, apArg3);
    BSResource_GlobalLocations_Insert(apArg1, apArg2, apArg3);
}
}   // namespace f4m_141b830f0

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

// @f4 0x141b835a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSResource::IEntryDB *,BSTScatterTableDefaultKVStorage,BSResource::Hash::HPol<unsigned int>,BSTStaticHashMapBase<unsigned int,BSResource::IEntr   bstscattertable.h:370
namespace f4m_141b835b0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141b835b0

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
