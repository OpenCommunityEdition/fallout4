#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiParticleInfo;
class NiStream;

class NiParticleInfo {
public:
    NiParticleInfo();
    void LoadBinary(NiStream &kStream);
    void SaveBinary(NiStream &kStream);
    bool IsEqual(const NiParticleInfo &kData);
    const NiPoint3 &QVelocity() const { return m_kVelocity; }
    NiPoint3 &QVelocityRef() { return m_kVelocity; }
    void SetVelocity(const NiPoint3 &arVel) {
        m_kVelocity.x = arVel.x;
        m_kVelocity.y = arVel.y;
        m_kVelocity.z = arVel.z;
    }
    void AddVelocity(const NiPoint3 &arValue) { m_kVelocity = m_kVelocity + arValue; }
    float QAge() const { return m_fAge; }
    void SetAge(float aAge) { m_fAge = aAge; }
    void AddAge(float aValue) { m_fAge = aValue + m_fAge; }
    float QLifeSpan() const { return m_fLifeSpan; }
    void SetLifeSpan(float aLifeSpan) { m_fLifeSpan = aLifeSpan; }
    float QLastUpdate() const { return m_fLastUpdate; }
    void SetLastUpdate(float aLastUpdate) { m_fLastUpdate = aLastUpdate; }
private:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
public:
    unsigned short m_usGeneration;
    unsigned short m_usCode;
    short sSubTexFrame;
    unsigned short sSubTexFrameCount;
};
