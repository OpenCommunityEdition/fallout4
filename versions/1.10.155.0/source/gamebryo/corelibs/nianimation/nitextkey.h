#pragma once
#include "bssystem/bsfixedstring.h"

class NiStream;
class NiTextKey;

class NiTextKey {
public:
    NiTextKey(float fTime, const BSFixedString &kText);
    NiTextKey() {}
    ~NiTextKey();
    void SetTime(float fTime) { m_fTime = fTime; }
    float GetTime() const { return m_fTime; }
    void SetText(const BSFixedString &kText);
    const BSFixedString &GetText() const { return m_kText; }
    NiTextKey *Copy();
    bool operator==(const NiTextKey &);
    bool operator!=(const NiTextKey &key) { return m_fTime != key.m_fTime || m_kText != key.m_kText; }
    void LoadBinary(NiStream &stream);
    void SaveBinary(NiStream &stream);
    void RegisterStreamables(NiStream &stream);
protected:
    float m_fTime;
    BSFixedString m_kText;
};
