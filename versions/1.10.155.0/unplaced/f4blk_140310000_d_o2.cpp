#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>


// 1.10.163: 0x14031d734
namespace f4m_14031d734 {
struct TESLevItemPrimaryBase_14031d734 {
    virtual ~TESLevItemPrimaryBase_14031d734();
    char pad[0x60];
};

struct TESLevItemSecondaryBase_14031d734 {
    virtual ~TESLevItemSecondaryBase_14031d734();
};

class TESLevItem : public TESLevItemPrimaryBase_14031d734, public TESLevItemSecondaryBase_14031d734 {
public:
    // src: RTTI 0x14031d734
    virtual ~TESLevItem();
};


template <class T>
void InstantiateVtable_14031d734() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14031d734<TESLevItem>();
}   // namespace f4m_14031d734
