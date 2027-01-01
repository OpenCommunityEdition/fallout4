inline unsigned int NiControllerManager::GetSequenceCount() const {
    return m_kSequenceArray.GetSize();
}

inline NiControllerSequence *NiControllerManager::GetSequenceByName(const BSFixedString &kName) {
    NiControllerSequence *pkSequence = nullptr;
    m_kStringMap.GetAt(kName, pkSequence);
    return pkSequence;
}

inline NiControllerSequence *NiControllerManager::GetSequenceAt(unsigned int uiIndex) {
    return m_kSequenceArray.GetAt(uiIndex);
}

inline bool NiControllerManager::ActivateSequence(NiControllerSequence *pkSequence, int iPriority, bool bStartOver, float fWeight,
                                                  float fEaseInTime, NiControllerSequence *pkTimeSyncSeq) {
    return pkSequence->Activate((char)iPriority, bStartOver, fWeight, fEaseInTime, pkTimeSyncSeq, false);
}

inline bool NiControllerManager::DeactivateSequence(NiControllerSequence *pkSequence, float fEaseOutTime) {
    return pkSequence->Deactivate(fEaseOutTime, false);
}

inline void NiControllerManager::DeactivateAll(float fEaseOutTime) {
    for (unsigned int i = 0; i < m_kActiveSequences.GetSize(); ++i)
        m_kActiveSequences.GetAt(i)->Deactivate(fEaseOutTime, false);
}

inline bool NiControllerManager::SetSequenceWeight(NiControllerSequence *pkSequence, float fWeight) {
    pkSequence->SetSequenceWeight(fWeight);
    return true;
}

inline bool NiControllerManager::BlendFromSequence(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName,
                                                   float fDuration, const BSFixedString &kDestTextKey, int iPriority, float fSourceWeight,
                                                   float fDestWeight, NiControllerSequence *kTimeSyncSeqName) {
    return kSourceSequenceName->StartBlend(kDestSequenceName, fDuration, kDestTextKey.QString(), iPriority, fSourceWeight, fDestWeight,
                                           kTimeSyncSeqName);
}

inline bool NiControllerManager::BlendFromSequence(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName,
                                                   float fDuration, float kDestTextKey, int iPriority, float fSourceWeight,
                                                   float fDestWeight, NiControllerSequence *kTimeSyncSeqName) {
    return kSourceSequenceName->StartBlend(kDestSequenceName, fDuration, kDestTextKey, iPriority, fSourceWeight, fDestWeight,
                                           kTimeSyncSeqName);
}

inline bool NiControllerManager::GetCumulativeAnimations() const {
    return m_bCumulative;
}

// The root of the first sequence: all of them have the same.
inline NiAVObject *NiControllerManager::GetAccumRoot() const {
    if (m_bCumulative) {
        for (unsigned int i = 0; i < m_kSequenceArray.GetSize(); ++i) {
            if (m_kSequenceArray.GetAt(i))
                return m_kSequenceArray.GetAt(i)->GetAccumRoot();
        }
    }
    return nullptr;
}

inline NiAVObjectPalette *NiControllerManager::GetObjectPalette() const {
    return m_spObjectPalette;
}

inline void NiControllerManager::NotifySequenceActivate(NiControllerSequence *pkSequence) {
    m_kActiveSequences.AddUnique(pkSequence);
}
