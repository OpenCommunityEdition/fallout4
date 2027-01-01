#pragma once
#include <functional>
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSTArrayHeapAllocator;
class NiRTTI;
template <class T> class NiPointer;
namespace NVFlex { class DebrisInstanceData; class DebrisInstanceDataOwner; struct DebrisData; }

namespace NVFlex {

struct DebrisData {
    float transform[12];  // 0x0
    float previousTransform[12];  // 0x30
    NiPoint2 uvOffset;  // 0x60
    NiPoint2 uvScale;  // 0x68
    NiColorA specular;  // 0x70
    NiColorA emissive;  // 0x80
};

class DebrisInstanceData : public NiRefObject {
public:
    typedef BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> DebrisDataArray;
private:
    DebrisInstanceData(const NVFlex::DebrisInstanceData &);
public:
    DebrisInstanceData();
    virtual ~DebrisInstanceData();
    bool QEmpty() const;
    unsigned int Write(std::function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &)> writer);
    void Read(std::function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &)> reader) const;
private:
    NVFlex::DebrisInstanceData & operator=(const NVFlex::DebrisInstanceData &);
    virtual void DeleteThis();
    BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> m_array;  // 0x10
    NiPointer<NVFlex::DebrisInstanceDataOwner> m_owner;  // 0x28
};

class DebrisInstanceDataOwner : public BSGeometry {
public:
    typedef BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator> DebrisInstanceDataArray;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    DebrisInstanceDataOwner();
    virtual ~DebrisInstanceDataOwner();
protected:
    NiPointer<NVFlex::DebrisInstanceData> CreateInstanceData();
    void RecycleInstanceData(NVFlex::DebrisInstanceData * data);
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator> m_instanceDataPool;  // 0x160
};

}  // namespace NVFlex
