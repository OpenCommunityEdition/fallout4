#pragma once
#include "gamebryo/corelibs/nianimation/bstreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"

class BSBlendTreadTransfInterpolator;
class BSFixedString;
class BSMultiTargetTreadTransfController;
class NiAVObject;
class NiBlendInterpolator;
class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSMultiTargetTreadTransfController : public NiInterpController {
public:
    struct LinkAVObj {
        LinkAVObj();
        unsigned short usBlendIdx;  // 0x0
        NiAVObject * pTarget;  // 0x8
        BSTreadTransfInterpolator::LinkInfo * pLink;  // 0x10
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSMultiTargetTreadTransfController * pkDest, NiCloningProcess & kCloning);
    BSMultiTargetTreadTransfController(unsigned short ausCount, unsigned short ausLinkCount);
    BSMultiTargetTreadTransfController();
    virtual ~BSMultiTargetTreadTransfController();
    BSBlendTreadTransfInterpolator * GetBlendInterpolator(unsigned short ausIndex);
    NiAVObject * GetInterpolatorTarget(unsigned short ausIndex);
    void SetInterpolatorTarget(unsigned short ausIndex, NiAVObject * apTarget);
    void SetInterpolatorTarget(unsigned short ausIndex, NiAVObject * apTarget, unsigned short ausBlendIdx, BSTreadTransfInterpolator::LinkInfo * apLink);
    unsigned short GetInterpolatorTargetIndex(NiAVObject * apTarget);
    unsigned short AddInterpolatorTarget(NiAVObject * apTarget, unsigned short ausBlendIdx, BSTreadTransfInterpolator::LinkInfo * apLink);
    virtual void Update(NiUpdateData & UpdateData);
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char * GetInterpolatorID(unsigned short ausIndex);
    virtual unsigned short GetInterpolatorIndex(const char * pcID) const;
    virtual unsigned short GetInterpolatorIndexFx(const BSFixedString & arName) const;
    virtual NiInterpolator * GetInterpolator(unsigned short ausIndex) const;
    virtual void SetInterpolator(NiInterpolator *, unsigned short);
    virtual void GuaranteeTimeRange(float afStartTime, float afEndTime);
    virtual NiBlendInterpolator * CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual NiInterpolator * CreatePoseInterpolator(unsigned short);
    void ReAllocateStorage(unsigned short ausCount, unsigned short ausLinkCount);
protected:
    void AllocateStorage(unsigned short usCount, unsigned short ausLinkCount);
    virtual bool TargetIsRequiredType() const;
    virtual bool InterpolatorIsCorrectType(NiInterpolator *, unsigned short) const;
public:
    static const NiRTTI ms_RTTI;
protected:
    BSBlendTreadTransfInterpolator * BlendInterpsA;  // 0x48
    unsigned short usNumInterps;  // 0x50
    BSMultiTargetTreadTransfController::LinkAVObj ** pLinksA;  // 0x58
    unsigned short usNumLinks;  // 0x60
};
