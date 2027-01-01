#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "shared/tesforms/objects/tesobjecttree_defs.h"

#undef BS_FILE
#define BS_FILE "BSSkinInstance.cpp"

NiObject *BSSkin::BoneData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SKIN, true, BS_FILE, 52);
    return new BoneData;
}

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

BSSkin::Instance::~Instance() {
    NiPoint3A *memory = pScaleA;
    if (memory) {
        MemoryManager::Instance().Deallocate(memory);
        pScaleA = 0;
    }
    _NiAlignedFree(pvBoneMatrices);
    _NiAlignedFree(pvPrevBoneMatrices);
}

void BSSkin::Instance::SetScales(const NiPoint3A *apScaleA, unsigned int auiSize) {
    if (apScaleA) {
        if (auiSize == BoneTransA.QSize()) {
            if (!pScaleA)
                pScaleA = new NiPoint3A[BoneTransA.QSize()];
            for (unsigned int i = 0; i < BoneTransA.QSize(); ++i)
                pScaleA[i] = apScaleA[i];
        }
    } else if (pScaleA) {
        delete[] pScaleA;
        pScaleA = 0;
    }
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

void BSSkin::Instance::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
    arStream.SaveLinkID(pRootParent);
    arStream.SaveLinkID(&QBoneData());
    unsigned int uiscales = BoneTransA.QSize();
    NiBinaryStream *stream = &arStream.Ostr();
    NiStreamSaveBinary(arStream, uiscales);
    for (const NiAVObject *&rAVObject : BoneA) {
        const NiObject *object = rAVObject;
        arStream.SaveLinkID(object);
    }
    const NiPoint3A *pscales = QScales();
    unsigned int uibones = pscales ? uiscales : 0;
    stream = &arStream.Ostr();
    NiStreamSaveBinary(arStream, uibones);
    if (uibones) {
        for (unsigned int i = 0; i < uibones; ++i)
            pscales[i].SaveBinary(arStream);
    }
}

void BSSkin::Instance::PostLinkObject(NiStream &) {
}

bool BSSkin::Instance::RegisterStreamables(NiStream &arStream) {
    if (!NiObject::RegisterStreamables(arStream))
        return false;
    if (pRootParent)
        const_cast<NiAVObject *>(pRootParent)->RegisterStreamables(arStream);
    spBoneData->RegisterStreamables(arStream);
    for (const NiAVObject *&it : BoneA) {
        if (it)
            const_cast<NiAVObject *>(it)->RegisterStreamables(arStream);
    }
    return true;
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
