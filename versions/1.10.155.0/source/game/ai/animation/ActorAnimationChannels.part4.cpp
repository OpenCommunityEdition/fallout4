#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f631d0
// ActorLeftWeaponSpeedChannel<Actor,float>::operator()   actoranimationchannels.cpp:345
namespace f4m_140f631e0 {
// A reference-counted object deleted through its virtual destructor.
class CountedRef {
public:
    virtual void* DeleteThis(uint32_t flags);
    volatile long refCount;
};

// A lookup result holding a counted reference.
struct LookupResult {
    ~LookupResult() {
        CountedRef* held = ref;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    uint64_t key;
    CountedRef* ref;
};

class ScoredActor {
public:
    LookupResult Actor_GetCurrentWeapon(uint32_t mode);
    float CombatFormulas_CalcWeaponAnimationSpeed(const LookupResult& result, uint32_t mode);
};

// Scores actor against its own lookup result into score.
void ActorLeftWeaponSpeedChannel_op_call(void* unused1, void* unused2, void* unused3, ScoredActor* actor, float* score) {
    LookupResult result = actor->Actor_GetCurrentWeapon(1);
    *score = actor->CombatFormulas_CalcWeaponAnimationSpeed(result, 1);
}
}   // namespace f4m_140f631e0
