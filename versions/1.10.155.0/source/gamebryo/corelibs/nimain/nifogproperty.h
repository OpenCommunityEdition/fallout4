#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niproperty.h"

class NiCloningProcess;
class NiFogProperty;
class NiObject;
class NiRTTI;
class NiStream;
template <class T> class NiPointer;

class NiFogProperty : public NiProperty {
public:
    enum FogFunction {
        FOG_Z_LINEAR,
        FOG_RANGE_SQ,
        FOG_VERTEX_ALPHA,
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiFogProperty * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos);
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const;
    void SetBit(bool bVal, unsigned short uMask);
    bool GetBit(unsigned short uMask) const;
public:
    NiFogProperty();
    void SetFog(bool bFog);
    bool GetFog() const;
    void SetFogFunction(NiFogProperty::FogFunction eFunc);
    NiFogProperty::FogFunction GetFogFunction() const;
    void SetFogNearColor(const NiColor & kColor);
    void SetFogFarColor(const NiColor & kColor);
    const NiColor & GetFogNearColor() const;
    const NiColor & GetFogFarColor() const;
    void SetDepth(float);
    float GetDepth() const;
    bool IsEqualFast(const NiFogProperty &) const;
    virtual int Type() const;
    static int GetType();
    static NiFogProperty * GetDefault();
    static void _SDMInit();
    static void _SDMShutdown();
    static const NiRTTI ms_RTTI;
protected:
    static NiPointer<NiFogProperty> ms_spDefault;
    NiTFlags<unsigned short, NiFogProperty> m_uFlags;  // 0x28
    float m_fDepth;  // 0x2c
    NiColor m_kNearColor;  // 0x30
    NiColor m_kFarColor;  // 0x3c
};
