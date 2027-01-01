#pragma once
#include "gamebryo/corelibs/nimain/niintegerextradata.h"

class BSFixedString;
class BSXFlags;
class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;

class BSXFlags : public NiIntegerExtraData {
public:
    enum FLAGS {
        ANIMATED = 1,
        HAVOK,
        RAGDOLL = 4,
        COMPLEX = 8,
        ADDON = 16,
        EDITORMARKER = 32,
        DYNAMIC = 64,
        ARTICULATED = 128,
        NEEDS_TRANS_UPDATE = 256,
        EXTERNAL_EMIT = 512,
        MAGIC_SHADER_PARTICLES = 0x400,
        LIGHTS = 0x800,
        BREAKABLE = 0x1000,
        SEARCHED_BREAKABLE = 0x2000,
        CONVEYOR = 0x4000,
        SEARCHED_CONVEYOR = 0x8000,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSXFlags *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSXFlags(const int aValue);
    BSXFlags();
    virtual ~BSXFlags();
    static unsigned int GetFlags(NiObjectNET *apObject, unsigned int aiFlags) {
        BSXFlags *pFind = Find(apObject);
        if (pFind)
            return pFind->m_iValue & aiFlags;
        return 0;
    }
    unsigned int GetFlags(unsigned int aFlags) const { return m_iValue & aFlags; }
    void SetFlags(unsigned int aiFlags, bool abTF) {
        if (abTF)
            m_iValue |= aiFlags;
        else
            m_iValue &= ~aiFlags;
    }
    void ClearFlags(unsigned int aiFlags) { m_iValue &= ~aiFlags; }
    bool QFlags(unsigned int aFlags) const { return (m_iValue & aFlags) != 0; }
    bool QAnimated() const { return (m_iValue & ANIMATED) != 0; }
    bool QNeedsTransformUpdates() const { return ((static_cast<unsigned int>(m_iValue) >> 8) & 1) != 0; }
    bool QMagicShaderParticles() const { return ((static_cast<unsigned int>(m_iValue) >> 10) & 1) != 0; }
    bool QHavok() const { return ((static_cast<unsigned int>(m_iValue) >> 1) & 1) != 0; }
    bool QRagDoll() const { return ((static_cast<unsigned int>(m_iValue) >> 2) & 1) != 0; }
    bool QComplex() const { return ((static_cast<unsigned int>(m_iValue) >> 3) & 1) != 0; }
    bool QAddon() const { return ((static_cast<unsigned int>(m_iValue) >> 4) & 1) != 0; }
    bool QEditorMarker() const { return ((static_cast<unsigned int>(m_iValue) >> 5) & 1) != 0; }
    bool QDynamic() const { return ((static_cast<unsigned int>(m_iValue) >> 6) & 1) != 0; }
    bool QArticulated() const { return ((static_cast<unsigned int>(m_iValue) >> 7) & 1) != 0; }
    bool QExternalEmit() const;
    bool QLights() const { return ((static_cast<unsigned int>(m_iValue) >> 11) & 1) != 0; }
    bool QBreakable() const;
    bool QSearchedBreakable() const { return ((static_cast<unsigned int>(m_iValue) >> 13) & 1) != 0; }
    bool QConveyor() const { return ((static_cast<unsigned int>(m_iValue) >> 14) & 1) != 0; }
    bool QSearchedConveyor() const { return ((static_cast<unsigned int>(m_iValue) >> 15) & 1) != 0; }
    static const BSFixedString &Tag() { return TagS; }
    static BSXFlags *Find(NiObjectNET *apObject);
    virtual bool KeepForExport() const { return true; }
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
};
