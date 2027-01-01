#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142977c40
// BSGeometryListCullingProcess::AppendVirtual   bsgeometrylistcullingprocess.cpp:40
namespace f4m_142977c50 {
class BSGeometry;
struct NiBound;

class NiBoundPtrArray {
public:
    unsigned Add(NiBound* const& bound);

private:
    unsigned char arrayData[0x18];
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
    unsigned GetSize() const { return size; }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
    }

    void EmplaceBack(T value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(value);
    }
};

class NiVisibleArray;

class BSCullingProcess {
public:
    virtual ~BSCullingProcess();
    virtual void AppendVirtual(BSGeometry& geometry);

protected:
    unsigned char cullingData[0x188];
    NiVisibleArray* visibleArray;
    unsigned char visibilityState[8];
};

class BSGeometryListCullingProcess : public BSCullingProcess {
public:
    virtual void AppendVirtual(BSGeometry& geometry);

private:
    BSTArray<BSGeometry*> geometries;
    BSTArray<unsigned> groupStarts;
    BSTArray<unsigned> groupEnds;
    NiBoundPtrArray groupBounds;
    BSTArray<bool> groupFlags;
    NiBound* currentBound;
    unsigned currentGroup;
    bool currentGroupFlag;
    bool collectGroups;
};

// src: PC_PDB_2019 0x142977c50
void BSGeometryListCullingProcess::AppendVirtual(BSGeometry& geometry)
{
    if (collectGroups) {
        if (currentGroup == ~0u) {
            currentGroup = groupStarts.GetSize();
            groupStarts.EmplaceBack(geometries.GetSize());
            groupEnds.EmplaceBack(geometries.GetSize());
            groupBounds.Add(currentBound);
            groupFlags.PushBack(currentGroupFlag);
        } else {
            ++groupEnds[currentGroup];
        }
    }
    geometries.PushBack(&geometry);
    if (visibleArray)
        BSCullingProcess::AppendVirtual(geometry);
}
}   // namespace f4m_142977c50

// @f4 0x142978030
// BSGeometryListCullingProcess::ResetCollectedGeometryArray   bsgeometrylistcullingprocess.cpp:177
namespace f4m_142978040 {
// BSGeometryListCullingProcess_ResetCollectedGeometryArray: 100 bytes.
// Real name (PC_PDB_2019): BSGeometryListCullingProcess::ResetCollectedGeometryArray
// Declaration: void BSGeometryListCullingProcess::ResetCollectedGeometryArray()
// Decorated: ?ResetCollectedGeometryArray@BSGeometryListCullingProcess@@QEAAXXZ
// Original source file: BSMain/BSGeometryListCullingProcess.cpp
// src: PC_PDB_2019 0x142978040

class NiAVObject;

extern "C" {
    bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* self, unsigned int count, unsigned int itemSize);
    bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* self, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
    void Resize(unsigned int newSize) {
        if (size == newSize || capacity >= newSize) {
            size = newSize;
            return;
        }
        bool ok;
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(static_cast<Allocator*>(this), newSize, sizeof(T));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(static_cast<Allocator*>(this), newSize, size, 0, 0, sizeof(T));
        }
        if (ok) {
            size = newSize;
        }
    }
};

class BSGeometryListCullingProcess {
public:
    char pad0[416];
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> pObjectA;

    // src: PC_PDB_2019 0x142978040
    void ResetCollectedGeometryArray();
};

void BSGeometryListCullingProcess::ResetCollectedGeometryArray()
{
    pObjectA.Resize(500);
}
}   // namespace f4m_142978040

// @f4 0x142b51560
// `dynamic initializer for 'BSGeometryListCullingProcess::ms_RTTI''   bsgeometrylistcullingprocess.cpp:24
namespace f4m_142b51570 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGeometryListCullingProcess_ms_RTTI;
extern TypeInfo BSCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGeometryListCullingProcess type by name.  src: STRING "BSGeometryListCullingProcess"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSGeometryListCullingProcess_ms_RTTI, "BSGeometryListCullingProcess", &BSCullingProcess_ms_RTTI);
}
}   // namespace f4m_142b51570
