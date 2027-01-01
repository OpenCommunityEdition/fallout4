#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>


// 1.10.163: 0x141a8ea00
namespace f4m_141a8ea00 {
struct hkInspectProcessPrimaryBase_141a8ea00 {
    virtual ~hkInspectProcessPrimaryBase_141a8ea00();
    char pad[0x8];
};

struct hkInspectProcessSecondaryBase_141a8ea00 {
    virtual ~hkInspectProcessSecondaryBase_141a8ea00();
};

class hkInspectProcess : public hkInspectProcessPrimaryBase_141a8ea00, public hkInspectProcessSecondaryBase_141a8ea00 {
public:
    // src: RTTI 0x141a8ea00
    virtual ~hkInspectProcess();
};


template <class T>
void InstantiateVtable_141a8ea00() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141a8ea00<hkInspectProcess>();
}   // namespace f4m_141a8ea00
