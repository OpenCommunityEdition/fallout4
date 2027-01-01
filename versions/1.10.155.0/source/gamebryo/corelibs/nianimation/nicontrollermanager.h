#pragma once
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "bscore/bsthashmap.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitset.h"

class BSAnimNoteListener;
class BSFixedString;
class NiAVObject;
class NiAVObjectPalette;
class NiCloningProcess;
class NiControllerManager;
class NiControllerSequence;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiQuatTransform;
class NiRTTI;
class NiStream;
class NiUpdateData;
template <class T, class U> struct BSTDefaultScatterTable;

class NiControllerManager : public NiTimeController {
public:
    virtual void Start() {}
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiControllerManager *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiControllerManager();
public:
    NiControllerManager(NiAVObject *pkTarget, bool bCumulativeAnimations);
    virtual ~NiControllerManager();
    virtual void Start(float) {}
    virtual void Stop() {}
    virtual void SetTarget(NiObjectNET *) {}
    virtual void Update(NiUpdateData &UpdateData);
    NiAVObjectPalette *GetObjectPalette() const;
    NiControllerSequence *AddSequenceFromFile(const NiStream &pcFilename, unsigned int uiIndex, const BSFixedString &kName);
    NiControllerSequence *AddSequenceFromFile(const char *pcFilename, unsigned int uiIndex, const BSFixedString &kName);
    bool AddAllSequencesFromFile(const char *pcFilename);
    bool AddSequence(NiControllerSequence *pkSequence, const BSFixedString &kName, bool bStoreTargets);
    void RemoveSequence(NiControllerSequence *kName, NiPointer<NiControllerSequence> &aspControllerSequence);
    void RemoveSequence(NiControllerSequence *pkSequence);
    void RemoveSequence(const BSFixedString &kName, NiPointer<NiControllerSequence> &aspControllerSequence);
    void RemoveAllSequences();
    unsigned int GetSequenceCount() const;
    NiControllerSequence *GetSequenceByName(const BSFixedString &kName);
    NiControllerSequence *GetSequenceAt(unsigned int uiIndex);
    bool ActivateSequence(NiControllerSequence *pkSequence, int iPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence *pkTimeSyncSeq);
    bool ActivateSequence(const BSFixedString &pkSequence, int iPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence *pkTimeSyncSeq);
    bool DeactivateSequence(NiControllerSequence *pkSequence, float fEaseOutTime);
    bool DeactivateSequence(const BSFixedString &pkSequence, float fEaseOutTime);
    bool DeactivateSequenceAndRemoveFromActive(NiControllerSequence *apSequence);
    void DeactivateAll(float fEaseOutTime);
    bool SetSequenceWeight(NiControllerSequence *pkSequence, float fWeight);
    bool SetSequenceWeight(const BSFixedString &pkSequence, float fWeight);
    bool CrossFade(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fDuration, int iPriority, bool bStartOver, float fWeight, NiControllerSequence *kTimeSyncSeqName);
    bool CrossFade(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fDuration, int iPriority, bool bStartOver, float fWeight, const BSFixedString &kTimeSyncSeqName);
    bool BlendFromSequence(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fDuration, float kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence *kTimeSyncSeqName);
    bool BlendFromSequence(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fDuration, const BSFixedString &kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence *kTimeSyncSeqName);
    bool BlendFromSequence(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fDuration, float kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight, const BSFixedString &kTimeSyncSeqName);
    bool BlendFromSequence(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fDuration, const BSFixedString &kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight, const BSFixedString &kTimeSyncSeqName);
    bool StopBlendFromSequence(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fEaseOutTime);
    bool StopBlendFromSequence(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fEaseOutTime);
    bool Morph(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fDuration, int iPriority, float fSourceWeight, float fDestWeight);
    bool Morph(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fDuration, int iPriority, float fSourceWeight, float fDestWeight);
    bool StopMorph(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fEaseOutTime);
    bool StopMorph(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fEaseOutTime);
    bool GetCumulativeAnimations() const;
    NiAVObject *GetAccumRoot() const;
    void ClearCumulativeAnimations();
    bool GetAccumulatedTransform(NiQuatTransform &kTransform) const;
    void SetAccumulatedTransform(const NiQuatTransform &kTransform);
    bool BlendFromPose(NiControllerSequence *kSequenceName, float kDestTextKey, float fDuration, int iPriority, NiControllerSequence *kSequenceToSynchronize);
    bool BlendFromPose(NiControllerSequence *kSequenceName, const BSFixedString &kDestTextKey, float fDuration, int iPriority, NiControllerSequence *kSequenceToSynchronize);
    bool BlendFromPose(const BSFixedString &kSequenceName, float kDestTextKey, float fDuration, int iPriority, const BSFixedString &kSequenceToSynchronize);
    bool BlendFromPose(const BSFixedString &kSequenceName, const BSFixedString &kDestTextKey, float fDuration, int iPriority, const BSFixedString &kSequenceToSynchronize);
    bool StopBlendFromPose(NiControllerSequence *kSequenceName);
    bool StopBlendFromPose(const BSFixedString &kSequenceName);
    bool Sum(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fWeight, int iPriority, float fEaseInTime);
    bool Sum(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fWeight, int iPriority, float fEaseInTime);
    bool SetSumWeight(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fWeight);
    bool SetSumWeight(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fWeight);
    bool StopSum(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fEaseOutTime);
    bool StopSum(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fEaseOutTime);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void PostLinkObject(NiStream &kStream);
    NiControllerSequence *FindControllerSequence(NiInterpolator *apInterpolator, bool abActiveOnly);
    bool StopTransSourceSequence(float fEaseOutTime);
    BSAnimNoteListener *QNoteListener() { return pListener; }
    void RemoveTempBlendSequences();
    static NiControllerManager *GetNiControllerManager(const NiObjectNET *apObject);
    virtual NiControllerManager *IsNiControllerManager() { return this; }
    unsigned int QNumActiveSequences();
protected:
    virtual bool TargetIsRequiredType() const;
    NiControllerSequence *CreateTempBlendSequence(NiControllerSequence *pkSequence, NiControllerSequence *pkSequenceToSynchronize);
    void NotifySequenceActivate(NiControllerSequence *pkSequence);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence *> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence *, BSTDefaultScatterTable> m_kStringMap;
    BSAnimNoteListener *pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

#include "gamebryo/corelibs/nianimation/nicontrollermanager.inl"
