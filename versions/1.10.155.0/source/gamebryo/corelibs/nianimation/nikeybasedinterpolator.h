#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"

class NiCloningProcess;
class NiKeyBasedInterpolator;
class NiObject;
class NiRTTI;
class NiStream;

class NiKeyBasedInterpolator : public NiInterpolator {
public:
    virtual unsigned short GetKeyChannelCount() const = 0;
    virtual unsigned int GetKeyCount(unsigned short) const = 0;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short) const = 0;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short) const = 0;
    virtual NiAnimationKey *GetKeyArray(unsigned short) const = 0;
    virtual unsigned char GetKeyStride(unsigned short) const = 0;
    virtual bool GetChannelPosed(unsigned short) const = 0;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiKeyBasedInterpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkOther);
    virtual ~NiKeyBasedInterpolator();
    unsigned int GetAllocatedSize(unsigned short usChannel) const;
    NiAnimationKey *GetKeyAt(unsigned int uiWhichKey, unsigned short usChannel) const;
    void FillDerivedValues(unsigned short usChannel);
    NiAnimationKey *GetAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize, unsigned short usChannel) const;
protected:
    NiKeyBasedInterpolator();
    void GetChannelTimeRange(unsigned short aChannel, float &arBegin, float &arEnd) const;
private:
    virtual void GetActiveTimeRangeImpl(float &arBegin, float &arEnd) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
private:
#endif
public:
    static const NiRTTI ms_RTTI;
};
