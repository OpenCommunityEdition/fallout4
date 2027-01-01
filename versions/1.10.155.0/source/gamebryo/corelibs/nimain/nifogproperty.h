#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niproperty.h"

class NiCloningProcess;
class NiFogProperty;
class NiObject;
class NiRTTI;
class NiStream;

class NiFogProperty : public NiProperty {
public:
    enum FogFunction {
        FOG_Z_LINEAR,
        FOG_RANGE_SQ,
        FOG_VERTEX_ALPHA,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiFogProperty *pkDest, NiCloningProcess &kCloning);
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
    NiFogProperty();
    void SetFog(bool bFog);
    bool GetFog() const;
    void SetFogFunction(FogFunction eFunc);
    FogFunction GetFogFunction() const;
    void SetFogNearColor(const NiColor &kColor) {
        m_kNearColor.r = kColor.r;
        m_kNearColor.g = kColor.g;
        m_kNearColor.b = kColor.b;
    }
    void SetFogFarColor(const NiColor &kColor) {
        m_kFarColor.r = kColor.r;
        m_kFarColor.g = kColor.g;
        m_kFarColor.b = kColor.b;
    }
    const NiColor &GetFogNearColor() const { return m_kNearColor; }
    const NiColor &GetFogFarColor() const { return m_kFarColor; }
    void SetDepth(float);
    float GetDepth() const;
    bool IsEqualFast(const NiFogProperty &) const;
    virtual int Type() const { return 4; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static int GetType();
    static NiFogProperty *GetDefault();
    static void _SDMInit();
    static void _SDMShutdown();
    static const NiRTTI ms_RTTI;
protected:
    static NiPointer<NiFogProperty> ms_spDefault;
    NiTFlags<unsigned short, NiFogProperty> m_uFlags;
    float m_fDepth;
    NiColor m_kNearColor;
    NiColor m_kFarColor;

protected:
    enum {
        FOG_MASK = 0x1,
        FOG_FUNCTION_MASK = 0x6,
        FOG_FUNCTION_POS = 1,
    };
#ifdef BETAVERSION
public:
    static char *GetViewerString(const char *pcPrefix, NiFogProperty::FogFunction eFunc);
#endif
};

#include "gamebryo/corelibs/nimain/nifogproperty.inl"
