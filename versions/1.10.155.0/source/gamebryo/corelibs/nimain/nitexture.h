#pragma once
#include "bscore/bsassert.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "bscore/bscriticalsection.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nitexturedefs.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Gamebryo\\CoreLibs\\NiMain/NiTexture.h"

class BSCriticalSection;
class BSResourceNiBinaryStream;
class ITextureDB;
class NiRTTI;
class NiTexture;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSGraphics { class Texture; }
namespace BSResource { class Stream; }
namespace BSTextureArray { class Texture; }

enum TEXTURE_UPGRADE_FLAGS {
    TEXTURE_WANT_SAME,
    TEXTURE_WANT_LOW,
    TEXTURE_WANT_NORMAL,
    TEXTURE_WANT_HD = 4,
    TEXTURE_WANT_MASK = 7,
    TEXTURE_BUSY = 16,
    TEXTURE_FRAME_TOGGLE = 32,
    TEXTURE_CAN_DEGRADE = 64,
    TEXTURE_FORCE_UPGRADE = 128,
    TEXTURE_HD_AVAIL = 256,
    TEXTURE_HD_INUSE = 512,
    TEXTURE_CREATING = 0x400,
    TEXTURE_CAN_DEGRADE_SAVE = 0x800,
};

class ITextureDB {
public:
    virtual ~ITextureDB() {}
    virtual void SetTexture(NiTexture *) = 0;
    virtual bool GetTexture(const char *, NiPointer<NiTexture> &) = 0;
    virtual void Demand(const char *, NiPointer<NiTexture> &, bool, bool, NITEXTURE_READ_LEVEL, bool, bool, bool) = 0;
    static void Install(ITextureDB *apHandler) {
        BSASSERT(67, !pHandler, "Not allowed to install two handlers.");
        pHandler = apHandler;
    }
    static void Uninstall(ITextureDB *apHandler) {
        BSASSERT(70, apHandler == pHandler, "Not allowed to uninstall what you don't know about.");
        pHandler = 0;
    }
    static ITextureDB &QInstance() { return *pHandler; }
    static ITextureDB *QInstancePtr() { return pHandler; }
private:
    static ITextureDB *pHandler;
};

class NiTexture : public NiObject {
public:
    virtual BSTextureArray::Texture *IsBSTextureArray();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    NiTexture();
    virtual ~NiTexture();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static NiTexture *Create(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &apStream, const char *apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);
    static NiTexture *Create(BSResourceNiBinaryStream *apStream, const char *apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);
    static NiTexture *Create(const BSFixedString &, bool, bool);
    static NiTexture *CreateStreaming(const void *apUserDataIn, void *apUserDataOut, const char *apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);
    static NiTexture *CreateEmpty(const BSFixedString &, bool, bool);
    unsigned int GetMemorySize() const;
    unsigned int GetTotalSize() const;
    const char *GetFormatString() const;
    void GetDimensions(unsigned int &arWidth, unsigned int &arHeight, unsigned int &arMipCount, unsigned int &arArrayCount) const;
    void GetDimensions(unsigned int &arWidth, unsigned int &arHeight, unsigned int &arMipCount) const;
    void GetDimensions(unsigned int &arWidth, unsigned int &arHeight) const;
    unsigned short GetMinLOD() const;
    unsigned int QRawFlags() const;
    bool GetFlag(unsigned int aiFlag) const { return (uiFlags & aiFlag) != 0; }
    static void SetLoadLevel(unsigned int aiLoadLevel);
    static unsigned int QLoadLevel();
    static void SetAllowDegrade(bool aAllowDegrade);
    void SetFlag(unsigned int aiFlag, bool abValue) {
        if (abValue) {
            uiFlags |= aiFlag;
        } else {
            uiFlags &= ~aiFlag;
        }
    }

    unsigned int QWantState() { return uiFlags & 7; }
    void SetWantState(unsigned int auiState) {
        uiFlags &= ~0x7;
        uiFlags |= auiState &7;
    }
    const BSFixedString &GetName() const { return m_kName; }
    void SetName(const BSFixedString &arName) { m_kName = arName; }
    NiTexture *GetListNext();
    NiTexture *GetListPrev();
    static NiTexture *GetListHead();
    static NiTexture *GetListTail();
    static void LockTextureList();
    static void UnlockTextureList();
    BSGraphics::Texture *QRendererTexture() const { return pRendererTexture; }
    BSGraphics::Texture **QRendererTexturePtr() { return &pRendererTexture; }
    void SetRendererTexture(BSGraphics::Texture *apRendererTexture) { pRendererTexture = apRendererTexture; }
    unsigned int QDesiredDegradeLevel() const { return DesiredDegradeLevel; }
    void SetDesiredDegradeLevel(unsigned int auiDesiredDegradeLevel) {
        BSASSERT(140, auiDesiredDegradeLevel < 256, "Bad degrade level");
        DesiredDegradeLevel = auiDesiredDegradeLevel;
    }
    void SaveDesiredDegradeLevel() { SavedDegradeLevel = DesiredDegradeLevel; }
    unsigned int QSavedDegradeLevel() const { return SavedDegradeLevel; }
    bool QIsDDX() const { return m_bIsDDX; }
    bool QIsSRGB() const { return m_bIsSRGB; }
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &QStream() { return spStream; }
protected:
    void AddTextureToList();
    void RemoveTextureFromList();
public:
    static const NiRTTI ms_RTTI;
protected:
    static NiTexture *ms_pkHead;
    static NiTexture *ms_pkTail;
    static BSCriticalSection ms_kTextureListCriticalSection;
    static bool ms_bMipmapByDefault;
#ifdef BETAVERSION
    static unsigned int uiTotalTextureCount;
#endif
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture *m_pkPrev;
    NiTexture *m_pkNext;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSGraphics::Texture *pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX : 1;
    bool m_bIsSRGB : 1;
#ifdef BETAVERSION
public:
    static unsigned int QTextureCount();
#endif
};

#include "gamebryo/corelibs/nimain/nitexture.inl"
