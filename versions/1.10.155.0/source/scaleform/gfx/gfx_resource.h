#pragma once
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_threads.h"

namespace Scaleform { class MemoryHeap; class StatBag; class String; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedEntry; template <class T, int U, class V> class Array; template <class T, int U> struct AllocatorGH; }
namespace Scaleform { namespace GFx { class Resource; class ResourceId; class ResourceKey; class ResourceLib; class ResourceLibBase; class ResourceReport; class ResourceWeakLib; struct ExporterInfo; struct ResourceFileInfo; }}

namespace Scaleform {

namespace GFx {

class ResourceId {
public:
    enum IdTypeConstants {
        IdType_Bit_IndexMask = 0xffff,
        IdType_Bit_TypeMask = 0xfff0000,
        IdType_Bit_SWF = 0,
        IdType_Bit_Static = 0x10000,
        IdType_Bit_Export = 0x20000,
        IdType_Bit_GenMask = 0x30000,
        IdType_Bit_TypeShift = 18,
        InvalidId = 0x40000,
    };
    enum IdType {
        IdType_None,
        IdType_InternalConstant = 0x10000,
        IdType_GradientImage = 0x50000,
        IdType_DynFontImage = 0x90000,
        IdType_FontImage = 0x60000,
    };
    class HashOp {
    public:
        unsigned __int64 operator()(const Scaleform::GFx::ResourceId & id) { return id.Id ^ (UPInt(id.Id) >> 8); }
    };
    ResourceId(const Scaleform::GFx::ResourceId & other) : Id(other.Id) { }
    ResourceId(unsigned long id) : Id(id) { }
    ResourceId() : Id(0x40000) {}
    Scaleform::GFx::ResourceId operator=(const Scaleform::GFx::ResourceId & other) {
        Id = other.Id;
        return *this;
    }

    bool operator==(unsigned long value) const { return Id == value; }
    bool operator==(const Scaleform::GFx::ResourceId & other) const { return Id == other.Id; }
    bool operator!=(unsigned long value) const { return Id != value; }
    bool operator!=(const Scaleform::GFx::ResourceId & other) const { return Id != other.Id; }
    unsigned long GetIdValue() const { return Id; }
    unsigned int GetIdIndex() const { return Id & IdType_Bit_IndexMask; }
    Scaleform::GFx::ResourceId::IdType GetIdType() const { return Scaleform::GFx::ResourceId::IdType(Id & 0xFFF0000); }
    unsigned int GenerateIdString(char *, unsigned __int64, char) const;
    Scaleform::GFx::ResourceId GenerateNextId() {
        ResourceId id(*this);
        ++Id;
        return id;
    }

private:
    unsigned long Id;  // 0x0
};

class FileTypeConstants {
public:
    enum FileFormatType {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG = 10,
        File_PNG,
        File_GIF,
        File_TGA,
        File_DDS,
        File_HDR,
        File_BMP,
        File_DIB,
        File_PFM,
        File_TIFF,
        File_WAVE,
        File_PVR,
        File_ETC,
        File_SIF,
        File_GXT,
        File_GTX,
        File_GNF,
        File_KTX,
        File_NextAvail,
        File_DDSBC = 0xfffd,
        File_MultiFormat,
        File_Original,
    };
};

struct ResourceFileInfo : public Scaleform::RefCountBaseNTS<Scaleform::GFx::ResourceFileInfo, 2> {
    ResourceFileInfo(const Scaleform::GFx::ResourceFileInfo &);
    ResourceFileInfo();
    unsigned __int64 GetHashCode() const;
    Scaleform::GFx::FileTypeConstants::FileFormatType Format;  // 0x10
    const Scaleform::GFx::ExporterInfo * pExporterInfo;  // 0x18
    Scaleform::String FileName;  // 0x20
};

class ResourceKey {
public:
    enum KeyType {
        Key_None,
        Key_Unique,
        Key_File,
        Key_Gradient,
        Key_SubImage,
    };
    class KeyInterface {
    public:
        virtual ~KeyInterface() { }
        virtual void AddRef(void *) = 0;
        virtual void Release(void *) = 0;
        virtual Scaleform::GFx::ResourceKey::KeyType GetKeyType(void *) const = 0;
        virtual unsigned __int64 GetHashCode(void *) const = 0;
        virtual bool KeyEquals(void *, const Scaleform::GFx::ResourceKey &) = 0;
        virtual const char * GetFileURL(void *) const { return 0; }
    };
    class HashOp {
    public:
        unsigned __int64 operator()(const Scaleform::GFx::ResourceKey & key) {
            return key.pKeyInterface ? key.pKeyInterface->GetHashCode(key.hKeyData) : 0;
        }
    };
    typedef void * KeyHandle;
    ResourceKey(const Scaleform::GFx::ResourceKey &);
    ResourceKey(Scaleform::GFx::ResourceKey::KeyInterface *, void *);
    ResourceKey() : pKeyInterface(NULL), hKeyData(NULL) { }
    Scaleform::GFx::ResourceKey & operator=(const Scaleform::GFx::ResourceKey &);
    ~ResourceKey() {
        if (pKeyInterface)
            pKeyInterface->Release(hKeyData);
    }
    Scaleform::GFx::ResourceKey::KeyType GetKeyType() const { return pKeyInterface ? pKeyInterface->GetKeyType(hKeyData) : Key_None; }
    const char * GetFileURL() const { return pKeyInterface ? pKeyInterface->GetFileURL(hKeyData) : NULL; }
    bool operator==(const Scaleform::GFx::ResourceKey & other) const {
        if (pKeyInterface && other.pKeyInterface)
            return pKeyInterface->KeyEquals(hKeyData, other);
        return false;
    }

    Scaleform::GFx::ResourceKey::KeyInterface * GetKeyInterface() const { return pKeyInterface; }
    void * GetKeyData() const { return hKeyData; }
protected:
    Scaleform::GFx::ResourceKey::KeyInterface * pKeyInterface;  // 0x0
    void * hKeyData;  // 0x8
};

class ResourceLibBase : public Scaleform::RefCountBase<Scaleform::GFx::ResourceLibBase, 2> {
public:
    virtual void RemoveResourceOnRelease(Scaleform::GFx::Resource *) = 0;
    virtual void PinResource(Scaleform::GFx::Resource *) = 0;
    virtual void UnpinResource(Scaleform::GFx::Resource *) = 0;
};

class Resource : public Scaleform::NewOverrideBase<2> {
public:
    enum ResourceType {
        RT_CharacterDef_Bit = 128,
        RT_None = 0,
        RT_Image,
        RT_Font,
        RT_MovieDef,
        RT_SoundSample,
        RT_MovieDataDef = 128,
        RT_ButtonDef,
        RT_TextDef,
        RT_EditTextDef,
        RT_SpriteDef,
        RT_ShapeDef,
        RT_VideoDef,
        RT_TypeCode_Mask = 0xff00,
        RT_TypeCode_Shift = 8,
    };
    enum ResourceUse {
        Use_None,
        Use_Bitmap,
        Use_Gradient,
        Use_FontTexture,
        Use_SoundSample,
        Use_TypeCode_Mask = 255,
    };
    virtual ~Resource() {}
    virtual Scaleform::GFx::ResourceKey GetKey() { return Scaleform::GFx::ResourceKey(); }
    virtual unsigned int GetResourceTypeCode() const { return 0; }
    virtual Scaleform::GFx::ResourceReport * GetResourceReport() { return 0; }
    void AddRef();
    void Release();
    bool AddRef_NotZero();
    long GetRefCount() const;
    Resource() {
        RefCount.Value = 1;
        pLib = 0;
    }
    void PinResource() {
        if (pLib)
            pLib->PinResource(this);
    }
    void UnpinResource();
    void SetOwnerResourceLib(Scaleform::GFx::ResourceLibBase * plib) { pLib = plib; }
    Scaleform::GFx::Resource::ResourceType GetResourceType() const {
        return static_cast<ResourceType>((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }

    Scaleform::GFx::Resource::ResourceUse GetResourceUse() const {
        return static_cast<ResourceUse>(GetResourceTypeCode() & Use_TypeCode_Mask);
    }

    static unsigned int MakeTypeCode(Scaleform::GFx::Resource::ResourceType rtype, Scaleform::GFx::Resource::ResourceUse ruse) {
        return (rtype << RT_TypeCode_Shift) | ruse;
    }

private:
    Scaleform::AtomicInt<long> RefCount;  // 0x8
    Scaleform::GFx::ResourceLibBase * pLib;  // 0x10
};

class ResourceReport {
public:
    virtual ~ResourceReport() {}
    virtual Scaleform::String GetResourceName() const { return Scaleform::String(); }
    virtual Scaleform::MemoryHeap * GetResourceHeap() const { return 0; }
    virtual void GetStats(Scaleform::StatBag *, bool) {}
};

class ResourceLib : public Scaleform::RefCountBase<Scaleform::GFx::ResourceLib, 2> {
public:
    struct ResourcePtrHashFunc {
        typedef Scaleform::GFx::Resource * C;
        unsigned __int64 operator()(Scaleform::GFx::Resource * const & presource) const {
            return (reinterpret_cast<UPInt>(presource) >> 6) ^ reinterpret_cast<UPInt>(presource);
        }

        static unsigned __int64 GetCachedHash(Scaleform::GFx::Resource * const &);
        static void SetCachedHash(Scaleform::GFx::Resource *&, unsigned __int64);
        static Scaleform::GFx::Resource * const & GetValue(Scaleform::GFx::Resource * const &);
        static Scaleform::GFx::Resource *& GetValue(Scaleform::GFx::Resource *&);
    };
    enum ResolveState {
        RS_Unbound,
        RS_Available,
        RS_WaitingResolve,
        RS_NeedsResolve,
        RS_Error,
    };
    class ResourceSlot : public Scaleform::RefCountBase<Scaleform::GFx::ResourceLib::ResourceSlot, 2> {
    public:
        enum ResolveState {
            Resolve_InProgress,
            Resolve_Success,
            Resolve_Fail,
        };
        ResourceSlot(Scaleform::GFx::ResourceWeakLib *, const Scaleform::GFx::ResourceKey &);
        virtual ~ResourceSlot();
        const Scaleform::GFx::ResourceKey & GetKey() const { return Key; }
        Scaleform::GFx::Resource * WaitForResolve();
        bool IsResolved() const;
        const char * GetError() const;
        void Resolve(Scaleform::GFx::Resource *);
        void CancelResolve(const char *);
    private:
        Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> pLib;  // 0x10
        volatile Scaleform::GFx::ResourceLib::ResourceSlot::ResolveState State;  // 0x18
        Scaleform::GFx::Resource * volatile pResource;  // 0x20
        Scaleform::GFx::ResourceKey Key;  // 0x28
        Scaleform::String ErrorMessage;  // 0x38
        Scaleform::Event ResolveComplete;  // 0x40
    };
    class BindHandle {
    public:
        BindHandle() : State(RS_Unbound), pResource(NULL) { }
        ~BindHandle() {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
                pSlot->Release();
        }

        void Clear();
        Scaleform::GFx::ResourceLib::ResolveState GetState() const { return State; }
        bool IsAvailable() const { return State == RS_Available; }
        bool NeedsResolve() const { return State == RS_NeedsResolve; }
        Scaleform::GFx::Resource * WaitForResolve();
        Scaleform::GFx::Resource * GetResource() const;
        const char * GetResolveError() const { return State >= RS_WaitingResolve ? pSlot->GetError() : ""; }
        void ResolveResource(Scaleform::GFx::Resource * presource) { pSlot->Resolve(presource); }
        void CancelResolve(const char * pstr) { pSlot->CancelResolve(pstr); }
        Scaleform::GFx::ResourceLib::ResolveState State;  // 0x0
        union {
            Scaleform::GFx::Resource * pResource;  // 0x8
            Scaleform::GFx::ResourceLib::ResourceSlot * pSlot;  // 0x8
        };
    };
    typedef Scaleform::HashSetUncached<Scaleform::GFx::Resource *, Scaleform::GFx::ResourceLib::ResourcePtrHashFunc, Scaleform::GFx::ResourceLib::ResourcePtrHashFunc, Scaleform::AllocatorGH<Scaleform::GFx::Resource *, 2> > PinHashSet;
    ResourceLib(bool);
    virtual ~ResourceLib();
    Scaleform::GFx::ResourceWeakLib * GetWeakLib() const { return pWeakLib; }
    Scaleform::GFx::Resource * GetResource(const Scaleform::GFx::ResourceKey &);
    Scaleform::GFx::ResourceLib::ResolveState BindResourceKey(Scaleform::GFx::ResourceLib::BindHandle *, const Scaleform::GFx::ResourceKey &);
    void GetResourceArray(Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::Resource>, 2, Scaleform::ArrayDefaultPolicy> *);
    void UnpinAll();
    Scaleform::MemoryHeap * GetImageHeap() const;
private:
    Scaleform::GFx::ResourceWeakLib * pWeakLib;  // 0x10
    Scaleform::HashSetUncached<Scaleform::GFx::Resource *, Scaleform::GFx::ResourceLib::ResourcePtrHashFunc, Scaleform::GFx::ResourceLib::ResourcePtrHashFunc, Scaleform::AllocatorGH<Scaleform::GFx::Resource *, 2> > PinSet;  // 0x18
    bool DebugFlag;  // 0x20
};

class ResourceWeakLib : public Scaleform::GFx::ResourceLibBase {
public:
    struct ResourceNode {
        enum NodeType {
            Node_Resource,
            Node_Resolver,
        };
        struct HashOp {
            unsigned __int64 operator()(const Scaleform::GFx::ResourceKey & key) const { return ResourceKey::HashOp()(key); }
            unsigned __int64 operator()(const Scaleform::GFx::ResourceWeakLib::ResourceNode & node) const {
                return operator()(node.Type == Node_Resource ? node.pResource->GetKey() : node.pResolver->GetKey());
            }
        };
        bool IsResource() const { return Type == Node_Resource; }
        bool operator==(const Scaleform::GFx::ResourceKey & other) const {
            return Type == Node_Resource ? pResource->GetKey() == other : pResolver->GetKey() == other;
        }

        bool operator!=(const Scaleform::GFx::ResourceKey & other) const { return !operator==(other); }
        Scaleform::GFx::ResourceWeakLib::ResourceNode::NodeType Type;  // 0x0
        union {
            Scaleform::GFx::ResourceLib::ResourceSlot * pResolver;  // 0x8
            Scaleform::GFx::Resource * pResource;  // 0x8
        };
    };
    ResourceWeakLib(Scaleform::GFx::ResourceLib *);
    virtual ~ResourceWeakLib();
    Scaleform::GFx::Resource * GetResource(const Scaleform::GFx::ResourceKey &);
    Scaleform::GFx::ResourceLib::ResolveState BindResourceKey(Scaleform::GFx::ResourceLib::BindHandle *, const Scaleform::GFx::ResourceKey &);
    bool IsPinned(Scaleform::GFx::Resource *);
    virtual void PinResource(Scaleform::GFx::Resource *);
    virtual void UnpinResource(Scaleform::GFx::Resource *);
    void UnpinAll();
    void GetResourceArray(Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::Resource>, 2, Scaleform::ArrayDefaultPolicy> *);
    Scaleform::MemoryHeap * GetImageHeap() const { return pImageHeap; }
    virtual void RemoveResourceOnRelease(Scaleform::GFx::Resource *);
    Scaleform::GFx::ResourceLib * GetResourceLib() const { return pStrongLib; }
private:
    Scaleform::GFx::ResourceLib * pStrongLib;  // 0x10
    Scaleform::Lock ResourceLock;  // 0x18
    Scaleform::HashSet<Scaleform::GFx::ResourceWeakLib::ResourceNode, Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp, Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp, Scaleform::AllocatorGH<Scaleform::GFx::ResourceWeakLib::ResourceNode, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::ResourceWeakLib::ResourceNode, Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp> > Resources;  // 0x40
    Scaleform::Ptr<Scaleform::MemoryHeap> pImageHeap;  // 0x48
};

inline void ResourceLib::UnpinAll() {
    pWeakLib->UnpinAll();
}

}  // namespace GFx

}  // namespace Scaleform
