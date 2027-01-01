#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1416b0b20
// BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>,IAnimationStanceData>::Create   bstcreatefactory.h:110
namespace f4m_1416b0b30 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator&);
extern void BSTArrayBase_ctor(BSTArrayBase&);

template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(allocator);
        BSTArrayBase_ctor(elements);
    }
    ~BSTArray();
};
template<class K, class V> struct BSTTuple;
template<class T> class AnimationStanceFireLocationData;
template<class T> class AnimationStanceNodeLocationData;
struct AnimationBoneTransform;
class __declspec(novtable) IAnimationStanceData {
    unsigned refCount;
public:
    IAnimationStanceData() : refCount(0) {}
    virtual ~IAnimationStanceData();
};
template<class T> class AnimationStanceData : public IAnimationStanceData {
    BSTArray<BSTTuple<unsigned, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<unsigned, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
public:
    virtual ~AnimationStanceData();
};
template<class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};
template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};
typedef AnimationStanceData<AnimationBoneTransform> BoneStanceData;
template<>
// src: PC_PDB_2019 0x1416b0b30
IAnimationStanceData* BSTDerivedCreator<BoneStanceData, IAnimationStanceData>::Create() const
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BoneStanceData), 0, false);
    return new (storage) BoneStanceData;
}
}   // namespace f4m_1416b0b30
