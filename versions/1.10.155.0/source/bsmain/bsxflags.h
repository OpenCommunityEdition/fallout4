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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSXFlags * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSXFlags(const int aValue);
    BSXFlags();
    virtual ~BSXFlags();
    static unsigned int GetFlags(NiObjectNET * apObject, unsigned int aiFlags);
    unsigned int GetFlags(unsigned int aFlags) const;
    void SetFlags(unsigned int aiFlags, bool abTF);
    void ClearFlags(unsigned int aiFlags);
    bool QFlags(unsigned int aFlags) const;
    bool QAnimated() const;
    bool QNeedsTransformUpdates() const;
    bool QMagicShaderParticles() const;
    bool QHavok() const;
    bool QRagDoll() const;
    bool QComplex() const;
    bool QAddon() const;
    bool QEditorMarker() const;
    bool QDynamic() const;
    bool QArticulated() const;
    bool QExternalEmit() const;
    bool QLights() const;
    bool QBreakable() const;
    bool QSearchedBreakable() const;
    bool QConveyor() const;
    bool QSearchedConveyor() const;
    static const BSFixedString & Tag();
    static BSXFlags * Find(NiObjectNET * apObject);
    virtual bool KeepForExport() const;
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
};
