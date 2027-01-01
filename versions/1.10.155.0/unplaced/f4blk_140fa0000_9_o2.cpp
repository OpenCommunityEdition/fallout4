#include "f4_common.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>


// 1.10.163: 0x140fa9914
namespace f4m_140fa9914 {
struct ConeProjectilePrimaryBase_140fa9914 {
    virtual ~ConeProjectilePrimaryBase_140fa9914();
    char pad[0x18];
};

struct ConeProjectileSecondaryBase_140fa9914 {
    virtual ~ConeProjectileSecondaryBase_140fa9914();
};

class ConeProjectile : public ConeProjectilePrimaryBase_140fa9914, public ConeProjectileSecondaryBase_140fa9914 {
public:
    // src: RTTI 0x140fa9914
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable_140fa9914() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa9914<ConeProjectile>();
}   // namespace f4m_140fa9914

// 1.10.163: 0x140fa9920
namespace f4m_140fa9920 {
struct ConeProjectilePrimaryBase_140fa9920 {
    virtual ~ConeProjectilePrimaryBase_140fa9920();
    char pad[0x28];
};

struct ConeProjectileSecondaryBase_140fa9920 {
    virtual ~ConeProjectileSecondaryBase_140fa9920();
};

class ConeProjectile : public ConeProjectilePrimaryBase_140fa9920, public ConeProjectileSecondaryBase_140fa9920 {
public:
    // src: RTTI 0x140fa9920
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable_140fa9920() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa9920<ConeProjectile>();
}   // namespace f4m_140fa9920

// 1.10.163: 0x140fa992c
namespace f4m_140fa992c {
// src: reasoned from the TESObjectREFR subobjects preceding the animation sink.
// Only the animation sink needs a separate virtual base interface here.
class ProjectilePrefix : public TESForm
{
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
};

// src: PC_PDB_2019 0x140fa992c
class Projectile : public ProjectilePrefix, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    Projectile();
    virtual ~Projectile();
};

// src: RTTI ConeProjectile, animation event sink destructor
class ConeProjectile : public Projectile
{
public:
    ConeProjectile();
    virtual ~ConeProjectile();
};

// The animation event sink dispatches destruction through an adjusting thunk.
ConeProjectile::ConeProjectile()
{
}
}   // namespace f4m_140fa992c

// 1.10.163: 0x140fa9938
namespace f4m_140fa9938 {
struct ConeProjectilePrimaryBase_140fa9938 {
    virtual ~ConeProjectilePrimaryBase_140fa9938();
    char pad[0x38];
};

struct ConeProjectileSecondaryBase_140fa9938 {
    virtual ~ConeProjectileSecondaryBase_140fa9938();
};

class ConeProjectile : public ConeProjectilePrimaryBase_140fa9938, public ConeProjectileSecondaryBase_140fa9938 {
public:
    // src: RTTI 0x140fa9938
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable_140fa9938() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa9938<ConeProjectile>();
}   // namespace f4m_140fa9938

// 1.10.163: 0x140fa9944
namespace f4m_140fa9944 {
// src: Reasoned from the TESObjectREFR base order.
// Only the animation graph interface needs independent virtual dispatch here.
// The preceding handle and event sinks occupy their usual positions.
class ProjectileFormPrefix : public TESForm
{
public:
    virtual ~ProjectileFormPrefix();

    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
};

// src: PC_PDB_2019 0x140fa9944
// Partial Projectile layout through the animation graph interface.
class Projectile : public ProjectileFormPrefix, public IAnimationGraphManagerHolder
{
public:
    virtual ~Projectile();
};

// src: RTTI ConeProjectile
class ConeProjectile : public Projectile
{
public:
    virtual ~ConeProjectile();
};

// src: RTTI ConeProjectile, animation graph destructor override
ConeProjectile::~ConeProjectile()
{
}
}   // namespace f4m_140fa9944

// 1.10.163: 0x140fa9950
namespace f4m_140fa9950 {
struct ConeProjectilePrimaryBase_140fa9950 {
    virtual ~ConeProjectilePrimaryBase_140fa9950();
    char pad[0x48];
};

struct ConeProjectileSecondaryBase_140fa9950 {
    virtual ~ConeProjectileSecondaryBase_140fa9950();
};

class ConeProjectile : public ConeProjectilePrimaryBase_140fa9950, public ConeProjectileSecondaryBase_140fa9950 {
public:
    // src: RTTI 0x140fa9950
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable_140fa9950() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa9950<ConeProjectile>();
}   // namespace f4m_140fa9950

// 1.10.163: 0x140fa995c
namespace f4m_140fa995c {
// src: PC_PDB_2019 0x140fa995c (Projectile layout)
// Model the interfaces preceding ActorValueOwner as embedded subobjects.
// Only the primary and ActorValueOwner destructor entries are needed here.
class Projectile : public TESForm
{
public:
    virtual ~Projectile();

    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationGraphSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventoryListSink;
    IAnimationGraphManagerHolder graphManagerHolder;
    IKeywordFormBase keywordForm;
};

// src: RTTI ConeProjectile, ActorValueOwner destructor thunk
class ConeProjectile : public Projectile, public ActorValueOwner
{
public:
    virtual ~ConeProjectile();
};

ConeProjectile::~ConeProjectile()
{
}
}   // namespace f4m_140fa995c
