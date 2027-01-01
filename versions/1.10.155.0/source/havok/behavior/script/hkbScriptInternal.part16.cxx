// @f4 0x141a26a70
// hkbInternal::hks::CodeGenerator::FunctionGenerationState::~FunctionGenerationState   compilersdcodegenerator.cpp:86
#include "f4_common.h"

namespace hkbInternal {
namespace hks {
enum AllocTypes {};
class MemoryManager;
}
}
void CodeGenerator_FunctionGenerationState_dtor(uint8_t *self);
namespace hkbInternal {
namespace hks {
class MemoryManager {
public:
    void release(void *, unsigned __int64, ::hkbInternal::hks::AllocTypes);
};
}
}

void hks_HksDynamicDestructVector_dtor(uint8_t *);
void hks_HksDynamicDestructVector_dtor_2(uint8_t *);
void hks_HksDynamicDestructVector_dtor_3(uint8_t *);
void hks_HksDynamicDestructVector_dtor_4(uint8_t *);
void hks_HksDynamicDestructVector_dtor_5(uint8_t *);
void hks_HksDynamicDestructVector_dtor_6(uint8_t *);
void hks_HksDynamicDestructVector_dtor_7(uint8_t *);
void hks_HksDynamicVector_dtor(uint8_t *);
void hks_HksDynamicVector_dtor_2(uint8_t *);
void hks_HksDynamicVector_dtor_3(uint8_t *);
void hks_HksDynamicVector_dtor_4(uint8_t *);

void CodeGenerator_FunctionGenerationState_dtor(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *v2;

    v2 = *(uint8_t **)(*(int64_t *)(self + 0x1de8) + 0x68);
    while (v2 != (uint8_t *)0x0) {
        v1 = *(uint8_t **)((int64_t)v2 + 0x68);
        ((::hkbInternal::hks::MemoryManager *)(*(uint8_t **)(*(int64_t *)(self + 0x1d68) + 0x10)))->release((void *)(v2), 0x78, (::hkbInternal::hks::AllocTypes)(0x21));
        v2 = v1;
    }
    hks_HksDynamicDestructVector_dtor_5 ((uint8_t *)(self + 0x17c0));
    hks_HksDynamicDestructVector_dtor_6 ((uint8_t *)(self + 0x1708));
    hks_HksDynamicDestructVector_dtor_4 ((uint8_t *)(self + 0x1340));
    hks_HksDynamicDestructVector_dtor_3 ((uint8_t *)(self + 0x1138));
    hks_HksDynamicVector_dtor_4 ((uint8_t *)(self + 0xf70));
    hks_HksDynamicDestructVector_dtor_7 ((uint8_t *)(self + 0xe90));
    v2 = *(uint8_t **)(*(int64_t *)(self + 0xe60) + 0x28);
    while (v2 != (uint8_t *)0x0) {
        v1 = *(uint8_t **)((int64_t)v2 + 0x28);
        ((::hkbInternal::hks::MemoryManager *)(*(uint8_t **)(*(int64_t *)(self + 0xe20) + 0x10)))->release((void *)(v2), 0x38, (::hkbInternal::hks::AllocTypes)(0x21));
        v2 = v1;
    }
    hks_HksDynamicDestructVector_dtor ((uint8_t *)(self + 0xcd8));
    v2 = *(uint8_t **)(*(int64_t *)(self + 0xcb0) + 0x48);
    while (v2 != (uint8_t *)0x0) {
        v1 = *(uint8_t **)((int64_t)v2 + 0x48);
        ((::hkbInternal::hks::MemoryManager *)(*(uint8_t **)(*(int64_t *)(self + 0xc50) + 0x10)))->release((void *)(v2), 0x58, (::hkbInternal::hks::AllocTypes)(0x21));
        v2 = v1;
    }
    hks_HksDynamicVector_dtor((uint8_t *)(self + 0x7f0));
    hks_HksDynamicVector_dtor_3 ((uint8_t *)(self + 0x3a8));
    hks_HksDynamicDestructVector_dtor_2 ((uint8_t *)(self + 0x260));
    hks_HksDynamicVector_dtor_2 ((uint8_t *)(self + 0x18));
    return;
}
