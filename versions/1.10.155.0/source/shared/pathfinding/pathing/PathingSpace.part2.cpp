#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x14077ba70
// PathingSpace::PathingSpace   pathingspace.cpp:21
namespace f4m_14077ba80 {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct PathingSpace : RC { virtual ~PathingSpace(); void* m10; unsigned int m18; PathingSpace(); };
// src: RTTI
PathingSpace::PathingSpace() : m10(0), m18(0xffffffff) {}
}   // namespace f4m_14077ba80

// @f4 0x14077baa0
// PathingSpace::PathingSpace   pathingspace.cpp:32
namespace f4m_14077bab0 {
struct WorldSpace;

struct Cell
{
    void* vtable;
    uint8_t formState[0x38];
    uint16_t flags;
    uint8_t cellState[0x86];
    WorldSpace* worldSpace;
};

struct PathingReference
{
    uint32_t referenceCount;

    PathingReference() : referenceCount(0) {}
};

struct PathingSpace : PathingReference
{
    enum Kind
    {
        Invalid = -1,
        InteriorCell = 0,
        ExteriorWorld = 1
    };

    virtual ~PathingSpace();
    PathingSpace(WorldSpace* worldSpace, Cell* cell);

    void* space;
    Kind kind;
};

inline PathingSpace::PathingSpace(WorldSpace* worldSpace, Cell* cell)
    : kind(Invalid)
{
    if (worldSpace)
    {
        space = worldSpace;
        kind = PathingSpace::ExteriorWorld;
        return;
    }

    if (!(cell->flags & 1))
    {
        WorldSpace* cellWorld = cell->worldSpace;
        if (cellWorld)
        {
            space = cellWorld;
            kind = PathingSpace::ExteriorWorld;
            return;
        }
    }

    space = cell;
    kind = PathingSpace::InteriorCell;
}

PathingSpace* PathingSpace_ctor(PathingSpace* pathingSpace, WorldSpace* worldSpace, Cell* cell)
{
    pathingSpace->PathingSpace::PathingSpace(worldSpace, cell);
    return pathingSpace;
}
}   // namespace f4m_14077bab0

// @f4 0x14077bb00
// PathingSpace::~PathingSpace   pathingspace.cpp:65
namespace f4m_14077bb10 {
// The destructor of BSPathingSpace: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSPathingSpace {
public:
    virtual ~BSPathingSpace();
};

BSPathingSpace::~BSPathingSpace()
{
}
}   // namespace f4m_14077bb10

// @f4 0x14077bb20
// PathingSpace::GetType   pathingspace.cpp:71
namespace f4m_14077bb30 {
extern "C" void BSCRC32_GenerateCRC(int* out, const char* name, uint32_t a, uint32_t b);

// src: reasoned name — looks up a named pathing-space id.
int PathingSpace_GetType(int unused)
{
    int value = 0;
    BSCRC32_GenerateCRC(&value, "PathingSpace", 0, 0);
    return value;
}
}   // namespace f4m_14077bb30

// @f4 0x14077bb60
// PathingSpace::GetClassType   pathingspace.cpp:78
namespace f4m_14077bb70 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142cfffa8[];

uint32_t PathingSpace_GetClassType()
{
    uint32_t outputValue1;
    outputValue1 = 0;
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(DAT_142cfffa8), 0, 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace f4m_14077bb70

// @f4 0x14077bba0
// PathingSpace::IsEqual   pathingspace.cpp:90
namespace f4m_14077bbb0 {
// src: PC_PDB_2019 0x14077bbb0

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject) {
            RefManager::Release(pObject);
        }
    }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESWorldSpace;
class TESObjectCELL;

class BSPathingSpace
{
public:
    virtual unsigned int QType() const;
    virtual void Unk01();
    virtual void Unk02();
    virtual ~BSPathingSpace();
    virtual bool IsEqual(const BSTSmartPointer<BSPathingSpace>& aspSpace) const = 0;
    volatile long uiRefCount;
};

class PathingSpace : public BSPathingSpace
{
public:
    enum PATHING_SPACE_TYPE
    {
        TYPE_WORLDSPACE = 0,
        TYPE_INTERIOR = 1
    };

    virtual bool IsEqual(const BSTSmartPointer<BSPathingSpace>& aspSpace) const;

    union {
        TESWorldSpace* pWorldSpace;
        TESObjectCELL* pInteriorCell;
    };                              // +0x10
    PATHING_SPACE_TYPE eType;       // +0x18
};

bool PathingSpace::IsEqual(const BSTSmartPointer<BSPathingSpace>& aspSpace) const
{
    bool bResult = false;
    if (aspSpace->QType() == QType()) {
        BSTSmartPointer<PathingSpace> spOther(static_cast<PathingSpace*>(aspSpace.get()));
        bResult = spOther->eType == eType && spOther->pWorldSpace == pWorldSpace;
    }
    return bResult;
}
}   // namespace f4m_14077bbb0

// @f4 0x14077bc40
// PathingSpace::GetFlightMaximumHeightAtPosition   pathingspace.cpp:109
namespace f4m_14077bc50 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

unsigned char TESWorldSpace_GetFlightMaxHeightAtPoint(unsigned __int64);

unsigned char PathingSpace_GetFlightMaximumHeightAtPosition(Object* apThis, void*, void*, Arg3* apArg3)
{
	apArg3->u0 = 0xff7fffff;
	if (apThis->u18 == 1)
	{
	unsigned char r0 = TESWorldSpace_GetFlightMaxHeightAtPoint(apThis->u10);
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14077bc50

// @f4 0x14077bc90
// <lambda_215df5de4ea3b91a4d81e879a9d6ac06>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14077bca0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_215df5de_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077bca0

// @f4 0x14077bd60
// <lambda_950244444dcb463dd78d153fea49a77a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14077bd70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_95024444_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14077bd70

// @f4 0x14077bd80
// <lambda_950244444dcb463dd78d153fea49a77a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14077bd90 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_95024444(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14077bd90

// @f4 0x14077be20
// BSPathingSpace::`scalar deleting destructor'
namespace f4m_14077be30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfff60;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPathingSpace_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfff60;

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
}   // namespace f4m_14077be30

// @f4 0x14077be70
// PathingSpace::`scalar deleting destructor'
namespace f4m_14077be80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfff60;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* PathingSpace_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfff60;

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
}   // namespace f4m_14077be80
