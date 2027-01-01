// @f4 0x140d6f1b0
// Actor::~Actor   actor.cpp:1540
#include "f4_common.h"
#include <intrin.h>
typedef uint64_t vfunc_t(...);

class Actor;
class BSTSmallArrayHeapAllocatorCore;
class MemoryManager;
void Actor_dtor(uint8_t *self);
class Actor {
public:
    virtual void Predestroy();
};
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};
class MemoryManager {
    friend void ::Actor_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142d05a08;
extern uint8_t DAT_142d3f208;
extern uint8_t DAT_142d3f340;
extern uint8_t DAT_142d3f358;
extern uint8_t DAT_142d3f370;
extern uint8_t DAT_142d3f388;
extern uint8_t DAT_142d3f3a0;
extern uint8_t DAT_142d3f3b8;
extern uint8_t DAT_142d3fd58;
extern uint8_t DAT_142d3fd70;
extern uint8_t DAT_142d3fd88;
extern uint8_t DAT_142d3fda0;
extern uint8_t DAT_142d3fdb8;
extern uint8_t DAT_142d3fe90;
extern uint8_t DAT_142d3feb8;
extern uint8_t DAT_142d3ff18;
extern uint8_t DAT_142d3ff88;
extern uint8_t DAT_142d400c8;
extern uint8_t DAT_142d400e0;
extern uint8_t DAT_142d400f8;
extern uint8_t DAT_142d40110;
extern uint8_t DAT_142d40128;
extern uint8_t DAT_142d40140;
extern uint8_t DAT_142d40158;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void BipedAnim_dtor(uint8_t *);
void TESObjectREFR_dtor(uint8_t *);
void MagicTarget_dtor(uint8_t *);

void BSTEventSource_dtor(uint8_t *);
void BSTEventSource_dtor_2(uint8_t *);
void BSTEventSource_dtor_3(uint8_t *);
void BSTEventSource_dtor_4(uint8_t *);
void ActorValueStorage_dtor(uint8_t *);
void IPostAnimationChannelUpdateFunctor_dtor(uint8_t *);

void BSTArrayBase_dtor(uint8_t *);

uint8_t IMovementInterface_dtor(uint8_t *);

struct SmallArrayCore {
    uint32_t flags;
    uint32_t pad;
    uint8_t *heap;
    uint8_t *Data() { return (flags & 0x80000000) ? (uint8_t *)&heap : heap; }
};
struct SmallArray {
    SmallArrayCore alloc;
    uint32_t size;
    void Destroy()
    {
        if (alloc.Data() != 0) {
            ((::BSTSmallArrayHeapAllocatorCore *)((uint8_t *)&alloc))->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor((uint8_t *)&size);
    }
};

void Actor_dtor(uint8_t *self)
{
    int *v1;
    uint8_t *this_00;
    uint64_t *v2;

    uint8_t loaded = self[0x10b];
    *(uint8_t ***)self = (uint8_t **)(&DAT_142d3f3b8);
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&DAT_142d3fd58);
    *(uint8_t ***)(self + 0x30) = (uint8_t **)(&DAT_142d3fd70);
    *(uint8_t ***)(self + 0x38) = (uint8_t **)(&DAT_142d3fd88);
    *(uint8_t ***)(self + 0x40) = (uint8_t **)(&DAT_142d3fda0);
    *(uint8_t ***)(self + 0x48) = (uint8_t **)(&DAT_142d3fdb8);
    *(uint8_t ***)(self + 0x50) = (uint8_t **)(&DAT_142d3fe90);
    *(uint8_t ***)(self + 0x58) = (uint8_t **)(&DAT_142d3feb8);
    *(uint8_t ***)(self + 0x110) = (uint8_t **)(&DAT_142d3ff18);
    *(uint8_t ***)(self + 0x128) = (uint8_t **)(&DAT_142d3ff88);
    *(uint8_t ***)(self + 0x138) = (uint8_t **)(&DAT_142d400c8);
    *(uint8_t ***)(self + 0x140) = (uint8_t **)(&DAT_142d400e0);
    *(uint8_t ***)(self + 0x148) = (uint8_t **)(&DAT_142d400f8);
    *(uint8_t ***)(self + 0x150) = (uint8_t **)(&DAT_142d40110);
    *(uint8_t ***)(self + 0x158) = (uint8_t **)(&DAT_142d40128);
    *(uint8_t ***)(self + 0x160) = (uint8_t **)(&DAT_142d40140);
    *(uint8_t ***)(self + 0x168) = (uint8_t **)(&DAT_142d40158);
    if (loaded == (uint8_t)0x0) {
        ((::Actor *)(self))->Actor::Predestroy();
    }
    this_00 = *(uint8_t **)(self + 0x428);
    if (this_00 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_00) == 0) {
            BipedAnim_dtor(this_00);
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
    }
    ((SmallArray *)(self + 0x3b0))->Destroy();
    ActorValueStorage_dtor((uint8_t *)(self + 0x338));
    v2 = *(uint64_t **)(self + 0x318);
    if (v2 != (uint64_t *)0x0) {
        v1 = (int *)(v2 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
        }
    }
    BSTEventSource_dtor((uint8_t *)(self + 0x278));
    BSTEventSource_dtor_2 ((uint8_t *)(self + 0x220));
    BSTEventSource_dtor_3 ((uint8_t *)(self + 0x1c8));
    BSTEventSource_dtor_4 ((uint8_t *)(self + 0x170));
    IPostAnimationChannelUpdateFunctor_dtor((uint8_t *)(self + 0x168));
    *(uint8_t ***)(self + 0x160) = (uint8_t **)(&DAT_142d3f3a0);
    *(uint8_t ***)(self + 0x158) = (uint8_t **)(&DAT_142d3f388);
    *(uint8_t ***)(self + 0x150) = (uint8_t **)(&DAT_142d3f370);
    *(uint8_t ***)(self + 0x148) = (uint8_t **)(&DAT_142d3f358);
    *(uint8_t ***)(self + 0x140) = (uint8_t **)(&DAT_142d05a08);
    *(uint8_t ***)(self + 0x138) = (uint8_t **)(&DAT_142d3f340);
    *(uint8_t ***)(self + 0x128) = (uint8_t **)(&DAT_142d3f208);
    IMovementInterface_dtor(self + 0x128);
    MagicTarget_dtor((uint8_t *)(self + 0x110));
    TESObjectREFR_dtor((uint8_t *)self);
    return;
}
