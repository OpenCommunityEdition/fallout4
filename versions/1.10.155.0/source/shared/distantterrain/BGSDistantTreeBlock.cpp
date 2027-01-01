#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsmain/bsutilities.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/distantterrain/bgsterrainnode.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\DistantTerrain\\BGSDistantTreeBlock.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> BGSDistantTreeBlock::TreeTypes;
SettingT<INISettingCollection> uDistantTreeBlockCacheSizePerCell("uDistantTreeBlockCacheSizePerCell:TerrainManager", 1u);

BGSDistantTreeBlock::BGSDistantTreeBlock(BGSTerrainNode *apNode, unsigned int auiLevel) : pNode(apNode), bDoneLoading(false),
                                         bAttached(false), bAllVisible(true) {
    uiLevel = auiLevel;
}

BGSDistantTreeBlock::~BGSDistantTreeBlock() {}

void BGSDistantTreeBlock::OnLoadFinished() {
    AutoMemContext memContext(MC_LOD_TREE, true, BS_FILE, 319);
    bDoneLoading = true;
    pNode->QManager()->SetNeedsImmediateUpdate(pNode->GetX(), pNode->GetY());
}

void BGSDistantTreeBlock::Detach() {
    ClearTrees();
}

void BGSDistantTreeBlock::UpdateShaderProperties() {
    for (unsigned int i = 0; i < TreeGroups.QSize(); ++i) {
        BGSDistantTreeBlock::TreeGroup *pTreeGroup = TreeGroups[i];
        if (!pTreeGroup->bShaderPropertyUpToDate && pTreeGroup->spGeometry && pTreeGroup->spGeometry->QGroupCount() > 0) {
            pTreeGroup->spGeometry->RemoveGroup(0);
            SetupInstanceVB(*pTreeGroup);
        }
    }
}

void BGSDistantTreeBlock::CullTrees(bool abCull) {
    for (unsigned int i = 0; i < TreeGroups.QSize(); ++i) {
        if (TreeGroups[i]->spGeometry)
            TreeGroups[i]->spGeometry->SetAppCulled(abCull);
    }
}

void BGSDistantTreeBlock::CompressInstance(const BGSDistantTreeBlock::StoredInstanceData &aSourceInstance,
                                           BGSDistantTreeBlock::InstanceData &aDestInstance) {
    aDestInstance.x = BSUtilities::ConvertFloatToHalf(aSourceInstance.Pos.x);
    aDestInstance.y = BSUtilities::ConvertFloatToHalf(aSourceInstance.Pos.y);
    aDestInstance.z = BSUtilities::ConvertFloatToHalf(aSourceInstance.Pos.z);
    aDestInstance.fScale = BSUtilities::ConvertFloatToHalf(aSourceInstance.fScale);
    aDestInstance.fRotZ = BSUtilities::ConvertFloatToHalf(aSourceInstance.fRotZ);
    aDestInstance.id = aSourceInstance.id;
    aDestInstance.bHidden = aSourceInstance.bHidden;
}

void BGSDistantTreeBlock::ExpandInstance(const BGSDistantTreeBlock::InstanceData &aSourceInstance,
    BGSDistantTreeBlock::StoredInstanceData &aDestInstance) {
    aDestInstance.Pos.x = BSUtilities::ConvertHalfToFloat(aSourceInstance.x);
    aDestInstance.Pos.y = BSUtilities::ConvertHalfToFloat(aSourceInstance.y);
    aDestInstance.Pos.z = BSUtilities::ConvertHalfToFloat(aSourceInstance.z);
    aDestInstance.fScale = BSUtilities::ConvertHalfToFloat(aSourceInstance.fScale);
    aDestInstance.fRotZ = BSUtilities::ConvertHalfToFloat(aSourceInstance.fRotZ);
    aDestInstance.id = aSourceInstance.id;
    aDestInstance.bHidden = aSourceInstance.bHidden;
}

namespace BGSBttDB { namespace {

BSResource::ID BttID(".btt");

}}  // namespace BGSBttDB

namespace BGSBttDB {

DBTraits::ArgsType::ArgsType() : pNode(0), uiLevel(0) {}

DBTraits::ArgsType::ArgsType(BGSTerrainNode *apNode, unsigned int auiLevel) : pNode(apNode), uiLevel(auiLevel) {}

DBTraits::ArgsType::ArgsType(const DBTraits::ArgsType &aRhs) : pNode(aRhs.pNode), uiLevel(aRhs.uiLevel) {}

const DBTraits::ArgsType &DBTraits::ArgsType::operator=(const DBTraits::ArgsType &aRhs) {
    pNode = aRhs.pNode;
    uiLevel = aRhs.uiLevel;
    return *this;
}

void DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer, const char *apString,
                      const DBTraits::ArgsType &arArgsType, BGSDistantTreeBlock *&arValue) {
    AutoMemContext memContext(MC_LOD_TREE, true, __FILE__, __LINE__);
    BSResourceNiBinaryStream kResourceNiBinaryStream(arTSmartPointer, true, false);
    BGSDistantTreeBlock *pDistantTreeBlock = new BGSDistantTreeBlock(arArgsType.QNode(), arArgsType.QLevel());
    arValue = pDistantTreeBlock;
    pDistantTreeBlock->Read(kResourceNiBinaryStream);
    arValue->OnLoadFinished();
}

}  // namespace BGSBttDB

bool BGSBttDB::DBTraits::IsReleasable(const BSResource::ID &, BGSDistantTreeBlock *const &) {
    return true;
}
