#include "bscore/bscoretypes.h"
#include "bscore/memorymanager.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistantobjectblock.local.h"

namespace BSTextureDB { BSResource::ErrorCode WaitFor(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle, bool abFlush); }
namespace { extern unsigned int uiTotalBlocksAttached; }
namespace { extern unsigned int uiTotalBlocksCreated; }
int BSsprintf(char *, unsigned __int64, const char *, ...);

unsigned int BGSDistantObjectBlock::QTotalAttached() {
    return uiTotalBlocksAttached;
}

unsigned int BGSDistantObjectBlock::QTotalCreated() {
    return uiTotalBlocksCreated;
}

namespace BGSBtoDB { namespace {

UpdateMultiBoundVisibilityFunctor::UpdateMultiBoundVisibilityFunctor(const NiCamera *apCamera, BSCullingProcess &aCullProc) :
                                                                     kCullProc(aCullProc),
                                                                     kViewPoint(apCamera->GetWorldTransform().m_Translate) {}

UpdateMultiBoundVisibilityFunctor::~UpdateMultiBoundVisibilityFunctor() {}

DisableBlockVisibilityFunctor::DisableBlockVisibilityFunctor() {}

DisableBlockVisibilityFunctor::~DisableBlockVisibilityFunctor() {}

EnableBlockVisibilityFunctor::EnableBlockVisibilityFunctor() {}

EnableBlockVisibilityFunctor::~EnableBlockVisibilityFunctor() {}

SetMapModeFunctor::SetMapModeFunctor(bool abSet) : bSet(abSet) {}

SetMapModeFunctor::~SetMapModeFunctor() {}

BSContainer::ForEachResult SetMapModeFunctor::operator()(const BSResource::ID &arID,
                                                       const BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,
                                                       BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                                       BSResource::EntryDB<DBTraits> > &arRHandleType) const {
    return BSContainer::Continue;
}

}}  // namespace BGSBtoDB

void BGSDistantObjectBlock::OnLoadFinished() {
    bDoneLoading = true;
}

namespace BGSBtoDB {

DBTraits::ArgsType::ArgsType() : pNode(0), iCellX(0), iCellY(0) {}

}  // namespace BGSBtoDB

void BGSBtoDB::DBTraits::ArgsType::WaitForTextures() const {
    BSTextureDB::WaitFor(Diffuse, true);
    BSTextureDB::WaitFor(Normal, true);
    BSTextureDB::WaitFor(Specular, true);
}

const BGSBtoDB::DBTraits::ArgsType &BGSBtoDB::DBTraits::ArgsType::operator=(const BGSBtoDB::DBTraits::ArgsType &aRhs) {
    pNode = aRhs.pNode;
    iCellX = aRhs.iCellX;
    iCellY = aRhs.iCellY;
    Diffuse = aRhs.Diffuse;
    Normal = aRhs.Normal;
    Specular = aRhs.Specular;
    return *this;
}

void BGSBtoDB::DBTraits::Destroy(BGSDistantObjectBlock *&arpBlock) {
    BGSDistantObjectBlock *ptr = arpBlock;
    if (ptr) {
        ptr->~BGSDistantObjectBlock();
        MemoryManager::Instance().Deallocate(ptr);
        arpBlock = 0;
        return;
    }
    arpBlock = 0;
}

bool BGSBtoDB::DBTraits::IsReleasable(const BSResource::ID &, BGSDistantObjectBlock *const &) {
    return true;
}

namespace BGSBtoDB {

OutputModelInfoFunctor::OutputModelInfoFunctor(NiBinaryStream *apStream, unsigned int auiMinReferences) : pStream(apStream),
                                               uiMinReferences(auiMinReferences) {}

OutputModelInfoFunctor::~OutputModelInfoFunctor() {}

BSContainer::ForEachResult OutputModelInfoFunctor::operator()(const BSResource::ID &arID,
                                                            const BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,
                                                            BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                                            BSResource::EntryDB<DBTraits> > &arRHandleType) {
    NiNode *pNode = arRHandleType->QData()->GetNode();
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

}  // namespace BGSBtoDB
