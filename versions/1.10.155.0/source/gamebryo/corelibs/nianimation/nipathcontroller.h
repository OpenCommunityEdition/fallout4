#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPathController * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    void SetField(unsigned short, unsigned short, unsigned short);
    unsigned short GetField(unsigned short, unsigned short) const;
    void SetBit(bool bVal, unsigned short uMask);
    bool GetBit(unsigned short uMask) const;
public:
    virtual ~NiPathController();
    virtual void Update(NiUpdateData & UpdateData);
    void SetPathData(NiPosData * pPathData);
    void GetPathData(NiPosKey *& pkPathData, unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    NiPosData * GetPathData();
    void SetPctData(NiFloatData * pPctData);
    void GetPctData(NiFloatKey *& pkPctData, unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    NiFloatData * GetPctData();
    void ReplacePathData(NiPosKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void ReplacePctData(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetAllowFlip(bool bAllowFlip);
    bool GetAllowFlip() const;
    void SetBank(bool bBank);
    bool GetBank() const;
    void SetBankDir(NiPathController::BankDir eDir);
    NiPathController::BankDir GetBankDir() const;
    void SetConstVelocity(bool bConstVelocity);
    bool GetConstVelocity() const;
    void SetFollow(bool bFollow);
    bool GetFollow() const;
    void SetMaxBankAngle(float fAngle);
    float GetMaxBankAngle() const;
    void SetSmoothing(float fSmooth);
    float GetSmoothing() const;
    void SetFollowAxis(short sAxis);
    short GetFollowAxis() const;
    void SetFlip(bool bFlip);
    bool GetFlip() const;
    bool GetCurveTypeOpen() const;
    float GetTotalPathLength() const;
    virtual bool IsTransformController() const;
    void SetCurveTypeOpen(bool bOpen);
    virtual void ProcessClone(NiCloningProcess & kCloning);
protected:
    NiPathController(NiPosData * pkPathData, NiFloatData * pkPctData);
    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);
    void CalcRefFrame(unsigned int ui1, unsigned int ui2, float fNormTime, NiMatrix3 & kRefFrame);
    void GetPercentLoc(float fPercent, unsigned int & uiI1, unsigned int & uiI2, float & fNormTime);
    void GetLoc(float fTime, unsigned int & uiI1, unsigned int & uiI2, float & fNormTime);
    void SetConstantVelocityData();
    float PathSpeed(int iI0, int iI1, float fTime) const;
    float PathLength(int iI0, int iI1, float fTime) const;
    void SetCVDataNeedsUpdate(bool bUpdate);
    bool GetCVDataNeedsUpdate() const;
    virtual bool TargetIsRequiredType() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiPathController> m_uFlags;  // 0x48
    unsigned int m_uiLastPathIdx;  // 0x4c
    unsigned int m_uiLastPctIdx;  // 0x50
    NiPointer<NiPosData> m_spPathData;  // 0x58
    NiPointer<NiFloatData> m_spPctData;  // 0x60
    float * m_pfPartialLength;  // 0x68
    float m_fTotalLength;  // 0x70
    float m_fMaxBankAngle;  // 0x74
    float m_fSmoothing;  // 0x78
    short m_sFollowAxis;  // 0x7c
    float m_fMaxCurvature;  // 0x80
    NiPathController::BankDir m_eBankDir;  // 0x84
};
