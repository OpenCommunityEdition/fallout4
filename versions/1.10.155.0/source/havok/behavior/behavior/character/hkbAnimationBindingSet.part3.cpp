#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141878760
// hkbAnimationBindingSet::clear   hkbanimationbindingset.cpp:31
namespace f4m_141878770 {
// hkbAnimationBindingSet::clear
// src: PC_PDB_2019 0x141878770

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
};

class hkbAssetBundle : public hkReferencedObject {
};

class hkbAnimationBindingSet : public hkReferencedObject {
public:
    void clear();

    hkArray<hkbAssetBundle*> m_assetBundles;                       // 10
    hkArray<hkRefPtr<hkbAnimationBindingWithTriggers> > m_bindings; // 20
};

void hkbAnimationBindingSet::clear()
{
    m_bindings.clear();
    const int numBundles = m_assetBundles.getSize();
    for (int i = 0; i < numBundles; ++i) {
        if (m_assetBundles[i] != 0) {
            m_assetBundles[i]->removeReference();
        }
    }
    m_assetBundles.clear();
}
}   // namespace f4m_141878770
