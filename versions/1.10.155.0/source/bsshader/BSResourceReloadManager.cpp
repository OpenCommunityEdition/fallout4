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

// @f4 0x14289b3f0
// BSResourceReloadManager::MaterialReloadData::MaterialReloadData
namespace f4m_14289b400 {
extern "C" void BSFixedString_ctor(void* self, void* other);

struct Cls_14289b400 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

extern "C" Cls_14289b400* BSResourceReloadManager_MaterialReloadData_ctor(Cls_14289b400* self, Cls_14289b400* other)
{
    BSFixedString_ctor(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    return self;
}
}   // namespace f4m_14289b400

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

// @f4 0x14289b470
// BSTList<NiAVObject *,BSTListHeapAllocator>::~BSTList<NiAVObject *,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_14289b480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear_3(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor(void* apArg1)
{
    BSTList_Clear_3(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_14289b480

// @f4 0x14289b4d0
// BSTList<BSResourceReloadManager::MaterialReloadData,BSTListHeapAllocator>::~BSTList<BSResourceReloadManager::MaterialReloadData,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_14289b4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear_2(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor_2(void* apArg1)
{
    BSTList_Clear_2(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_14289b4e0

// @f4 0x14289b530
// BSTList<BSFixedString,BSTListHeapAllocator>::~BSTList<BSFixedString,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_14289b540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor_3(void* apArg1)
{
    BSTList_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_14289b540

// @f4 0x14289b6b0
// BSResourceReloadManager::MaterialReloadData::`scalar deleting destructor'
namespace f4m_14289b6c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSResourceReloadManager_MaterialReloadData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14289b6c0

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

// @f4 0x14289ba50
// BSTListHeapAllocator<NiAVObject *>::Allocate   bstlist.inl:1306
namespace f4m_14289ba60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14289ba60

// @f4 0x14289ba90
// BSTListHeapAllocator<BSResourceReloadManager::MaterialReloadData>::Allocate   bstlist.inl:1306
namespace f4m_14289baa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate_2()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 48, 0, false);
}
}   // namespace f4m_14289baa0

// @f4 0x14289bad0
// BSTListHeapAllocator<BSFixedString>::Allocate   bstlist.inl:1306
namespace f4m_14289bae0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate_3()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14289bae0

// @f4 0x14289bb70
// BSTList<NiAVObject *,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_14289bb80 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void BSTList_Clear_3(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_14289bb80

// @f4 0x14289bbf0
// BSTList<BSResourceReloadManager::MaterialReloadData,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_14289bc00 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14289bc00 {
    Node_14289bc00* next;
    Node_14289bc00* prev;
    uint8_t unk10[0x10];
};

struct List_14289bc00 {
    Node_14289bc00* head;
};

extern "C" void BSTList_Clear_2(List_14289bc00* self)
{
    Node_14289bc00* node = self->head;
    if (node != nullptr) {
        Node_14289bc00* cur = node->next;
        if (cur != node) {
            do {
                Node_14289bc00* next = cur->next;
                BSFixedString_dtor(&cur->unk10);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
                cur = next;
            } while (cur != self->head);
        }
        Node_14289bc00* head = self->head;
        head->prev = head;
        self->head->next = self->head;
    }
}
}   // namespace f4m_14289bc00

// @f4 0x14289bc80
// BSTList<BSFixedString,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_14289bc90 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14289bc00 {
    Node_14289bc00* next;
    Node_14289bc00* prev;
    uint8_t unk10[0x10];
};

struct List_14289bc00 {
    Node_14289bc00* head;
};

extern "C" void BSTList_Clear(List_14289bc00* self)
{
    Node_14289bc00* node = self->head;
    if (node != nullptr) {
        Node_14289bc00* cur = node->next;
        if (cur != node) {
            do {
                Node_14289bc00* next = cur->next;
                BSFixedString_dtor(&cur->unk10);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
                cur = next;
            } while (cur != self->head);
        }
        Node_14289bc00* head = self->head;
        head->prev = head;
        self->head->next = self->head;
    }
}
}   // namespace f4m_14289bc90

// @f4 0x14289bd20
// BSTListNode<BSResourceReloadManager::MaterialReloadData>::ConstructT   bstlist.inl:1474
namespace f4m_14289bd30 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_14289bd30 {
    void* data;
};

struct Sub_14289bd30 {
    BSFixedString_14289bd30 str;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

struct Obj_14289bd30 {
    uint64_t unk00;
    uint64_t unk08;
    Sub_14289bd30 sub;
};

extern "C" void BSTListNode_ConstructT(Obj_14289bd30* self, Sub_14289bd30* src)
{
    Sub_14289bd30* dst = &self->sub;
    if (dst != nullptr) {
        BSFixedString_ctor(&dst->str, &src->str);
        dst->unk08 = src->unk08;
        dst->unk0c = src->unk0c;
        dst->unk10 = src->unk10;
        dst->unk18 = src->unk18;
    }
}
}   // namespace f4m_14289bd30

// @f4 0x14289bd80
// BSTList<NiAVObject *,BSTListHeapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_14289bd90 {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* initState);

bool BSTList_CreateList(ListNode** result)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ListNode* node = (ListNode*)DAT_1438cc980.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace f4m_14289bd90

// @f4 0x14289bde0
// BSTList<BSResourceReloadManager::MaterialReloadData,BSTListHeapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_14289bdf0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct ListNode {
    ListNode* next;
    ListNode* prev;
    uint8_t unk10[0x20];
};

// Allocates an empty circular list head; true on success.
bool BSTList_CreateList_2(ListNode** head) {
    *head = static_cast<ListNode*>(GetMemoryManager().Allocate(0x30, 0, false));
    if (*head) {
        (*head)->next = *head;
        (*head)->prev = *head;
    }
    return *head != 0;
}
}   // namespace f4m_14289bdf0

// @f4 0x14289be40
// BSTList<BSFixedString,BSTListHeapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_14289be50 {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* initState);

bool BSTList_CreateList_3(ListNode** result)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ListNode* node = (ListNode*)DAT_1438cc980.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace f4m_14289be50

// @f4 0x14289bea0
// BSTList<NiAVObject *,BSTListHeapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_14289beb0 {
// BSTList_CreateNode: makes a new 24-byte node on the heap and builds a copy of the given value in it; returns the node (or
// null). The list's own fields are not used. The list, its node and the value are private stand-ins in own words;
// MemoryManager::Allocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct NodeValue
{
    void* data;
};

struct ListNode
{
    ListNode* links[2];
    NodeValue value;
};

struct NodeList
{
    ListNode* BSTList_CreateNode(const NodeValue& value);
};

ListNode* NodeList::BSTList_CreateNode(const NodeValue& value)
{
    ListNode* node = static_cast<ListNode*>(GetMemoryManager().Allocate(sizeof(ListNode), 0, false));
    if (node)
        new (&node->value) NodeValue(value);
    return node;
}
}   // namespace f4m_14289beb0

// @f4 0x14289bf00
// BSTList<BSResourceReloadManager::MaterialReloadData,BSTListHeapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_14289bf10 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    void* data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* initState);

struct Triple {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Item {
    BSFixedString name;
    Triple triple;
    uint32_t pad14;
    uint64_t value18;

    Item(const Item& other) throw()
        : name(other.name), triple(other.triple), value18(other.value18)
    {
    }
};

struct Node {
    void* next;
    void* prev;
    Item item;
};

Node* BSTList_CreateNode_2(void* unused, const Item* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* node = (Node*)DAT_1438cc980.Allocate(sizeof(Node), 0, false);
    if (node) {
        Item* slot = &node->item;
        if (slot)
            new (slot) Item(*source);
    }
    return node;
}
}   // namespace f4m_14289bf10

// @f4 0x14289bf90
// BSTList<BSFixedString,BSTListHeapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_14289bfa0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void BSFixedString_ctor(void* self, const void* other);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14289bfa0 {
    uint8_t unk00[0x10];
    uint8_t str[8];
};

extern "C" Cls_14289bfa0* BSTList_CreateNode_3(void* self, const void* other)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Cls_14289bfa0* obj = static_cast<Cls_14289bfa0*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
    if (obj != nullptr) {
        void* str = &obj->str;
        if (str != nullptr) {
            BSFixedString_ctor(str, other);
            return obj;
        }
    }
    return obj;
}
}   // namespace f4m_14289bfa0

// @f4 0x14289c000
// BSTListHeapAllocator<NiAVObject *>::Deallocate   bstlist.inl:1314
namespace f4m_14289c010 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14289c010

// @f4 0x14289c040
// BSTListHeapAllocator<BSResourceReloadManager::MaterialReloadData>::Deallocate   bstlist.inl:1314
namespace f4m_14289c050 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14289c050

// @f4 0x14289c080
// BSTListHeapAllocator<BSFixedString>::Deallocate   bstlist.inl:1314
namespace f4m_14289c090 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14289c090

// @f4 0x14289c0c0
// BSTList<NiAVObject *,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_14289c0d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_14289c0d0

// @f4 0x14289c110
// BSTList<BSResourceReloadManager::MaterialReloadData,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_14289c120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList_2(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_14289c120

// @f4 0x14289c160
// BSTList<BSFixedString,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_14289c170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList_3(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_14289c170

// @f4 0x14289c240
// BSTList<NiAVObject *,BSTListHeapAllocator>::RemoveFirst   bstlist.inl:921
namespace f4m_14289c250 {
struct ListNode
{
    ListNode* previous;
    ListNode* next;
};

struct NodeList
{
    ListNode* head;
};

struct Object
{
    NodeList* list;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void BSTList_RemoveFirst(Object* object)
{
    NodeList* list = object->list;
    ListNode* node = list->head;

    node->next->previous = node->previous;
    node->previous->next = node->next;
    node->next = NULL;
    node->previous = NULL;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    DAT_1438cc980.Deallocate(node, false);
}
}   // namespace f4m_14289c250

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
