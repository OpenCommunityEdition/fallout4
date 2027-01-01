#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14289a850
// BSResourceReloadManager::BSResourceReloadManager   bsresourcereloadmanager.cpp:48
namespace f4m_14289a860 {
// src: PC_PDB_2019 0x14289a860 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145aa4708;
uint8_t* BSDirectoryMonitor_ctor(uint8_t*);

struct Q14289a860
{
    uint8_t pad0[0x28];
    uint64_t volatile q;
};

uint64_t BSResourceReloadManager_ctor(uint8_t* a0)
{
    DAT_145aa4708 = (uint64_t)a0;
    *(uint64_t*)(a0 + 0x8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    BSDirectoryMonitor_ctor((a0 + 0x18));
    BSDirectoryMonitor_ctor((a0 + 0x20));
    BSSpinLock* l = (BSSpinLock*)(a0 + 0x28);
    l->owningThread = 0;
    l->lockCount = 0;
    (void)((Q14289a860*)a0)->q;
    return (uint64_t)a0;
}
}   // namespace f4m_14289a860

// @f4 0x14289a8a0
// BSResourceReloadManager::~BSResourceReloadManager   bsresourcereloadmanager.cpp:53
namespace f4m_14289a8b0 {
struct PoolState { int state; };
extern MemoryManager DAT_1438cc980;
extern PoolState DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
extern void* DAT_145aa4708;
struct ListA { void* p; void BSTList_Clear(); };
struct ListB { void* p; void BSTList_Clear_2(); };
struct Res { void* p; void BSDirectoryMonitor_StopMonitoring(); void BSDirectoryMonitor_dtor(); };
template <class T> inline void FreeField(T& f) {
    void* p = f.p;
    if (p) {
        if (DAT_1438cce00.state != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
        f.p = 0;
    }
}
struct Mgr {
    void* vt; ListA a; ListB b; Res r1; Res r2;
    void BSResourceReloadManager_dtor();
};
void Mgr::BSResourceReloadManager_dtor() {
    r1.BSDirectoryMonitor_StopMonitoring();
    r2.BSDirectoryMonitor_StopMonitoring();
    r2.BSDirectoryMonitor_dtor();
    r1.BSDirectoryMonitor_dtor();
    b.BSTList_Clear_2();
    FreeField(b);
    a.BSTList_Clear();
    FreeField(a);
    DAT_145aa4708 = 0;
}
}   // namespace f4m_14289a8b0

// @f4 0x14289a9a0
// BSResourceReloadManager::Shutdown   bsresourcereloadmanager.cpp:122
namespace f4m_14289a9b0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member20_Object k20;
};

void BSDirectoryMonitor_StopMonitoring(void*);

void BSResourceReloadManager_Shutdown(Object* apThis)
{
	BSDirectoryMonitor_StopMonitoring(&apThis->k18);
	BSDirectoryMonitor_StopMonitoring(&apThis->k20);
}
}   // namespace f4m_14289a9b0

// @f4 0x14289a9d0
// BSResourceReloadManager::Update   bsresourcereloadmanager.cpp:249
namespace f4m_14289a9e0 {
// Does nothing (an empty override or callback).
void BSResourceReloadManager_Update()
{
}
}   // namespace f4m_14289a9e0

// @f4 0x14289aff0
// `BSResourceReloadManager::RegisterTextureForReload'::`2'::NameContext::NameContext   bsresourcereloadmanager.cpp:140
namespace f4m_14289b000 {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* f_2_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "textures\\");
	return apThis;
}
}   // namespace f4m_14289b000

// @f4 0x14289b050
// <lambda_6de13da0cc2c4a0949c61a1af02a6b9c>::operator()   bsresourcereloadmanager.cpp:210
namespace f4m_14289b060 {
void BSTList_AddFront(void* object, void* destination);

int lambda_6de13da0_op_call(void** source, void* value)
{
    BSTList_AddFront(*source, &value);
    return 1;
}
}   // namespace f4m_14289b060

// @f4 0x14289b090
// <lambda_26c4bd6ad19445c28760e0ab669f1613>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14289b0a0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_26c4bd6a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14289b0a0

// @f4 0x14289b110
// <lambda_c11214f7635805f5fc5f9e24e496edb2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14289b120 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c11214f7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14289b120

// @f4 0x14289b1a0
// <lambda_5eb5ad754723e8e402ec2bc8033dd8bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14289b1b0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5eb5ad75_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14289b1b0

// @f4 0x14289b1c0
// <lambda_5eb5ad754723e8e402ec2bc8033dd8bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14289b1d0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_5eb5ad75(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14289b1d0

// @f4 0x14289b210
// <lambda_f54064c8be9350dea53bbd0b18b8b1f2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14289b220 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_f54064c8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14289b220

// @f4 0x14289b230
// <lambda_f54064c8be9350dea53bbd0b18b8b1f2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14289b240 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force_2(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_f54064c8(void* item)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_14289b240

// @f4 0x14289b260
// NiNode::ForEachChild<<lambda_6de13da0cc2c4a0949c61a1af02a6b9c> >   ninode.inl:64
namespace f4m_14289b270 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_6de13da0cc2c4a0949c61a1af02a6b9c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// The allocator of a linked list.  src: modding community (Buffout 4 PDB, name)
struct BSTListHeapAllocator;

// A linked list.  src: modding community (Buffout 4 PDB, name)
template <class T, class Allocator>
class BSTList;

template <>
class BSTList<NiAVObject*, BSTListHeapAllocator> {
public:
    // BSTList<NiAVObject*,BSTListHeapAllocator>::AddFront  // src: modding community (Buffout 4 PDB)
    void BSTList_AddFront(NiAVObject*& object);
};

// _lambda_6de13da0cc2c4a0949c61a1af02a6b9c_: puts each child in a list (its type has no name in C++).
struct ListChildren6de13da0 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        list->BSTList_AddFront(child);
        return BSContainer::kContinue;
    }

    BSTList<NiAVObject*, BSTListHeapAllocator>* list;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild<ListChildren6de13da0>(ListChildren6de13da0& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_14289b270

// @f4 0x14289b3c0
// `anonymous namespace'::MaterialNameContext::MaterialNameContext   bsresourcereloadmanager.cpp:41
namespace f4m_14289b3d0 {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* MaterialNameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "materials\\");
	return apThis;
}
}   // namespace f4m_14289b3d0

// @f4 0x14289b430
// BSResourceReloadManager::MaterialReloadData::MaterialReloadData   bsresourcereloadmanager.h:63
namespace f4m_14289b440 {
struct Object_14289b440 {
    char head[8];
    char name[0x10];  // 08
    void* extra;      // 18
};
void BSFixedString_ctor(Object_14289b440* object);
const char* BSFixedString_QString(void* name);
void BSResource_ID_ctor(void* name, const char* text);

// Constructs the object from the source name: its head, the name text at +8, and a null +0x18.
Object_14289b440* BSResourceReloadManager_MaterialReloadData_ctor_2(Object_14289b440* object, void* source)
{
    BSFixedString_ctor(object);
    BSResource_ID_ctor(object->name, BSFixedString_QString(source));
    object->extra = 0;
    return object;
}
}   // namespace f4m_14289b440

// @f4 0x14289b740
// BSTList<BSResourceReloadManager::MaterialReloadData,BSTListHeapAllocator>::AddBack   bstlist.inl:311
namespace f4m_14289b750 {
namespace BSResource {
struct ID {
    unsigned int file;
    unsigned int extension;
    unsigned int directory;
};
}

class BSShaderData;

// src: PC_PDB_2019 0x14289b750
class BSResourceReloadManager {
public:
    struct MaterialReloadData {
        BSFixedString MaterialPath;
        BSResource::ID MaterialResID;
        BSShaderData* pShaderData;
    };
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager* GetSingleton() // src: Reasoned name for accessing the shared memory manager.
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence); // src: PC_PDB_2019 0x141b0f450
};

// src: Reasoned names for the list links and stored value.
template <class T>
class BSTListNode {
public:
    BSTListNode* pNext;
    BSTListNode* pPrevious;
    T value;
};

// src: PC_PDB_2019 0x14289b750
template <class T>
class BSTListHeapAllocator {
protected:
    static BSTListNode<T>* AllocateNode() // src: Reasoned name for allocating node storage.
    {
        return static_cast<BSTListNode<T>*>(
            MemoryManager::GetSingleton()->Allocate(sizeof(BSTListNode<T>), 0, false));
    }
};

template <class T, template <class> class Allocator>
class BSTList : private Allocator<T> {
public:
    bool AddBack(const T& aValue);

private:
    BSTListNode<T>* CreateNode(const T& aValue); // src: PC_PDB_2019 0x14289bf10

    bool CreateList() // src: Reasoned name for allocating and linking the sentinel.
    {
        pList = this->AllocateNode();
        if (pList) {
            pList->pNext = pList;
            pList->pPrevious = pList;
        }
        return pList != nullptr;
    }

    BSTListNode<T>* pList;
};

// src: PC_PDB_2019 0x14289b750
template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddBack(const T& aValue)
{
    bool added = false;
    if (pList || CreateList()) {
        BSTListNode<T>* node = CreateNode(aValue);
        if (node) {
            node->pNext = pList;
            node->pPrevious = pList->pPrevious;
            pList->pPrevious->pNext = node;
            pList->pPrevious = node;
            added = true;
        }
    }
    return added;
}

template bool BSTList<BSResourceReloadManager::MaterialReloadData, BSTListHeapAllocator>::AddBack(
    const BSResourceReloadManager::MaterialReloadData& aValue);
}   // namespace f4m_14289b750

// @f4 0x14289b960
// BSTList<NiAVObject *,BSTListHeapAllocator>::AddFront   bstlist.inl:156
namespace f4m_14289b970 {
// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& Instance();
    void* Allocate(size_t size, unsigned int alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x1400048a0
inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 0x14289b970
class NiAVObject;
class BSTListHeapAllocator {
protected:
    static void* Allocate(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

// src: reasoned names for the two links and stored value
template <class T>
class BSTListNode {
public:
    BSTListNode* next;
    BSTListNode* previous;
    T value;
};

// src: PC_PDB_2019 0x14289b970
template <class T, class Allocator>
class BSTList : private Allocator {
public:
    bool AddFront(const T& aValue);

private:
    bool CreateList()
    {
        sentinel = static_cast<BSTListNode<T>*>(Allocator::Allocate(sizeof(BSTListNode<T>)));
        if (sentinel) {
            sentinel->next = sentinel;
            sentinel->previous = sentinel;
        }
        return sentinel != nullptr;
    }

    BSTListNode<T>* sentinel;  // src: reasoned name for the circular list anchor
};

// src: PC_PDB_2019 0x14289b970
template <>
bool BSTList<NiAVObject*, BSTListHeapAllocator>::AddFront(NiAVObject* const& aValue)
{
    bool inserted = false;
    if (sentinel || CreateList()) {
        BSTListNode<NiAVObject*>* node =
            static_cast<BSTListNode<NiAVObject*>*>(Allocate(sizeof(BSTListNode<NiAVObject*>)));
        if (node) {
            new (&node->value) NiAVObject*(aValue);
            node->previous = sentinel;
            node->next = sentinel->next;
            sentinel->next->previous = node;
            sentinel->next = node;
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14289b970

// @f4 0x142b4f510
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142b4f520 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_f(void (*callback)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4f520

// @f4 0x142b4f520
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4f530 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142b4f530

// @f4 0x142c0b5e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142c0b5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c0b5f0

// @f4 0x142c0b5f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0b600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142c0b600
