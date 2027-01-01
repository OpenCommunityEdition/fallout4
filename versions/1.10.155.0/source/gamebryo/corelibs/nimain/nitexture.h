#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nitexturedefs.h"

class BSCriticalSection;
class BSResourceNiBinaryStream;
class ITextureDB;
class NiRTTI;
class NiTexture;
template <class T> class NiPointer;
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
    virtual ~ITextureDB();
    virtual void SetTexture(NiTexture *) = 0;
    virtual bool GetTexture(const char *, NiPointer<NiTexture> &) = 0;
    virtual void Demand(const char *, NiPointer<NiTexture> &, bool, bool, NITEXTURE_READ_LEVEL, bool, bool, bool) = 0;
    static void Install(ITextureDB * apHandler);
    static void Uninstall(ITextureDB * apHandler);
    static ITextureDB & QInstance();
    static ITextureDB * QInstancePtr();
private:
    static ITextureDB * pHandler;
};

class NiTexture : public NiObject {
public:
    virtual BSTextureArray::Texture * IsBSTextureArray();
    virtual const NiRTTI * GetRTTI() const;
    NiTexture();
    virtual ~NiTexture();
    static NiTexture * Create(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & apStream, const char * apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);
    static NiTexture * Create(BSResourceNiBinaryStream * apStream, const char * apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);
    static NiTexture * Create(const BSFixedString &, bool, bool);
    static NiTexture * CreateStreaming(const void * apUserDataIn, void * apUserDataOut, const char * apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);
    static NiTexture * CreateEmpty(const BSFixedString &, bool, bool);
    unsigned int GetMemorySize() const;
    unsigned int GetTotalSize() const;
    const char * GetFormatString() const;
    void GetDimensions(unsigned int & arWidth, unsigned int & arHeight, unsigned int & arMipCount, unsigned int & arArrayCount) const;
    void GetDimensions(unsigned int & arWidth, unsigned int & arHeight, unsigned int & arMipCount) const;
    void GetDimensions(unsigned int & arWidth, unsigned int & arHeight) const;
    unsigned short GetMinLOD() const;
    unsigned int QRawFlags() const;
    bool GetFlag(unsigned int aiFlag) const;
    static void SetLoadLevel(unsigned int aiLoadLevel);
    static unsigned int QLoadLevel();
    static void SetAllowDegrade(bool aAllowDegrade);
    void SetFlag(unsigned int aiFlag, bool abValue);
    unsigned int QWantState();
    void SetWantState(unsigned int auiState);
    const BSFixedString & GetName() const;
    void SetName(const BSFixedString & arName);
    NiTexture * GetListNext();
    NiTexture * GetListPrev();
    static NiTexture * GetListHead();
    static NiTexture * GetListTail();
    static void LockTextureList();
    static void UnlockTextureList();
    BSGraphics::Texture * QRendererTexture() const;
    BSGraphics::Texture ** QRendererTexturePtr();
    void SetRendererTexture(BSGraphics::Texture * apRendererTexture);
    unsigned int QDesiredDegradeLevel() const;
    void SetDesiredDegradeLevel(unsigned int auiDesiredDegradeLevel);
    void SaveDesiredDegradeLevel();
    unsigned int QSavedDegradeLevel() const;
    bool QIsDDX() const;
    bool QIsSRGB() const;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & QStream();
protected:
    void AddTextureToList();
    void RemoveTextureFromList();
public:
    static const NiRTTI ms_RTTI;
protected:
    static NiTexture * ms_pkHead;
    static NiTexture * ms_pkTail;
    static BSCriticalSection ms_kTextureListCriticalSection;
    static bool ms_bMipmapByDefault;
    BSFixedString m_kName;  // 0x10
    unsigned int uiFlags;  // 0x18
    NiTexture * m_pkPrev;  // 0x20
    NiTexture * m_pkNext;  // 0x28
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // 0x30
    BSGraphics::Texture * pRendererTexture;  // 0x38
    unsigned char DesiredDegradeLevel;  // 0x40
    unsigned char SavedDegradeLevel;  // 0x41
    bool m_bIsDDX : 1;  // 0x42
    bool m_bIsSRGB : 1;  // 0x42
};
