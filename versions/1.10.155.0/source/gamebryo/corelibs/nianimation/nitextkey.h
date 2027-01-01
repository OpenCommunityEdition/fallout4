#pragma once
#include "bssystem/bsfixedstring.h"

class NiStream;
class NiTextKey;

class NiTextKey {
public:
    NiTextKey(float fTime, const BSFixedString & kText);
    NiTextKey();
    ~NiTextKey();
    void SetTime(float fTime);
    float GetTime() const;
    void SetText(const BSFixedString & kText);
    const BSFixedString & GetText() const;
    NiTextKey * Copy();
    bool operator==(const NiTextKey &);
    bool operator!=(const NiTextKey & key);
    void LoadBinary(NiStream & stream);
    void SaveBinary(NiStream & stream);
    void RegisterStreamables(NiStream & stream);
protected:
    float m_fTime;  // 0x0
    BSFixedString m_kText;  // 0x8
};
