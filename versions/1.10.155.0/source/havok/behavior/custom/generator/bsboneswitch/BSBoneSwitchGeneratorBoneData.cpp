#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorbonedata.h"

BSBoneSwitchGeneratorBoneData::BSBoneSwitchGeneratorBoneData() : m_pGenerator(0) {
    m_spBoneWeight = 0;
}
