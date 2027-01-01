#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiParticleInfo;
class NiStream;

class NiParticleInfo {
public:
    NiParticleInfo();
    void LoadBinary(NiStream & kStream);
    void SaveBinary(NiStream & kStream);
    bool IsEqual(const NiParticleInfo & kData);
    const NiPoint3 & QVelocity() const;
    NiPoint3 & QVelocityRef();
    void SetVelocity(const NiPoint3 & arVel);
    void AddVelocity(const NiPoint3 & arValue);
    float QAge() const;
    void SetAge(float aAge);
    void AddAge(float aValue);
    float QLifeSpan() const;
    void SetLifeSpan(float aLifeSpan);
    float QLastUpdate() const;
    void SetLastUpdate(float aLastUpdate);
private:
    NiPoint3 m_kVelocity;  // 0x0
    float m_fAge;  // 0xc
    float m_fLifeSpan;  // 0x10
    float m_fLastUpdate;  // 0x14
public:
    unsigned short m_usGeneration;  // 0x18
    unsigned short m_usCode;  // 0x1a
    short sSubTexFrame;  // 0x1c
    unsigned short sSubTexFrameCount;  // 0x1e
};
