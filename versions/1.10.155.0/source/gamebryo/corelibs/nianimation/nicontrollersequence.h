#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/nistringpalette.h"
#include "gamebryo/corelibs/nianimation/nitextkeyextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include <float.h>

class NiAVObject;
class NiAVObjectPalette;
class NiCloningProcess;
class NiControllerManager;
class NiControllerSequence;
class NiObjectNET;
class NiRTTI;
class NiSequence;
class NiStream;
class NiTextKeyMatch;
template <class T> class NiTObjectArray;

class NiControllerSequence : public NiObject {
public:
    enum AnimState {
        INACTIVE,
        ANIMATING,
        EASEIN,
        EASEOUT,
        TRANSSOURCE,
        TRANSDEST,
        MORPHSOURCE,
    };
    class IDTag {
    public:
        IDTag(const IDTag &kOther);
        IDTag(const BSFixedString &kAVObjectName, const BSFixedString &kPropertyType, const BSFixedString &kCtlrType, const BSFixedString &kCtlrID, const BSFixedString &kInterpolatorID);
        const BSFixedString &GetAVObjectName() const;
        void SetAVObjectName(const BSFixedString &kAVObjectName);
        const BSFixedString &GetPropertyType() const;
        void SetPropertyType(const BSFixedString &kPropertyType);
        const BSFixedString &GetCtlrType() const;
        void SetCtlrType(const BSFixedString &kCtlrType);
        const BSFixedString &GetCtlrID() const;
        void SetCtlrID(const BSFixedString &kCtlrID);
        const BSFixedString &GetInterpolatorID() const;
        void SetInterpolatorID(const BSFixedString &kInterpolatorID);
        IDTag &operator=(const IDTag &kTag);
        void ClearValues();
        bool AreValuesClear();
        void RegisterStreamables(NiStream &kStream);
        void SaveBinary(NiStream &kStream);
        void LoadBinary(NiStream &, void *&);
        void HandleDeprecatedExtraData(NiStringPalette *pkPalette, NiStream &kStream);
        bool IsEqual(const IDTag &kDest);
        bool IsTransformController() {
            const char *pcCtlrType = m_kCtlrType;

            if (pcCtlrType && pcCtlrType[2] == 'T' && pcCtlrType[7] == 'f') {
                return true;
            }

            return false;
        }
        bool IsTreadController() {
            static BSFixedString pc("BSTreadTransfController");
            return pc == m_kCtlrType;
        }
    protected:
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };
    class InterpArrayItem {
    public:
        InterpArrayItem();
        void ClearValues();
        bool AreValuesClear();
        void RegisterStreamables(NiStream &kStream);
        void SaveBinary(NiStream &kStream);
        void LoadBinary(NiStream &kStream);
        bool IsEqual(const InterpArrayItem &kDest);
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator *m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };
    virtual bool Deactivate(float fEaseOutTime, bool bTransition);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiControllerSequence *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiControllerSequence();
public:
    NiControllerSequence(const BSFixedString &kName, unsigned int uiArraySize, unsigned int uiArrayGrowBy);
    virtual ~NiControllerSequence();
    static void CreateSequenceFromFile(const NiStream &pcFilename, unsigned int uiIndex, NiPointer<NiControllerSequence> &aspControllerSequence);
    static void CreateSequenceFromFile(const char *pcFilename, unsigned int uiIndex, NiPointer<NiControllerSequence> &aspControllerSequence);
    static bool CreateAllSequencesFromFile(const NiStream &pcFilename, NiTObjectArray<NiPointer<NiControllerSequence> > &kSequences);
    static bool CreateAllSequencesFromFile(const char *pcFilename, NiTObjectArray<NiPointer<NiControllerSequence> > &kSequences);
    static void ConvertOldSequence(NiSequence *pkOldSequence, NiPointer<NiControllerSequence> &aspControllerSequence);
    const BSFixedString &GetName() const { return m_kName; }
    void SetName(const BSFixedString &kName);
    NiTextKeyExtraData *GetTextKeys() const;
    void SetTextKeys(NiTextKeyExtraData *pkKeys);
    void ResetSequence();
    AnimState GetState() const { return m_eState; }
    float GetOffset() const { return m_fOffset; }
    void SetOffset(float fOffset) { m_fOffset = fOffset; }
    float GetDestFrame() const { return m_fDestFrame; }
    float GetBeginKeyTime() const { return m_fBeginKeyTime; }
    float GetEndKeyTime() const { return m_fEndKeyTime; }
    float GetPhase() const;
    void SetPhase(float afPhase, bool abUpdateControllers);
    unsigned int AddInterpolator(NiInterpolator *pkInterpolator, const IDTag &kIDTag, unsigned char ucPriority);
    unsigned int AddInterpolator(NiInterpolator *pkInterpolator, const BSFixedString &kAVObjectName, const BSFixedString &kPropertyType, const BSFixedString &kCtlrType, const BSFixedString &kCtlrID, const BSFixedString &kInterpolatorID);
    void RemoveInterpolator(unsigned int uiIndex, NiPointer<NiInterpolator> &aspInterpolator);
    void RemoveInterpolator(unsigned int uiIndex);
    void CompactArray();
    unsigned int GetArraySize() const { return m_uiArraySize; }
    void SetArraySize(unsigned int uiNewArraySize);
    unsigned int GetArrayGrowBy() const;
    void SetArrayGrowBy(unsigned int);
    NiInterpolator *GetInterpolatorAt(unsigned int uiIndex) const;
    void GetInterpInfoAt(unsigned int, const char *&, const char *&, const char *&, const char *&, const char *&);
    NiInterpController *GetControllerAt(unsigned int) const;
    NiObjectNET *GetTargetAt(unsigned int) const;
    NiBlendInterpolator *GetBlendInterpolatorAt(unsigned int) const;
    unsigned char GetBlendIdxAt(unsigned int);
    float GetSequenceWeight() const;
    void SetSequenceWeight(float fWeight);
    float GetTimeAt(NiTextKeyMatch *kTextKey, float fCurrentTime);
    float GetTimeAt(const BSFixedString &kTextKey, float fCurrentTime);
    float GetKeyTimeAt(NiTextKeyMatch *kTextKey) const;
    float GetKeyTimeAt(const BSFixedString &kTextKey) const;
    float GetKeyTimeAtDivFreq(const BSFixedString &kTextKey) const;
    float GetBeginKeyTimeDivFreq() const;
    float GetEndKeyTimeDivFreq() const;
    float TimeDivFreq(float fTime) const;
    float TimeMultFreq(float) const;
    NiTimeController::CycleType GetCycleType() const { return m_eCycleType; }
    bool SetCycleType(NiTimeController::CycleType eCycleType);
    float GetFrequency() const { return m_fFrequency; }
    void SetFrequency(float fFrequency) { m_fFrequency = fFrequency; }
    void SetBeginKeyTime(float fBeginKeyTime) { m_fBeginKeyTime = fBeginKeyTime; }
    void SetEndKeyTime(float fEndKeyTime) { m_fEndKeyTime = fEndKeyTime; }
    float GetLength();
    float GetLastTime() const { return m_fLastTime; }
    float GetLastScaledTime() const { return m_fLastScaledTime; }
    float GetLastWeightedTime() const { return m_fWeightedLastTime; }
    void GetObjectNameAt(unsigned int uiIndex, char *pcObjectName) const;
    bool AddNameControllerPair(const char *pcObjectName, NiTimeController *pkController);
    void RemoveNameControllerPair(unsigned int uiIndex);
    unsigned int GetIDTagCount();
    IDTag *GetIDTag(unsigned int);
    void Update(float fTime, bool bUpdateInterpolators);
    NiControllerManager *GetOwner() const { return m_pkOwner; }
    bool SetOwner(NiControllerManager *pkOwner);
    bool StoreTargets(NiAVObject *pkRoot);
    void ClearTargets();
    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence *pkTimeSyncSeq, bool bTransition);
    bool StartBlend(NiControllerSequence *pkDestSequence, float fDuration, float pcDestTextKey, int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence *pkTimeSyncSeq);
    bool StartBlend(NiControllerSequence *pkDestSequence, float fDuration, const char *pcDestTextKey, int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence *pkTimeSyncSeq);
    bool StartMorph(NiControllerSequence *pkDestSequence, float fDuration, int iPriority, float fSourceWeight, float fDestWeight);
    void PopulatePoseSequence(NiControllerSequence *, unsigned int, NiControllerSequence *, bool);
    void SetAccumRootName(const BSFixedString &kAccumRootName);
    const BSFixedString &GetAccumRootName() const { return m_kAccumRootName; }
    NiAVObject *GetAccumRoot() const { return m_pkAccumRoot; }
    void SetControllerAt(NiInterpController *, unsigned int);
    void ReplaceInterpolatorAt(NiInterpolator *pkInterp, unsigned int uiIndex);
    bool CanSyncTo(NiControllerSequence *pkTargetSequence);
    float FindCorrespondingMorphFrame(NiControllerSequence *pkSourceSequence, float fSourceSequenceTime);
    float ComputeScaledTime(float fTime, bool bStoreLastTime);
    float GetEaseEndTime() const;
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void PostLinkObject(NiStream &kStream);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void ChangeBlendInterpolator(NiAVObject *apRoot);
    float GetStartTime() { return m_fStartTime; }
    void SetMorphTag(char *);
    NiControllerSequence *GetPartnerSequence();
    void CopySequenceMembers(NiControllerSequence *pDest, NiCloningProcess &kCloning);
    void SetPriority(unsigned int aiIndex, NiAVObject *apRoot);
    void SetPriority(unsigned int aiIndex, unsigned char apRoot);
    unsigned char GetPriority(unsigned int);
    void SetAnimNotes(NiPointer<BSAnimNote> *);
    void SetNumAnimNotes(unsigned short);
    bool GetRemovableObjects();
    void SetupSequenceFromLoadedData(float afTime, float afLastTime, float afWeightedLastTime, float afDestFrame, const AnimState &areState);
protected:
    void SortByBlendInterpolator();
    void AttachInterpolators(char cPriority);
    void DetachInterpolators();
    bool ConvertOldNameControllerPair(const char *pcObjectName, NiInterpController *pkController);
    void SetInterpsWeightAndTime(float fWeight, float fEaseSpinner, float fTime);
    bool VerifyDependencies(NiControllerSequence *pkSequence);
    bool VerifyMatchingMorphKeys(NiControllerSequence *pkTimeSyncSeq);
    bool ReallocateArrays();
    bool ResolveTransformInterpolators(NiAVObject *, NiAVObjectPalette *, unsigned int);
    void SetState(AnimState eState);
public:
    static const NiRTTI ms_RTTI;
    static const float INVALID_TIME;
    static const unsigned int INVALID_INDEX;
    static const char *pMorphTag;
    static unsigned int uiMorphTagLen;
protected:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem *m_pkInterpArray;
    IDTag *m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager *m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence *m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject *m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote> *spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
#ifdef BETAVERSION
public:
    static char *GetViewerString(const char *apPrefix, NiControllerSequence::AnimState aeState);
#endif
};

#include "gamebryo/corelibs/nianimation/nicontrollersequence.inl"
