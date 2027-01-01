#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class NiCloningProcess;
class NiFloatData;
class NiFloatKey;
class NiMatrix3;
class NiObject;
class NiPathController;
class NiPoint3;
class NiPosData;
class NiPosKey;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiPathController : public NiTimeController {
public:
    enum BankDir {
        NEGATIVE = -1,
        POSITIVE = 1,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPathController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos) { m_uFlags.SetField(uVal, uMask, uPos); }
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const { return m_uFlags.GetField(uMask, uPos); }
    void SetBit(bool bVal, unsigned short uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned short uMask) const { return m_uFlags.GetBit(uMask); }
public:
    virtual ~NiPathController();
    virtual void Update(NiUpdateData &UpdateData);
    void SetPathData(NiPosData *pPathData);
    void GetPathData(NiPosKey *&pkPathData, unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const;
    NiPosData *GetPathData();
    void SetPctData(NiFloatData *pPctData);
    void GetPctData(NiFloatKey *&pkPctData, unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const;
    NiFloatData *GetPctData();
    void ReplacePathData(NiPosKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void ReplacePctData(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetAllowFlip(bool bAllowFlip);
    bool GetAllowFlip() const;
    void SetBank(bool bBank);
    bool GetBank() const;
    void SetBankDir(BankDir eDir) { m_eBankDir = eDir; }
    BankDir GetBankDir() const { return m_eBankDir; }
    void SetConstVelocity(bool bConstVelocity);
    bool GetConstVelocity() const;
    void SetFollow(bool bFollow);
    bool GetFollow() const;
    void SetMaxBankAngle(float fAngle) { m_fMaxBankAngle = fAngle; }
    float GetMaxBankAngle() const { return m_fMaxBankAngle; }
    void SetSmoothing(float fSmooth) { m_fSmoothing = fSmooth; }
    float GetSmoothing() const { return m_fSmoothing; }
    void SetFollowAxis(short sAxis) { m_sFollowAxis = sAxis; }
    short GetFollowAxis() const { return m_sFollowAxis; }
    void SetFlip(bool bFlip);
    bool GetFlip() const;
    bool GetCurveTypeOpen() const;
    float GetTotalPathLength() const;
    virtual bool IsTransformController() const { return true; }
    void SetCurveTypeOpen(bool bOpen);
    virtual void ProcessClone(NiCloningProcess &kCloning);
protected:
    NiPathController(NiPosData *pkPathData, NiFloatData *pkPctData);
    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);
    void CalcRefFrame(unsigned int ui1, unsigned int ui2, float fNormTime, NiMatrix3 &kRefFrame);
    void GetPercentLoc(float fPercent, unsigned int &uiI1, unsigned int &uiI2, float &fNormTime);
    void GetLoc(float fTime, unsigned int &uiI1, unsigned int &uiI2, float &fNormTime);
    void SetConstantVelocityData();
    float PathSpeed(int iI0, int iI1, float fTime) const;
    float PathLength(int iI0, int iI1, float fTime) const;
    void SetCVDataNeedsUpdate(bool bUpdate);
    bool GetCVDataNeedsUpdate() const;
    virtual bool TargetIsRequiredType() const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float *m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    BankDir m_eBankDir;

protected:
    enum {
        CVDATA_NEEDS_UPDATE_MASK = 0x1,
        CURVE_TYPE_OPEN_MASK = 0x2,
        ALLOW_FLIP_MASK = 0x4,
        BANK_MASK = 0x8,
        CONST_VELOCITY_MASK = 0x10,
        FOLLOW_MASK = 0x20,
        FLIP_MASK = 0x40,
    };
};

#include "gamebryo/corelibs/nianimation/nipathcontroller.inl"
