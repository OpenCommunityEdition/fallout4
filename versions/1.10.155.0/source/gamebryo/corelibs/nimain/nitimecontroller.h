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
    virtual void SetTarget(NiObjectNET *pkTarget);
    virtual bool IsTransformController() const { return false; }
    virtual bool IsVertexController() const { return false; }
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const { return true; }
protected:
    virtual bool TargetIsRequiredType() const = 0;
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiTimeController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos) { m_uFlags.SetField(uVal, uMask, uPos); }
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const { return m_uFlags.GetField(uMask, uPos); }
    void SetBit(bool bVal, unsigned short uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned short uMask) const { return m_uFlags.GetBit(uMask); }
public:
    NiTimeController();
    virtual ~NiTimeController();
    void SetAnimType(AnimType eType);
    AnimType GetAnimType() const;
    void SetCycleType(CycleType eType);
    CycleType GetCycleType() const;
    void SetPlayBackwards(bool bPlayBackwards);
    bool GetPlayBackwards() const;
    void SetFrequency(float fFreq) { m_fFrequency = fFreq; }
    float GetFrequency() const { return m_fFrequency; }
    void SetPhase(float fPhase) { m_fPhase = fPhase; }
    float GetPhase() const { return m_fPhase; }
    void SetBeginKeyTime(float fBegin) { m_fLoKeyTime = fBegin; }
    float GetBeginKeyTime() const { return m_fLoKeyTime; }
    void SetEndKeyTime(float fEnd) { m_fHiKeyTime = fEnd; }
    float GetEndKeyTime() const { return m_fHiKeyTime; }
    NiObjectNET *GetTarget() const { return m_pkTarget; }
    void SetMandatoryUpdate(bool abUpdate);
    bool QMandatoryUpdate() const;
    static void StartAnimations(NiObjectNET *pkObj);
    static void StartAnimations(NiObjectNET *pkObj, float fTime);
    static void StopAnimations(NiObjectNET *pkObj);
    unsigned int ItemsInList() const;
    void SetNext(NiTimeController *pkNext);
    NiTimeController *GetNext() const;
    float GetLastScaledTime() const;
    bool DontDoUpdate(float fTime);
    float GetStartTime() const { return m_fStartTime; }
    float GetLastTime() const { return m_fLastTime; }
    static void OnPreDisplayIterate(NiTimeController *);
    void SetActive(bool bActive);
    bool GetActive() const;
    bool GetManagerControlledBit() const;
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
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
    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET *m_pkTarget;
    NiPointer<NiTimeController> m_spNext;

protected:
    enum {
        ANIM_TYPE_MASK = 0x1,
        ANIM_TYPE_POS = 0,
        CYCLE_TYPE_MASK = 0x6,
        CYCLE_TYPE_POS = 1,
        ACTIVE_MASK = 0x8,
        PLAY_BACKWARDS_MASK = 0x10,
        MANAGER_CONTROLLED_BIT_MASK = 0x20,
        COMPUTE_SCALED_TIME_MASK = 0x40,
        FORCE_UPDATE_MASK = 0x80,
        MANDATORY_UPDATE_MASK = 0x100,
    };
#ifdef BETAVERSION
public:
    static char *GetViewerString(const char *pcPrefix, NiTimeController::CycleType eType);
    static char *GetViewerString(const char *pcPrefix, NiTimeController::AnimType eType);
#endif
};

#include "gamebryo/corelibs/nimain/nitimecontroller.inl"
