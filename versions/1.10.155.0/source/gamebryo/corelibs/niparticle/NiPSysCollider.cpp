#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"
#include "gamebryo/corelibs/niparticle/nipsyscollidermanager.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysspawnmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPSysCollider::NiPSysCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier *pkSpawnModifier) :
                               m_fBounce(fBounce), m_bSpawnOnCollide(bSpawnOnCollide), m_bDieOnCollide(bDieOnCollide),
                               m_pkSpawnModifier(pkSpawnModifier), m_kCollisionPoint(NiPoint3::ZERO), m_fCollisionTime(0.0f),
                               m_pkManager(0) {
    m_spNext = 0;
}

NiPSysCollider::NiPSysCollider() : m_fBounce(1.0f), m_bSpawnOnCollide(false), m_bDieOnCollide(false), m_pkSpawnModifier(0),
    m_kCollisionPoint(NiPoint3::ZERO), m_fCollisionTime(0.0f), m_pkManager(0) {
}

void NiPSysCollider::Update(float afValue, NiPSysData *apPSysData, unsigned short ausValue, NiPoint3 *apPoint3, NiPoint3 *apPoint32,
                            NiColorA *apColorA) {
    apPoint3[ausValue] = m_kCollisionPoint;
    if (m_bSpawnOnCollide && m_pkSpawnModifier)
        m_pkSpawnModifier->SpawnParticles(afValue, m_fCollisionTime, ausValue, m_pkManager->GetSystemPointer(), apPoint3, apColorA);
    if (m_bDieOnCollide)
        apPSysData->RemoveParticle(ausValue);
}

void NiPSysCollider::CopyMembers(NiPSysCollider *pkDest, NiCloningProcess &kCloning) {
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->m_fBounce = m_fBounce;
    pkDest->m_bSpawnOnCollide = m_bSpawnOnCollide;
    pkDest->m_bDieOnCollide = m_bDieOnCollide;
    if (m_spNext) {
        NiObject *pCreateClone = m_spNext->CreateClone(kCloning);
        pkDest->m_spNext = static_cast<NiPSysCollider *>(pCreateClone);
    }
}

void NiPSysCollider::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_fBounce, 4);
    char spawn;
    NiBinaryStream *s2 = &kStream.Istr();
    s2->Read(&spawn, 1);
    m_bSpawnOnCollide = spawn != 0;
    char die;
    NiBinaryStream *s3 = &kStream.Istr();
    s3->Read(&die, 1);
    m_bDieOnCollide = die != 0;
    kStream.ReadLinkID();
    kStream.ReadLinkID();
    kStream.ReadLinkID();
}

void NiPSysCollider::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
    m_pkSpawnModifier = static_cast<NiPSysSpawnModifier *>(kStream.GetObjectFromLinkID());
    m_pkManager = static_cast<NiPSysColliderManager *>(kStream.GetObjectFromLinkID());
    NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
    m_spNext = static_cast<NiPSysCollider *>(pObjectFromLinkID);
}

bool NiPSysCollider::RegisterStreamables(NiStream &kStream) {
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    NiPSysCollider *sub = m_spNext;
    if (sub)
        sub->RegisterStreamables(kStream);
    return true;
}

bool NiPSysCollider::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject) && m_fBounce == static_cast<NiPSysCollider *>(pkObject)->m_fBounce
        && m_bSpawnOnCollide == static_cast<NiPSysCollider *>(pkObject)->m_bSpawnOnCollide
        && m_bDieOnCollide == static_cast<NiPSysCollider *>(pkObject)->m_bDieOnCollide && !((m_pkSpawnModifier
        && !static_cast<NiPSysCollider *>(pkObject)->m_pkSpawnModifier) || (!m_pkSpawnModifier
        && static_cast<NiPSysCollider *>(pkObject)->m_pkSpawnModifier)) && (!m_pkSpawnModifier
        || !static_cast<NiPSysCollider *>(pkObject)->m_pkSpawnModifier
        || m_pkSpawnModifier->IsEqual(static_cast<NiPSysCollider *>(pkObject)->m_pkSpawnModifier)) && !((m_pkManager
        && !static_cast<NiPSysCollider *>(pkObject)->m_pkManager) || (!m_pkManager
        && static_cast<NiPSysCollider *>(pkObject)->m_pkManager)) && !((m_spNext && !static_cast<NiPSysCollider *>(pkObject)->m_spNext)
        || (!m_spNext && static_cast<NiPSysCollider *>(pkObject)->m_spNext)) && (!m_spNext
        || !static_cast<NiPSysCollider *>(pkObject)->m_spNext || m_spNext->IsEqual(static_cast<NiPSysCollider *>(pkObject)->m_spNext));
}
