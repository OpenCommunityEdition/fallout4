#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1407990c0
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::Add<BSPathingLocation,NiPoint3>   bstarray.inl:641
namespace f4m_1407990d0 {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c4a948[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSPathingLocation_ctor(void*, void*);
void* BSPathingLocation_dtor(void*);
void* BSPathingNode_ctor(void*, void*, void*);

int BSTArray_Add(Object* aP0, void* aP1, Object2* apArg1, Tag)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    StackObj20 tmp3;
    int value = aP0->m8;
    tmp.m8 = aP0;
    tmp.m0 = DAT_142c4a948;
    unsigned int result = BSTArrayBase_AddUninitialized(&aP0->m10, &tmp, value, 0x48);
    tmp.m0 = DAT_142c496c8;
    void* value8 = apArg1;
    if (result != -1)
    {
        float value3 = apArg1->m4;
        tmp3.m0 = apArg1->m0;
        float value4 = apArg1->m8;
        tmp3.m4 = value3;
        tmp3.m8 = value4;
        void* result2 = BSPathingLocation_ctor(tmp2, aP1);
        uint64_t idx = result;
        void* target = (uint8_t*)aP0->m0 + idx * 72;
        if (target != 0)
        {
            BSPathingNode_ctor(target, result2, &tmp3);
        }
        BSPathingLocation_dtor(result2);
        value8 = result2;
    }
    BSPathingLocation_dtor(aP1);
    return result;
}
}   // namespace f4m_1407990d0

// @f4 0x140799190
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::ConstructItems<BSPathingLocation,NiPoint3>   bstarray.inl:1366
namespace f4m_1407991a0 {
extern "C" void BSPathingNode_ctor(void* self, void* a, void* b);
extern "C" void BSPathingLocation_dtor(void* self);

struct Cls_1407991a0 {
    void* data;
};

extern "C" void BSTArray_ConstructItems(Cls_1407991a0* self, uint32_t index, uint32_t count, void* a, void* b)
{
    uint8_t* rbx = static_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0x48;
    if (count != 0) {
        uint64_t edi = count;
        do {
            if (rbx != nullptr) {
                BSPathingNode_ctor(rbx, a, b);
            }
            rbx += 0x48;
            --edi;
        } while (edi != 0);
    }
    BSPathingLocation_dtor(a);
}
}   // namespace f4m_1407991a0

// @f4 0x140799200
// AutoRegisterPathBuilderFactory<PathingRequestClosePoint,`anonymous namespace'::PathBuilderClosePointPath>::AutoRegisterPathBuilderFactory<PathingRequestClosePoint,`anonymous namespace'::PathBuilderClo   bspathfind.h:553
namespace f4m_140799210 {
class PathingRequestClosePoint;
namespace { class PathBuilderClosePointPath; }

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

extern const void* DAT_142d01440[];   // vtable of the close-point path builder factory

// Registers a close-point path builder factory under its type id, growing the registry until the insert succeeds.
void** AutoRegisterPathBuilderFactory_ctor(void** self, unsigned int typeId)
{
    *self = (void*)DAT_142d01440;
    const unsigned int key = typeId;
    void* factory = self;
    char* registry = BSTSingletonImplicit_QInstance() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
    return self;
}
}   // namespace f4m_140799210

// @f4 0x1407992d0
// AutoRegisterPathBuilderFactory<PathingRequestClosePoint,`anonymous namespace'::PathBuilderClosePointPath>::`scalar deleting destructor'
namespace f4m_1407992e0 {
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
}   // namespace f4m_1407992e0

// @f4 0x140799320
// BSPathingSolution::AddPathingNode   bspathingsolution.h:417
namespace f4m_140799330 {
struct PositionVector {
    float x;
    float y;
    float z;
};

struct PositionedEntryValue {
    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
    void* unknown10;
    void* unknown18;
    void* reference;
    uint16_t unknown28;
    uint8_t unknown2a;
    uint8_t unknown2b;
};

struct PositionedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

class PositionedEntryOwner;

PositionedEntryValue* BSPathingLocation_ctor(PositionedEntryValue* destination, const PositionedEntryValue* source);
uint32_t BSTArray_Add(PositionedEntryArray* entries, PositionedEntryValue* value, const PositionVector* position);

// src: reasoned name from copying the value and appending it with its position.
uint32_t AddPositionedEntry(PositionedEntryOwner* owner, const PositionedEntryValue* value,
                            const PositionVector& position)
{
    PositionVector coordinates;
    coordinates.x = position.x;
    coordinates.y = position.y;
    coordinates.z = position.z;

    PositionedEntryValue storage;
    PositionedEntryValue* copy = BSPathingLocation_ctor(&storage, value);
    PositionedEntryArray* entries = reinterpret_cast<PositionedEntryArray*>(
        reinterpret_cast<unsigned char*>(owner) + 0x90);
    return BSTArray_Add(entries, copy, &coordinates);
}
}   // namespace f4m_140799330

// @f4 0x140799370
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140799380 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 72);
}
}   // namespace f4m_140799380

// @f4 0x1407993b0
// AutoRegisterPathBuilderFactory<PathingRequestClosePoint,`anonymous namespace'::PathBuilderClosePointPath>::BuildPath   bspathfind.h:563
namespace f4m_1407993c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* ptr, int flags) throw();

struct PathingRequest
{
    virtual void* DeleteThis(unsigned int flags) throw();
    virtual int GetTypeID() const throw();
    volatile long refCount;
};

struct PathingRequestClosePoint : PathingRequest
{
};

struct PathBuilderClosePointPath;
void BSPathingSolution_dtor(PathBuilderClosePointPath* path) throw();

struct PathBuilderClosePointPath
{
    volatile long refCount;
};

struct PathingRequestPtr
{
    PathingRequest* ptr;
};

struct ClosePointRequestPtr
{
    PathingRequestClosePoint* ptr;
    ClosePointRequestPtr(PathingRequestClosePoint* request) : ptr(request)
    {
        if (ptr)
            _InterlockedIncrement((long*)&ptr->refCount);
    }
    ~ClosePointRequestPtr()
    {
        PathingRequestClosePoint* request = ptr;
        if (request && _InterlockedDecrement((long*)&request->refCount) == 0)
            request->DeleteThis(1);
    }
};

struct ClosePointPathPtr
{
    PathBuilderClosePointPath* ptr;
    ClosePointPathPtr(const ClosePointPathPtr& other);
    ~ClosePointPathPtr()
    {
        PathBuilderClosePointPath* path = ptr;
        if (path && _InterlockedDecrement((long*)&path->refCount) == 0) {
            BSPathingSolution_dtor(path);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, path, 0);
        }
    }
};

int PathingRequestClosePoint_GetClassType() throw();
bool PathBuilderClosePointPath_BuildPath(void* builders, const ClosePointRequestPtr& request, ClosePointPathPtr& path) throw();

struct ClosePointPathBuilderFactory
{
    void* vtable;
    char builders;
    bool BuildPath(const PathingRequestPtr& request, ClosePointPathPtr path) throw();
};

// src: reasoned name; owner RTTI AutoRegisterPathBuilderFactory<PathingRequestClosePoint, PathBuilderClosePointPath>, slot 1
bool ClosePointPathBuilderFactory::BuildPath(const PathingRequestPtr& request, ClosePointPathPtr path) throw()
{
    bool result;
    if (request.ptr && request.ptr->GetTypeID() == PathingRequestClosePoint_GetClassType())
        result = PathBuilderClosePointPath_BuildPath(&builders, ClosePointRequestPtr(static_cast<PathingRequestClosePoint*>(request.ptr)), path);
    else
        result = false;
    return result;
}
}   // namespace f4m_1407993c0

// @f4 0x142a66630
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a66640 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a66640

// @f4 0x142a66650
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a66660 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a66660

// @f4 0x142a66670
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathBuilderClosePointPath''   pathbuilderclosepoint.cpp:95
namespace f4m_142a66680 {
extern "C" {
int PathingRequestClosePoint_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* factory, int typeId);
int atexit_f(void* obj);
extern char DAT_145a07648[];
extern char destroy_autoRegisterPathBuilderClosePointPath[];
}

int init_autoRegisterPathBuilderClosePointPath() {
    int typeId = PathingRequestClosePoint_GetClassType();
    AutoRegisterPathBuilderFactory_ctor(DAT_145a07648, typeId);
    return atexit_f(destroy_autoRegisterPathBuilderClosePointPath);
}
}   // namespace f4m_142a66680

// @f4 0x142a666a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a666b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a666b0

// @f4 0x142a666c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a666d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a666d0

// @f4 0x142a666e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a666f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a666f0

// @f4 0x142bbe5e0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathBuilderClosePointPath''
namespace f4m_142bbe5f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07648;

void destroy_autoRegisterPathBuilderClosePointPath_2()
{
    DAT_145a07648 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe5f0
