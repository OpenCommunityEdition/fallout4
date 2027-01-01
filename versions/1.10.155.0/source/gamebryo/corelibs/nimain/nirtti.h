#pragma once

class NiRTTI;

class NiRTTI {
public:
    NiRTTI(const char * pcName, const NiRTTI * pkBaseRTTI);
    const char * GetName() const;
    const NiRTTI * GetBaseRTTI() const;
protected:
    const char * m_pcName;  // 0x0
    const NiRTTI * m_pkBaseRTTI;  // 0x8
};
