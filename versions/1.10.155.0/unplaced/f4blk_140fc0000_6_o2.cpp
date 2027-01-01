#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include <memory>
#include "MemoryManager.h"
#include <intrin.h>


// 1.10.163: 0x140fc6b88
namespace f4m_140fc6b88 {
struct MissileProjectilePrimaryBase_140fc6b88 {
    virtual ~MissileProjectilePrimaryBase_140fc6b88();
    char pad[0x18];
};

struct MissileProjectileSecondaryBase_140fc6b88 {
    virtual ~MissileProjectileSecondaryBase_140fc6b88();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6b88, public MissileProjectileSecondaryBase_140fc6b88 {
public:
    // src: RTTI 0x140fc6b88
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6b88() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6b88<MissileProjectile>();
}   // namespace f4m_140fc6b88

// 1.10.163: 0x140fc6b94
namespace f4m_140fc6b94 {
struct BSActiveGraphIfInactiveEvent;

// src: RTTI MissileProjectile, reference layout before the active graph event sink
class ProjectileReferencePrefix : public TESForm
{
public:
    BSHandleRefObject handle;
};

// src: RTTI MissileProjectile, active graph event sink destructor
class MissileProjectile : public ProjectileReferencePrefix, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    virtual ~MissileProjectile();
};

MissileProjectile::~MissileProjectile()
{
}
}   // namespace f4m_140fc6b94

// 1.10.163: 0x140fc6ba0
namespace f4m_140fc6ba0 {
struct MissileProjectilePrimaryBase_140fc6ba0 {
    virtual ~MissileProjectilePrimaryBase_140fc6ba0();
    char pad[0x30];
};

struct MissileProjectileSecondaryBase_140fc6ba0 {
    virtual ~MissileProjectileSecondaryBase_140fc6ba0();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6ba0, public MissileProjectileSecondaryBase_140fc6ba0 {
public:
    // src: RTTI 0x140fc6ba0
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6ba0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6ba0<MissileProjectile>();
}   // namespace f4m_140fc6ba0

// 1.10.163: 0x140fc6bac
namespace f4m_140fc6bac {
struct MissileProjectilePrimaryBase_140fc6bac {
    virtual ~MissileProjectilePrimaryBase_140fc6bac();
    char pad[0x38];
};

struct MissileProjectileSecondaryBase_140fc6bac {
    virtual ~MissileProjectileSecondaryBase_140fc6bac();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6bac, public MissileProjectileSecondaryBase_140fc6bac {
public:
    // src: RTTI 0x140fc6bac
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6bac() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6bac<MissileProjectile>();
}   // namespace f4m_140fc6bac

// 1.10.163: 0x140fc6bb8
namespace f4m_140fc6bb8 {
// src: TESObjectREFR base order. Model the subobjects preceding the graph holder.
struct ProjectileReferencePrefix : TESForm
{
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
};

// src: RTTI MissileProjectile, IAnimationGraphManagerHolder destructor override
class MissileProjectile : public ProjectileReferencePrefix, public IAnimationGraphManagerHolder
{
public:
    virtual ~MissileProjectile();
};

// Q14: Instantiate construction so the secondary destructor thunk is emitted.
template class std::allocator<MissileProjectile>;
}   // namespace f4m_140fc6bb8

// 1.10.163: 0x140fc6bc4
namespace f4m_140fc6bc4 {
struct MissileProjectilePrimaryBase_140fc6bc4 {
    virtual ~MissileProjectilePrimaryBase_140fc6bc4();
    char pad[0x48];
};

struct MissileProjectileSecondaryBase_140fc6bc4 {
    virtual ~MissileProjectileSecondaryBase_140fc6bc4();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6bc4, public MissileProjectileSecondaryBase_140fc6bc4 {
public:
    // src: RTTI 0x140fc6bc4
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6bc4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6bc4<MissileProjectile>();
}   // namespace f4m_140fc6bc4

// 1.10.163: 0x140fc6bd0
namespace f4m_140fc6bd0 {
struct MissileProjectilePrimaryBase_140fc6bd0 {
    virtual ~MissileProjectilePrimaryBase_140fc6bd0();
    char pad[0x50];
};

struct MissileProjectileSecondaryBase_140fc6bd0 {
    virtual ~MissileProjectileSecondaryBase_140fc6bd0();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6bd0, public MissileProjectileSecondaryBase_140fc6bd0 {
public:
    // src: RTTI 0x140fc6bd0
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6bd0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6bd0<MissileProjectile>();
}   // namespace f4m_140fc6bd0
