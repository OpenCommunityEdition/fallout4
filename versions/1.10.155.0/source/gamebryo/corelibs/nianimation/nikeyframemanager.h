#pragma once
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitstringmap.h"

class NiObject;
class NiRTTI;
class NiSequence;
class NiStream;
class NiUpdateData;
template <class T> class NiPointer;

class NiKeyframeManager : public NiTimeController {
public:
    class LinkRecord {
    public:
        NiTPrimitiveArray<unsigned int> m_kTextKeyReferences;  // 0x0
        NiTPrimitiveArray<char *> m_kSequenceNames;  // 0x18
        NiTPrimitiveArray<unsigned int> m_kNumSequenceKeys;  // 0x30
        NiTPrimitiveArray<char *> m_kObjectName;  // 0x48
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiKeyframeManager();
    virtual bool TargetIsRequiredType() const;
    bool Add(NiSequence * pkSequence);
    bool Add(const char * pcSequenceFile, const char * pcSequenceName, unsigned int uiIndex);
    virtual void Update(NiUpdateData &);
public:
    static const NiRTTI ms_RTTI;
protected:
    static NiKeyframeManager::LinkRecord * ms_pkLinkRecord;
    NiTStringPointerMap<NiPointer<NiSequence> > m_kMap;  // 0x48
};
