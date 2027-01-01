#include <intrin.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiSkinData::BoneVertData::BoneVertData() : m_usVert(0), m_fWeight(0.0f) {}

int NiSkinData::BoneVertData::Compare(const void *pv0, const void *pv1) {
    if (static_cast<const NiSkinData::BoneVertData *>(pv0)->m_usVert < static_cast<const NiSkinData::BoneVertData *>(pv1)->m_usVert)
        return -1;
    return static_cast<const NiSkinData::BoneVertData *>(pv0)->m_usVert > static_cast<const NiSkinData::BoneVertData *>(pv1)->m_usVert;
}

NiSkinData::~NiSkinData() {
    FreeBoneVertData();
    NiSkinData::BoneData *boneData = m_pkBoneData;
    MemoryManager::Instance().Deallocate(boneData);
}

namespace CreateNS_NiSkinData {

NiObject *Create() {
    return NiSkinData::CreateObject();
}

}  // namespace CreateNS_NiSkinData

void NiSkinData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiSkinData::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiObject::RegisterStreamables(kStream);
    return bResult != false;
}
