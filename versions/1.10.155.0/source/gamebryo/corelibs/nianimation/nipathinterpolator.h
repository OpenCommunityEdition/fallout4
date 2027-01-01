#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiCloningProcess;
class NiColorA;
class NiFloatData;
class NiFloatKey;
class NiInterpolator;
class NiMatrix3;
class NiObject;
class NiObjectNET;
class NiPathInterpolator;
class NiPosData;
class NiPosKey;
class NiQuatTransform;
class NiRTTI;
class NiStream;

class NiPathInterpolator : public NiKeyBasedInterpolator {
public:
    enum Channel {
        PATH,
        PERCENTAGE,
    };
    enum BankDir {
        NEGATIVE = -1,
        POSITIVE = 1,
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPathInterpolator * pkDest, NiCloningProcess & kCloning);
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
    NiPathInterpolator(NiPosData * pkPathData, NiFloatData * pkPctData);
    virtual ~NiPathInterpolator();
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    virtual bool IsTransformValueSupported() const;
    void SetPathData(NiPosData * pPathData);
    NiPosData * GetPathData();
    void SetPctData(NiFloatData * pPctData);
    NiFloatData * GetPctData();
    NiPosKey * GetPathKeys(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplacePathKeys(NiPosKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    NiFloatKey * GetPctKeys(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplacePctKeys(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetAllowFlip(bool bAllowFlip);
    bool GetAllowFlip() const;
    void SetBank(bool bBank);
    bool GetBank() const;
    void SetBankDir(NiPathInterpolator::BankDir eDir);
    NiPathInterpolator::BankDir GetBankDir() const;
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
    virtual unsigned short GetKeyChannelCount() const;
    virtual unsigned int GetKeyCount(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short usChannel) const;
    virtual NiAnimationKey * GetKeyArray(unsigned short usChannel) const;
    virtual unsigned char GetKeyStride(unsigned short usChannel) const;
    virtual bool GetChannelPosed(unsigned short usChannel) const;
    void SetCurveTypeOpen(bool bOpen);
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual NiInterpolator * GetSequenceInterpolator(float aStartTime, float aEndTime);
    virtual void ProcessClone(NiCloningProcess & kCloning);
private:
    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);
    void CalcRefFrame(unsigned int ui1, unsigned int ui2, float fNormTime, NiMatrix3 & kRefFrame);
    void GetPercentLoc(float fPercent, unsigned int & uiI1, unsigned int & uiI2, float & fNormTime);
    void GetLoc(float fTime, unsigned int & uiI1, unsigned int & uiI2, float & fNormTime);
    void SetConstantVelocityData();
    float PathSpeed(int iI0, int iI1, float fTime) const;
    float PathLength(int iI0, int iI1, float fTime) const;
    void SetCVDataNeedsUpdate(bool bUpdate);
    bool GetCVDataNeedsUpdate() const;
    virtual void GetActiveTimeRangeImpl(float & arBegin, float & arEnd) const;
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiPathInterpolator> m_uFlags;  // 0x18
private:
    unsigned int m_uiLastPathIdx;  // 0x1c
    unsigned int m_uiLastPctIdx;  // 0x20
    NiPointer<NiPosData> m_spPathData;  // 0x28
    NiPointer<NiFloatData> m_spPctData;  // 0x30
    float * m_pfPartialLength;  // 0x38
    float m_fTotalLength;  // 0x40
    float m_fMaxBankAngle;  // 0x44
    float m_fSmoothing;  // 0x48
    short m_sFollowAxis;  // 0x4c
    float m_fMaxCurvature;  // 0x50
    NiPathInterpolator::BankDir m_eBankDir;  // 0x54
    NiQuaternion m_kRotation;  // 0x58
    NiPoint3 m_kPosition;  // 0x68
    float m_fLastTime;  // 0x74
};
