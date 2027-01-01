#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"

void _NiFree(void *);
void _NiAlignedFree(void *);

NiSkinInstance::~NiSkinInstance() {
    _NiFree(m_ppkBones);
    _NiFree(m_ppkBoneWorldTransforms);
    _NiAlignedFree(m_pvBoneMatrices);
}
