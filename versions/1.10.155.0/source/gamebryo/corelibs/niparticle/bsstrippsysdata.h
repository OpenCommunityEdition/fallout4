#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"

class BSStripPSysData;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSStripPSysData : public NiPSysData {
public:
    class PointData {
    public:
        NiPoint3 kPoint;  // 0x0
        NiPoint3 kVertex[4];  // 0xc
        NiPoint3 kStartVertex[4];  // 0x3c
        NiPoint3 kDir;  // 0x6c
        NiPoint3 kNormal[2];  // 0x78
        NiPoint3 kVelocity;  // 0x90
        NiColorA kColor;  // 0x9c
        float fSize;  // 0xac
        float fRadii;  // 0xb0
        float fBirthTime;  // 0xb4
    };
    class StripData {
    public:
        int NormalizeIndex(int aiIndex);
        int NextIndex(int aiIndex);
        int PrevIndex(int aiIndex);
        void IncFirstIndex();
        void IncLastIndex();
        void DecLastIndex();
        BSStripPSysData::PointData * pPointList;  // 0x0
        int usPointCount;  // 0x8
        int usHighestPointCount;  // 0xc
        int usMaxPointCount;  // 0x10
        int iFirstIndex;  // 0x14
        int iLastIndex;  // 0x18
        float fLastTime;  // 0x1c
        float fTimeOfLastNewSegment;  // 0x20
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSStripPSysData * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    BSStripPSysData();
public:
    BSStripPSysData(unsigned short ausMaxNumParticles, bool abHasColors, unsigned short ausMaxNumSegments, float afStartCapSize, float afEndCapSize, bool abDoZPrePass);
    virtual ~BSStripPSysData();
    virtual void RemoveParticle(unsigned short ausParticle);
    void SetStartCapSize(float);
    void SetEndCapSize(float);
    void SetDoZPrePass(bool);
    float GetStartCapSize();
    float GetEndCapSize();
    bool GetDoZPrePass();
    void InitializePoint(unsigned short ausParticle);
    void UpdatePoints(unsigned short ausParticle, float afTime, NiPoint3 * apPositions, NiColorA * apColors);
    unsigned short GetPointCount(unsigned short ausParticle) const;
    float GetTexCoordDelta(unsigned short ausParticle);
    unsigned short GetMaxPointCount() const;
    float GetPointLastUpdateTime(unsigned short ausParticle) const;
    const NiPoint3 * GetPointPoint(unsigned short ausParticle, unsigned short ausPoint) const;
    const NiPoint3 * GetPointVelocity(unsigned short ausParticle, unsigned short ausPoint) const;
    const NiColorA * GetPointColor(unsigned short ausParticle, unsigned short ausPoint) const;
    float GetPointSize(unsigned short ausParticle, unsigned short ausPoint) const;
    float GetPointRadii(unsigned short ausParticle, unsigned short ausPoint) const;
    const NiPoint3 * GetPointVerts(unsigned short ausParticle, unsigned short ausPoint) const;
    const NiPoint3 * GetPointNorms(unsigned short ausParticle, unsigned short ausPoint) const;
    int GetFirstIndex(unsigned short ausParticle) const;
    int GetLastIndex(unsigned short) const;
    int GetNextIndex(unsigned short ausParicle, int aiIndex);
protected:
    void CreatePointData(unsigned short ausMaxNumParticles);
public:
    static const NiRTTI ms_RTTI;
protected:
    BSStripPSysData::StripData * pStripList;  // 0xb0
    float fStartCapSize;  // 0xb8
    float fEndCapSize;  // 0xbc
    float fPointAge;  // 0xc0
    unsigned short usMaxPointCount;  // 0xc4
    bool bDoZPrePass;  // 0xc6
};
