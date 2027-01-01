#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>


// 1.10.163: 0x141a94af0
namespace f4m_141a94af0 {
struct hkServerDebugDisplayHandlerPrimaryBase_141a94af0 {
    virtual ~hkServerDebugDisplayHandlerPrimaryBase_141a94af0();
    char pad[0x8];
};

struct hkServerDebugDisplayHandlerSecondaryBase_141a94af0 {
    virtual ~hkServerDebugDisplayHandlerSecondaryBase_141a94af0();
};

class hkServerDebugDisplayHandler : public hkServerDebugDisplayHandlerPrimaryBase_141a94af0, public hkServerDebugDisplayHandlerSecondaryBase_141a94af0 {
public:
    // src: RTTI 0x141a94af0
    virtual ~hkServerDebugDisplayHandler();
};


template <class T>
void InstantiateVtable_141a94af0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141a94af0<hkServerDebugDisplayHandler>();
}   // namespace f4m_141a94af0

// 1.10.163: 0x141a94afc
namespace f4m_141a94afc {
struct hkServerDebugDisplayHandlerPrimaryBase_141a94afc {
    virtual ~hkServerDebugDisplayHandlerPrimaryBase_141a94afc();
    char pad[0x38];
};

struct hkServerDebugDisplayHandlerSecondaryBase_141a94afc {
    virtual ~hkServerDebugDisplayHandlerSecondaryBase_141a94afc();
};

class hkServerDebugDisplayHandler : public hkServerDebugDisplayHandlerPrimaryBase_141a94afc, public hkServerDebugDisplayHandlerSecondaryBase_141a94afc {
public:
    // src: RTTI 0x141a94afc
    virtual ~hkServerDebugDisplayHandler();
};


template <class T>
void InstantiateVtable_141a94afc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141a94afc<hkServerDebugDisplayHandler>();
}   // namespace f4m_141a94afc
