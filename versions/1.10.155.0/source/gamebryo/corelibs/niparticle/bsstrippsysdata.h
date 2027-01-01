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
        NiPoint3 kPoint;
        NiPoint3 kVertex[4];
        NiPoint3 kStartVertex[4];
        NiPoint3 kDir;
        NiPoint3 kNormal[2];
        NiPoint3 kVelocity;
        NiColorA kColor;
        float fSize;
        float fRadii;
        float fBirthTime;
    };
    class StripData {
    public:
        int NormalizeIndex(int aiIndex) {
            aiIndex %= usMaxPointCount;
            if (aiIndex < 0) {
                aiIndex += usMaxPointCount;
            }

            return aiIndex;
        }
        int NextIndex(int aiIndex) { return NormalizeIndex(aiIndex + 1); }
        int PrevIndex(int aiIndex) { return NormalizeIndex(aiIndex - 1); }
        void IncFirstIndex() { iFirstIndex = NextIndex(iFirstIndex); }
        void IncLastIndex() { iLastIndex = NextIndex(iLastIndex); }
        void DecLastIndex() { iLastIndex = PrevIndex(iLastIndex); }
        PointData *pPointList;
        int usPointCount;
        int usHighestPointCount;
        int usMaxPointCount;
        int iFirstIndex;
        int iLastIndex;
        float fLastTime;
        float fTimeOfLastNewSegment;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSStripPSysData *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    BSStripPSysData();
public:
    BSStripPSysData(unsigned short ausMaxNumParticles, bool abHasColors, unsigned short ausMaxNumSegments, float afStartCapSize, float afEndCapSize, bool abDoZPrePass);
    virtual ~BSStripPSysData();
    virtual void RemoveParticle(unsigned short ausParticle);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetStartCapSize(float);
    void SetEndCapSize(float);
    void SetDoZPrePass(bool);
    float GetStartCapSize();
    float GetEndCapSize();
    bool GetDoZPrePass();
    void InitializePoint(unsigned short ausParticle);
    void UpdatePoints(unsigned short ausParticle, float afTime, NiPoint3 *apPositions, NiColorA *apColors);
    unsigned short GetPointCount(unsigned short ausParticle) const;
    float GetTexCoordDelta(unsigned short ausParticle);
    unsigned short GetMaxPointCount() const;
    float GetPointLastUpdateTime(unsigned short ausParticle) const;
    const NiPoint3 *GetPointPoint(unsigned short ausParticle, unsigned short ausPoint) const;
    const NiPoint3 *GetPointVelocity(unsigned short ausParticle, unsigned short ausPoint) const;
    const NiColorA *GetPointColor(unsigned short ausParticle, unsigned short ausPoint) const;
    float GetPointSize(unsigned short ausParticle, unsigned short ausPoint) const;
    float GetPointRadii(unsigned short ausParticle, unsigned short ausPoint) const;
    const NiPoint3 *GetPointVerts(unsigned short ausParticle, unsigned short ausPoint) const;
    const NiPoint3 *GetPointNorms(unsigned short ausParticle, unsigned short ausPoint) const;
    int GetFirstIndex(unsigned short ausParticle) const { return pStripList[ausParticle].iFirstIndex; }
    int GetLastIndex(unsigned short) const;
    int GetNextIndex(unsigned short ausParticle, int aiIndex) { return pStripList[ausParticle].NextIndex(aiIndex); }
protected:
    void CreatePointData(unsigned short ausMaxNumParticles);
public:
    static const NiRTTI ms_RTTI;
protected:
    StripData *pStripList;
    float fStartCapSize;
    float fEndCapSize;
    float fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
};
