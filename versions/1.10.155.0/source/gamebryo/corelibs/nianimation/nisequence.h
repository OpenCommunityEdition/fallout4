#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class NiRTTI;
class NiSequence;
class NiStream;
class NiTextKeyExtraData;
class NiTransformController;

class NiSequence : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    virtual ~NiSequence();
    static void CreateFromKFFile(const NiStream & pcSequenceFile, unsigned int uiIndex, NiPointer<NiSequence> & aspSequence, const char * pcSequenceName);
    static void CreateFromKFFile(const char * pcSequenceFile, unsigned int uiIndex, NiPointer<NiSequence> & aspSequence, const char * pcSequenceName);
    const char * GetName() const;
    unsigned int GetCount() const;
    const char * GetObjectName(unsigned int uiIndex);
    NiTransformController * GetController(unsigned int uiIndex);
    NiTextKeyExtraData * GetTextKeys() const;
protected:
    NiSequence(const char * apcName, unsigned int auiInitSize, unsigned int auiGrowBy);
    static NiSequence * ConvertSequence(const NiStream & kStream, unsigned int uiIndex, const char * pcSequenceName);
    unsigned int AddNameControllerPair(const char * apcName, NiTransformController * apController);
    void SetName(const char * apcName);
    void SetTextKeyReference(unsigned int);
    void SetTextKeys(NiTextKeyExtraData *);
public:
    static const NiRTTI ms_RTTI;
protected:
    char * m_pcName;  // 0x10
    NiTPrimitiveArray<char *> m_kObjectName;  // 0x18
    NiTObjectArray<NiPointer<NiTransformController> > m_kCtrl;  // 0x30
    NiPointer<NiTextKeyExtraData> m_spTextKeys;  // 0x48
    unsigned int m_uiTextKeyReference;  // 0x50
};
