#pragma once
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niproperty.h"

class NiAlphaProperty;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
template <class T> class NiPointer;

class NiAlphaProperty : public NiProperty {
public:
    enum AlphaFunction {
        ALPHA_ONE,
        ALPHA_ZERO,
        ALPHA_SRCCOLOR,
        ALPHA_INVSRCCOLOR,
        ALPHA_DESTCOLOR,
        ALPHA_INVDESTCOLOR,
        ALPHA_SRCALPHA,
        ALPHA_INVSRCALPHA,
        ALPHA_DESTALPHA,
        ALPHA_INVDESTALPHA,
        ALPHA_SRCALPHASAT,
        ALPHA_MAX_MODES,
    };
    enum TestFunction {
        TEST_ALWAYS,
        TEST_LESS,
        TEST_EQUAL,
        TEST_LESSEQUAL,
        TEST_GREATER,
        TEST_NOTEQUAL,
        TEST_GREATEREQUAL,
        TEST_NEVER,
        TEST_MAX_MODES,
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiAlphaProperty * pkDest, NiCloningProcess & kCloning);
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
    NiAlphaProperty();
    void SetAlphaBlending(bool bAlpha);
    bool GetAlphaBlending() const;
    void SetSrcBlendMode(NiAlphaProperty::AlphaFunction eSrcBlend);
    NiAlphaProperty::AlphaFunction GetSrcBlendMode() const;
    void SetDestBlendMode(NiAlphaProperty::AlphaFunction eDestBlend);
    NiAlphaProperty::AlphaFunction GetDestBlendMode() const;
    void SetAlphaTesting(bool bAlpha);
    unsigned int GetAlphaTestBatchRendererFlag() const;
    bool GetAlphaTesting() const;
    void SetTestMode(NiAlphaProperty::TestFunction eTestFunc);
    NiAlphaProperty::TestFunction GetTestMode() const;
    void SetTestRef(unsigned char ucRef);
    unsigned char GetTestRef() const;
    void SetNoSorter(bool bNoSort);
    bool GetNoSorter() const;
    void SetUnique();
    void SetEnableEditorAlphaRef(bool abEditorAlphaRef);
    bool GetEnableEditorAlphaRef() const;
    bool IsEqualFast(const NiAlphaProperty &) const;
    virtual int Type() const;
    static int GetType();
    static NiAlphaProperty * GetDefault();
    static void _SDMInit();
    static void _SDMShutdown();
    static NiAlphaProperty::AlphaFunction GetNiAlphaFunctionFromD3D(unsigned int);
    static const NiRTTI ms_RTTI;
    static bool abCloneUnique;
protected:
    static NiPointer<NiAlphaProperty> ms_spDefault;
    NiTFlags<unsigned short, NiProperty> m_uFlags;  // 0x28
    unsigned char m_ucAlphaTestRef;  // 0x2a
};
