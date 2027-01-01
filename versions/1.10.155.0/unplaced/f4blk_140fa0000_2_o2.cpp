#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"


// 1.10.163: 0x140fa2c60
namespace f4m_140fa2c60 {
struct ArrowProjectilePrimaryBase_140fa2c60 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c60();
    char pad[0x18];
};

struct ArrowProjectileSecondaryBase_140fa2c60 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c60();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c60, public ArrowProjectileSecondaryBase_140fa2c60 {
public:
    // src: RTTI 0x140fa2c60
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c60() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c60<ArrowProjectile>();
}   // namespace f4m_140fa2c60

// 1.10.163: 0x140fa2c6c
namespace f4m_140fa2c6c {
struct BSActiveGraphIfInactiveEvent;

// src: RTTI ArrowProjectile, primary form and graph event sink
// Only the reference prefix preceding the graph event sink is needed here.
class ProjectileForm : public TESForm
{
public:
    BSHandleRefObject handle;
};

class Projectile : public ProjectileForm, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    Projectile();
    virtual ~Projectile();
};

class ArrowProjectile : public Projectile
{
public:
    ArrowProjectile();
    virtual ~ArrowProjectile();
};

ArrowProjectile::ArrowProjectile()
{
}
}   // namespace f4m_140fa2c6c

// 1.10.163: 0x140fa2c78
namespace f4m_140fa2c78 {
struct ArrowProjectilePrimaryBase_140fa2c78 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c78();
    char pad[0x30];
};

struct ArrowProjectileSecondaryBase_140fa2c78 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c78();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c78, public ArrowProjectileSecondaryBase_140fa2c78 {
public:
    // src: RTTI 0x140fa2c78
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c78() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c78<ArrowProjectile>();
}   // namespace f4m_140fa2c78

// 1.10.163: 0x140fa2c84
namespace f4m_140fa2c84 {
struct ArrowProjectilePrimaryBase_140fa2c84 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c84();
    char pad[0x38];
};

struct ArrowProjectileSecondaryBase_140fa2c84 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c84();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c84, public ArrowProjectileSecondaryBase_140fa2c84 {
public:
    // src: RTTI 0x140fa2c84
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c84() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c84<ArrowProjectile>();
}   // namespace f4m_140fa2c84

// 1.10.163: 0x140fa2c90
namespace f4m_140fa2c90 {
struct ArrowProjectilePrimaryBase_140fa2c90 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c90();
    char pad[0x40];
};

struct ArrowProjectileSecondaryBase_140fa2c90 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c90();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c90, public ArrowProjectileSecondaryBase_140fa2c90 {
public:
    // src: RTTI 0x140fa2c90
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c90() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c90<ArrowProjectile>();
}   // namespace f4m_140fa2c90

// 1.10.163: 0x140fa2c9c
namespace f4m_140fa2c9c {
struct ArrowProjectilePrimaryBase_140fa2c9c {
    virtual ~ArrowProjectilePrimaryBase_140fa2c9c();
    char pad[0x48];
};

struct ArrowProjectileSecondaryBase_140fa2c9c {
    virtual ~ArrowProjectileSecondaryBase_140fa2c9c();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c9c, public ArrowProjectileSecondaryBase_140fa2c9c {
public:
    // src: RTTI 0x140fa2c9c
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c9c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c9c<ArrowProjectile>();
}   // namespace f4m_140fa2c9c

// 1.10.163: 0x140fa2ca8
namespace f4m_140fa2ca8 {
// src: RTTI and TESObjectREFR layout. Only the primary and ActorValueOwner
// vtables participate in this destructor adjustment. Keep the intervening
// subobjects in their original order.
class ProjectileForm : public TESForm
{
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
    IAnimationGraphManagerHolder graphHolder;
    IKeywordFormBase keywordForm;
};

static_assert(sizeof(ProjectileForm) == 0x58, "ActorValueOwner base offset");

// src: RTTI, ArrowProjectile scalar deleting destructor for ActorValueOwner.
class ArrowProjectile : public ProjectileForm, public ActorValueOwner
{
public:
    ArrowProjectile();
    virtual ~ArrowProjectile();
};

// The constructor installs the secondary vtable with its adjusting destructor.
ArrowProjectile::ArrowProjectile()
{}
}   // namespace f4m_140fa2ca8
