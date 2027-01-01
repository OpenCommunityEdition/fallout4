#pragma once
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

class BSFixedString;
class BSShaderTextureSet;
class BSTextureSet;
class NiObject;
class NiRTTI;
class NiStream;
template <class T> class NiPointer;
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

class BSTextureSet : public NiObject {
public:
    struct PrefetchArgs {
        BSShaderProperty::TextureTypeEnum eTextureType;  // 0x0
        bool bSRGB;  // 0x4
    };
    virtual const BSFixedString & GetTextureFilenameFS(BSShaderProperty::TextureTypeEnum) const = 0;
    virtual const char * GetTextureFilename(BSShaderProperty::TextureTypeEnum) const = 0;
    virtual void GetTexture(BSShaderProperty::TextureTypeEnum, NiPointer<NiTexture> &, bool) const = 0;
    virtual void GetTexture(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > & arPrefetchedHandle, BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture> & aspTexture, bool abSRGB) const;
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum, const char *) = 0;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    void AttemptPrefetch(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet::PrefetchArgs * apArgsA, unsigned int auiArgCount, unsigned int auiPriority) const;
    bool GetTextureFileID(BSShaderProperty::TextureTypeEnum aiType, BSResource::ID & arResult) const;
    static bool CompareTextureNames(const BSTextureSet * apLhs, const BSTextureSet * apRhs, BSShaderProperty::TextureTypeEnum aeType);
    static const NiRTTI ms_RTTI;
};

class BSShaderTextureSet : public BSTextureSet {
public:
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject *);
    static NiObject * CreateObject();
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual const BSFixedString & GetTextureFilenameFS(BSShaderProperty::TextureTypeEnum aiType) const;
    virtual const char * GetTextureFilename(BSShaderProperty::TextureTypeEnum aiType) const;
    virtual void GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture> & aspTexture, bool abSRGB) const;
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aiType, const char * apFilename);
    void CopyTextureFileNames(const BSShaderTextureSet & arRhs);
    static void SetAllowDegradeOverride(bool aAllowDegrade);
    static const NiRTTI ms_RTTI;
protected:
    BSFixedString pTextureNames[10];  // 0x10
};
