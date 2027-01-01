#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14082ef40
// TransitionState::Begin   tescamerastate.cpp:33
namespace f4m_14082ef50 {
class NiMatrix3;
class NiQuaternion;
class TransitionState;
class NiQuaternion {
public:
    void FromRotation(NiMatrix3 const &);
};
class TransitionState {
public:
    static void CorrectQuaternion(NiQuaternion &, NiQuaternion const &);
protected:
    virtual void Begin();
};

extern uint64_t DAT_145b5b6d8;
bool TESCamera_GetCameraRoot(uint8_t *, uint8_t *);

inline uint32_t decref_16(int64_t * v1, int64_t * home_10)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*home_10 + 8))(home_10);
    }
    return count;
}

// src: PC_PDB_2019 0x14082ef50
void TransitionState::Begin()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    bool v2;
    int64_t *home_10;

    home_10 = (int64_t *)0x0;
    v2 = TESCamera_GetCameraRoot(*(uint8_t **)(self + 0x18),(uint8_t *)&home_10);
    if (v2) {
        ((NiQuaternion *)((uint8_t *)(self + 0x28)))->FromRotation(*(NiMatrix3 const *)((uint8_t *)(home_10 + 6)));
        TransitionState::CorrectQuaternion(*(NiQuaternion *)((uint8_t *)(self + 0x28)), *(NiQuaternion const *)((uint8_t *)(self + 0x38)));
        *(int *)(self + 0x48) = (int)home_10[0x14];
        *(uint32_t *)(self + 0x4c) = *(uint32_t *)((int64_t)home_10 + 0xa4);
        *(int *)(self + 0x50) = (int)home_10[0x15];
        *(uint64_t *)(self + 0x60) = DAT_145b5b6d8;
    }
    if (home_10 != (int64_t *)0x0) {
        v1 = home_10 + 1;
        decref_16(v1, home_10);
    }
    return;
}
}   // namespace f4m_14082ef50
