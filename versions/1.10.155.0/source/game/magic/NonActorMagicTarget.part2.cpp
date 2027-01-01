#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c782d0
// NonActorMagicTarget::NonActorMagicTarget   nonactormagictarget.cpp:27
namespace f4m_140c782e0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// Something magic effects can be applied to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MagicTarget {
public:
    MagicTarget() : effects(0), dirty(false) {}
    virtual ~MagicTarget();

    void* effects;
    bool dirty;
};

class TESObjectREFR;

// Magic effects on an object that is not an actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NonActorMagicTarget : public BSExtraData, public MagicTarget {
public:
    NonActorMagicTarget();

    ~NonActorMagicTarget();
    TESObjectREFR* ref;
    BSTArray effectList;
    bool processing;
};

// src: modding community (Buffout 4 PDB)
NonActorMagicTarget::NonActorMagicTarget() : BSExtraData(0x32), processing(false)
{
    ref = 0;
}
}   // namespace f4m_140c782e0

// @f4 0x140c78340
// NonActorMagicTarget::NonActorMagicTarget   nonactormagictarget.cpp:33
namespace f4m_140c78350 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// Something magic effects can be applied to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MagicTarget {
public:
    MagicTarget() : effects(0), dirty(false) {}
    virtual ~MagicTarget();

    void* effects;
    bool dirty;
};

class TESObjectREFR;

// Magic effects on an object that is not an actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NonActorMagicTarget : public BSExtraData, public MagicTarget {
public:
    NonActorMagicTarget(TESObjectREFR* ref);

    ~NonActorMagicTarget();
    TESObjectREFR* ref;
    BSTArray effectList;
    bool processing;
};

// src: modding community (Buffout 4 PDB)
NonActorMagicTarget::NonActorMagicTarget(TESObjectREFR* ref) : BSExtraData(0x32), processing(false)
{
    this->ref = ref;
}
}   // namespace f4m_140c78350
