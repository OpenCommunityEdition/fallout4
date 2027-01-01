#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/memorymanager.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsninode.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainchunk.local.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/distantterrain/bgsterrainnode.h"
#include "shared/distantterrain/bgsterrainutils.h"

int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace { extern BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > NoiseTextureHandle; }
namespace BSTextureDB { BSResource::ErrorCode Request(const char *, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &, bool, bool, unsigned int, unsigned int, bool, bool, bool); }
namespace { extern BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > DetailNormalTextureHandle; }
namespace BSTextureDB { BSResource::ErrorCode WaitFor(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &, bool); }

namespace {

CountTerrainChunkFunc::CountTerrainChunkFunc(BGSTerrainManager *apManager) : pManager(apManager), uiCount(0) {}

BSContainer::ForEachResult CountTerrainChunkFunc::operator()(const BSResource::ID &arID,
                                                           const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,
                                                           BSResource::EntryDBTraits<BGSBtrDB::DBTraits,
                                                           BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
                                                           BSResource::EntryDB<BGSBtrDB::DBTraits> > &arRHandleType) {
    if (arRHandleType->QData() && arRHandleType->QData()->GetOwningNode() &&
        arRHandleType->QData()->GetOwningNode()->QManager() == pManager)
        ++uiCount;
    return BSContainer::Continue;
}

}  // namespace

BSLightingShaderProperty *BGSTerrainChunk::GetShadeProperty() {
    return static_cast<BSLightingShaderProperty *>(spLandMesh->QShaderProperty());
}

void BGSTerrainChunk::AllocateStaticData() {
    if (!NoiseTextureHandle && BSTextureDB::Request(BGSTerrainUtils::GetLandNoiseTextureFileName(), NoiseTextureHandle, true, false, 0, 0,
        false, false, true) == BSResource::EC_NOT_EXIST)
        BSWARNING(WARN_TEXTURES, "LOD noise texture missing");
    if (!DetailNormalTextureHandle) {
        BSResource::ErrorCode eRequest = BSTextureDB::Request(BGSTerrainUtils::GetLandDetailNormalTextureFileName(),
            DetailNormalTextureHandle, true, false, 0, 0, false, false, true);
        if (eRequest == BSResource::EC_NOT_EXIST)
            BSWARNING(static_cast<WARNING_TYPES>(eRequest + 11), "LOD detail normal map missing");
    }
}

namespace BGSBtrDB { namespace {

UpdateMultiBoundVisibilityFunctor::UpdateMultiBoundVisibilityFunctor(const NiCamera *apCamera, BSCullingProcess &aCullProc) :
                                                                     kCullProc(aCullProc), pCamera(apCamera) {}

UpdateMultiBoundVisibilityFunctor::~UpdateMultiBoundVisibilityFunctor() {}

AttachWaterFunctor::AttachWaterFunctor(bool abAttach) : bAttach(abAttach) {}

AttachWaterFunctor::~AttachWaterFunctor() {}

SetMapModeFunctor::SetMapModeFunctor(bool abSet) : bSet(abSet) {}

SetMapModeFunctor::~SetMapModeFunctor() {}

BSContainer::ForEachResult SetMapModeFunctor::operator()(const BSResource::ID &arID,
                                                       const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,
                                                       BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                                       BSResource::EntryDB<DBTraits> > &arRHandleType) {
    return BSContainer::Continue;
}

}}  // namespace BGSBtrDB

void BGSTerrainChunk::Hide() {
    BSGeometry *pGeometry = spLandMesh;
    if (pGeometry)
        pGeometry->SetAppCulled(true);
    BSMultiBoundNode *pMultiBoundNode = spWaterNode;
    if (pMultiBoundNode)
        pMultiBoundNode->SetAppCulled(true);
}

void BGSTerrainChunk::Show() {
    BSGeometry *a = spLandMesh;
    if (a)
        a->SetAppCulled(false);
    BSMultiBoundNode *b = spWaterNode;
    if (b)
        b->SetAppCulled(false);
}

namespace BGSBtrDB {

BSResource::ID BtrID(".btr");

DBTraits::ArgsType::ArgsType() : pNode(0), iCellX(0), iCellY(0) {}

void DBTraits::ArgsType::WaitForTextures() const {
    BSTextureDB::WaitFor(Diffuse, true);
    BSTextureDB::WaitFor(Normal, true);
    BSTextureDB::WaitFor(NoiseTextureHandle, true);
}

}  // namespace BGSBtrDB

const BGSBtrDB::DBTraits::ArgsType &BGSBtrDB::DBTraits::ArgsType::operator=(const BGSBtrDB::DBTraits::ArgsType &aRhs) {
    pNode = aRhs.pNode;
    iCellX = aRhs.iCellX;
    iCellY = aRhs.iCellY;
    Diffuse = aRhs.Diffuse;
    Normal = aRhs.Normal;
    return *this;
}

namespace BGSBtrDB {

void DBTraits::Destroy(BGSTerrainChunk *&arpChunk) {
    delete arpChunk;
    arpChunk = 0;
}

}  // namespace BGSBtrDB

bool BGSBtrDB::DBTraits::IsReleasable(const BSResource::ID &, BGSTerrainChunk *const &) {
    return true;
}

namespace BGSBtrDB {

OutputModelInfoFunctor::OutputModelInfoFunctor(NiBinaryStream *apStream, unsigned int auiMinReferences) : pStream(apStream),
                                               uiMinReferences(auiMinReferences) {}

OutputModelInfoFunctor::~OutputModelInfoFunctor() {}

BSContainer::ForEachResult OutputModelInfoFunctor::operator()(const BSResource::ID &arID,
                                                            const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,
                                                            BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                                            BSResource::EntryDB<DBTraits> > &arRHandleType) {
    BSMultiBoundNode *pNode = arRHandleType->QData()->GetNode();
    if (pNode)
        pNode->IncRefCount();
    if (pNode->GetRefCount() > uiMinReferences) {
        const char *pString = pNode->GetName().QString();
        BSsprintf(cTextLine, 388, "\t%4u\t%s\t%.02f\r\n", pNode->GetRefCount(), pString ? pString : "unnamed node",
            pNode->GetLocalTransform().m_fScale);
        if (pStream)
            pStream->PutS(cTextLine);
    }
    pNode->DecRefCount();
    return BSContainer::Continue;
}

}  // namespace BGSBtrDB
