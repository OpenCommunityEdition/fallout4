#pragma once
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiCloningProcess;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiTimeController;
class NiUpdateData;

class NiTimeController : public NiObject {
public:
    enum AnimType {
        APP_TIME,
        APP_INIT,
    };
    enum CycleType {
        LOOP,
        REVERSE,
        CLAMP,
        MAX_CYCLE_TYPES,
    };
    virtual void Start(float fTime);
    virtual void Stop();
    virtual void Update(NiUpdateData &) = 0;
    virtual void SetTarget(NiObjectNET * pkTarget);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
protected:
    virtual bool TargetIsRequiredType() const = 0;
public:
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(NiTimeController * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos);
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const;
    void SetBit(bool bVal, unsigned short uMask);
    bool GetBit(unsigned short uMask) const;
public:
    NiTimeController();
    virtual ~NiTimeController();
    void SetAnimType(NiTimeController::AnimType eType);
    NiTimeController::AnimType GetAnimType() const;
    void SetCycleType(NiTimeController::CycleType eType);
    NiTimeController::CycleType GetCycleType() const;
    void SetPlayBackwards(bool bPlayBackwards);
    bool GetPlayBackwards() const;
    void SetFrequency(float fFreq);
    float GetFrequency() const;
    void SetPhase(float fPhase);
    float GetPhase() const;
    void SetBeginKeyTime(float fBegin);
    float GetBeginKeyTime() const;
    void SetEndKeyTime(float fEnd);
    float GetEndKeyTime() const;
    NiObjectNET * GetTarget() const;
    void SetMandatoryUpdate(bool abUpdate);
    bool QMandatoryUpdate() const;
    static void StartAnimations(NiObjectNET * pkObj);
    static void StartAnimations(NiObjectNET * pkObj, float fTime);
    static void StopAnimations(NiObjectNET * pkObj);
    unsigned int ItemsInList() const;
    void SetNext(NiTimeController * pkNext);
    NiTimeController * GetNext() const;
    float GetLastScaledTime() const;
    bool DontDoUpdate(float fTime);
    float GetStartTime() const;
    float GetLastTime() const;
    static void OnPreDisplayIterate(NiTimeController *);
    void SetActive(bool bActive);
    bool GetActive() const;
    bool GetManagerControlledBit() const;
    virtual void ProcessClone(NiCloningProcess & kCloning);
    void ForceNextUpdate();
protected:
    void SetManagerControlledBit(bool bManagerControlled);
    void SetForceUpdate(bool bForceUpdate);
    bool GetForceUpdate() const;
    void SetComputeScaledTime(bool bComputeScaledTime);
    bool GetComputeScaledTime() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiTimeController> m_uFlags;  // 0x10
    float m_fFrequency;  // 0x14
    float m_fPhase;  // 0x18
    float m_fLoKeyTime;  // 0x1c
    float m_fHiKeyTime;  // 0x20
    float m_fStartTime;  // 0x24
    float m_fLastTime;  // 0x28
    float m_fWeightedLastTime;  // 0x2c
    float m_fScaledTime;  // 0x30
    NiObjectNET * m_pkTarget;  // 0x38
    NiPointer<NiTimeController> m_spNext;  // 0x40
};
