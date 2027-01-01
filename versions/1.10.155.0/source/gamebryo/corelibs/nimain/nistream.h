#pragma once
#include "bscore/bstsmallarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/nitpointermap.h"

class BSCriticalSection;
class BSFixedString;
class BSTransform;
class NiAVObject;
class NiBinaryStream;
class NiObject;
class NiObjectGroup;
class NiSearchPath;
class NiStream;
class NiTexture;
struct BSMatrix;
template <class T> class NiPointer;
template <class T> class NiTPrimitiveArray;
template <class T> class NiTStringPointerMap;

struct BSStreamHeader {
    BSStreamHeader();
    static const unsigned int uiMaxHeaderStrLenC;
    static const int uiMinVersion;
    static const unsigned int uiCurrVersion;
    unsigned int uiVersion;  // 0x0
    char pAuthor[64];  // 0x4
    char pProcessScript[64];  // 0x44
    char pExportScript[64];  // 0x84
    char pMaxFilePath[260];  // 0xc4
};

class NiStream {
public:
    enum STREAM_FLAGS {
        LOAD_TEXTURES = 1,
    };
    typedef NiObject * (*CreateFunction)();
    typedef void (*PostProcessFunction)(NiStream &, NiObject *);
    typedef BSTSmallArray<NiObjectGroup *, 4> NiObjectGroupArray;
    typedef NiTPrimitiveArray<void (*)(NiStream &, NiObject *)> PostProcessFunctionArray;
    virtual ~NiStream();
    virtual bool Load(const char * pcFileName);
    virtual bool Load(char * apcBuffer, unsigned __int64 auiBufferSize);
    virtual bool Load(NiBinaryStream * pcFileName);
    virtual bool Save(const char * pcFileName);
    virtual bool Save(char *& apcBuffer, unsigned __int64 & auiBufferSize);
    virtual bool Save(NiBinaryStream * pcFileName);
    virtual bool RegisterFixedString(const BSFixedString & kString);
    virtual bool RegisterSaveObject(NiObject * pkObject);
    virtual void ChangeObject(NiObject * pkNewObject);
    virtual unsigned int GetLinkIDFromObject(const NiObject * pkObject) const;
    virtual void SaveLinkID(const NiObject * pkObject);
protected:
    virtual bool LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();
    virtual bool SaveStream();
    virtual void RegisterObjects();
    virtual void LoadTopLevelObjects();
    virtual void SaveTopLevelObjects();
    virtual bool LoadObject();
    virtual unsigned __int64 PreSaveObjectSizeTable();
    virtual bool SaveObjectSizeTable(unsigned __int64 auiStartOffset);
    virtual bool LoadObjectSizeTable();
public:
    NiStream();
    void InsertObject(NiObject * pkObject);
    void RemoveObject(NiObject * pkObject);
    void RemoveAllObjects();
    unsigned int GetObjectCount() const;
    NiObject * GetObjectAt(unsigned int i) const;
    bool GetSaveAsLittleEndian();
    void SetSaveAsLittleEndian(bool bLittle);
    bool GetSourceIsLittleEndian();
    bool IsFlagSet(unsigned int aFlags) const;
    void SetFlag(unsigned int aFlags, bool abTF);
    bool ShouldLoadTextures() const;
    static unsigned int GetVersionFromString(const char * pcVersionString);
    static unsigned int GetVersion(unsigned int uiMajor, unsigned int uiMinor, unsigned int uiPatch, unsigned int uiInternal);
    unsigned int GetFileVersion() const;
    unsigned int GetFileUserDefinedVersion() const;
    void SetLastError(unsigned int error);
    unsigned int GetLastError() const;
    const char * GetLastErrorMessage() const;
    void ResetLastErrorInfo();
    void LoadCString(char *& pcString);
    void SaveCString(const char * pcString);
    void LoadFixedString(BSFixedString & kString);
    void SaveFixedString(const BSFixedString & kString);
    void LoadCStringAsFixedString(BSFixedString & kString);
    void LoadBSMatrixBinary(BSMatrix &);
    void SaveBSMatrixBinary(const BSMatrix &);
    void LoadBSTransformBinary(BSTransform &);
    void SaveBSTransformBinary(const BSTransform &);
    void ReadLinkID();
    unsigned int ReadMultipleLinkIDs();
    NiObject * ResolveLinkID();
    NiObject * GetObjectFromLinkID();
    unsigned int GetNumberOfLinkIDs();
    void SetNumberOfLinkIDs(unsigned int uiLinks);
    NiObjectGroup * GetGroupFromID(unsigned int uiID) const;
    unsigned int GetIDFromGroup(NiObjectGroup * pkGroup) const;
    NiBinaryStream & Istr();
    NiBinaryStream & Ostr();
    void SetTexture(NiTexture * pkTexture);
    void GetTexture(const char * pcURL, NiPointer<NiTexture> & arTexture) const;
    NiSearchPath * GetSearchPath() const;
    void SetSearchPath(NiSearchPath *);
    const char * GetLastLoadedRTTI() const;
    unsigned short GetLastNiAVObjectFlags() const;
    void SetLastNiAVObjectFlags(unsigned short);
    unsigned short GetLastNiTimeControllerFlags() const;
    void SetLastNiTimeControllerFlags(unsigned short);
    unsigned short GetLastNiPropertyFlags() const;
    void SetLastNiPropertyFlags(unsigned short);
    static int RegisterLoader(const char * pcName, NiObject * (*pfnFunc)());
    static void UnregisterLoader(const char * pcClassName);
    static void RegisterPostProcessFunction(void (*pfnFunc)(NiStream &, NiObject *));
    static void UnregisterPostProcessFunction(void (*pfnFunc)(NiStream &, NiObject *));
    static void _SDMInit();
    static void _SDMShutdown();
    static NiObject * CreateObjectByRTTI(const char * pcRTTI);
    const char * GetFileName();
    void SetFilePath(const char * pcFilePath);
    static void ResetSearchPath();
    bool GetNextSearchPath(char *, unsigned int);
protected:
    void FreeLoadData();
    void DoThreadPause();
    void SetSelectiveUpdateFlagsForOldVersions();
    void SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject * pkAVObject);
    void LoadRTTIString(char * pcString);
    bool LoadRTTI();
    void SaveRTTI();
    void RTTIError(const char * pcRTTI);
    unsigned int GetStringID(const BSFixedString & kString);
    void SaveFixedStringTable();
    bool LoadFixedStringTable();
    void LoadObjectGroups();
    void SaveObjectGroups();
    void UpdateObjectGroups();
public:
    static const unsigned int NULL_LINKID;
protected:
    static const unsigned int ms_uiNifMinVersion;
    static const unsigned int ms_uiNifMaxVersion;
    static const unsigned int ms_uiNifMinUserDefinedVersion;
    static const unsigned int ms_uiNifMaxUserDefinedVersion;
    static NiTStringPointerMap<NiObject * (*)()> * ms_pkLoaders;
    static NiTPrimitiveArray<void (*)(NiStream &, NiObject *)> * ms_pkPostProcessFunctions;
    static BSCriticalSection ms_kCleanupCriticalSection;
    static bool bUseDefaultPath;
public:
    BSStreamHeader m_BSStreamHeader;  // 0x8
protected:
    BSTSmallArray<NiObjectGroup *, 4> m_kGroups;  // 0x1d0
    unsigned int m_uiNifFileVersion;  // 0x200
    unsigned int m_uiNifFileUserDefinedVersion;  // 0x204
    char m_acFileName[260];  // 0x208
    bool m_bSaveLittleEndian;  // 0x30c
    bool m_bSourceIsLittleEndian;  // 0x30d
    NiSearchPath * m_pkSearchPath;  // 0x310
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;  // 0x318
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;  // 0x338
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;  // 0x358
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;  // 0x378
    NiBinaryStream * m_pkIstr;  // 0x398
    NiBinaryStream * m_pkOstr;  // 0x3a0
    unsigned int m_uiLinkIndex;  // 0x3a8
    unsigned int m_uiLinkBlockIndex;  // 0x3ac
    NiTPointerMap<const NiObject *, unsigned int> m_kRegisterMap;  // 0x3b0
    unsigned short m_usNiAVObjectFlags;  // 0x3d0
    unsigned short m_usNiTimeControllerFlags;  // 0x3d2
    unsigned short m_usNiPropertyFlags;  // 0x3d4
    unsigned short StreamFlags;  // 0x3d6
    unsigned int m_uiLoad;  // 0x3d8
    unsigned int m_uiLink;  // 0x3dc
    unsigned int m_uiPostLink;  // 0x3e0
    char m_acLastLoadedRTTI[260];  // 0x3e4
    unsigned int m_uiLastError;  // 0x4e8
    char m_acLastErrorMessage[260];  // 0x4ec
    char m_acFilePath[260];  // 0x5f0
};
