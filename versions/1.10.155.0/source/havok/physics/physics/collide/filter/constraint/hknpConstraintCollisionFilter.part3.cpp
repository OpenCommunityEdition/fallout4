#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x14176a8a0
// hknpConstraintCollisionFilter::hknpConstraintCollisionFilter   hknpconstraintcollisionfilter.cpp:15
namespace f4m_14176a8b0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned char u10;
	char pad11[0x1f];
	unsigned __int64 u30;
};
extern void* DAT_142dc4848[];
void hknpPairCollisionFilter_ctor(Object* apThis);

Object* hknpConstraintCollisionFilter_ctor(Object* apThis)
{
	hknpPairCollisionFilter_ctor(apThis);
	apThis->pVtable = DAT_142dc4848;
	apThis->u10 = 1;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_14176a8b0

// @f4 0x14176a940
// hknpConstraintCollisionFilter::updateFromWorld   hknpconstraintcollisionfilter.cpp:31
namespace f4m_14176a950 {
struct Block64 {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

struct Block256 {
    Block64 b00, b40, b80, bc0;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpConstraint {
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t m_flags;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class hknpConstraintManager {
public:
    struct Iterator {
        Iterator(const hknpConstraintManager& manager);

        bool isValid() const { return m_index != 0x7fffffff; }
        const hknpConstraint& getConstraint() const { return m_entries[m_index]; }

        void next() {
            while (++m_index < m_count) {
                if (m_entries[m_index].m_bodyIdA.m_serialAndIndex != 0x7fffffff) {
                    return;
                }
            }
            m_index = 0x7fffffff;
        }

        const hknpConstraint* m_entries;
        uint32_t m_count;
        uint32_t m_index;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class hknpWorld {
public:
    Block256 b000;
    uint64_t f100, f108, f110, f118;
    hknpConstraintManager m_constraintManager;
    Block256 b150, b250, b350, b450, b550;
    Block64 b650;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpConstraintManager::Iterator getConstraintIterator() {
        m_threadSafetyCheck.acquireReadAccess();
        hknpConstraintManager::Iterator it(m_constraintManager);
        m_threadSafetyCheck.releaseReadAccess();
        return it;
    }
};

class hknpPairCollisionFilter {
public:
    void clearAll();
    int disableCollisionsBetween(hknpWorld* world, hknpBodyId bodyA, hknpBodyId bodyB);
};

class hknpConstraintCollisionFilter : public hknpPairCollisionFilter {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    hknpWorld* m_subscribedWorld;

    void updateFromWorld(hknpWorld* world);
};

// src: PC_PDB_2019 0x14176a950
void hknpConstraintCollisionFilter::updateFromWorld(hknpWorld* world)
{
    clearAll();

    hknpConstraintManager::Iterator it = world->getConstraintIterator();
    while (it.isValid()) {
        if (!(it.getConstraint().m_flags & 4)) {
            disableCollisionsBetween(world, it.getConstraint().m_bodyIdA, it.getConstraint().m_bodyIdB);
        }
        it.next();
    }
}
}   // namespace f4m_14176a950

// @f4 0x14176aa30
// hknpConstraintCollisionFilter::subscribeToWorld   hknpconstraintcollisionfilter.cpp:44
namespace f4m_14176aa40 {
struct Arg1;
struct Object;

struct Member560_Arg1
{
	char data[0x8];
};

struct Member568_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x560];
	Member560_Arg1 k560;
	Member568_Arg1 k568;
};

struct Object
{
	char pad00[0x30];
	Arg1* p30;
};

extern char DAT_142dc4890[];
void hknpConstraintCollisionFilter_unsubscribeFromWorld();
void hknpConstraintCollisionFilter_onConstraintEnabledSignal();
unsigned __int64 hkSignal2_subscribe(void*, Object*, void*, void*);
void hknpConstraintCollisionFilter_onConstraintDisabledSignal();

void hknpConstraintCollisionFilter_subscribeToWorld(Object* apThis, Arg1* apArg1)
{
	hknpConstraintCollisionFilter_unsubscribeFromWorld();
	unsigned __int64 r1 = hkSignal2_subscribe(&apArg1->k560, apThis, hknpConstraintCollisionFilter_onConstraintEnabledSignal, DAT_142dc4890);
	unsigned __int64 v0 = r1;
	unsigned __int64 r2 = hkSignal2_subscribe(&apArg1->k568, apThis, hknpConstraintCollisionFilter_onConstraintDisabledSignal, DAT_142dc4890);
	unsigned __int64 v1 = r2;
	apThis->p30 = apArg1;
}
}   // namespace f4m_14176aa40
