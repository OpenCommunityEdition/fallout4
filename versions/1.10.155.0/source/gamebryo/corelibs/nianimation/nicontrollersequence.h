#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class BSAnimNote;
class NiAVObject;
class NiAVObjectPalette;
class NiBlendInterpolator;
class NiCloningProcess;
class NiControllerManager;
class NiControllerSequence;
class NiInterpController;
class NiInterpolator;
class NiObjectNET;
class NiRTTI;
class NiSequence;
class NiStream;
class NiStringPalette;
class NiTextKeyExtraData;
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
        IDTag(const NiControllerSequence::IDTag & kOther);
        IDTag(const BSFixedString & kAVObjectName, const BSFixedString & kPropertyType, const BSFixedString & kCtlrType, const BSFixedString & kCtlrID, const BSFixedString & kInterpolatorID);
        const BSFixedString & GetAVObjectName() const;
        void SetAVObjectName(const BSFixedString & kAVObjectName);
        const BSFixedString & GetPropertyType() const;
        void SetPropertyType(const BSFixedString & kPropertyType);
        const BSFixedString & GetCtlrType() const;
        void SetCtlrType(const BSFixedString & kCtlrType);
        const BSFixedString & GetCtlrID() const;
        void SetCtlrID(const BSFixedString & kCtlrID);
        const BSFixedString & GetInterpolatorID() const;
        void SetInterpolatorID(const BSFixedString & kInterpolatorID);
        NiControllerSequence::IDTag & operator=(const NiControllerSequence::IDTag & kTag);
        void ClearValues();
        bool AreValuesClear();
        void RegisterStreamables(NiStream & kStream);
        void SaveBinary(NiStream & kStream);
        void LoadBinary(NiStream &, void *&);
        void HandleDeprecatedExtraData(NiStringPalette * pkPalette, NiStream & kStream);
        bool IsEqual(const NiControllerSequence::IDTag & kDest);
        bool IsTransformController();
        bool IsTreadController();
    protected:
        BSFixedString m_kAVObjectName;  // 0x0
        BSFixedString m_kPropertyType;  // 0x8
        BSFixedString m_kCtlrType;  // 0x10
        BSFixedString m_kCtlrID;  // 0x18
        BSFixedString m_kInterpolatorID;  // 0x20
    };
    class InterpArrayItem {
    public:
        InterpArrayItem();
        void ClearValues();
        bool AreValuesClear();
        void RegisterStreamables(NiStream & kStream);
        void SaveBinary(NiStream & kStream);
        void LoadBinary(NiStream & kStream);
        bool IsEqual(const NiControllerSequence::InterpArrayItem & kDest);
        NiPointer<NiInterpolator> m_spInterpolator;  // 0x0
        NiPointer<NiInterpController> m_spInterpCtlr;  // 0x8
        NiBlendInterpolator * m_pkBlendInterp;  // 0x10
        unsigned char m_ucBlendIdx;  // 0x18
        unsigned char m_ucPriority;  // 0x19
    };
    virtual bool Deactivate(float fEaseOutTime, bool bTransition);
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiControllerSequence * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiControllerSequence();
public:
    NiControllerSequence(const BSFixedString & kName, unsigned int uiArraySize, unsigned int uiArrayGrowBy);
    virtual ~NiControllerSequence();
    static void CreateSequenceFromFile(const NiStream & pcFilename, unsigned int uiIndex, NiPointer<NiControllerSequence> & aspControllerSequence);
    static void CreateSequenceFromFile(const char * pcFilename, unsigned int uiIndex, NiPointer<NiControllerSequence> & aspControllerSequence);
    static bool CreateAllSequencesFromFile(const NiStream & pcFilename, NiTObjectArray<NiPointer<NiControllerSequence> > & kSequences);
    static bool CreateAllSequencesFromFile(const char * pcFilename, NiTObjectArray<NiPointer<NiControllerSequence> > & kSequences);
    static void ConvertOldSequence(NiSequence * pkOldSequence, NiPointer<NiControllerSequence> & aspControllerSequence);
    const BSFixedString & GetName() const;
    void SetName(const BSFixedString & kName);
    NiTextKeyExtraData * GetTextKeys() const;
    void SetTextKeys(NiTextKeyExtraData * pkKeys);
    void ResetSequence();
    NiControllerSequence::AnimState GetState() const;
    float GetOffset() const;
    void SetOffset(float fOffset);
    float GetDestFrame() const;
    float GetBeginKeyTime() const;
    float GetEndKeyTime() const;
    float GetPhase() const;
    void SetPhase(float afPhase, bool abUpdateControllers);
    unsigned int AddInterpolator(NiInterpolator * pkInterpolator, const NiControllerSequence::IDTag & kIDTag, unsigned char ucPriority);
    unsigned int AddInterpolator(NiInterpolator * pkInterpolator, const BSFixedString & kAVObjectName, const BSFixedString & kPropertyType, const BSFixedString & kCtlrType, const BSFixedString & kCtlrID, const BSFixedString & kInterpolatorID);
    void RemoveInterpolator(unsigned int uiIndex, NiPointer<NiInterpolator> & aspInterpolator);
    void RemoveInterpolator(unsigned int uiIndex);
    void CompactArray();
    unsigned int GetArraySize() const;
    void SetArraySize(unsigned int uiNewArraySize);
    unsigned int GetArrayGrowBy() const;
    void SetArrayGrowBy(unsigned int);
    NiInterpolator * GetInterpolatorAt(unsigned int uiIndex) const;
    void GetInterpInfoAt(unsigned int, const char *&, const char *&, const char *&, const char *&, const char *&);
    NiInterpController * GetControllerAt(unsigned int) const;
    NiObjectNET * GetTargetAt(unsigned int) const;
    NiBlendInterpolator * GetBlendInterpolatorAt(unsigned int) const;
    unsigned char GetBlendIdxAt(unsigned int);
    float GetSequenceWeight() const;
    void SetSequenceWeight(float fWeight);
    float GetTimeAt(NiTextKeyMatch * kTextKey, float fCurrentTime);
    float GetTimeAt(const BSFixedString & kTextKey, float fCurrentTime);
    float GetKeyTimeAt(NiTextKeyMatch * kTextKey) const;
    float GetKeyTimeAt(const BSFixedString & kTextKey) const;
    float GetKeyTimeAtDivFreq(const BSFixedString & kTextKey) const;
    float GetBeginKeyTimeDivFreq() const;
    float GetEndKeyTimeDivFreq() const;
    float TimeDivFreq(float fTime) const;
    float TimeMultFreq(float) const;
    NiTimeController::CycleType GetCycleType() const;
    bool SetCycleType(NiTimeController::CycleType eCycleType);
    float GetFrequency() const;
    void SetFrequency(float fFrequency);
    void SetBeginKeyTime(float fBeginKeyTime);
    void SetEndKeyTime(float fEndKeyTime);
    float GetLength();
    float GetLastTime() const;
    float GetLastScaledTime() const;
    float GetLastWeightedTime() const;
    void GetObjectNameAt(unsigned int uiIndex, char * pcObjectName) const;
    bool AddNameControllerPair(const char * pcObjectName, NiTimeController * pkController);
    void RemoveNameControllerPair(unsigned int uiIndex);
    unsigned int GetIDTagCount();
    NiControllerSequence::IDTag * GetIDTag(unsigned int);
    void Update(float fTime, bool bUpdateInterpolators);
    NiControllerManager * GetOwner() const;
    bool SetOwner(NiControllerManager * pkOwner);
    bool StoreTargets(NiAVObject * pkRoot);
    void ClearTargets();
    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence * pkTimeSyncSeq, bool bTransition);
    bool StartBlend(NiControllerSequence * pkDestSequence, float fDuration, float pcDestTextKey, int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence * pkTimeSyncSeq);
    bool StartBlend(NiControllerSequence * pkDestSequence, float fDuration, const char * pcDestTextKey, int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence * pkTimeSyncSeq);
    bool StartMorph(NiControllerSequence * pkDestSequence, float fDuration, int iPriority, float fSourceWeight, float fDestWeight);
    void PopulatePoseSequence(NiControllerSequence *, unsigned int, NiControllerSequence *, bool);
    void SetAccumRootName(const BSFixedString & kAccumRootName);
    const BSFixedString & GetAccumRootName() const;
    NiAVObject * GetAccumRoot() const;
    void SetControllerAt(NiInterpController *, unsigned int);
    void ReplaceInterpolatorAt(NiInterpolator * pkInterp, unsigned int uiIndex);
    bool CanSyncTo(NiControllerSequence * pkTargetSequence);
    float FindCorrespondingMorphFrame(NiControllerSequence * pkSourceSequence, float fSourceSequenceTime);
    float ComputeScaledTime(float fTime, bool bStoreLastTime);
    float GetEaseEndTime() const;
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual void PostLinkObject(NiStream & kStream);
    void ChangeBlendInterpolator(NiAVObject * apRoot);
    float GetStartTime();
    void SetMorphTag(char *);
    NiControllerSequence * GetPartnerSequence();
    void CopySequenceMembers(NiControllerSequence * pDest, NiCloningProcess & kCloning);
    void SetPriority(unsigned int aiIndex, NiAVObject * apRoot);
    void SetPriority(unsigned int aiIndex, unsigned char apRoot);
    unsigned char GetPriority(unsigned int);
    void SetAnimNotes(NiPointer<BSAnimNote> *);
    void SetNumAnimNotes(unsigned short);
    bool GetRemovableObjects();
    void SetupSequenceFromLoadedData(float afTime, float afLastTime, float afWeightedLastTime, float afDestFrame, const NiControllerSequence::AnimState & areState);
protected:
    void SortByBlendInterpolator();
    void AttachInterpolators(char cPriority);
    void DetachInterpolators();
    bool ConvertOldNameControllerPair(const char * pcObjectName, NiInterpController * pkController);
    void SetInterpsWeightAndTime(float fWeight, float fEaseSpinner, float fTime);
    bool VerifyDependencies(NiControllerSequence * pkSequence);
    bool VerifyMatchingMorphKeys(NiControllerSequence * pkTimeSyncSeq);
    bool ReallocateArrays();
    bool ResolveTransformInterpolators(NiAVObject *, NiAVObjectPalette *, unsigned int);
    void SetState(NiControllerSequence::AnimState eState);
public:
    static const NiRTTI ms_RTTI;
    static const float INVALID_TIME;
    static const unsigned int INVALID_INDEX;
    static const char * pMorphTag;
    static unsigned int uiMorphTagLen;
protected:
    BSFixedString m_kName;  // 0x10
    unsigned int m_uiArraySize;  // 0x18
    unsigned int m_uiArrayGrowBy;  // 0x1c
    NiControllerSequence::InterpArrayItem * m_pkInterpArray;  // 0x20
    NiControllerSequence::IDTag * m_pkIDTagArray;  // 0x28
    float m_fSeqWeight;  // 0x30
    NiPointer<NiTextKeyExtraData> m_spTextKeys;  // 0x38
    NiTimeController::CycleType m_eCycleType;  // 0x40
    float m_fFrequency;  // 0x44
    float m_fBeginKeyTime;  // 0x48
    float m_fEndKeyTime;  // 0x4c
    float m_fLastTime;  // 0x50
    float m_fWeightedLastTime;  // 0x54
    float m_fLastScaledTime;  // 0x58
    NiControllerManager * m_pkOwner;  // 0x60
    NiControllerSequence::AnimState m_eState;  // 0x68
    float m_fOffset;  // 0x6c
    float m_fStartTime;  // 0x70
    float m_fEndTime;  // 0x74
    float m_fDestFrame;  // 0x78
    NiControllerSequence * m_pkPartnerSequence;  // 0x80
    BSFixedString m_kAccumRootName;  // 0x88
    NiAVObject * m_pkAccumRoot;  // 0x90
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;  // 0x98
    short ssCurAnimNIdx;  // 0xa0
    NiPointer<BSAnimNote> * spAnimNotesA;  // 0xa8
    unsigned short usNumNotes;  // 0xb0
    bool bRemovableObjects;  // 0xb2
};
