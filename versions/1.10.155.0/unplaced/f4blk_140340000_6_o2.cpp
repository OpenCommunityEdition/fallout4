#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>


// 1.10.163: 0x140346d68
namespace f4m_140346d68 {
struct TESObjectSTATPrimaryBase_140346d68 {
    virtual ~TESObjectSTATPrimaryBase_140346d68();
    char pad[0x60];
};

struct TESObjectSTATSecondaryBase_140346d68 {
    virtual ~TESObjectSTATSecondaryBase_140346d68();
};

class TESObjectSTAT : public TESObjectSTATPrimaryBase_140346d68, public TESObjectSTATSecondaryBase_140346d68 {
public:
    // src: RTTI 0x140346d68
    virtual ~TESObjectSTAT();
};


template <class T>
void InstantiateVtable_140346d68() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140346d68<TESObjectSTAT>();
}   // namespace f4m_140346d68
