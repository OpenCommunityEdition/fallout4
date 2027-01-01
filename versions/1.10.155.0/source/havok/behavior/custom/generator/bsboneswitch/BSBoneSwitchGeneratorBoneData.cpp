#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorbonedata.h"

BSBoneSwitchGeneratorBoneData::BSBoneSwitchGeneratorBoneData() : m_pGenerator(0) {
    m_spBoneWeight = 0;
}

void BSBoneSwitchGeneratorBoneData::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
    if (m_spBoneWeight)
        m_spBoneWeight->collectBindables(arHkbBindableCollector);
}
