#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <string.h>
#include <math.h>
#include <cmath>

// @f4 0x141c14c70
// NiControllerSequence::Update   nicontrollersequence.cpp:547
namespace f4m_141c14c80 {
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSAnimNote : public NiObject {
public:
    int eType;
    float fTime;
};

class BSAnimNoteListener {
public:
    void Update(BSAnimNote* apNote);
};

class NiControllerSequence;

class NiControllerManager {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    BSAnimNoteListener* pListener;

protected:
    friend class NiControllerSequence;
    void NotifySequenceActivate(NiControllerSequence* pkSequence);
};

class NiControllerSequence : public NiObject {
public:
    enum AnimState { INACTIVE, ANIMATING, EASEIN, EASEOUT, TRANSSOURCE, TRANSDEST, MORPHSOURCE };

    virtual bool Deactivate(float fEaseOutTime, bool bTransition);

    void Update(float fTime, bool bUpdateInterpolators);
    float FindCorrespondingMorphFrame(NiControllerSequence* pkSourceSequence, float fSourceSequenceTime);
    float ComputeScaledTime(float fTime, bool bUpdateLastTime);
    float GetLastTime() const { return m_fLastTime; }
    void SetState(AnimState eState)
    {
        bool bWasInactive = m_eState == INACTIVE;
        m_eState = eState;
        if (bWasInactive)
            m_pkOwner->NotifySequenceActivate(this);
    }

protected:
    void SetInterpsWeightAndTime(float fWeight, float fEaseSpinner, float fTime);

public:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    void* m_pkAccumRoot;
    void* m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

const float NI_INFINITY = 3.402823466e+38f;

// src: PC_PDB_2019 0x141c14c80
void NiControllerSequence::Update(float fTime, bool bUpdateInterpolators)
{
    if (m_eState == INACTIVE) {
        ssCurAnimNIdx = -1;
        return;
    }
    if (m_fOffset == -NI_INFINITY)
        m_fOffset = -fTime;
    if (m_fStartTime == -NI_INFINITY) {
        m_fStartTime = fTime;
        m_fEndTime = fTime + m_fEndTime;
    }
    float fEaseSpinner = 1.0f;
    float fTransSpinner = 1.0f;
    switch (m_eState) {
    case EASEIN:
        if (fTime < m_fEndTime) {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fEaseSpinner = (fTime - m_fStartTime) / (m_fEndTime - m_fStartTime);
        } else {
            m_eState = ANIMATING;
            m_fStartTime = 0.0f;
        }
        break;
    case TRANSDEST:
        if (fTime < m_fEndTime) {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fTransSpinner = (fTime - m_fStartTime) / (m_fEndTime - m_fStartTime);
        } else {
            if (m_fDestFrame != -NI_INFINITY) {
                m_fOffset = -fTime + m_fDestFrame;
                m_fDestFrame = -NI_INFINITY;
            }
            SetState(ANIMATING);
            m_fStartTime = 0.0f;
        }
        break;
    case EASEOUT:
        if (fTime < m_fEndTime) {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fEaseSpinner = (m_fEndTime - fTime) / (m_fEndTime - m_fStartTime);
        } else {
            Deactivate(0.0f, false);
            return;
        }
        break;
    case MORPHSOURCE: {
        float fStartFrame = m_pkPartnerSequence->FindCorrespondingMorphFrame(this, m_fOffset + fTime);
        fStartFrame /= m_pkPartnerSequence->m_fFrequency;
        m_pkPartnerSequence->m_fOffset = fStartFrame - fTime;
        SetState(TRANSSOURCE);
    }
    case TRANSSOURCE:
        if (fTime < m_fEndTime) {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fTransSpinner = (m_fEndTime - fTime) / (m_fEndTime - m_fStartTime);
        } else {
            Deactivate(0.0f, true);
            return;
        }
        break;
    case ANIMATING:
        m_fStartTime = m_fLastScaledTime;
        break;
    default:
        break;
    }
    float fOldScaledTime = m_fLastScaledTime;
    if (bUpdateInterpolators) {
        float fUpdateTime;
        if (m_fDestFrame != -NI_INFINITY) {
            fUpdateTime = m_fDestFrame;
        } else if (m_pkPartnerSequence) {
            if (m_pkPartnerSequence->GetLastTime() != m_pkPartnerSequence->m_fOffset + fTime)
                m_pkPartnerSequence->Update(fTime, false);
            fUpdateTime = FindCorrespondingMorphFrame(m_pkPartnerSequence, m_pkPartnerSequence->m_fOffset + fTime);
            fUpdateTime /= m_fFrequency;
        } else {
            fUpdateTime = m_fOffset + fTime;
        }
        SetInterpsWeightAndTime(m_fSeqWeight * fTransSpinner, fEaseSpinner, ComputeScaledTime(fUpdateTime, true));
        if (spAnimNotesA) {
            if (fOldScaledTime > m_fLastScaledTime)
                ssCurAnimNIdx = -1;
            for (short sIndex = ssCurAnimNIdx + 1; sIndex < usNumNotes; sIndex++) {
                if (fUpdateTime > spAnimNotesA[sIndex]->fTime) {
                    ssCurAnimNIdx = sIndex;
                    m_pkOwner->pListener->Update(spAnimNotesA[sIndex]);
                } else {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_141c14c80

// @f4 0x141c158f0
// NiControllerSequence::StartBlend   nicontrollersequence.cpp:1387
namespace f4m_141c15900 {
class NiControllerManager;
class NiControllerSequence;
extern void NiControllerSequence_AttachInterpolators(NiControllerSequence *self, char cPriority);
extern void NiControllerManager_NotifySequenceActivate(NiControllerManager *self, NiControllerSequence *pkSequence);
extern bool NiControllerSequence_Activate(NiControllerSequence *self, char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence *pkTimeSyncSeq, bool bTransition);

class NiControllerSequence {
public:
  struct Operations {
    void (*objectAndSequenceMethods[40])();
    bool (*Deactivate)(NiControllerSequence *, float, bool);
  } *operations;
  unsigned m_uiRefCount;
  const char *m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  void *m_pkInterpArray, *m_pkIDTagArray;
  float m_fSeqWeight;
  void *m_spTextKeys;
  int m_eCycleType;
  float m_fFrequency, m_fBeginKeyTime, m_fEndKeyTime, m_fLastTime,
      m_fWeightedLastTime, m_fLastScaledTime;
  NiControllerManager *m_pkOwner;
  enum AnimState { INACTIVE, ANIMATING } m_eState;
  float m_fOffset, m_fStartTime, m_fEndTime, m_fDestFrame;
  NiControllerSequence *m_pkPartnerSequence;
  void SetState(AnimState state) {
    bool wasInactive = m_eState == INACTIVE;
    m_eState = state;
    if (wasInactive) NiControllerManager_NotifySequenceActivate(m_pkOwner, this);
  }
  bool StartBlend(NiControllerSequence *, float, float, int, float, float, NiControllerSequence *);
};

// src: PC_PDB_2019 0x141c15900
bool NiControllerSequence::StartBlend(NiControllerSequence *pkDestSequence, float fDuration, float fDestFrame,
                                      int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence *pkTimeSyncSeq) {
  operations->Deactivate(this, 0.f, true);
  if (fDuration <= 0.f)
    fDuration = 0.0001f;
  if (pkDestSequence->m_eState != INACTIVE || m_eState != INACTIVE)
    return false;
  m_fSeqWeight = fSourceWeight;
  m_pkPartnerSequence = 0;
  NiControllerSequence_AttachInterpolators(this, static_cast<char>(iPriority));
  SetState(ANIMATING);
  m_fStartTime = 0.f;
  m_fLastTime = -FLT_MAX;
  m_fLastScaledTime = 0.f;
  if (!NiControllerSequence_Activate(pkDestSequence, static_cast<char>(iPriority), false, fDestWeight, fDuration, pkTimeSyncSeq, true))
    return false;
  operations->Deactivate(this, fDuration, true);
  m_fDestFrame = m_fLastScaledTime / m_fFrequency;
  pkDestSequence->m_fDestFrame = fDestFrame / pkDestSequence->m_fFrequency;
  return true;
}
}   // namespace f4m_141c15900

// @f4 0x141c16010
// NiControllerSequence::FindCorrespondingMorphFrame   nicontrollersequence.cpp:1534
namespace f4m_141c16020 {
struct KeyString {
  const char *entry;
};
extern const char *BSFixedString_QString(const KeyString *);
struct TextKey {
  float time;
  KeyString text;
  const char *name() const { return BSFixedString_QString(&text); }
};
struct TextKeyData {
  char extraData[0x18];
  unsigned count;
  TextKey *keys;
};
struct Sequence {
  char objectData[0x38];
  TextKeyData *textKeys;
  char timingData[8];
  float start, end;
};
extern float NiControllerSequence_ComputeScaledTime(Sequence *, float, bool);
extern const char *NiControllerSequence_pMorphTag;
extern unsigned NiControllerSequence_uiMorphTagLen;

float NiControllerSequence_FindCorrespondingMorphFrame(Sequence *target, Sequence *source, float time) {
  float scaled = NiControllerSequence_ComputeScaledTime(source, time, false);
  unsigned count = source->textKeys->count;
  TextKey *keys = source->textKeys->keys;
  TextKey *first = 0, *before = 0, *after = 0, *last = 0;
  for (unsigned i = 0; i < count; ++i) {
    TextKey *key = &keys[i];
    const char *name = key->name();
    if (name && !_strnicmp(name, NiControllerSequence_pMorphTag, NiControllerSequence_uiMorphTagLen)) {
      if (!first)
        first = key;
      last = key;
      if (scaled > keys[i].time)
        before = key;
      else if (!after)
        after = key;
    }
  }
  float phase = 0.0f;
  bool wrapped = false;
  if (after) {
    if (before) {
      float low = before->time;
      float high = after->time;
      phase = (scaled - low) / (high - low);
    } else {
      before = last;
      float low = (source->start - source->end) + last->time;
      float high = after->time;
      phase = (scaled - low) / (high - low);
    }
  } else if (before) {
    float low = before->time;
    float high = (source->end - source->start) + first->time;
    phase = (scaled - low) / (high - low);
    after = first;
    wrapped = true;
  }
  TextKey *loKey = 0;
  TextKey *hiKey = 0;
  count = target->textKeys->count;
  keys = target->textKeys->keys;
  bool foundLo = before == 0;
  bool foundHi = after == 0;
  for (unsigned i = 0; i < count; ++i) {
    if (foundLo && foundHi)
      break;
    if (!foundLo && !_stricmp(keys[i].name(), before->name())) {
      loKey = &keys[i];
      foundLo = true;
    }
    if (!foundHi && !_stricmp(keys[i].name(), after->name())) {
      hiKey = &keys[i];
      foundHi = true;
    }
  }
  float hi = 0, lo = 0;
  if (loKey == hiKey) {
    lo = loKey->time;
    hi = hiKey->time;
    if (wrapped)
      hi += target->end - target->start;
    else
      lo -= target->end - target->start;
  } else {
    if (hiKey)
      hi = hiKey->time;
    if (loKey)
      lo = loKey->time;
    if (lo > hi)
      hi += target->end - target->start;
  }
  float mapped = lo + (hi - lo) * phase;
  if (mapped < target->start)
    mapped += target->end - target->start;
  else if (mapped > target->end)
    mapped -= target->end - target->start;
  return mapped;
}
}   // namespace f4m_141c16020
