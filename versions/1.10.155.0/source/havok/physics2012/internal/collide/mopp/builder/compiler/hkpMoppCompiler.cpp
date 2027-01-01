#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/internal/collide/mopp/builder/assembler/hkpmoppassembler.h"
#include "havok/physics2012/internal/collide/mopp/builder/compiler/hkpmoppcompiler.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppcostfunction.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplitter.h"

hkpMoppCompiler::~hkpMoppCompiler() {}

void hkpMoppCompiler::setSplitParams(const hkpMoppSplitter::hkpMoppSplitParams &arMoppSplitParams) {
    m_splitParams = arMoppSplitParams;
}

void hkpMoppCompiler::setCostParams(const hkpMoppCostFunction::hkpMoppSplitCostParams &arMoppSplitCostParams) {
    m_splitCostParams = arMoppSplitCostParams;
}

void hkpMoppCompiler::setAssemblerParams(const hkpMoppAssembler::hkpMoppAssemblerParams &arMoppAssemblerParams) {
    m_assemblerParams = arMoppAssemblerParams;
}

void hkpMoppCompiler::enableInterleavedBuilding(bool abValue) {
    m_splitParams.m_interleavedBuildingEnabled = abValue;
    m_assemblerParams.m_interleavedBuildingEnabled = abValue;
}
