#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsmeshlodtrishape.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderutil.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

namespace { extern bool bMeshLODDebug; }
namespace { extern SettingT<INISettingCollection> bAllowMeshLODDebug; }
namespace { extern NiColorA DebugColorA[3]; }
#endif

void BSMeshLODTriShape::CopyMembers(BSMeshLODTriShape *pkDest, NiCloningProcess &kCloning) {
    BSTriShape::CopyMembers(pkDest, kCloning);
    pkDest->uiNumPrimitivesA[0] = uiNumPrimitivesA[0];
    pkDest->uiNumPrimitivesA[1] = uiNumPrimitivesA[1];
    pkDest->uiNumPrimitivesA[2] = uiNumPrimitivesA[2];
}

namespace CreateNS_BSMeshLODTriShape {

NiObject *Create() {
    return BSMeshLODTriShape::CreateObject();
}

}  // namespace CreateNS_BSMeshLODTriShape

void BSMeshLODTriShape::LoadBinary(NiStream &kStream) {
    BSTriShape::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, uiNumPrimitivesA, 3);
}

void BSMeshLODTriShape::LinkObject(NiStream &kStream) {
    BSTriShape::LinkObject(kStream);
}

bool BSMeshLODTriShape::RegisterStreamables(NiStream &kStream) {
    return BSTriShape::RegisterStreamables(kStream);
}

void BSMeshLODTriShape::SaveBinary(NiStream &kStream) {
    BSTriShape::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiNumPrimitivesA, 3);
}

bool BSMeshLODTriShape::IsEqual(NiObject *pkObject) {
    return BSTriShape::IsEqual(pkObject);
}

namespace {

#ifdef BETAVERSION
SettingT<INISettingCollection> bAllowMeshLODDebug("bAllowMeshLODDebug:General", true);
#endif

}  // namespace

#ifdef BETAVERSION
void BSMeshLODTriShape::SetMeshLODDebug(bool abVal) {
    bMeshLODDebug = bAllowMeshLODDebug.Bool() ? abVal : bMeshLODDebug;
}

bool BSMeshLODTriShape::QMeshLODDebugEnabled() {
    return bAllowMeshLODDebug.Bool();
}

void BSMeshLODTriShape::DebugTintGeometry(unsigned int aLODLevel) {
    if (bAllowMeshLODDebug.Bool()) {
        if (bMeshLODDebug && aLODLevel < 3)
            BSShaderUtil::TintGeometry(this, DebugColorA[aLODLevel], false);
        else
            BSShaderUtil::UndoTintGeometry(this);
    }
}
#endif

void BSMeshLODTriShape::OnVisible(NiCullingProcess &kCuller) {
    AutoMemContext tempMemContext(MC_GB_MESH, false, __FILE__, __LINE__);
    const BSFadeNode *pfadenode = static_cast<BSShaderProperty *>(spProperties[1].getPtr())->QFadeNode();
    unsigned int lod = pfadenode->QCurrentMeshLODLevel();
    bool bmeshlodtorender = pfadenode->IsMeshLODFading();
    bool a = GetNumPrimitivesAtLodMode(lod) != 0;
    if (bmeshlodtorender)
        bmeshlodtorender = GetNumPrimitivesAtLodMode(lod | 0x80) != 0;
    bool bResult = a || bmeshlodtorender;
    if (bResult)
        BSGeometry::OnVisible(kCuller);
}

unsigned int BSMeshLODTriShape::GetRenderableTris(unsigned int auiLODMode) {
    return GetNumPrimitivesAtLodMode(auiLODMode);
}

bool BSMeshLODTriShape::GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade) {
    bool bmeshlodtorender = GetNumPrimitivesAtLodMode(auiLODMode) ? true : false;
    if (abMeshLODFade)
        abMeshLODFade = GetNumPrimitivesAtLodMode(auiFadeLOD) ? true : false;
    return bmeshlodtorender || abMeshLODFade;
}
