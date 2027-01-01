#include "f4_common.h"
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" { extern const __declspec(align(16)) int hkVector4fComparison_maskToComparison_f[16 * 4]; }
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1407d6cd0
// BGSWaterCollisionManager::ShouldProcessBody   bgswatercollisionmanager.cpp:225
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1407d6ce0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char pad44[0x90 - 0x44];
    bool isValid() const { return (m_flags & 3) != 0; }
};

class hknpBSWorld {
public:
    char pad000[0x20];
    hkArray<hknpBody> m_bodies;
    char pad030[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_check;

    struct ReadAccess {
        hknpThreadSafetyCheck* check;
        __forceinline ReadAccess(hknpThreadSafetyCheck* c) throw() : check(c) { check->acquireReadAccess(); }
        __forceinline void Release() throw() { check->releaseReadAccess(); }
    };
    __forceinline unsigned isBodyValid(hknpBodyId aId) const throw() {
        ReadAccess access(&m_check);
        unsigned valid = aId.isValid() && aId.value() < (unsigned)m_bodies.getCapacity() && m_bodies[(int)aId.value()].isValid();
        access.Release();
        return valid;
    }
    __forceinline const hknpBody& getBody(hknpBodyId aId) const throw() {
        ReadAccess access(&m_check);
        const hknpBody& body = m_bodies[(int)aId.value()];
        access.Release();
        return body;
    }
};

struct BodyIdSet {
    struct Entry {
        hknpBodyId key;
        Entry* next;
    };
    unsigned pad00;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue) throw();
extern bool BSTSetBase_GetIsElement(void* self, const hknpBodyId& arElem) throw();

extern BodyIdSet DAT_14374a1c0;
extern unsigned char BGSWaterCollisionManager_UnderwaterBodySet[];
extern hkVector4f PlayerPosition;
extern float fDistanceLODSquared;
extern float DAT_14372b460;
extern float fBS2HkScaleSC;

static __forceinline bool Contains(const BodyIdSet& set, const hknpBodyId& key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key.value(), 0);
    if (set.entries) {
        const BodyIdSet::Entry* cursor = set.entries + ((set.capacity - 1) & size_t(hash));
        if (cursor && cursor->next) {
            do {
                if (cursor->key.value() == key.value())
                    return true;
                cursor = cursor->next;
            } while (cursor && cursor != set.sentinel);
        }
    }
    return false;
}

namespace BGSWaterCollisionManager {
// src: PC_PDB_2019 0x1407d6ce0
bool ShouldProcessBody(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld, float afWaterHeight) {
    if (apPhysicsWorld) {
        if (!apPhysicsWorld->isBodyValid(aBodyId))
            return false;
        if (Contains(DAT_14374a1c0, aBodyId))
            return false;
        hkVector4f position = apPhysicsWorld->getBody(aBodyId).m_transform.getTranslation();
        hkVector4f offset;
        offset.setSub(position, PlayerPosition);
        if (!(fDistanceLODSquared >= offset.lengthSquared<3>().getReal())) {
            BSTSetBase_GetIsElement(BGSWaterCollisionManager_UnderwaterBodySet, aBodyId);
            return false;
        }
        if (!(fBS2HkScaleSC * DAT_14372b460 + afWaterHeight >= position.getComponent(2).getReal()))
            return BSTSetBase_GetIsElement(BGSWaterCollisionManager_UnderwaterBodySet, aBodyId);
        return true;
    }
    return false;
}
}
}   // namespace f4m_1407d6ce0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
