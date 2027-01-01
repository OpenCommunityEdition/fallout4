#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niproperty.h"

class NiAlphaProperty;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiAlphaProperty *pkDest, NiCloningProcess &kCloning);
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
    NiAlphaProperty();
    void SetAlphaBlending(bool bAlpha);
    bool GetAlphaBlending() const;
    void SetSrcBlendMode(AlphaFunction eSrcBlend);
    AlphaFunction GetSrcBlendMode() const;
    void SetDestBlendMode(AlphaFunction eDestBlend);
    AlphaFunction GetDestBlendMode() const;
    void SetAlphaTesting(bool bAlpha);
    unsigned int GetAlphaTestBatchRendererFlag() const;
    bool GetAlphaTesting() const;
    void SetTestMode(TestFunction eTestFunc);
    TestFunction GetTestMode() const;
    void SetTestRef(unsigned char ucRef) { m_ucAlphaTestRef = ucRef; }
    unsigned char GetTestRef() const { return m_ucAlphaTestRef; }
    void SetNoSorter(bool bNoSort);
    bool GetNoSorter() const;
    void SetUnique() { SetBit(true, UNIQUE_MASK); }
    void SetEnableEditorAlphaRef(bool abEditorAlphaRef);
    bool GetEnableEditorAlphaRef() const;
    bool IsEqualFast(const NiAlphaProperty &) const;
    virtual int Type() const { return 0; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static int GetType();
    static NiAlphaProperty *GetDefault() { return ms_spDefault; }
    static void _SDMInit();
    static void _SDMShutdown();
    static AlphaFunction GetNiAlphaFunctionFromD3D(unsigned int);
    static const NiRTTI ms_RTTI;
    static bool abCloneUnique;
protected:
    static NiPointer<NiAlphaProperty> ms_spDefault;
    NiTFlags<unsigned short, NiProperty> m_uFlags;
    unsigned char m_ucAlphaTestRef;

protected:
    enum {
        ALPHA_BLENDING_MASK = 0x1,
        SRC_BLEND_MODE_MASK = 0x1e,
        SRC_BLEND_MODE_POS = 1,
        DEST_BLEND_MODE_MASK = 0x1e0,
        DEST_BLEND_MODE_POS = 5,
        ALPHA_TESTING_MASK = 0x200,
        TEST_MODE_MASK = 0x1c00,
        TEST_MODE_POS = 10,
        NO_SORTER_MASK = 0x2000,
        UNIQUE_MASK = 0x4000,
        EDITOR_ALPHA_REF_MASK = 0x8000,
    };
#ifdef BETAVERSION
public:
    static char *GetViewerString(const char *pcPrefix, NiAlphaProperty::TestFunction eFunc);
    static char *GetViewerString(const char *pcPrefix, NiAlphaProperty::AlphaFunction eFunc);
#endif
};

#include "gamebryo/corelibs/nimain/nialphaproperty.inl"
