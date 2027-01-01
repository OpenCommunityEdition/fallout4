#include "bscore/bstarray.h"
#include "bscore/compactingstore.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bstexturearray.h"
#include "bssystem/bsfixedstring.h"
#include "facegen/trifileio.hpp"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "shared/facegen/bsfacegenmorphdata.h"
#include "shared/facegen/bsfacegenmorphdata.local.h"

namespace BSGraphics { namespace Utility { void ConvertHALFToNiPoint3Stream(const unsigned short *apSrc, NiPoint3 *apDest, unsigned int auiCount, unsigned int auiStride); } }

const NiRTTI BSFaceGenMorphData::ms_RTTI("BSFaceGenMorphData", 0);
BSFixedString BSFaceGenBaseMorphExtraData::sTag;

BSFaceGenMorphData::~BSFaceGenMorphData() {}

const FffTriMorphS *BSFaceGenMorphData::GetMorph(CompactingStore::Accessor &arAccessor, unsigned int auiValue) const {
    if (auiValue < 176)
        return rTri.GetDiffMorph(arAccessor, auiValue);
    if (auiValue < 255)
        return rTri.GetStatMorph(arAccessor, auiValue - 176);
    return 0;
}

const FffTriMorphS *BSFaceGenMorphDataHead::GetMorphByIndex(CompactingStore::Accessor &arAccessor, unsigned char aeMatchingIndex) const {
    const FffTriMorphS *presult = 0;
    for (unsigned int i = 0; i < 108; i += 2) {
        if (presult)
            break;
        if (MorphMapping[i] == aeMatchingIndex) {
            unsigned int slot = MorphMapping[i + 1];
            const FffTriDiffMorphS *match = 0;
            if (slot < 176) {
                match = rTri.GetDiffMorph(arAccessor, slot);
            } else if (slot < 255)
                match = reinterpret_cast<const FffTriDiffMorphS *>(rTri.GetStatMorph(arAccessor, slot - 176));
            presult = match;
        }
    }
    return presult;
}

ExtractWrinkleDataFunctor::ExtractWrinkleDataFunctor(float *apfWeights, unsigned int &auiRLE, unsigned int &auiLastNonZero,
                                                     unsigned int auiMaxWeights) : pfWeights(apfWeights), uiRLE(auiRLE),
                                                     uiLastNonZero(auiLastNonZero), uiMaxWeights(auiMaxWeights), uiCurrWeights(0) {}

BSFaceGenMorphDataHair::BSFaceGenMorphDataHair(const FffTriFileDataS &arFaceGenTri) : BSFaceGenMorphData(arFaceGenTri),
                                               uiHairMorphIndex(arFaceGenTri.diffMorphList.QSize() > 0 ? 0 : 255) {}

BSFaceGenMorphDataHair::~BSFaceGenMorphDataHair() {}

BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData(BSGeometry *apMesh) : NiExtraData(sTag) {
    AutoMemContext tempMemContext(MC_FG_ANIM, false, __FILE__, __LINE__);
    BSDynamicTriShape *pdtri = apMesh->IsDynamicTriShape();
    if (pdtri) {
        iVertsCount = iVertsModelCount = pdtri->QVertexCount();
        AllocateBaseVerts();
        CompactingStore::Accessor maccess;
        NiPoint3 *pdest = pBaseVerts;
        const unsigned short *ppositions = static_cast<const unsigned short *>(pdtri->LockDynamicDataForRead());
        BSGraphics::Utility::ConvertHALFToNiPoint3Stream(ppositions, pdest, iVertsCount, pdtri->GetVertexSize1());
        pdtri->UnlockDynamicData();
    } else {
        pBaseVerts = 0;
        iVertsCount = 0;
        iVertsModelCount = 0;
    }
}

void BSFaceGenBaseMorphExtraData::AllocateBaseVerts() {
    if (iVertsCount)
        pBaseVerts = new NiPoint3[iVertsCount];
    else
        pBaseVerts = 0;
}

void BSFaceGenBaseMorphExtraData::FreeBaseVerts() {
    NiPoint3 *ptr = pBaseVerts;
    if (ptr)
        MemoryManager::Instance().Deallocate(ptr);
}

NiPoint3 *BSFaceGenBaseMorphExtraData::AccessBaseVerts(CompactingStore::Accessor &arAccessor) const {
    return pBaseVerts;
}

void BSFaceGenBaseMorphExtraData::InitSDM() {
    sTag = BSFixedString("FOD");
}

void BSFaceGenBaseMorphExtraData::KillSDM() {
    sTag = BSFixedString(0);
}
