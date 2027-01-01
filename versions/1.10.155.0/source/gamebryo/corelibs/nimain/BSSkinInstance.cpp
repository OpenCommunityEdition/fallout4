#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "shared/tesforms/objects/tesobjecttree_defs.h"

namespace BSSkin { namespace CreateNS_BoneData {

NiObject *Create() {
    return BoneData::CreateObject();
}

}}  // namespace BSSkin::CreateNS_BoneData

void BSSkin::BoneData::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool BSSkin::BoneData::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

bool BSSkin::BoneData::IsEqual(NiObject *apObject) {
    return NiObject::IsEqual(apObject);
}

namespace BSSkin {

void Instance::AllocBoneData() {
    if (!spBoneData) {
        BoneData *pBoneData = new BoneData(BoneTransA.QSize());
        spBoneData = pBoneData;
    }
}

}  // namespace BSSkin

NiObject *BSSkin::Instance::CreateClone(NiCloningProcess &arProcess) {
    if (NeedClone(arProcess))
        return MakeClone(arProcess);
    return this;
}

namespace BSSkin {

const NiAVObject *Instance::ReplaceBone(unsigned int auiIndex, const NiAVObject *apBone) {
    if (apBone && auiIndex < BoneTransA.QSize()) {
        const NiAVObject *const pAVObject = BoneA[auiIndex];
        BoneA[auiIndex] = apBone;
        BoneTransA[auiIndex] = &apBone->GetWorldTransform();
        return pAVObject;
    }
    return 0;
}

}  // namespace BSSkin

NiObject *BSSkin::Instance::CreateObject() {
    AutoMemContext tempMemContext24(MC_GB_SKIN, false, __FILE__, __LINE__);
    return new BSSkin::Instance;
}

namespace BSSkin { namespace CreateNS_Instance {

NiObject *Create() {
    return Instance::CreateObject();
}

}}  // namespace BSSkin::CreateNS_Instance

void BSSkin::Instance::PostLinkObject(NiStream &) {
}

bool BSSkin::Instance::IsEqual(NiObject *apObject) {
    return NiObject::IsEqual(apObject);
}

namespace BSSkin {

void RegisterLoaders() {
    NiStream::RegisterLoader("BSSkin::BoneData", BSSkin::BoneData::CreateObject);
    NiStream::RegisterLoader("BSSkin::Instance", BSSkin::Instance::CreateObject);
}

void UnregisterLoaders() {
    NiStream::UnregisterLoader("BSSkin::BoneData");
    NiStream::UnregisterLoader("BSSkin::Instance");
}

}  // namespace BSSkin
