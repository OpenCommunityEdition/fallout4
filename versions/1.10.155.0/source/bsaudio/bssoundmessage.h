#pragma once
#include "bsaudio/bsaudiodefines.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSSoundMessage;
class NiAVObject;
class NiPoint3;

class BSSoundMessage {
public:
    BSSoundMessage(const BSSoundMessage &);
    BSSoundMessage(SOUND_MSG aeMsg, unsigned int auiID, __int64 aiData, void * apData, NiAVObject * apAVObjData, const NiPoint3 & aVec);
    BSSoundMessage();
    ~BSSoundMessage();
    SOUND_MSG QMessage() const;
    void SetMessage(SOUND_MSG aeNewMsg);
    bool QForwarded() const;
    void SetForwarded(bool abIn);
    unsigned int QID() const;
    void SetSID(unsigned int auiID);
    __int64 QIData() const;
    void SetIData(__int64 aiIn);
    void * QPData() const;
    void SetPData(void * apIn);
    void QSPData(NiPointer<NiAVObject> & arspObjOut) const;
    const NiPointer<NiAVObject> & QSPData() const;
    void SetSPData(const NiPointer<NiAVObject> & arspIn);
    NiPoint3 GetVector3() const;
    void SetVector3(const NiPoint3 &);
    unsigned short GetCurveValue(unsigned int auiIndex) const;
    void SetCurveValue(unsigned int auiIndex, unsigned short ausValue);
    const BSSoundMessage & operator=(const BSSoundMessage & arCopy);
    void SetNext(BSSoundMessage * apNextMsg);
    void SetPrev(BSSoundMessage * apPrevMsg);
    BSSoundMessage * GetNext() const;
    BSSoundMessage * GetPrev() const;
private:
    union {
        float vector3[3];  // 0x0
        unsigned short curve[5];  // 0x0
    };
    __int64 iData;  // 0x10
    void * pData;  // 0x18
    NiPointer<NiAVObject> spData;  // 0x20
    BSSoundMessage * pNext;  // 0x28
    BSSoundMessage * pPrev;  // 0x30
    unsigned int uiID;  // 0x38
    unsigned int uiMessage : 31;  // 0x3c
    unsigned int bitForwarded : 1;  // 0x3c
};
