#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"


// 1.10.163: 0x1404a7c58
namespace f4m_1404a7c58 {
struct BGSCollisionLayerPrimaryBase_1404a7c58 {
    virtual ~BGSCollisionLayerPrimaryBase_1404a7c58();
    char pad[0x18];
};

struct BGSCollisionLayerSecondaryBase_1404a7c58 {
    virtual ~BGSCollisionLayerSecondaryBase_1404a7c58();
};

class BGSCollisionLayer : public BGSCollisionLayerPrimaryBase_1404a7c58, public BGSCollisionLayerSecondaryBase_1404a7c58 {
public:
    // src: RTTI 0x1404a7c58
    virtual ~BGSCollisionLayer();
};


template <class T>
void InstantiateVtable_1404a7c58() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1404a7c58<BGSCollisionLayer>();
}   // namespace f4m_1404a7c58
