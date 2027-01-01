#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>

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
