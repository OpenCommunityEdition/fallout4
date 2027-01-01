#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/internal/collide/mopp/builder/assembler/hkpmoppassembler.h"
#include "havok/physics2012/internal/collide/mopp/builder/assembler/hkpmoppcodegenerator.h"
#include "havok/physics2012/internal/collide/mopp/builder/assembler/hkpmoppdefaultassembler.h"
#include "havok/physics2012/internal/collide/mopp/builder/assembler/hkpmoppnodeinfotypes.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplittypes.h"
#include "havok/physics2012/internal/collide/mopp/code/hkpmoppcommands.h"
#include "havok/source/common/base/types/hkbasetypes.h"

void hkpMoppDefaultAssembler::updateParams(const hkpMoppAssembler::hkpMoppAssemblerParams &arMoppAssemblerParams) {
    m_params = arMoppAssemblerParams;
}

hkpMoppDefaultAssembler::~hkpMoppDefaultAssembler() {
}

int hkpMoppDefaultAssembler::calcRescaleBits(const hkpMoppAssemblerNodeInfo &arMoppAssemblerNodeInfo,
                                             hkpMoppAssemblerNodeInfo &arMoppAssemblerNodeInfo2) {
    int iValue = arMoppAssemblerNodeInfo2.m_maxExtentsSignificantBits - 8;
    int iValue2 = arMoppAssemblerNodeInfo.m_currentBitsResolution - (iValue > 0 ? iValue : 0);
    return iValue2 > arMoppAssemblerNodeInfo.m_currentBitsResolution ? arMoppAssemblerNodeInfo.m_currentBitsResolution : iValue2;
}

void hkpMoppDefaultAssembler::fixScale(hkpMoppTreeNode *apMoppTreeNode) {
    for (hkpMoppTreeNode *pMoppTreeNode = apMoppTreeNode; pMoppTreeNode; pMoppTreeNode = pMoppTreeNode->m_parent) {
        if (pMoppTreeNode->m_assemblerData.m_scaleIsValid)
            return;
        pMoppTreeNode->m_assemblerData.m_scaleIsValid = true;
    }
}

void hkpMoppDefaultAssembler::updateMaxCutPlanePosition(hkpMoppTreeNode *apMoppTreeNode,
                                                        HK_MOPP_SPLIT_DIRECTIONS aeHK_MOPP_SPLIT_DIRECTIONS, int aiValue) {
    if (aeHK_MOPP_SPLIT_DIRECTIONS <= HK_MOPP_SD_Z)
        apMoppTreeNode->m_assemblerData.m_maxCutPlanePosition[aeHK_MOPP_SPLIT_DIRECTIONS] = 0x7FFFFFFF;
}

void hkpMoppDefaultAssembler::updateMinCutPlanePosition(hkpMoppTreeNode *apMoppTreeNode,
                                                        HK_MOPP_SPLIT_DIRECTIONS aeHK_MOPP_SPLIT_DIRECTIONS, int aiValue) {
    if (aeHK_MOPP_SPLIT_DIRECTIONS <= HK_MOPP_SD_Z)
        apMoppTreeNode->m_assemblerData.m_minCutPlanePosition[aeHK_MOPP_SPLIT_DIRECTIONS] = 0;
}

void hkpMoppDefaultAssembler::initTopDown(hkpMoppTreeNode *apMoppTreeNode, const hkpMoppAssemblerNodeInfo &arMoppAssemblerNodeInfo,
                                          hkpMoppAssemblerNodeInfo &arMoppAssemblerNodeInfo2,
                                          hkpMoppAssemblerRescaleCommand &arMoppAssemblerRescaleCommand) {
    if (apMoppTreeNode->m_assemblerData.m_rescaleCommandType.val() == 1)
        recalcRescale(arMoppAssemblerNodeInfo, arMoppAssemblerNodeInfo2, arMoppAssemblerRescaleCommand);
    calcReoffset(apMoppTreeNode, arMoppAssemblerNodeInfo, arMoppAssemblerNodeInfo2);
}

int hkpMoppDefaultAssembler::addJumpChunk(int aiValue) {
    m_code->addCommand32(112, aiValue);
    return 5;
}

void hkpMoppDefaultAssembler::checkAndAddProperties(hkpMoppTreeNode *apMoppTreeNode,
                                                    const hkpMoppAssemblerNodeInfo &arMoppAssemblerNodeInfo,
                                                    hkpMoppAssemblerNodeInfo &arMoppAssemblerNodeInfo2) {
    if (apMoppTreeNode->m_parent) {
        if (arMoppAssemblerNodeInfo2.m_propertiesSpread[0] == 0 && arMoppAssemblerNodeInfo.m_propertiesSpread[0] != 0)
            addProperty(0, arMoppAssemblerNodeInfo2.m_propertiesOffset[0]);
    } else if (arMoppAssemblerNodeInfo2.m_propertiesSpread[0] == 0 && arMoppAssemblerNodeInfo2.m_propertiesOffset[0] != 0)
        addProperty(0, arMoppAssemblerNodeInfo2.m_propertiesOffset[0]);
}
