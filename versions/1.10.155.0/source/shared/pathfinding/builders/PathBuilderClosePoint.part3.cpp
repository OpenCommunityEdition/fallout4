#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>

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
