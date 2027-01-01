#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x14187e150
// hkbCharacter::getName   hkbcharacter.cpp:141
namespace f4m_14187e160 {
struct Owner_14187e160
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

struct Inner_14187e160
{
    uint8_t unk00[0x40];
    void* unk40;
};

struct Deep_14187e160
{
    uint8_t unk00[0xb0];
    void* unk_b0;
};

void hkStringPtr_ctor(void* result, void* source);
void hkStringPtr_ctor_2(void* result);

void* hkbCharacter_getName(Owner_14187e160* self, void* result)
{
    if ((self->unk38 & ~1ull) != 0)
    {
        hkStringPtr_ctor(result, &self->unk38);
        return result;
    }

    void* inner = self->unk78;
    if (inner != 0)
    {
        Inner_14187e160* innerObj = (Inner_14187e160*)inner;
        void* deep = innerObj->unk40;
        if (deep != 0)
        {
            Deep_14187e160* deepObj = (Deep_14187e160*)deep;
            if (deepObj->unk_b0 != 0)
            {
                hkStringPtr_ctor(result, (uint8_t*)deepObj->unk_b0 + 0xa0);
                return result;
            }
        }
    }

    hkStringPtr_ctor_2(result);
    return result;
}
}   // namespace f4m_14187e160

// @f4 0x14187e1d0
// hkbCharacter::getSpatialQueryInterface   hkbcharacter.cpp:693
namespace f4m_14187e1e0 {
// Minimal stand-ins for the Havok types involved.
class hkaRaycastInterface {};

class hkbSpatialQueryInterface : public hkaRaycastInterface {
};

class hkbWorld {
public:
    char m_reserved[0xf8];
    void* m_spatialQueryHolder;
};

class hkbCharacter {
public:
    char m_reserved[0x98];
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    char m_tail[0x70];

    hkbSpatialQueryInterface* getSpatialQueryInterface() const;
};

// src: PC_PDB_2019 0x14187e1e0
hkbSpatialQueryInterface* hkbCharacter::getSpatialQueryInterface() const
{
    hkbSpatialQueryInterface* iface = m_spatialQueryInterface;
    if (!iface && m_world) {
        void* holder = m_world->m_spatialQueryHolder;
        if (holder) {
            iface = (hkbSpatialQueryInterface*)((char*)holder + 0x10);
            return iface;
        }
        return (hkbSpatialQueryInterface*)holder;
    }
    return iface;
}
}   // namespace f4m_14187e1e0

// @f4 0x14187e210
// hkbCharacter::setWorld   hkbcharacter.cpp:118
namespace f4m_14187e220 {
class hkbWorld;

// src: PC_PDB_2019 (hkbCharacter; only the world pointer at 0xa0 is used here)
class hkbCharacter {
public:
    void setWorld(hkbWorld* world);

    uint8_t unk00[0xa0];
    hkbWorld* m_world;   // a0
};

// Sets the behavior world the character belongs to.
// src: PC_PDB_2019 0x14187e220
void hkbCharacter::setWorld(hkbWorld* world)
{
    m_world = world;
}
}   // namespace f4m_14187e220

// @f4 0x14187e3c0
// hkbCharacter::getNearbyCharacters   hkbcharacter.cpp:124
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14187e3d0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

struct hkbTrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    int m_pad;
    unsigned char m_flags;
    char m_pad2[3];
};

class hkbGeneratorOutputTracks
{
public:
    int m_masterHeader;
    int m_numTracks;
    char m_pad[8];
    hkbTrackHeader m_headers[1];
};

class hkbGeneratorOutput
{
public:
    hkbGeneratorOutputTracks* m_tracks;
    bool m_deleteTracks;

    const hkQsTransformf& getWorldFromModel() const
    {
        return *(const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_headers[0].m_dataOffset);
    }
};

class hkbCharacter : public hkReferencedObject
{
public:
    virtual void getNearbyRigidBodies();
    virtual void getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters);

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
};

// src: PC_PDB_2019 0x14187e3d0
void hkbCharacter::getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters)
{
    const hkVector4f& myPos = m_generatorOutput->getWorldFromModel().getTranslation();
    const int numNearby = m_nearbyCharacters.getSize();
    for (int i = 0; i < numNearby; ++i)
    {
        const hkVector4f& otherPos = m_nearbyCharacters[i]->m_generatorOutput->getWorldFromModel().getTranslation();
        const float dist = otherPos.distanceTo3(myPos);
        if (dist > maxDistance)
        {
            continue;
        }
        characters.pushBack(m_nearbyCharacters[i]);
    }
}
}   // namespace f4m_14187e3d0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187e670
// hkbCharacter::activate   hkbcharacter.cpp:497
namespace f4m_14187e680 {
class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbWorld;

class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface = 0, hkbAttachmentManager* attachmentManager = 0) throw();
    ~hkbContext() throw();

private:
    char m_data[0x58];
};

class hkbWorldListener
{
public:
    virtual ~hkbWorldListener() {}
    virtual void characterAddedCallback(hkbCharacter* character) {}
    virtual void characterRemovedCallback(hkbCharacter* character) {}
    virtual void characterBehaviorChangedCallback(hkbCharacter* character, class hkbBehaviorGraph* oldBehavior) {}
    virtual void activeNodesChangedCallback(hkbCharacter* character) {}
    virtual void characterActivatedCallback(hkbCharacter* character) {}
};

class hkbWorld
{
public:
    const hkArray<hkbWorldListener*>& getListeners() const throw();
    hkbPhysicsInterface* getPhysicsInterface() const { return m_physicsInterface; }
    hkbAttachmentManager* getAttachmentManager() const { return m_attachmentManager; }

private:
    char m_pad[0xf0];
    hkbAttachmentManager* m_attachmentManager;
    hkbPhysicsInterface* m_physicsInterface;
};

extern void hkStringPtr_ctor_3(void* self, const char* str) throw();

class NameRef
{
public:
    __forceinline NameRef() throw() { hkStringPtr_ctor_3(this, 0); }
private:
    const char* m_string;
};

class hkaBoneAttachment : public hkReferencedObject
{
public:
    hkaBoneAttachment() throw() : m_attachment(0), m_boneIndex(-1) {}

    NameRef m_originalSkeletonName;
    char m_pad[8];
    hkMatrix4f m_boneFromAttachment;
    void* m_attachment;
    NameRef m_name;
    hkInt16 m_boneIndex;
};

class hkbCharacterData
{
public:
    int getNumBoneAttachments() const throw();
    void getBoneAttachment(int index, hkaBoneAttachment& attachmentOut) const throw();
};

class hkbCharacterSetup
{
public:
    char m_pad[0x40];
    hkbCharacterData* m_data;
};

class hkbBehaviorGraph
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void activateVirtual(const hkbContext& context);
    __forceinline void activate(const hkbContext& context) throw() { activateVirtual(context); }

    char m_pad[0x1aa - 8];
    hkBool m_isActive;
};

class hkbCharacter
{
public:
    void activate() throw();
    void allocateOutput() throw();

    char m_pad0[0x30];
    void* m_generatorOutput;
    char m_pad1[0x78 - 0x38];
    hkbCharacterSetup* m_setup;
    hkbBehaviorGraph* m_behaviorGraph;
    char m_pad2[0xa0 - 0x88];
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*> m_boneAttachments;

    __forceinline hkbPhysicsInterface* physOrNull() const { if (m_world == 0) return 0; return m_world->getPhysicsInterface(); }
    __forceinline hkbAttachmentManager* attOrNull() const { if (m_world == 0) return 0; return m_world->getAttachmentManager(); }
private:
    void activateInternal(const hkbContext* context) throw();
};

// src: PC_PDB_2019 0x14187e680
void hkbCharacter::activate() throw()
{
    if (m_behaviorGraph && !m_behaviorGraph->m_isActive)
    {
        hkbContext context(this, physOrNull(), attOrNull());
        activateInternal(&context);
        m_behaviorGraph->activate(context);

        hkbWorld* world = m_world;
        if (world)
        {
            for (int i = 0; i < world->getListeners().getSize(); ++i)
            {
                world->getListeners()[i]->characterActivatedCallback(this);
            }
        }
    }

    hkbCharacterData* characterData = m_setup->m_data;
    for (int i = 0; i < characterData->getNumBoneAttachments(); ++i)
    {
        hkaBoneAttachment* attachment = new hkaBoneAttachment();
        characterData->getBoneAttachment(i, *attachment);
        m_boneAttachments.pushBack(attachment);
    }

    if (!m_generatorOutput)
    {
        allocateOutput();
    }
}
}   // namespace f4m_14187e680

// @f4 0x14187e9b0
// hkbCharacter::deactivate   hkbcharacter.cpp:566
namespace f4m_14187e9c0 {
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbContext;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbRagdollDriver;
class hkbCharacter {
public:
    void deactivate(bool cleanupOutput);
private:
    void deactivateInternal(hkbContext const *);
};
class hkbCharacterControllerDriver {
public:
    void reset();
};
class hkbFootIkDriver {
public:
    void reset();
};
class hkbHandIkDriver {
public:
    void reset();
};
class hkbRagdollDriver {
public:
    void reset();
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkMemoryRouter_easyFree(uint8_t *, uint8_t *);
void hkReferencedObject_removeReferences(uint8_t * *, int, int);

uint8_t hkbContext_ctor(uint8_t *, uint8_t *, uint8_t *, uint8_t *);
void hkbContext_dtor(uint8_t *);

uint8_t * hkbWorld_getListeners(uint8_t *);

extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

inline uint8_t *GetF0_FUN_14187e9c0(uint8_t *p)
{
    return p == 0 ? 0 : *(uint8_t **)(p + 0xf0);
}

inline uint8_t *GetF8_FUN_14187e9c0(uint8_t *p)
{
    return p == 0 ? 0 : *(uint8_t **)(p + 0xf8);
}

// src: PC_PDB_2019 0x14187e9c0
void hkbCharacter::deactivate(bool cleanupOutput)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint64_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t * v4;
    int v5;
    int64_t v6;
    uint8_t s68[96];

    if ((*(int64_t *)(self + 0x80) != 0) && (*(char *)(*(int64_t *)(self + 0x80) + 0x1aa) != '\0')) {
        v6 = *(int64_t *)(self + 0xa0);
        hkbContext_ctor(s68,self,GetF8_FUN_14187e9c0(*(uint8_t **)(self + 0xa0)),GetF0_FUN_14187e9c0(*(uint8_t **)(self + 0xa0)));
        ((hkbCharacter *)(self))->deactivateInternal((hkbContext const *)(s68));
        (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(self + 0x80) + 0x50))(*(int64_t **)(self + 0x80),s68);
        if (*(uint8_t **)(self + 0x58) != (uint8_t *)0x0) {
            ((hkbFootIkDriver *)(*(uint8_t **)(self + 0x58)))->reset();
        }
        if (*(uint8_t **)(self + 0x60) != (uint8_t *)0x0) {
            ((hkbHandIkDriver *)(*(uint8_t **)(self + 0x60)))->reset();
        }
        if (*(uint8_t **)(self + 0x50) != (uint8_t *)0x0) {
            ((hkbCharacterControllerDriver *)(*(uint8_t **)(self + 0x50)))->reset();
        }
        if (*(uint8_t **)(self + 0x40) != (uint8_t *)0x0) {
            ((hkbRagdollDriver *)(*(uint8_t **)(self + 0x40)))->reset();
        }
        this_00 = *(uint8_t **)(self + 0xa0);
        if (this_00 != (uint8_t *)0x0) {
            v5 = 0;
            v3 = hkbWorld_getListeners(this_00);
            if (0 < *(int *)(v3 + 8)) {
                v6 = 0;
                do {
                    v3 = hkbWorld_getListeners(this_00);
                    (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(v6 + *(int64_t *)v3) + 0x30))(*(int64_t **)(v6 + *(int64_t *)v3),self);
                    v5 = v5 + 1;
                    v6 = v6 + 8;
                    v3 = hkbWorld_getListeners(this_00);
                } while (v5 < *(int *)(v3 + 8));
            }
        }
        hkbContext_dtor(s68);
    }
    hkReferencedObject_removeReferences(*(uint8_t ***)(self + 0xa8),*(int *)(self + 0xb0),8);
    *(uint32_t *)(self + 0xb0) = 0;
    if ((cleanupOutput) && (v1 = *(uint64_t **)(self + 0x30), v1 != (uint64_t *)0x0)) {
        if (*(char *)(v1 + 1) != '\0') {
            v2 = (uint8_t *)*v1;
            v4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
            hkMemoryRouter_easyFree(*(uint8_t **)((int64_t)v4 + 0x58),v2);
        }
        v4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        (*(void (**)(int64_t *, uint64_t *, uint64_t))(**(int64_t **)((int64_t)v4 + 0x58) + 0x10))(*(int64_t **)((int64_t)v4 + 0x58),v1,0x10);
        *(uint64_t *)(self + 0x30) = 0;
    }
    return;
}
}   // namespace f4m_14187e9c0

// @f4 0x14187ec50
// hkbCharacter::allocateOutput   hkbcharacter.cpp:264
namespace f4m_14187ec60 {
// rewrite: shlmul (insights R1800)

// src: PC_PDB_2019 0x14187ec60 (declaration types; members are read and written at byte offsets)

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkbCharacter_getOutputSetupInternal(uint8_t*, uint8_t*);
void hkbCharacter_allocateOutputInternal(uint8_t*, uint8_t*);

void hkbCharacter_allocateOutput(uint8_t* self)
{
    uint64_t l38[6];
    uint32_t t0;
    *(uint64_t*)((uint8_t*)l38) = (uint64_t)1;
    *(uint32_t*)((uint8_t*)l38 + 0x14) = 0x15;
    *(uint32_t*)((uint8_t*)l38 + 0x24) = 0x80000000u;
    *(uint64_t*)((uint8_t*)l38 + 0x8) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l38 + 0x10) = 0;
    *(uint64_t*)((uint8_t*)l38 + 0x18) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l38 + 0x20) = 0;
    *(uint32_t*)((uint8_t*)l38 + 0x28) = 0;
    hkbCharacter_getOutputSetupInternal(self, ((uint8_t*)l38));
    hkbCharacter_allocateOutputInternal(self, ((uint8_t*)l38));
    t0 = *(uint32_t*)((uint8_t*)l38 + 0x24);
    *(uint32_t*)((uint8_t*)l38 + 0x20) = 0;
    if (((int32_t)t0 >= 0)) {
        ((void (*)(uint8_t*, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)hkContainerHeapAllocator_s_alloc + 0x20))(hkContainerHeapAllocator_s_alloc, *(uint64_t*)((uint8_t*)l38 + 0x18), ((t0 & 0x3fffffff) * 4));
    }
}
}   // namespace f4m_14187ec60

// @f4 0x14187ece0
// hkbCharacter::setCapabilities   hkbcharacter.cpp:660
namespace f4m_14187ecf0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
    int md4; // +0xd4
};

void hkbCharacter_ensureDriversSupportCapabilities(Object*, int);
void hkbCharacter_refreshOutput(Object*);

void hkbCharacter_setCapabilities(Object* apArg1, int apArg2)
{
    int value = apArg1->md4;
    apArg1->md0 = apArg2;
    apArg1->md4 = apArg2;
    hkbCharacter_ensureDriversSupportCapabilities(apArg1, apArg2);
    if (value != apArg1->md4)
    {
        hkbCharacter_refreshOutput(apArg1);
    }
}
}   // namespace f4m_14187ecf0

// @f4 0x14187ed30
// hkbCharacter::optimizeCapabilities   hkbcharacter.cpp:677
namespace f4m_14187ed40 {
extern void hkbCharacter_clearUnsupportedBits(uint64_t, uint64_t, uint8_t);
extern void hkbCharacter_refreshOutput(uint64_t);

void hkbCharacter_optimizeCapabilities(int64_t argument1)
{
  int value1;

  value1 = *(int *)(argument1 + 0xd4);
  *(uint32_t *)(argument1 + 0xd4) = *(uint32_t *)(argument1 + 0xd0);
  hkbCharacter_clearUnsupportedBits((uint64_t)(argument1), (uint64_t)(argument1 + 0xd4), (uint8_t)(1));
  if (value1 != *(int *)(argument1 + 0xd4)) {
    hkbCharacter_refreshOutput((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_14187ed40

// @f4 0x14187ed90
// hkbCharacter::setAssetManager   hkbcharacter.cpp:731
namespace f4m_14187eda0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void hkbProjectAssetManager_unloadCharacterInstanceInternal(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbCharacter_setAssetManager(Object* apArg1, void* apArg2)
{
    if ((void*)apArg1->mc8 != (void*)apArg2)
    {
        if (apArg2 != 0)
        {
            HkAddReference(apArg2);
        }
        if (apArg1->mc8 != 0)
        {
            hkbProjectAssetManager_unloadCharacterInstanceInternal(apArg1->mc8, apArg1);
            HkRemoveReference(apArg1->mc8);
        }
        apArg1->mc8 = apArg2;
    }
}
}   // namespace f4m_14187eda0

// @f4 0x14187ee40
// hkbCharacter::accessAnimationBindingSet   hkbcharacter.cpp:641
namespace f4m_14187ee50 {
struct hkbRefCounted
{
    void** methods;
    union {
        volatile long count;
        struct { unsigned short refs, allocationFlags; };
    };

    __forceinline void Release()
    {
        if (!allocationFlags)
            return;
        long expected;
        long updated;
        do {
            expected = count;
            updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
        } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
        if ((updated & 0xffff) == 0) {
            typedef void (*Destroy)(hkbRefCounted*);
            reinterpret_cast<Destroy>(methods[3])(this);
        }
    }
};

class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    hkbAnimationBindingSet() {}
    virtual ~hkbAnimationBindingSet() {}

    hkArray<void*> m_bindings;
    hkArray<void*> m_assetBundles;
};

class hkbCharacterSetup
{
public:
    char m_pad[0x38];
    hkbAnimationBindingSet* m_animationBindingSet;
};

class hkbCharacter
{
public:
    hkbAnimationBindingSet* accessAnimationBindingSet();

    char m_pad0[0x78];
    hkbCharacterSetup* m_setup;
    char m_pad1[0x90 - 0x80];
    hkbAnimationBindingSet* m_animationBindingSet;
};

// src: PC_PDB_2019 0x14187ee50
hkbAnimationBindingSet* hkbCharacter::accessAnimationBindingSet()
{
    if (m_animationBindingSet != 0)
    {
        return m_animationBindingSet;
    }
    if (m_setup->m_animationBindingSet == 0)
    {
        hkbAnimationBindingSet* set = new hkbAnimationBindingSet();
        hkbCharacterSetup* setup = m_setup;
        hkbRefCounted* old = reinterpret_cast<hkbRefCounted*>(setup->m_animationBindingSet);
        if (old != 0 && old != reinterpret_cast<hkbRefCounted*>(set))
        {
            old->Release();
        }
        setup->m_animationBindingSet = set;
    }
    return m_setup->m_animationBindingSet;
}
}   // namespace f4m_14187ee50

// @f4 0x14187ef40
// hkbCharacter::setAnimationBindingSet   hkbcharacter.cpp:655
namespace f4m_14187ef50 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbAnimationBindingSet : public hkReferencedObject
{
};

class hkbCharacter : public hkReferencedObject
{
public:
    void setAnimationBindingSet(hkbAnimationBindingSet* animationBindingSet);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
};

// src: PC_PDB_2019 0x14187ef50
void hkbCharacter::setAnimationBindingSet(hkbAnimationBindingSet* animationBindingSet)
{
    m_animationBindingSet = animationBindingSet;
}
}   // namespace f4m_14187ef50

// @f4 0x14187efd0
// hkbCharacter::setRagdollInterface   hkbcharacter.cpp:721
namespace f4m_14187efe0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    void* m48; // +0x48
};


void hkbRagdollDriver_setRagdollInterface(void*, void*);
void hkbCharacter_refreshOutput(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbCharacter_setRagdollInterface(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m48 != 0)
    {
        HkRemoveReference(apArg1->m48);
    }
    (&apArg1->m48)[0] = apArg2;
    if (apArg1->m40 != 0)
    {
        hkbRagdollDriver_setRagdollInterface(apArg1->m40, apArg2);
    }
    hkbCharacter_refreshOutput(apArg1);
}
}   // namespace f4m_14187efe0

// @f4 0x14187f080
// hkbCharacter::getLuaState   hkbcharacter.cpp:442
namespace f4m_14187f090 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    void* mc0; // +0xc0
};


void* hkbCharacter_getLuaState(Object* apArg1)
{
    return apArg1->mc0;
}
}   // namespace f4m_14187f090

// @f4 0x14187f090
// hkbCharacter::clearUnsupportedBits   hkbcharacter.cpp:171
namespace f4m_14187f0a0 {
extern void hkbCharacter_ensureDriversSupportCapabilities(uint64_t, uint64_t);

void hkbCharacter_clearUnsupportedBits(int64_t argument1,uint32_t *argument2,char argument3)
{
  int64_t value1;

  if (*(int64_t *)(argument1 + 0x48) == 0) {
    *argument2 = *argument2 & 0xffffffdf;
  }
  if ((*(int64_t *)(argument1 + 0x78) == 0) ||
     (value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x78) + 0x40), value1 == 0)) {
    *argument2 = *argument2 & 0xffffffa5;
  }
  else {
    if (*(int64_t *)(value1 + 0x30) == 0) {
      *argument2 = *argument2 & 0xffffffef;
    }
    if (*(int64_t *)(value1 + 0x98) == 0) {
      *argument2 = *argument2 & 0xffffffbf;
    }
    if (*(int64_t *)(value1 + 0xa0) == 0) {
      *argument2 = *argument2 & 0xfffffff7;
    }
    if (*(int64_t *)(value1 + 0xb8) == 0) {
      *argument2 = *argument2 & 0xfffffffd;
    }
  }
  if (argument3 != '\0') {
    hkbCharacter_ensureDriversSupportCapabilities((uint64_t)(argument1), (uint64_t)(*argument2));
    return;
  }
  if (*(int64_t *)(argument1 + 0x40) == 0) {
    *argument2 = *argument2 & 0xffffffdf;
  }
  if (*(int64_t *)(argument1 + 0x50) == 0) {
    *argument2 = *argument2 & 0xffffffef;
  }
  if (*(int64_t *)(argument1 + 0x58) == 0) {
    *argument2 = *argument2 & 0xffffffbf;
  }
  if (*(int64_t *)(argument1 + 0x60) == 0) {
    *argument2 = *argument2 & 0xfffffff7;
  }
  if (*(int64_t *)(argument1 + 0x68) == 0) {
    *argument2 = *argument2 & 0xfffffffb;
  }
  if (*(int64_t *)(argument1 + 0x70) == 0) {
    *argument2 = *argument2 & 0xffffff7f;
  }
  return;
}
}   // namespace f4m_14187f0a0

// @f4 0x14187f140
// hkbCharacter::ensureDriversSupportCapabilities   hkbcharacter.cpp:207
#pragma push_macro("g_vectorfConstants")
namespace f4m_14187f150 {
#define g_vectorfConstants g_vectorfConstants_f

class hkbCharacter;
class hkbRagdollInterface;

class hkbRagdollDriver : public hkReferencedObject {
public:
  hkbRagdollDriver(hkbCharacter *character, bool useRagdoll) throw();
  void setRagdollInterface(hkbRagdollInterface *ragdollInterface) throw();
  char m_pad[0xc0 - 0x10];
};
class hkbCharacterControllerDriver : public hkReferencedObject {
public:
  hkbCharacterControllerDriver() throw();
  char m_pad[0x90 - 0x10];
};
class hkbFootIkDriver : public hkReferencedObject {
public:
  hkbFootIkDriver() throw();
  char m_pad[0x80 - 0x10];
};
class hkbHandIkDriver : public hkReferencedObject {
public:
  hkbHandIkDriver() throw();
  char m_pad[0x28 - 0x10];
};
class hkbDockingDriver : public hkReferencedObject {
public:
  hkbDockingDriver() throw() {
    m_first.setIdentity();
    m_second.setIdentity();
  }
  hkRefPtr<hkReferencedObject> m_object;
  char m_pad0[0x20 - 0x18];
  hkQsTransformf m_first;
  hkQsTransformf m_second;
  char m_pad1[0x120 - 0x80];
};

class hkbCharacter {
public:
  void ensureDriversSupportCapabilities(int capabilities) const;

private:
  char m_pad[0x40];
  mutable hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
  hkbRagdollInterface *m_ragdollInterface;
  mutable hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
  mutable hkRefPtr<hkbFootIkDriver> m_footIkDriver;
  mutable hkRefPtr<hkbHandIkDriver> m_handIkDriver;
  mutable hkRefPtr<hkbDockingDriver> m_dockingDriver;
};

// src: PC_PDB_2019 0x14187f150
void hkbCharacter::ensureDriversSupportCapabilities(int capabilities) const {
  if (!(capabilities & 0x20)) {
    m_ragdollDriver = 0;
  } else if (!m_ragdollDriver) {
    hkbRagdollDriver *driver = new hkbRagdollDriver(const_cast<hkbCharacter *>(this), true);
    m_ragdollDriver.setAndDontIncrementRefCount(driver);
    driver->setRagdollInterface(m_ragdollInterface);
  }
  if (!(capabilities & 0x10)) {
    m_characterControllerDriver = 0;
  } else if (!m_characterControllerDriver) {
    m_characterControllerDriver.setAndDontIncrementRefCount(new hkbCharacterControllerDriver());
  }
  if (!(capabilities & 0x40)) {
    m_footIkDriver = 0;
  } else if (!m_footIkDriver) {
    m_footIkDriver.setAndDontIncrementRefCount(new hkbFootIkDriver());
  }
  if (!(capabilities & 8)) {
    m_handIkDriver = 0;
  } else if (!m_handIkDriver) {
    m_handIkDriver.setAndDontIncrementRefCount(new hkbHandIkDriver());
  }
  if (!(capabilities & 4)) {
    m_dockingDriver = 0;
  } else if (!m_dockingDriver) {
    m_dockingDriver.setAndDontIncrementRefCount(new hkbDockingDriver());
  }
}
}   // namespace f4m_14187f150
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14187f5e0
// hkbCharacter::getOutputSetupInternal   hkbcharacter.cpp:272
namespace f4m_14187f5f0 {
class hkaBone;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbCharacterControllerCinfo;
class hkbCharacterControllerDriver;
class hkbCharacterPropertyInfo;
class hkbCharacterStringData;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbFootIkDriverInfo;
class hkbHandIkDriver;
class hkbHandIkDriverInfo;
class hkbMirroredSkeletonInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbRagdollDriver;
class hkbSpatialQueryInterface;
class hkbSymbolIdMap;
class hkbVariableValueSet;
class hkbWorld;

// src: RTTI, with member names inferred from their use.
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

// src: RTTI, with virtual names from the ragdoll implementations.
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(float scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
};

// src: reasoned layout from controller setup and character data usage.
struct hkbCharacterControllerSetup
{
    float m_capsuleHeight;
    float m_capsuleRadius;
    unsigned int m_collisionFilterInfo;
    hkRefPtr<hkbCharacterControllerCinfo> m_characterControllerCinfo;
};

// src: RTTI, with member names inferred from character setup usage.
class hkbCharacterData : public hkReferencedObject
{
public:
    hkbCharacterControllerSetup m_characterControllerInfo;
    hkVector4 m_modelUpMS;
    hkVector4 m_modelForwardMS;
    hkVector4 m_modelRightMS;
    hkArray<hkbCharacterPropertyInfo> m_characterPropertyInfos;
    hkArray<hkStringPtr> m_characterPropertyNames;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<hkaBoneAttachment> m_boneAttachments;
    hkArray<hkRefPtr<hkReferencedObject> > m_characterPropertyObjects;
    float m_scale;
    int m_characterControllerFlags;
    int m_characterFlags;
    short m_numHands;
    short m_numFloatSlots;
};

// src: RTTI, with member names inferred from character setup usage.
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeleton> m_ragdollSkeleton;
    hkRefPtr<const hkaSkeleton> m_unscaledSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbCharacterData> m_data;
};

// src: reasoned layout from the enabled track bit storage.
class hkBitField
{
    hkArray<unsigned int> m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x14187f5f0
class hkbGeneratorOutput
{
public:
    struct OutputSetup
    {
        int m_numBones;
        int m_numRagdollBones;
        int m_numAttributes;
        int m_numHands;
        int m_numFloatSlots;
        int m_numTracks;
        hkBitField m_enabledTracks;
    };
};

// src: PC_PDB_2019 0x14187f5f0
class hkbCharacter : public hkReferencedObject
{
    // src: reasoned names from the output counts each capability enables.
    enum Capability
    {
        CAPABILITY_ANIMATION = 1,
        CAPABILITY_HAND_IK = 8,
        CAPABILITY_RAGDOLL = 0x20
    };

    void getOutputSetupInternal(hkbGeneratorOutput::OutputSetup& setup) const;
    void computeOutputTracks(hkbGeneratorOutput::OutputSetup& setup) const;

    hkArray<hkbCharacter*> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

extern "C" int hkbBehaviorGraph_getNumAttributes(const hkbBehaviorGraph* behaviorGraph);

// src: PC_PDB_2019 0x14187f5f0
void hkbCharacter::getOutputSetupInternal(hkbGeneratorOutput::OutputSetup& setup) const
{
    setup.m_numBones = 0;
    setup.m_numRagdollBones = 0;
    setup.m_numAttributes = 0;
    setup.m_numHands = 0;
    setup.m_numFloatSlots = 0;
    computeOutputTracks(setup);

    if (m_setup)
    {
        if (m_setup->m_animationSkeleton)
        {
            int numBones;
            if (m_currentLod != -1 && m_setup->m_data)
                numBones = m_setup->m_data->m_numBonesPerLod[m_currentLod];
            else
                numBones = m_setup->m_animationSkeleton->m_bones.getSize();

            setup.m_numBones = numBones;
            if (!(m_effectiveCapabilities & CAPABILITY_ANIMATION))
                setup.m_numBones = hkMath::min2(numBones, 1);
        }

        if (m_setup->m_data)
        {
            if (m_effectiveCapabilities & CAPABILITY_HAND_IK)
                setup.m_numHands = m_setup->m_data->m_numHands;

            setup.m_numFloatSlots = m_setup->m_data->m_numFloatSlots;
        }
    }

    if (m_ragdollInterface && (m_effectiveCapabilities & CAPABILITY_RAGDOLL))
        setup.m_numRagdollBones = static_cast<short>(m_ragdollInterface->getSkeleton()->m_bones.getSize());

    if (m_behaviorGraph)
        setup.m_numAttributes = hkbBehaviorGraph_getNumAttributes(m_behaviorGraph);
}
}   // namespace f4m_14187f5f0

// @f4 0x14187f6d0
// hkbCharacter::refreshOutput   hkbcharacter.cpp:344
namespace f4m_14187f6e0 {
struct Object_14187f6e0 {
    char pad00[0x30];
    void* pTarget;
};

void hkbCharacter_allocateOutput(Object_14187f6e0* object);

void hkbCharacter_refreshOutput(Object_14187f6e0* object)
{
    if (object->pTarget != 0)
        hkbCharacter_allocateOutput(object);
}
}   // namespace f4m_14187f6e0

// @f4 0x14187f6f0
// hkbCharacter::filterRigidBodyResults   hkbcharacter.cpp:399
namespace f4m_14187f700 {
class hkbCharacter;

class hkbPhysLockBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void lock() throw();
    virtual void unlock() throw();
};

class hkbPhysicsInterface {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void getCharacterFromRigidBody(hkbCharacter** out, void* rb, int flags) const;
    char m_pad[8];
    hkbPhysLockBase m_lock;
};

class hkbCharacter {
public:
    void filterRigidBodyResults(hkbPhysicsInterface* physicsInterface, hkArray<void*>& rbsInOut, bool excludeThisCharacter, bool inCharactersOnly);
};

// src: PC_PDB_2019 0x14187f700
void hkbCharacter::filterRigidBodyResults(hkbPhysicsInterface* physicsInterface, hkArray<void*>& rbsInOut, bool excludeThisCharacter, bool inCharactersOnly)
{
    if ((excludeThisCharacter || inCharactersOnly) && physicsInterface)
    {
        physicsInterface->m_lock.lock();
        for (int i = rbsInOut.getSize() - 1; i >= 0; --i)
        {
            if (rbsInOut[i] == 0)
            {
                rbsInOut.removeAt(i);
            }
            else
            {
                hkbCharacter* c;
                physicsInterface->getCharacterFromRigidBody(&c, rbsInOut[i], 0x1400);
                if ((excludeThisCharacter && c == this) || (inCharactersOnly && c == 0))
                {
                    rbsInOut.removeAt(i);
                }
            }
        }
        physicsInterface->m_lock.unlock();
    }
}
}   // namespace f4m_14187f700

// @f4 0x14187f7f0
// hkbCharacter::computeOutputTracks   hkbcharacter.cpp:447
namespace f4m_14187f800 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_14187f800;
struct hkbCharacter;
struct Object3_14187f800;
struct Object4_14187f800;

struct Object_14187f800
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct hkbCharacter
{
    void computeOutputTracks(Object_14187f800* setup) const;
    uint8_t pad0[0xd4];
    unsigned char md4; // +0xd4
};

struct Object3_14187f800
{
    Object4_14187f800* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object4_14187f800
{
    int m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkBitFieldBase_setSizeAndFill(void*, int, int, int);
void* hkArrayUtil_reserve(void*, void*, Object3_14187f800*, int, int);

// src: PC_PDB_2019 0x14187f800
void hkbCharacter::computeOutputTracks(Object_14187f800* setup) const
{
    __int64 tmp;
    setup->m14 = 0;
    hkBitFieldBase_setSizeAndFill(&setup->m18, 0, 0 + 0x17, 0);
    Object3_14187f800* value4 = (Object3_14187f800*)&setup->m18;
    if ((this->md4 & 0x80) != 0)
    {
        Object3_14187f800* sub = (Object3_14187f800*)&setup->m18;
        Object4_14187f800* value3 = sub->m0;
        setup->m14 = 0x17;
        value3->m0 |= 0x600000;
        value4 = sub;
    }
    if ((this->md4 & 0x40) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0x15;
        }
        value4->m0->m0 |= 0x100000;
    }
    if ((this->md4 & 0x20) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0x14;
        }
        value4->m0->m0 |= 0xfe000;
    }
    if ((this->md4 & 0x10) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0xd;
        }
        value4->m0->m0 |= 0x1000;
    }
    if ((this->md4 & 8) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0xc;
        }
        value4->m0->m0 |= 0xf00;
    }
    if ((this->md4 & 4) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 8;
        }
        value4->m0->m0 |= 0x80;
    }
    if (setup->m14 == 0)
    {
        setup->m14 = 7;
    }
    value4->m0->m0 |= 0x7f;
    int value11 = setup->m14 + 0x1f;
    value4->m10 = setup->m14;
    if (((int)(value4->mc & 0x3fffffff)) < (value11 >> 5))
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, value4, ((value11 >> 5) < ((int)((value4->mc & 0x3fffffff) + (value4->mc & 0x3fffffff))) ? (value4->mc & 0x3fffffff) + (value4->mc & 0x3fffffff) : value11 >> 5), 4);
    }
    value4->m8 = value11 >> 5;
}
}   // namespace f4m_14187f800

// @f4 0x14187f940
// hkbCharacter::allocateOutputInternal   hkbcharacter.cpp:354
#pragma push_macro("g_vectorfConstants")
namespace f4m_14187f950 {
#define g_vectorfConstants g_vectorfConstants_f

extern void hkString_memCpy(void *dst, const void *src, int n) throw();

class hkbGeneratorOutput {
public:
  struct OutputSetup {
    int m_numPoseLocal;
    int m_a, m_b, m_c, m_d;
    int m_numTracks;
    hkArray<int> m_extra;
    int m_e;
    OutputSetup() throw() : m_numPoseLocal(0), m_a(0), m_b(0), m_c(0), m_d(0), m_numTracks(0), m_e(0) {}
  };
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  __forceinline void *operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbGeneratorOutput)); }
  __forceinline void operator delete(void *p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkbGeneratorOutput)); }
  hkbGeneratorOutput(const OutputSetup &setup) throw();
  ~hkbGeneratorOutput() throw() {
    if (m_deleteTracks) {
      void *p = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
    }
  }
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int numPoseLocal() const {
    return hasTrack(2) ? m_tracks->m_trackHeaders[2].m_numData : 0;
  }
  hkQsTransformf *poseLocal() const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset);
  }
  hkQsTransformf *worldFromModel() const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[0].m_dataOffset);
  }
  Tracks *m_tracks;
  bool m_deleteTracks;
};

extern void hkbGeneratorOutputUtils_zeroTracks(hkbGeneratorOutput &output) throw();

struct hkaSkeletonX { char pad[0x30]; int m_numBones; char pad2[4]; hkQsTransformf *m_referencePose; };
struct hkbCharacterSetupX { char pad[0x20]; hkaSkeletonX *m_skeleton; };

class hkbCharacter {
public:
  char pad0[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  char pad1[0x40];
  hkbCharacterSetupX *m_setup;
  void allocateOutputInternal(hkbGeneratorOutput::OutputSetup &setup);
};

// src: PC_PDB_2019 0x14187f950
void hkbCharacter::allocateOutputInternal(hkbGeneratorOutput::OutputSetup &setup)
{
  if (m_setup && m_setup->m_skeleton) {
    setup.m_numPoseLocal = m_setup->m_skeleton->m_numBones;
  }
  hkbGeneratorOutput *output = new hkbGeneratorOutput(setup);
  hkbGeneratorOutputUtils_zeroTracks(*output);
  if (m_generatorOutput == 0) {
    output->worldFromModel()->setIdentity();
  }
  if (m_generatorOutput == 0 || m_generatorOutput->numPoseLocal() == 0) {
    if (setup.m_numPoseLocal > 0) {
      hkString_memCpy(output->poseLocal(), m_setup->m_skeleton->m_referencePose, output->numPoseLocal() * 0x30);
    }
  }
  if (m_generatorOutput) {
    *output->worldFromModel() = *m_generatorOutput->worldFromModel();
    const int newCount = output->numPoseLocal();
    const int oldCount = m_generatorOutput->numPoseLocal();
    hkString_memCpy(output->poseLocal(), m_generatorOutput->poseLocal(), (oldCount < newCount ? oldCount : newCount) * 0x30);
    delete m_generatorOutput;
  }
  m_generatorOutput = output;
}
}   // namespace f4m_14187f950
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14187fe80
// hkaBoneAttachment::hkaBoneAttachment   hkaboneattachment.h:37
namespace f4m_14187fe90 {
void hkStringPtr_ctor_3(void* object, int flags);

extern const char DAT_142dcc618;

struct BoneAttachment_14187fe90 {
    const void* vtable;         
    uint32_t flags;             
    uint8_t unk0c[4];           
    uint8_t unk10[0x50];        
    uint64_t slot60;            
    uint8_t unk68[8];           
    int16_t unk70;              
};

BoneAttachment_14187fe90* hkaBoneAttachment_ctor(BoneAttachment_14187fe90* object)
{
    const void* vtable = &DAT_142dcc618;
    object->flags = 0xffff0001u;
    object->vtable = vtable;
    hkStringPtr_ctor_3(&object->unk10, 0);
    object->slot60 = 0;
    hkStringPtr_ctor_3(&object->unk68, 0);
    object->unk70 = -1;
    return object;
}
}   // namespace f4m_14187fe90

// @f4 0x14187ff30
// hkArray<hkaBoneAttachment *,hkContainerHeapAllocator>::~hkArray<hkaBoneAttachment *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14187ff40 {
// src: PC_PDB_2019 0x140060630 (twin 0x14187ff40)

struct hkMemoryAllocator_14187ff40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14187ff40 {
    uint64_t f;
};

template <typename T>
struct hkArray_14187ff40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14187ff40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14187ff40<Elem_14187ff40>;
}   // namespace f4m_14187ff40

// @f4 0x14187ff90
// hkArray<hkbCharacter *,hkContainerHeapAllocator>::~hkArray<hkbCharacter *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14187ffa0 {
// src: PC_PDB_2019 0x14187ffa0
// hkArray<hkbCharacter*, hkContainerHeapAllocator>::~hkArray

class hkbCharacter;

// The allocator interface containers are released through; deallocate is the
// fifth virtual slot.
class hkMemoryAllocator
{
public:
    virtual void* BlockAlloc(int numBytes);              // 0x00
    virtual void  BlockFree(void* p, int numBytes);      // 0x08
    virtual void* BufAlloc(int& reqNumBytesInOut);       // 0x10
    virtual void  BufFree(void* p, int numBytes);        // 0x18
    virtual void  Deallocate(void* p, int numBytes);     // 0x20
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    static hkContainerHeapAllocator& GetInstance();
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;   // the shared container heap

inline hkContainerHeapAllocator& hkContainerHeapAllocator::GetInstance()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Alloc>
class hkArray
{
public:
    enum
    {
        DontDeallocateFlag = (int)0x80000000,
        CapacityMask       = 0x3fffffff
    };

    ~hkArray()
    {
        int flags = m_capacityAndFlags;

        m_size = 0;

        if (flags >= 0)
        {
            // Owning array: hand the backing store back to the allocator.
            int numBytes = (flags & CapacityMask) * (int)sizeof(T);
            Alloc::GetInstance().Deallocate(m_data, numBytes);
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
        else
        {
            // Borrowed memory: nothing to hand back, just clear the array.
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
    }

private:
    T*   m_data;              // 0x00
    int  m_size;              // 0x08
    int  m_capacityAndFlags;  // 0x0c
};

void hkArray_dtor(hkArray<hkbCharacter*, hkContainerHeapAllocator>* array)
{
    // hkArray's destructor is inline; it is invoked here.
    array->~hkArray();
}
}   // namespace f4m_14187ffa0

// @f4 0x141880010
// hkRefPtr<hkbCharacterControllerDriver>::~hkRefPtr<hkbCharacterControllerDriver>   hkrefptr.inl:61
namespace f4m_141880020 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880020 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880020();
};

hkRefPtr_141880020::~hkRefPtr_141880020() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880020

// @f4 0x141880070
// hkRefPtr<hkbCharacterSetup>::~hkRefPtr<hkbCharacterSetup>   hkrefptr.inl:61
namespace f4m_141880080 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880080 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880080();
};

hkRefPtr_141880080::~hkRefPtr_141880080() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880080

// @f4 0x1418800d0
// hkRefPtr<hkbDockingDriver>::~hkRefPtr<hkbDockingDriver>   hkrefptr.inl:61
namespace f4m_1418800e0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418800e0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418800e0();
};

hkRefPtr_1418800e0::~hkRefPtr_1418800e0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418800e0

// @f4 0x141880130
// hkRefPtr<hkbDockingTarget>::~hkRefPtr<hkbDockingTarget>   hkrefptr.inl:61
namespace f4m_141880140 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880140 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880140();
};

hkRefPtr_141880140::~hkRefPtr_141880140() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880140

// @f4 0x141880190
// hkRefPtr<hkbFootIkDriver>::~hkRefPtr<hkbFootIkDriver>   hkrefptr.inl:61
namespace f4m_1418801a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418801a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418801a0();
};

hkRefPtr_1418801a0::~hkRefPtr_1418801a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418801a0

// @f4 0x1418801f0
// hkRefPtr<hkbHandIkDriver>::~hkRefPtr<hkbHandIkDriver>   hkrefptr.inl:61
namespace f4m_141880200 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880200 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880200();
};

hkRefPtr_141880200::~hkRefPtr_141880200() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880200

// @f4 0x141880250
// hkRefPtr<hkbProjectData>::~hkRefPtr<hkbProjectData>   hkrefptr.inl:61
namespace f4m_141880260 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880260 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880260();
};

hkRefPtr_141880260::~hkRefPtr_141880260() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880260

// @f4 0x1418802b0
// hkRefPtr<hkbRagdollDriver>::~hkRefPtr<hkbRagdollDriver>   hkrefptr.inl:61
namespace f4m_1418802c0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418802c0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418802c0();
};

hkRefPtr_1418802c0::~hkRefPtr_1418802c0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418802c0

// @f4 0x141880310
// hkRefPtr<hkbRagdollInterface>::~hkRefPtr<hkbRagdollInterface>   hkrefptr.inl:61
namespace f4m_141880320 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880320 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880320();
};

hkRefPtr_141880320::~hkRefPtr_141880320() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880320

// @f4 0x1418803f0
// hkbDockingDriver::~hkbDockingDriver
namespace f4m_141880400 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char DAT_142c4a7c0[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbDockingDriver_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141880400

// @f4 0x141880450
// hkaBoneAttachment::operator new   hkaboneattachment.h:24
namespace f4m_141880460 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkaBoneAttachment_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141880460

// @f4 0x141880480
// hkbCharacterControllerDriver::operator new   hkbcharactercontrollerdriver.h:23
namespace f4m_141880490 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbCharacterControllerDriver_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141880490

// @f4 0x1418804b0
// hkbDockingDriver::operator new   hkbdockingdriver.h:22
namespace f4m_1418804c0 {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbDockingTarget;

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
};

struct __declspec(align(16)) hkQsTransformf {
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

class hkbDockingDriver : public hkReferencedObject {
public:
    hkRefPtr<hkbDockingTarget> m_dockingTarget;
    hkQsTransformf m_worldFromNewReference;
    hkQsTransformf m_worldFromOldReference;
    hkQsTransformf m_lastTarget;
    hkQsTransformf m_firstTarget;
    hkQsTransformf m_lastDesiredTarget;
    float m_lastBlend;

    static void* operator new(unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x1418804c0
void* hkbDockingDriver::operator new(unsigned __int64 nbytes)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(router + 0x58);
    return heap->blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1418804c0

// @f4 0x1418804e0
// hkbEventQueue::operator new   hkbeventqueue.h:28
namespace f4m_1418804f0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbEventQueue_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace f4m_1418804f0

// @f4 0x141880510
// hkbFootIkDriver::operator new   hkbfootikdriver.h:28
namespace f4m_141880520 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbFootIkDriver_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141880520

// @f4 0x141880540
// hkbHandIkDriver::operator new   hkbhandikdriver.h:32
namespace f4m_141880550 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbHandIkDriver_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141880550

// @f4 0x141880570
// hkbRagdollDriver::operator new   hkbragdolldriver.h:27
namespace f4m_141880580 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbRagdollDriver_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141880580

// @f4 0x1418805a0
// hkaBoneAttachment::operator delete   hkaboneattachment.h:24
namespace f4m_1418805b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaBoneAttachment_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418805b0

// @f4 0x1418805f0
// hkbCharacter::operator delete   hkbcharacter.h:44
namespace f4m_141880600 {
// src: PC_PDB_2019 0x141880600
// hkbCharacter::operator delete

// The thread-local memory router of the Havok memory system.
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Memory interface of the Havok memory system: the third entry of the table
// frees a block of the given size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int numBytesIn) = 0;
    virtual void BlockFree(void* p, int numBytesIn) = 0;
};

// The per-thread stack allocator, 0x50 bytes.
class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* BlockAlloc(int numBytesIn);
    virtual void BlockFree(void* p, int numBytesIn);

private:
    void* impl;                             // 0x08
    int slabSize;                           // 0x10
    void* cur;                              // 0x18
    void* end;                              // 0x20
    void* firstNonLifoEnd;                  // 0x28
    void* cachedEmptySlab;                  // 0x30
    hkMemoryAllocator* slabAllocator;       // 0x38
    hkMemoryAllocator* largeAllocator;      // 0x40
    hkMemoryAllocator* internalAllocator;   // 0x48
};

// Per-thread entry of the Havok memory system.
class hkMemoryRouter
{
public:
    static hkMemoryRouter* GetInstance()
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkLifoAllocator stack;                  // 0x00
    hkMemoryAllocator* temp;                // 0x50
    hkMemoryAllocator* heap;                // 0x58
    hkMemoryAllocator* debug;               // 0x60
    hkMemoryAllocator* solver;              // 0x68
    void* userData;                         // 0x70
    unsigned int refObjLocalStore;          // 0x78
};

// The block handed out for a character: its byte size sits at 0x0A, 0xFFFF
// marks a block too large to have been taken from the small-block pool.
struct hkbCharacterBlock
{
    unsigned __int64 header;    // 0x00
    unsigned short kind;        // 0x08
    unsigned short size;        // 0x0A
};

class hkbCharacter
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

void hkbCharacter::operator delete(void* p, unsigned __int64 nbytes)
{
    const hkbCharacterBlock* block = static_cast<const hkbCharacterBlock*>(p);
    unsigned int size = static_cast<unsigned int>(nbytes);
    if (block->size != 0xFFFF)
        size = block->size;

    hkMemoryRouter::GetInstance()->heap->BlockFree(p, static_cast<int>(size));
}
}   // namespace f4m_141880600

// @f4 0x141880640
// hkbDockingDriver::operator delete   hkbdockingdriver.h:22
namespace f4m_141880650 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbDockingDriver_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141880650

// @f4 0x141880690
// hkbEventQueue::operator delete   hkbeventqueue.h:28
namespace f4m_1418806a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkbEventQueue_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1418806a0

// @f4 0x1418806d0
// hkRefPtr<hkbAnimationBindingSet>::operator=   hkrefptr.inl:109
namespace f4m_1418806e0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418806e0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418806e0
template <>
void hkRefPtr<Obj_1418806e0>::operator=(Obj_1418806e0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418806e0

// @f4 0x141880760
// hkRefPtr<hkbCharacterControllerDriver>::operator=   hkrefptr.inl:109
namespace f4m_141880770 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141880770 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880770
template <>
void hkRefPtr<Obj_141880770>::operator=(Obj_141880770* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141880770

// @f4 0x1418807f0
// hkRefPtr<hkbDockingDriver>::operator=   hkrefptr.inl:109
namespace f4m_141880800 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141880800 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880800
template <>
void hkRefPtr<Obj_141880800>::operator=(Obj_141880800* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141880800

// @f4 0x141880880
// hkRefPtr<hkbFootIkDriver>::operator=   hkrefptr.inl:109
namespace f4m_141880890 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141880890 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880890
template <>
void hkRefPtr<Obj_141880890>::operator=(Obj_141880890* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141880890

// @f4 0x141880910
// hkRefPtr<hkbHandIkDriver>::operator=   hkrefptr.inl:109
namespace f4m_141880920 {
class hkBaseObject
{
public:
	virtual ~hkBaseObject();
	virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
	virtual const void* getClassType() const;
	virtual void deleteThisReferencedObject() const;

	void addReference() const
	{
		if (m_memSize != 0)
		{
			long* p = (long*)&m_referenceCount;
			long oldValue, newValue;
			do
			{
				oldValue = *p;
				newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
			} while (_InterlockedCompareExchange(p, newValue, oldValue) != oldValue);
		}
	}

	void removeReference() const
	{
		if (m_memSize != 0)
		{
			long* p = (long*)&m_referenceCount;
			long oldValue, newValue;
			do
			{
				oldValue = *p;
				newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
			} while (_InterlockedCompareExchange(p, newValue, oldValue) != oldValue);
			if ((unsigned short)newValue == 0)
				deleteThisReferencedObject();
		}
	}

	mutable unsigned short m_referenceCount;
	unsigned short m_memSize;
};

class hkbHandIkDriver : public hkReferencedObject
{
public:
	char m_internalHandData[0x10];
	bool m_isSetUp;
};

template <class TYPE>
class hkRefPtr
{
public:
	void operator=(TYPE* e);
	TYPE* m_pntr;
};

// src: PC_PDB_2019 0x141880920
template <class TYPE>
void hkRefPtr<TYPE>::operator=(TYPE* e)
{
	if (e)
		e->addReference();
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = e;
}

template void hkRefPtr<hkbHandIkDriver>::operator=(hkbHandIkDriver* e);
}   // namespace f4m_141880920

// @f4 0x1418809a0
// hkRefPtr<hkbRagdollDriver>::operator=   hkrefptr.inl:109
namespace f4m_1418809b0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418809b0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418809b0
template <>
void hkRefPtr<Obj_1418809b0>::operator=(Obj_1418809b0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418809b0

// @f4 0x141880a30
// hkRefPtr<hkbRagdollInterface>::operator=   hkrefptr.inl:109
namespace f4m_141880a40 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141880a40 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880a40
template <>
void hkRefPtr<Obj_141880a40>::operator=(Obj_141880a40* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141880a40

// @f4 0x141880b40
// hkaBoneAttachment::`scalar deleting destructor'
namespace f4m_141880b50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaBoneAttachment_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141880b50(hkObj* self, uint32_t flags) {
    hkaBoneAttachment_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141880b50

// @f4 0x141880ba0
// hkbCharacter::`scalar deleting destructor'
namespace f4m_141880bb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacter_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141880bb0(hkObj* self, uint32_t flags) {
    hkbCharacter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141880bb0

// @f4 0x141880c00
// hkbDockingDriver::`scalar deleting destructor'
namespace f4m_141880c10 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x141880c10)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Heap_141880c10 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_141880c10 {
    uint64_t f0[11];
    Heap_141880c10* m_heap;
};

struct hkRefObj_141880c10 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141880c10*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_141880c10 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj_141880c10* m_nameReg;

    void* hkbDockingDriver_scalar_deleting_destructor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 288 : m_memSizeAndFlags;
            Router_141880c10* r = reinterpret_cast<Router_141880c10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_141880c10(Wrapper_141880c10* w, uint32_t flags) {
    return w->hkbDockingDriver_scalar_deleting_destructor(flags);
}
}   // namespace f4m_141880c10

// @f4 0x141880cb0
// hkbEventQueue::`scalar deleting destructor'
namespace f4m_141880cc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkQueue_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hkbEventQueue_scalar_deleting_destructor(void* p, uint32_t flags) {
    hkQueue_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x18);
    }
    return p;
}
}   // namespace f4m_141880cc0

// @f4 0x141880d00
// hkArrayBase<hkaBoneAttachment *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141880d10 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141880d10

// @f4 0x141880d60
// hkArrayBase<hkbCharacter *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141880d70 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141880d70

// @f4 0x141880dc0
// hkArrayBase<hkaBoneAttachment *>::_pushBack   hkarray.inl:274
namespace f4m_141880dd0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141880dd0

// @f4 0x141880e10
// hkArrayBase<hkbCharacter *>::_pushBack   hkarray.inl:274
namespace f4m_141880e20 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_2(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141880e20

// @f4 0x141880e90
// hkArray<hkaBoneAttachment *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141880ea0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate();
};

void BufferStub::hkArray_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141880ea0

// @f4 0x141880ef0
// hkArray<hkbCharacter *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141880f00 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_2();
};

void BufferStub::hkArray_clearAndDeallocate_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141880f00

// @f4 0x141880fe0
// hkbPhysicsInterface::getRigidBodyProperty   hkbphysicsinterface.h:195
namespace f4m_141880ff0 {
class Object_141880ff0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26(void* result);
};

// src: reasoned; fills *result through vtable slot 26 and returns result. Name unknown.
void* hkbPhysicsInterface_getRigidBodyProperty(Object_141880ff0* object, void* result)
{
    object->Slot26(result);
    return result;
}
}   // namespace f4m_141880ff0

// @f4 0x141881030
// hkArray<hkaBoneAttachment *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141881040 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141881040

// @f4 0x141881090
// hkArray<hkbCharacter *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418810a0 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_1418810a0

// @f4 0x141881120
// hkRefPtr<hkbCharacterControllerDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141881130 {
// A reference-counted object. The 32-bit word at +0x08 holds the number of owning
// references in its low half and the allocation size and flags in its high half;
// an object whose flags are zero takes part in no reference counting.
// src: reasoned name (16-bit count above 16 bits of flags, as the atomics show)
class RefCountedObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Destroy();     // +0x18 releases an object whose last reference goes

    union RefCountWord {
        uint32_t value;                 // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0A allocation size and flags, zero when untracked
        };
    };
    RefCountWord refCount;   // +0x08
};

extern "C" long _InterlockedCompareExchange(long*, long, long);

// A holder of one reference-counted pointer at +0.  src: inferred from the
// store to [rcx] and the release of the previously held pointee.
class RefHolder {
public:
    RefCountedObject* ptr;   // +0x00
};

// Drops the reference held by the old pointee, if any, and installs `value`
// in the holder.  src: reasoned name (RefHolder pointer assignment that releases the previous reference)
void AssignRefCountedPtr(RefHolder* self, RefCountedObject* value)
{
    RefCountedObject* old = self->ptr;
    if (old && old != value && old->refCount.memSizeAndFlags != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = old->refCount.value;
            newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
        } while (_InterlockedCompareExchange((long*)&old->refCount.value,
                                             (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            old->Destroy();
    }
    self->ptr = value;
}
}   // namespace f4m_141881130

// @f4 0x141881190
// hkRefPtr<hkbDockingDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1418811a0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418811a0

// @f4 0x141881200
// hkRefPtr<hkbFootIkDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141881210 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_2(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141881210

// @f4 0x141881270
// hkRefPtr<hkbHandIkDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141881280 {
// Object whose control word at +8 packs a 16-bit count and a 16-bit flag.
struct RefObject {
    void** vtable;
    uint16_t refCount;
    uint16_t flag;
};

struct SmartPointer {
    RefObject* ptr;
};

void hkRefPtr_setAndDontIncrementRefCount_3(SmartPointer* self, RefObject* value) {
    RefObject* old = self->ptr;
    if (old != nullptr && old != value && old->flag != 0) {
        uint32_t expected, desired;
        for (;;) {
            expected = *(uint32_t*)&old->refCount;
            desired = expected ^ (((expected - 1) ^ expected) & 0xffffu);
            if (_InterlockedCompareExchange((long*)&old->refCount,
                                            (long)desired, (long)expected) == (long)expected)
                break;
        }
        if ((uint16_t)desired == 0) {
            typedef void (__fastcall* ReleaseFn)(RefObject*);
            ((ReleaseFn)old->vtable[3])(old);
        }
    }
    self->ptr = value;
}
}   // namespace f4m_141881280

// @f4 0x1418812e0
// hkRefPtr<hkbRagdollDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1418812f0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_4(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418812f0
