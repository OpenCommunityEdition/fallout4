#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bshavok/bsclothextradata.h"
#include "bshavok/bsclothutils.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

#undef BS_FILE
#define BS_FILE "BSClothExtraData.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

const BSFixedString BSClothExtraData::ExtraDataStr("CED");

NiObject *BSClothExtraData::CreateObject() {
    AutoMemContext memContext(MC_HAVOK_SYSTEM, true, BS_FILE, 102);
    return new BSClothExtraData;
}

namespace CreateNS_BSClothExtraData {

NiObject *Create() {
    return BSClothExtraData::CreateObject();
}

}  // namespace CreateNS_BSClothExtraData

void BSClothExtraData::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSClothExtraData::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

bool BSClothExtraData::IsEqual(NiObject *pObject) {
    return NiObject::IsEqual(pObject);
}

NiObject *BSClothExtraData::CreateClone(NiCloningProcess &arCloning) {
    AutoMemContext memContext(MC_HAVOK_SYSTEM, true, BS_FILE, 155);
    BSClothExtraData *pClothExtraData = new BSClothExtraData;
    CopyMembers(pClothExtraData, arCloning);
    return pClothExtraData;
}

bool BSClothExtraData::KeepForExport() const {
    return true;
}

void BSClothExtraData::SetTargetLODLevel(BSClothUtils::BSClothLODLevel aeClothLodLevel) {
    for (hkRefPtr<hclClothInstance> &rRefPtr : ClothInstanceA) {
        hclClothInstance *pcloth = rRefPtr.val();
        if (pcloth->m_transformSets.getSize() > 0)
            static_cast<BSClothUtils::BSTransformSet *>(*pcloth->m_transformSets.begin())->SetTargetLODLevel(aeClothLodLevel);
    }
}

void BSClothExtraData::SetSettleOnTransitionToSim(bool abSettle) {
    unsigned int count = ClothInstanceA.QSize();
    hkRefPtr<hclClothInstance> *iterator = 0;
    if (count)
        iterator = &ClothInstanceA.GetFirst();
    hkRefPtr<hclClothInstance> *current = iterator;
    hkRefPtr<hclClothInstance> *pRefPtr = 0;
    if (count)
        pRefPtr = &(&ClothInstanceA.GetFirst())[count];
    hkRefPtr<hclClothInstance> *end = pRefPtr;
    while (current != end) {
        hclClothInstance *pcloth = (*current).val();
        if (pcloth->m_transformSets.getSize() > 0)
            static_cast<BSClothUtils::BSTransformSet *>(*pcloth->m_transformSets.begin())->SetSettleOnTransitionToSim(abSettle);
        ++current;
    }
}
