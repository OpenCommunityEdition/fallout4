#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407a5640
// AutoRegisterPathBuilderFactory<PathingRequestLOS,PathBuilderLOS::PathBuilderLOSPath>::AutoRegisterPathBuilderFactory<PathingRequestLOS,PathBuilderLOS::PathBuilderLOSPath>   bspathfind.h:553
namespace f4m_1407a5650 {
class PathingRequestLOS;
class PathBuilderLOS
{
public:
    class PathBuilderLOSPath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestLOS, PathBuilderLOS::PathBuilderLOSPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestLOS, PathBuilderLOS::PathBuilderLOSPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a5650

// @f4 0x1407a5700
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_1407a5710 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" uint8_t DAT_142c4a948[];

struct Cls_1407a5710 {
    uint8_t unk00[0x10];
    uint32_t size;
};

extern "C" Cls_1407a5710* BSTArray_ctor(Cls_1407a5710* self, uint32_t count, uint32_t newSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    self->size = 0;
    void* functor[2];
    functor[0] = DAT_142c4a948;
    functor[1] = self;
    uint32_t required = count > newSize ? count : newSize;
    bool ok = BSTArrayBase_InitialReserve(&self->size, functor, required, 0x18);
    if (ok && newSize != 0) {
        self->size = newSize;
    }
    return self;
}
}   // namespace f4m_1407a5710

// @f4 0x1407a5790
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_1407a57a0 {
// The functor handed to BSTArrayBase::InitialReserve: the allocator functor's vtable pointer and
// the allocator whose heap block gets reserved.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>: the allocator's block first, the
// element count at 0x10.  // src: PDB 1.10.155
struct BSTArrayTriLocation {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern const unsigned char DAT_142c4a948[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize,
// unsigned int aiInitialSize)  // src: PDB 1.10.155
BSTArrayTriLocation* BSTArray_ctor_2(BSTArrayTriLocation* array, unsigned int aiReserveSize,
                                   unsigned int aiInitialSize)
{
    AllocatorFunctor functor;

    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    functor.vftable = DAT_142c4a948;
    array->base.size = 0;
    functor.allocator = &array->allocator;

    unsigned int reserveSize = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        reserveSize = aiReserveSize;

    if (BSTArrayBase_InitialReserve(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, reserveSize, 0x20) &&
        aiInitialSize != 0)
    {
        array->base.size = aiInitialSize;
    }
    return array;
}
}   // namespace f4m_1407a57a0

// @f4 0x1407a58a0
// AutoRegisterPathBuilderFactory<PathingRequestLOS,PathBuilderLOS::PathBuilderLOSPath>::`scalar deleting destructor'
namespace f4m_1407a58b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407a58b0

// @f4 0x1407a58f0
// AutoRegisterPathBuilderFactory<PathingRequestLOS,PathBuilderLOS::PathBuilderLOSPath>::BuildPath   bspathfind.h:563
namespace f4m_1407a5900 {
struct ProcedureFragment {
    long count;
};
void BSPathingSolution_dtor(ProcedureFragment*) throw();

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct StoredHeapFragment {
    ProcedureFragment* value;
    ~StoredHeapFragment() throw()
    {
        ProcedureFragment* v = value;
        if (v && _InterlockedDecrement(&v->count) == 0) {
            BSPathingSolution_dtor(v);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(v, false);
        }
    }
};

class PathTarget_1407a5900 {
public:
    virtual void* Delete(uint32_t) throw();
    virtual int GetType() throw();
    long count;
};

struct PathTargetRef_1407a5900 {
    PathTarget_1407a5900* value;
    PathTargetRef_1407a5900(const PathTargetRef_1407a5900& o) throw() : value(o.value)
    {
        if (value)
            _InterlockedIncrement(&value->count);
    }
    ~PathTargetRef_1407a5900() throw()
    {
        PathTarget_1407a5900* v = value;
        if (v && _InterlockedDecrement(&v->count) == 0)
            v->Delete(1);
    }
};

int PathingRequestLOS_GetClassType() throw();
bool PathBuilderLOS_BuildLOSPath(PathTargetRef_1407a5900*, StoredHeapFragment*) throw();

bool AutoRegisterPathBuilderFactory_BuildPath(void* self, PathTargetRef_1407a5900* target, StoredHeapFragment* path) throw()
{
    bool result;
    if (target->value && target->value->GetType() == PathingRequestLOS_GetClassType()) {
        PathTargetRef_1407a5900 copy(*target);
        result = PathBuilderLOS_BuildLOSPath(&copy, path);
    } else {
        result = false;
    }
    path->~StoredHeapFragment();
    return result;
}
}   // namespace f4m_1407a5900

// @f4 0x1407a5a60
// BSPathingSolution::GetVirtualNode   bspathingsolution.h:511
namespace f4m_1407a5a70 {
struct Cls_1407a5a70 {
    uint8_t unk00[8];
    uint32_t flags;
    uint32_t unk0c;
    void* data;
};

extern "C" void* BSPathingSolution_GetVirtualNode(Cls_1407a5a70* self, uint32_t index)
{
    void* base;
    if (self->flags & 0x80000000U) {
        base = &self->data;
    } else {
        base = self->data;
    }
    return reinterpret_cast<uint8_t*>(base) + static_cast<uint64_t>(index) * 0x38;
}
}   // namespace f4m_1407a5a70

// @f4 0x1407a5a90
// BSPathingSolution::GetVirtualNodeCount   bspathingsolution.h:506
namespace f4m_1407a5aa0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    unsigned int unk80;
};

unsigned int BSPathingSolution_GetVirtualNodeCount(C* self)
{
    return self->unk80;
}
}   // namespace f4m_1407a5aa0

// @f4 0x1407a5aa0
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407a5ab0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_1407a5ab0

// @f4 0x1407a5ae0
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407a5af0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_1407a5af0

// @f4 0x1407a5b20
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1407a5b30 {
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize); // allocates the block

// src: modding community (BSTArray of 24-byte elements)
class BSTArray_1407a5b30 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void BSTArray_InitialSetup(uint32_t capacity, uint32_t count);
};

// Empties the array, allocates room for max(capacity, count) elements and, on success, sets the size to count.
void BSTArray_1407a5b30::BSTArray_InitialSetup(uint32_t capacity, uint32_t count)
{
    size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (BSTArrayBase_InitialReserve(this, functor, capacity > count ? capacity : count, 0x18) && count)
    {
        size = count;
    }
}
}   // namespace f4m_1407a5b30

// @f4 0x1407a5b80
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1407a5b90 {
extern const void* const DAT_142c4a948[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayFor20ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {DAT_142c4a948, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x20) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_1407a5b90

// @f4 0x142a66e10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a66e20 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a66e20

// @f4 0x142a66e30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a66e40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a66e40

// @f4 0x142a66e50
// PathBuilderLOS::`dynamic initializer for 'autoRegisterPathBuilderLOSPath''   pathbuilderlos.cpp:34
namespace f4m_142a66e60 {
extern char PathBuilderLOS_autoRegisterPathBuilderLOSPath;
int PathingRequestLOS_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* apThis, int aiValue);
void PathBuilderLOS_destroy_autoRegisterPathBuilderLOSPath();
int atexit_f(void (*apFunc)());

void PathBuilderLOS_init_autoRegisterPathBuilderLOSPath()
{
	AutoRegisterPathBuilderFactory_ctor(&PathBuilderLOS_autoRegisterPathBuilderLOSPath, PathingRequestLOS_GetClassType());
	atexit_f(PathBuilderLOS_destroy_autoRegisterPathBuilderLOSPath);
}
}   // namespace f4m_142a66e60

// @f4 0x142a66e80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a66e90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a66e90

// @f4 0x142a66ea0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a66eb0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a66eb0

// @f4 0x142a66ec0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a66ed0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a66ed0

// @f4 0x142bbe7e0
// PathBuilderLOS::`dynamic atexit destructor for 'autoRegisterPathBuilderLOSPath''
namespace f4m_142bbe7f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderLOS_autoRegisterPathBuilderLOSPath;

void PathBuilderLOS_destroy_autoRegisterPathBuilderLOSPath()
{
    PathBuilderLOS_autoRegisterPathBuilderLOSPath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe7f0
