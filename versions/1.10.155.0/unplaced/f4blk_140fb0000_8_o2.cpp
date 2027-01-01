#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"


// 1.10.163: 0x140fb8548
namespace f4m_140fb8548 {
// src: RTTI FlameProjectile, TESForm and BSHandleRefObject subobjects
// Only the two bases involved in the destructor adjustment are shown.
class FlameProjectile : public TESForm, public BSHandleRefObject
{
public:
    FlameProjectile();
    virtual ~FlameProjectile();
};

// src: PC_PDB_2019 0x140fb8548
// The secondary table uses the adjusting entry for the virtual destructor.
FlameProjectile::FlameProjectile()
{
}
}   // namespace f4m_140fb8548

// 1.10.163: 0x140fb8554
namespace f4m_140fb8554 {
struct FlameProjectilePrimaryBase_140fb8554 {
    virtual ~FlameProjectilePrimaryBase_140fb8554();
    char pad[0x28];
};

struct FlameProjectileSecondaryBase_140fb8554 {
    virtual ~FlameProjectileSecondaryBase_140fb8554();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8554, public FlameProjectileSecondaryBase_140fb8554 {
public:
    // src: RTTI 0x140fb8554
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8554() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8554<FlameProjectile>();
}   // namespace f4m_140fb8554

// 1.10.163: 0x140fb8560
namespace f4m_140fb8560 {
struct FlameProjectilePrimaryBase_140fb8560 {
    virtual ~FlameProjectilePrimaryBase_140fb8560();
    char pad[0x30];
};

struct FlameProjectileSecondaryBase_140fb8560 {
    virtual ~FlameProjectileSecondaryBase_140fb8560();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8560, public FlameProjectileSecondaryBase_140fb8560 {
public:
    // src: RTTI 0x140fb8560
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8560() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8560<FlameProjectile>();
}   // namespace f4m_140fb8560

// 1.10.163: 0x140fb856c
namespace f4m_140fb856c {
struct FlameProjectilePrimaryBase_140fb856c {
    virtual ~FlameProjectilePrimaryBase_140fb856c();
    char pad[0x38];
};

struct FlameProjectileSecondaryBase_140fb856c {
    virtual ~FlameProjectileSecondaryBase_140fb856c();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb856c, public FlameProjectileSecondaryBase_140fb856c {
public:
    // src: RTTI 0x140fb856c
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb856c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb856c<FlameProjectile>();
}   // namespace f4m_140fb856c

// 1.10.163: 0x140fb8578
namespace f4m_140fb8578 {
struct FlameProjectilePrimaryBase_140fb8578 {
    virtual ~FlameProjectilePrimaryBase_140fb8578();
    char pad[0x40];
};

struct FlameProjectileSecondaryBase_140fb8578 {
    virtual ~FlameProjectileSecondaryBase_140fb8578();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8578, public FlameProjectileSecondaryBase_140fb8578 {
public:
    // src: RTTI 0x140fb8578
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8578() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8578<FlameProjectile>();
}   // namespace f4m_140fb8578

// 1.10.163: 0x140fb8584
namespace f4m_140fb8584 {
struct FlameProjectilePrimaryBase_140fb8584 {
    virtual ~FlameProjectilePrimaryBase_140fb8584();
    char pad[0x48];
};

struct FlameProjectileSecondaryBase_140fb8584 {
    virtual ~FlameProjectileSecondaryBase_140fb8584();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8584, public FlameProjectileSecondaryBase_140fb8584 {
public:
    // src: RTTI 0x140fb8584
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8584() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8584<FlameProjectile>();
}   // namespace f4m_140fb8584

// 1.10.163: 0x140fb8590
namespace f4m_140fb8590 {
struct FlameProjectilePrimaryBase_140fb8590 {
    virtual ~FlameProjectilePrimaryBase_140fb8590();
    char pad[0x50];
};

struct FlameProjectileSecondaryBase_140fb8590 {
    virtual ~FlameProjectileSecondaryBase_140fb8590();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8590, public FlameProjectileSecondaryBase_140fb8590 {
public:
    // src: RTTI 0x140fb8590
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8590() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8590<FlameProjectile>();
}   // namespace f4m_140fb8590
