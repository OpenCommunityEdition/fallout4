#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiExtraDataContainer::Remove(unsigned int auiIndex) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);
    bool bres = auiIndex < ExtraA.QSize();
    if (bres)
        ExtraA.RemoveFast(auiIndex, 1);
    return bres;
}

bool NiExtraDataContainer::RemoveExtra(const BSFixedString &arKey) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);
    int iindex = FindIndex(arKey);
    bool bres = iindex >= 0;
    if (bres)
        ExtraA.RemoveFast(iindex, 1);
    return bres;
}

void NiExtraDataContainer::CheckLargeSize() const {
}

NiExtraData::NiExtraData() {
}

NiExtraData::NiExtraData(const BSFixedString &kName) {
    m_kName = kName;
}

NiExtraData::~NiExtraData() {
}

const BSFixedString &NiExtraData::GetName() const {
    return m_kName;
}

void NiExtraData::SetName(const BSFixedString &kName) {
    m_kName = kName;
}

bool NiExtraData::IsCloneable() const {
    return true;
}

bool NiExtraData::IsStreamable() const {
    return true;
}

void NiExtraData::CopyMembers(NiExtraData *pDest, NiCloningProcess &kCloning) {
    NiObject::CopyMembers(pDest, kCloning);
    pDest->m_kName = m_kName;
}

namespace CreateNS_NiExtraData {

NiObject *Create() {
    return NiExtraData::CreateObject();
}

}  // namespace CreateNS_NiExtraData

NiObject *NiExtraData::CreateObject() {
    AutoMemContext tempMemContext5(MC_GB_EXTRADATA, false, __FILE__, __LINE__);
    return new NiExtraData;
}

void NiExtraData::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    kStream.LoadFixedString(m_kName);
}

void NiExtraData::LinkObject(NiStream &) {
}

void NiExtraData::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    kStream.SaveFixedString(m_kName);
}

bool NiExtraData::IsEqual(NiObject *pObject) {
    if (!NiObject::IsEqual(pObject))
        return false;
    if (m_kName != static_cast<NiExtraData *>(pObject)->m_kName)
        return false;
    return true;
}
