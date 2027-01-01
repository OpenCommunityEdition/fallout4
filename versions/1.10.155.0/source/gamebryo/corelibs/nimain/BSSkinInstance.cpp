#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void BSSkin::BoneData::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool BSSkin::BoneData::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

bool BSSkin::BoneData::IsEqual(NiObject *apObject) {
    return NiObject::IsEqual(apObject);
}

NiObject * BSSkin::Instance::CreateClone(NiCloningProcess &arProcess) {
    if (NeedClone(arProcess))
        return MakeClone(arProcess);
    return this;
}

void BSSkin::Instance::PostLinkObject(NiStream &__formal) {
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
