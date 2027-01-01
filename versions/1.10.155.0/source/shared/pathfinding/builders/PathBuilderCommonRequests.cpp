#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"

// @f4 0x140799950
// `anonymous namespace'::BuildZeroLengthPath   pathbuildercommonrequests.cpp:34
namespace f4m_140799960 {
// A point (three floats) passed by value.
struct P9960Point {
    float x;   // 00
    float y;   // 04
    float z;   // 08

    P9960Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

// A key made from a name (0x30 bytes).
struct P9960Key {
    char unk00[0x30];   // 00
};

// The object being reset: a part at +0x08 and the point table at +0x90.
struct P9960Target {
    char unk00[0x08];    // 00
    char part[0x88];     // 08
    char points[0x08];   // 90
};

// What the visitor captures: the source object (its name at +0x10).
struct P9960Capture {
    char* source;   // 00
};

extern float NiPoint3_ZERO;  // the default point's x
extern float DAT_145c08da4;  // the default point's y
extern float DAT_145c08da8;  // the default point's z

void* BSPathingLocation_ctor(P9960Key* key, const void* name);                 // makes a key from a name
void BSTArray_Add(void* part, void* key);                            // clears the part's entry for a key
void BSPathingSolution_SetLoadedVirtualNodeIndices(P9960Target* target, uint32_t unk1, uint32_t unk2); // refreshes the target
void BSTArray_Add_2(void* points, void* key, P9960Point* point);       // sets the point for a key

// src: reasoned name (a capturing visitor; the real name is not known yet).
// Clears the target's entries for the source's name twice, refreshes the target, then sets the name's point to the
// default point twice. Always continues.
bool BuildZeroLengthPath_f(P9960Capture* capture, P9960Target** target)
{
    const void* name = capture->source + 0x10;
    P9960Key key;
    P9960Target* object = *target;
    BSTArray_Add(object->part, BSPathingLocation_ctor(&key, name));
    object = *target;
    BSTArray_Add(object->part, BSPathingLocation_ctor(&key, name));
    BSPathingSolution_SetLoadedVirtualNodeIndices(*target, 0, 1);
    {
        object = *target;
        P9960Point point(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
        BSTArray_Add_2(object->points, BSPathingLocation_ctor(&key, name), &point);
    }
    {
        object = *target;
        P9960Point point(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
        BSTArray_Add_2(object->points, BSPathingLocation_ctor(&key, name), &point);
    }
    return true;
}
}   // namespace f4m_140799960

// @f4 0x140799aa0
// AutoRegisterPathBuilderFactory<PathingRequest,`anonymous namespace'::PathBuilderPathingRequest>::AutoRegisterPathBuilderFactory<PathingRequest,`anonymous namespace'::PathBuilderPathingRequest>   bspathfind.h:553
namespace f4m_140799ab0 {
extern const unsigned char DAT_142d01470[];

struct IPathBuilderFactoryBase
{
    const void* vftable;
};

// One slot of the factory scatter table: identifier -> factory, chained to the next slot.
struct PathBuilderFactoryEntry
{
    unsigned int identifier;
    const IPathBuilderFactoryBase* factory;
    PathBuilderFactoryEntry* next;
};

// BSTStaticHashMapBase<unsigned int, const IPathBuilderFactoryBase*, 64>: inline storage, table header, entries.
struct PathBuilderFactoryMap
{
    PathBuilderFactoryEntry staticEntries[64];
    unsigned int padding;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    PathBuilderFactoryEntry* sentinel;
    PathBuilderFactoryEntry* entries;
};

struct NoOpPreviousValueFunctor
{
};

extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BSCRC32_GenerateCRC(unsigned int* aiCRC, unsigned int aData, unsigned int aiCRCStart);
extern "C" bool BSTScatterTableKernel_SetAt(PathBuilderFactoryMap* map, PathBuilderFactoryEntry* entries, unsigned int hash,
                              const unsigned int* key, const IPathBuilderFactoryBase* const* value,
                              NoOpPreviousValueFunctor* previous);
extern "C" void BSTScatterTableBase_Rehash(PathBuilderFactoryMap* map);

struct AutoRegisterPathBuilderFactory
{
    const void* vftable;

    AutoRegisterPathBuilderFactory(unsigned int aIdentifier);
};

// src: PC_PDB_2019 0x140799ab0
AutoRegisterPathBuilderFactory::AutoRegisterPathBuilderFactory(unsigned int aIdentifier)
{
    unsigned int identifier = aIdentifier;
    vftable = DAT_142d01470;
    const IPathBuilderFactoryBase* factory = reinterpret_cast<const IPathBuilderFactoryBase*>(this);
    PathBuilderFactoryMap* map = reinterpret_cast<PathBuilderFactoryMap*>(static_cast<uint8_t*>(BSTSingletonImplicit_QInstance()) + 8);

    unsigned int crc;
    BSCRC32_GenerateCRC(&crc, identifier, 0);
    unsigned int hash = crc;

    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, &aIdentifier, &factory, &previous))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140799ab0

// @f4 0x140799b60
// AutoRegisterPathBuilderFactory<PathingRequestRotate,`anonymous namespace'::PathBuilderRotatePath>::AutoRegisterPathBuilderFactory<PathingRequestRotate,`anonymous namespace'::PathBuilderRotatePath>   bspathfind.h:553
namespace f4m_140799b70 {
// The builder table the factory registers into; only the fields the factory
// touches are modelled.  src: reasoned name
struct PathBuilderBase {
    char pad00[4];       // 0x000
    uint32_t mask;       // 0x004
    uint32_t count;      // 0x008
    char pad0c[4];       // 0x00c
    void* head;          // 0x010
    char pad18[0x600];   // 0x018
    void* buckets;       // 0x618
};

// The registered path-builder factory object.  src: RTTI (class key)
struct PathingFactory {
    void* vtable;        // 0x000
};

extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt(PathBuilderBase* self, void* buckets, uint32_t hash,
                              const int* key, void** owner, uint8_t* flag);
extern "C" void BSTScatterTableBase_Rehash(PathBuilderBase* self);
extern "C" char DAT_142d014a0[];

// Registers the path-builder factory in the global builder table and returns it.
// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>)
PathingFactory* AutoRegisterPathBuilderFactory_ctor(PathingFactory* self, int kind)
{
    int key = kind;
    self->vtable = DAT_142d014a0;
    void* owner = self;

    PathBuilderBase* base = (PathBuilderBase*)((char*)BSTSingletonImplicit_QInstance() + 8);

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, (uint32_t)key, 0);
    uint32_t id = hash;

    uint8_t flag;
    while (!BSTScatterTableKernel_SetAt(base, base->buckets, id, &kind, &owner, &flag))
        BSTScatterTableBase_Rehash(base);

    return self;
}
}   // namespace f4m_140799b70

// @f4 0x140799c20
// AutoRegisterPathBuilderFactory<PathingRequestStopMoving,`anonymous namespace'::PathBuilderStopMovingPath>::AutoRegisterPathBuilderFactory<PathingRequestStopMoving,`anonymous namespace'::PathBuilderSto   bspathfind.h:553
namespace f4m_140799c30 {
// src: PC_PDB_2019 0x140799c30

class PathingRequestStopMoving {};

class IPathBuilderFactoryBase {
public:
    void* vftable;
};

namespace {
class PathBuilderStopMovingPath {};
}

struct PathBuilderFactoryEntry;

struct PathBuilderFactoryScatterTable {
    struct NoOpPreviousValueFunctor {};

    uint8_t pad00[0x618];
    PathBuilderFactoryEntry* pEntries;
};

struct PathBuilderFactoryManager {
    uint8_t pad00[8];
    PathBuilderFactoryScatterTable kTable;
};

extern "C" {
extern void* DAT_142d01488[];
PathBuilderFactoryManager* BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(
    PathBuilderFactoryScatterTable* apTable,
    PathBuilderFactoryEntry* apEntries,
    uint32_t auiHash,
    const uint32_t& arKey,
    const IPathBuilderFactoryBase* const& arValue,
    PathBuilderFactoryScatterTable::NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash(PathBuilderFactoryScatterTable* apTable);
void BSCRC32_GenerateCRC(uint32_t& arCRC, uint32_t aData, uint32_t aSeed);
}

template <class TRequest, class TBuilder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, public TBuilder {
public:
    AutoRegisterPathBuilderFactory(unsigned int aIdentifier);
};

// src: PC_PDB_2019 0x140799c30
template <>
AutoRegisterPathBuilderFactory<PathingRequestStopMoving, PathBuilderStopMovingPath>::AutoRegisterPathBuilderFactory(unsigned int aIdentifier) {
    vftable = DAT_142d01488;
    uint32_t uiId = aIdentifier;
    const IPathBuilderFactoryBase* pFactory = this;
    PathBuilderFactoryScatterTable* pTable = &BSTSingletonImplicit_QInstance()->kTable;
    uint32_t uiCRC;
    BSCRC32_GenerateCRC(uiCRC, uiId, 0);
    uint32_t uiHash = uiCRC;
    PathBuilderFactoryScatterTable::NoOpPreviousValueFunctor kFunctor;
    while (!BSTScatterTableKernel_SetAt(pTable, pTable->pEntries, uiHash, aIdentifier, pFactory, kFunctor)) {
        BSTScatterTableBase_Rehash(pTable);
    }
}
}   // namespace f4m_140799c30

// @f4 0x140799d90
// AutoRegisterPathBuilderFactory<PathingRequest,`anonymous namespace'::PathBuilderPathingRequest>::`scalar deleting destructor'
namespace f4m_140799da0 {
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
}   // namespace f4m_140799da0

// @f4 0x140799de0
// AutoRegisterPathBuilderFactory<PathingRequestRotate,`anonymous namespace'::PathBuilderRotatePath>::`scalar deleting destructor'
namespace f4m_140799df0 {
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
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140799df0

// @f4 0x140799e30
// AutoRegisterPathBuilderFactory<PathingRequestStopMoving,`anonymous namespace'::PathBuilderStopMovingPath>::`scalar deleting destructor'
namespace f4m_140799e40 {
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
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor_3(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140799e40

// @f4 0x140799ea0
// AutoRegisterPathBuilderFactory<PathingRequest,`anonymous namespace'::PathBuilderPathingRequest>::BuildPath   bspathfind.h:563
namespace f4m_140799eb0 {
extern unsigned DAT_1438cce00;  // src: PC_PDB_2019, uiinitFence

// src: PC_PDB_2019
class MemoryManager {
public:
    void Deallocate(void* memory, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* storage, unsigned* initFence) throw();

    friend class BSPathingSolution;
};

extern MemoryManager DAT_1438cc980;  // src: PC_PDB_2019, cbuffer

// src: RTTI
class BSPathingRequest {
public:
    virtual ~BSPathingRequest() throw();
    virtual unsigned QClassType() const throw();  // src: reasoned name for the virtual type query

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

protected:
    long refCount;  // src: reasoned name from intrusive reference counting
};

// src: PC_PDB_2019
class PathingRequest : public BSPathingRequest {
public:
    long DecRefCount() { return _InterlockedExchangeAdd(&refCount, -1) - 1; }
};

extern "C" unsigned PathingRequest_GetClassType() throw();

// src: PC_PDB_2019
class BSPathingSolution {
public:
    ~BSPathingSolution() throw();

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

    static void operator delete(void* memory) throw() {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, false);
    }

private:
    long refCount;  // src: reasoned name from intrusive reference counting
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* ptr) {
        if (ptr) {
            ptr->IncRefCount();
        }
    }

    template <class T>
    static void Release(T* ptr) {
        if (ptr && ptr->DecRefCount() == 0) {
            delete ptr;
        }
    }
};

// src: PC_PDB_2019
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* ptr) throw() : pPtr(ptr) { RefCount::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr) {
        RefCount::Acquire(pPtr);
    }
    ~BSTSmartPointer() throw() { RefCount::Release(pPtr); }

    T* get() const { return pPtr; }

private:
    T* pPtr;
};

// src: PC_PDB_2019
class BSPathBuilder {
public:
    BSPathBuilder(const BSTSmartPointer<BSPathingRequest>& request,
                  const BSTSmartPointer<BSPathingSolution>& solution) throw();
    virtual ~BSPathBuilder() throw();
    virtual bool BuildPath() throw();

private:
    // The builder owns this state. Its fields are accessed by its out-of-line members.
    std::aligned_storage<0x58, 8>::type state;
};

namespace {
// src: PC_PDB_2019
class PathBuilderPathingRequest {
protected:
    bool BuildPath(const BSTSmartPointer<PathingRequest>& request,
                   const BSTSmartPointer<BSPathingSolution>& solution) const throw() {
        BSPathBuilder builder(request.get(), solution);
        return builder.BuildPath();
    }
};
}  // namespace

// src: RTTI
class IPathBuilderFactoryBase {
public:
    virtual ~IPathBuilderFactoryBase();
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                           BSTSmartPointer<BSPathingSolution> aspRetSolution) const throw() = 0;
};

// src: PC_PDB_2019
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, private Builder {
public:
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                           BSTSmartPointer<BSPathingSolution> aspRetSolution) const throw();
};

// src: PC_PDB_2019 0x140799eb0
template <>
bool AutoRegisterPathBuilderFactory<PathingRequest, PathBuilderPathingRequest>::BuildPath(
    const BSTSmartPointer<BSPathingRequest>& aspRequest,
    BSTSmartPointer<BSPathingSolution> aspRetSolution) const throw() {
    bool builtPath;
    if (aspRequest.get() && aspRequest.get()->QClassType() == PathingRequest_GetClassType()) {
        BSTSmartPointer<PathingRequest> request(static_cast<PathingRequest*>(aspRequest.get()));
        builtPath = PathBuilderPathingRequest::BuildPath(request, aspRetSolution);
    } else {
        builtPath = false;
    }
    return builtPath;
}
}   // namespace f4m_140799eb0

// @f4 0x14079a1d0
// `anonymous namespace'::PathBuilderPathingRequest::BuildPath   pathbuildercommonrequests.cpp:26
namespace f4m_14079a1e0 {
// A navigation request object: vtable at +0, intrusive count at +8.
struct NavTarget {
    virtual ~NavTarget() {}
    volatile long refCount;
};

// Holds one reference to a NavTarget for the duration of a scope.
struct NavRef {
    NavTarget* ptr;

    NavRef(NavTarget* p) : ptr(p) {
        if (p) _InterlockedIncrement(&p->refCount);
    }
    ~NavRef() {
        NavTarget* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) delete p;
    }
};

// Stand-in for the stack-local path builder object.
struct PathBuilderLocal {
    void* vtable;
    void* base00;
    void* base08;
    void* base10;
    void* base18;
    void* base20;
    void* base28;
    NavTarget* source;
    void* goal;
    void* field48;
    uint32_t field50;
    uint32_t field54;
    void* field58;
};

extern "C" void BSPathBuilder_ctor(void* builder, NavRef* source, void* goal);
extern "C" bool BSPathBuilder_BuildPath(void* builder);
extern "C" void BSPathBuilder_dtor(void* builder);

bool PathBuilderPathingRequest_BuildPath(void* self, NavTarget** source, void* goal) {
    PathBuilderLocal builder;
    {
        NavRef held(*source);
        BSPathBuilder_ctor(&builder, &held, goal);
    }
    bool ok = BSPathBuilder_BuildPath(&builder);
    BSPathBuilder_dtor(&builder);
    return ok;
}
}   // namespace f4m_14079a1e0

// @f4 0x14079a240
// `anonymous namespace'::PathBuilderRotatePath::BuildPath   pathbuildercommonrequests.cpp:67
namespace f4m_14079a250 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
};


unsigned char BuildZeroLengthPath_f(void*, void*, void*);

int PathBuilderRotatePath_BuildPath(void* apArg1, Object* apArg2, void* apArg3)
{
    Object3* tmp;
    tmp = (Object3*)apArg2->m0;
    Object2* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->m8);
        value2 = (Object2*)tmp;
    }
    unsigned char result = BuildZeroLengthPath_f(&tmp, apArg3, apArg3);
    if (value2 != 0)
    {
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            tmp->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_14079a250

// @f4 0x14079a2a0
// `anonymous namespace'::PathBuilderStopMovingPath::BuildPath   pathbuildercommonrequests.cpp:57
namespace f4m_14079a2b0 {
extern "C" bool BuildZeroLengthPath_f(void* self, void* arg);

struct RefCounted_14079a2b0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_14079a2b0 {
    RefCounted_14079a2b0* ptr;
};

extern "C" uint8_t PathBuilderStopMovingPath_BuildPath(Cls_14079a2b0* self, void* arg, void* r8)
{
    RefCounted_14079a2b0* rbx = *static_cast<RefCounted_14079a2b0**>(arg);
    RefCounted_14079a2b0* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
        rbx = local;
    }
    uint8_t edi = BuildZeroLengthPath_f(&local, r8);
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            RefCounted_14079a2b0* p = local;
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    return edi;
}
}   // namespace f4m_14079a2b0

// @f4 0x142a66700
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a66710 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a66710

// @f4 0x142a66720
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a66730 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a66730

// @f4 0x142a66740
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathBuilderPathingRequest''   pathbuildercommonrequests.cpp:73
namespace f4m_142a66750 {
// Static registration of the pathing request builder factory: it asks for the
// class id of PathingRequest, builds the registrar object, and hands the
// registrar's teardown to the runtime's exit table.
uint32_t PathingRequest_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_2(void* registrar, uint32_t classID);
int atexit_f(void* teardown);

extern unsigned char DAT_145a07668[];
extern unsigned char destroy_autoRegisterPathBuilderPathingRequest[];

// src: reasoned name (dynamic initializer of the AutoRegisterPathBuilderFactory
// object for PathingRequest; RTTI names the registered builder class)
int RegisterPathingRequestBuilderFactory()
{
    uint32_t classID = PathingRequest_GetClassType();
    AutoRegisterPathBuilderFactory_ctor_2(DAT_145a07668, classID);
    return atexit_f(destroy_autoRegisterPathBuilderPathingRequest);
}
}   // namespace f4m_142a66750

// @f4 0x142a66770
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathBuilderRotatePath''   pathbuildercommonrequests.cpp:75
namespace f4m_142a66780 {
extern char DAT_145a07678;
int PathingRequestRotate_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* apThis, int aiValue);
void destroy_autoRegisterPathBuilderRotatePath();
int atexit_f(void (*apFunc)());

void init_autoRegisterPathBuilderRotatePath()
{
	AutoRegisterPathBuilderFactory_ctor(&DAT_145a07678, PathingRequestRotate_GetClassType());
	atexit_f(destroy_autoRegisterPathBuilderRotatePath);
}
}   // namespace f4m_142a66780

// @f4 0x142a667a0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathBuilderStopMovingPath''   pathbuildercommonrequests.cpp:74
namespace f4m_142a667b0 {
extern char DAT_145a07670;
int PathingRequestStopMoving_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_3(void* apThis, int aiValue);
void destroy_autoRegisterPathBuilderStopMovingPath();
int atexit_f(void (*apFunc)());

void init_autoRegisterPathBuilderStopMovingPath()
{
	AutoRegisterPathBuilderFactory_ctor_3(&DAT_145a07670, PathingRequestStopMoving_GetClassType());
	atexit_f(destroy_autoRegisterPathBuilderStopMovingPath);
}
}   // namespace f4m_142a667b0

// @f4 0x142a667d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a667e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a667e0

// @f4 0x142a667f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a66800 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a66800

// @f4 0x142a66810
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a66820 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a66820

// @f4 0x142bbe5f0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathBuilderPathingRequest''
namespace f4m_142bbe600 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07668;

void destroy_autoRegisterPathBuilderPathingRequest_2()
{
    DAT_145a07668 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe600

// @f4 0x142bbe600
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathBuilderRotatePath''
namespace f4m_142bbe610 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07678;

void destroy_autoRegisterPathBuilderRotatePath()
{
    DAT_145a07678 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe610

// @f4 0x142bbe610
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathBuilderStopMovingPath''
namespace f4m_142bbe620 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07670;

void destroy_autoRegisterPathBuilderStopMovingPath()
{
    DAT_145a07670 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe620
