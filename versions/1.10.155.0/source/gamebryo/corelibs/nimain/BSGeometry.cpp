#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bsmergeinstancedtrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSGeometry::~BSGeometry() {}

void BSGeometry::SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid) {
    NiAVObject::SetSelectiveUpdateFlags(bSelectiveUpdate, bSelectiveUpdateTransforms, bRigid);
    if (spSkinInstance) {
        m_uFlags.SetBit(true, 4);
        bSelectiveUpdate = true;
        m_uFlags.SetBit(true, 2);
        bRigid = false;
    }
}

void BSGeometry::PostLinkObject(NiStream &kStream) {
    NiObjectNET::PostLinkObject(kStream);
    if (spSkinInstance && kStream.m_BSStreamHeader.uiVersion < 112)
        SetSkinInstance(0);
    if (spProperties[1] && spProperties[1]->GetControllers())
        m_uFlags.SetBit(true, 0x400000000000);
    if (spProperties[0] && spProperties[0]->GetControllers())
        m_uFlags.SetBit(true, 0x400000000000);
}

void BSGeometry::LoadBinary(NiStream &kStream) {
    NiAVObject::LoadBinary(kStream);
    kModelBound.LoadBinary(kStream);
    kStream.ReadLinkID();
    kStream.ReadLinkID();
    kStream.ReadLinkID();
    NiBinaryStream *pBinaryStream = &kStream.Istr();
    pBinaryStream->Read(&uiVertexDesc, 8);
}

bool BSGeometry::RegisterStreamables(NiStream &kStream) {
    if (!NiAVObject::RegisterStreamables(kStream))
        return false;
    if (spSkinInstance)
        spSkinInstance->RegisterStreamables(kStream);
    if (spProperties[1])
        spProperties[1]->RegisterStreamables(kStream);
    if (spProperties[0])
        spProperties[0]->RegisterStreamables(kStream);
    return true;
}

void BSGeometry::SaveBinary(NiStream &kStream) {
    NiAVObject::SaveBinary(kStream);
    kModelBound.SaveBinary(kStream);
    kStream.SaveLinkID(spSkinInstance);
    kStream.SaveLinkID(spProperties[1]);
    kStream.SaveLinkID(spProperties[0]);
    NiStreamSaveBinary(kStream, uiVertexDesc);
}

bool BSGeometry::IsEqual(NiObject *pkObject) {
    return false;
}

void BSGeometry::SetVertexDesc(unsigned __int64 auiVertexDesc) {
    void *m = QRendererData();
    uiVertexDesc = auiVertexDesc;
    if (m)
        static_cast<BSGraphics::TriShape *>(m)->uiVertexDesc = auiVertexDesc;
}

unsigned __int64 BSGeometry::GetVertexDesc() const {
    if (QRendererData())
        return static_cast<BSGraphics::TriShape *>(QRendererData())->uiVertexDesc;
    return uiVertexDesc;
}

BSGeometry *BSGeometry::IsGeometry() {
    return this;
}

BSCombinedTriShape *BSGeometry::IsBSCombinedTriShape() {
    return 0;
}

BSMergeInstancedTriShape *BSGeometry::IsBSMergeInstancedTriShape() {
    return 0;
}
