#pragma once
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class BSAttachRefController;
class NiAVObject;
class NiRTTI;
class NiUpdateData;
class TESObjectREFR;

class BSAttachRefController : public NiTimeController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> * pkStrings);
#endif
protected:
    void SetField(unsigned short, unsigned short, unsigned short);
    unsigned short GetField(unsigned short, unsigned short) const;
    void SetBit(bool, unsigned short);
    bool GetBit(unsigned short) const;
public:
    BSAttachRefController();
    virtual void Update(NiUpdateData & UpdateData);
    void SetParent(TESObjectREFR & arParentRef, NiAVObject * apParentNode);
    void SetOffset(const NiTransform & arOffset);
    NiAVObject *QParentNode() const { return spParentNode; }
    const TESObjectREFR *QParentRef() const { return spParentRef; }
    const NiTransform & QOffset() const;
protected:
    virtual bool TargetIsRequiredType() const;
    void ComputeWorldTransform(NiAVObject * apNode, NiTransform & arTransform);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, BSAttachRefController> m_uFlags;  // 0x48
    NiTransform Offset;  // 0x50
    NiPointer<TESObjectREFR> spParentRef;  // 0x90
    NiPointer<NiAVObject> spParentNode;  // 0x98
};
