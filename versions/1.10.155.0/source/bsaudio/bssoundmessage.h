#pragma once
#include "bsaudio/bsaudiodefines.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobjectgarbage.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSSoundMessage;
class NiPoint3;

class BSSoundMessage {
public:
    BSSoundMessage(const BSSoundMessage &);
    BSSoundMessage(SOUND_MSG aeMsg, unsigned int auiID, __int64 aiData, void * apData, NiAVObject * apAVObjData, const NiPoint3 & aVec);
    BSSoundMessage();
    ~BSSoundMessage() {
        if (spData)
            NiObjectGarbage::Add(NiPointer<NiRefObject>(static_cast<NiAVObject *>(spData)));
        spData = 0;
    }
    SOUND_MSG QMessage() const { return static_cast<SOUND_MSG>(uiMessage); }
    void SetMessage(SOUND_MSG aeNewMsg) { uiMessage = aeNewMsg; }
    bool QForwarded() const { return bitForwarded != 0; }
    void SetForwarded(bool abIn) { bitForwarded = abIn ? 1 : 0; }
    unsigned int QID() const { return uiID; }
    void SetSID(unsigned int auiID) { uiID = auiID; }
    __int64 QIData() const { return iData; }
    void SetIData(__int64 aiIn) { iData = aiIn; }
    void * QPData() const { return pData; }
    void SetPData(void * apIn) { pData = apIn; }
    void QSPData(NiPointer<NiAVObject> & arspObjOut) const;
    const NiPointer<NiAVObject> & QSPData() const { return spData; }
    void SetSPData(const NiPointer<NiAVObject> & arspIn);
    NiPoint3 GetVector3() const;
    void SetVector3(const NiPoint3 &);
    unsigned short GetCurveValue(unsigned int auiIndex) const { return curve[auiIndex]; }
    void SetCurveValue(unsigned int auiIndex, unsigned short ausValue) { curve[auiIndex] = ausValue; }
    const BSSoundMessage & operator=(const BSSoundMessage & arCopy);
    void SetNext(BSSoundMessage * apNextMsg) { pNext = apNextMsg; }
    void SetPrev(BSSoundMessage * apPrevMsg) { pPrev = apPrevMsg; }
    BSSoundMessage * GetNext() const { return pNext; }
    BSSoundMessage * GetPrev() const { return pPrev; }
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
