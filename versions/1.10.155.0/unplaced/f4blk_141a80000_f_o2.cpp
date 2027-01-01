#include "f4_common.h"
#include <cstdint>
#include <stdint.h>


// 1.10.163: 0x141a8f60c
namespace f4m_141a8f60c {
struct hkRemoteObjectProcessPrimaryBase_141a8f60c {
    virtual ~hkRemoteObjectProcessPrimaryBase_141a8f60c();
    char pad[0x8];
};

struct hkRemoteObjectProcessSecondaryBase_141a8f60c {
    virtual ~hkRemoteObjectProcessSecondaryBase_141a8f60c();
};

class hkRemoteObjectProcess : public hkRemoteObjectProcessPrimaryBase_141a8f60c, public hkRemoteObjectProcessSecondaryBase_141a8f60c {
public:
    // src: RTTI 0x141a8f60c
    virtual ~hkRemoteObjectProcess();
};


template <class T>
void InstantiateVtable_141a8f60c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141a8f60c<hkRemoteObjectProcess>();
}   // namespace f4m_141a8f60c
