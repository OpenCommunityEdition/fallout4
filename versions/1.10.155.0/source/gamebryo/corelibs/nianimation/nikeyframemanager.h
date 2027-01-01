#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nianimation/nisequence.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitstringmap.h"

class NiObject;
class NiRTTI;
class NiSequence;
class NiStream;
class NiUpdateData;

class NiKeyframeManager : public NiTimeController {
public:
    class LinkRecord {
    public:
        NiTPrimitiveArray<unsigned int> m_kTextKeyReferences;
        NiTPrimitiveArray<char *> m_kSequenceNames;
        NiTPrimitiveArray<unsigned int> m_kNumSequenceKeys;
        NiTPrimitiveArray<char *> m_kObjectName;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiKeyframeManager();
    virtual bool TargetIsRequiredType() const;
    bool Add(NiSequence *pkSequence);
    bool Add(const char *pcSequenceFile, const char *pcSequenceName, unsigned int uiIndex);
    virtual void Update(NiUpdateData &) {}
public:
    static const NiRTTI ms_RTTI;
protected:
    static LinkRecord *ms_pkLinkRecord;
    NiTStringPointerMap<NiPointer<NiSequence> > m_kMap;
};
