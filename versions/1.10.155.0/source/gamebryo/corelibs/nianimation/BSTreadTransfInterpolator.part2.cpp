#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <new>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141c49a90
// BSTreadTransfInterpolator::LoadBinary   bstreadtransfinterpolator.cpp:55
namespace f4m_141c49aa0 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class BSFixedString;
class MemoryManager;
class NiKeyBasedInterpolator;
class NiObject;
class NiQuatTransform;
class NiStream;
extern void NiKeyBasedInterpolator_LoadBinary(NiKeyBasedInterpolator *self, class NiStream & kStream);
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void NiStream_LoadFixedString(NiStream *self, class BSFixedString & kString);
extern void NiQuatTransform_LoadBinary(NiQuatTransform *self, class NiStream & kStream);
extern class NiObject * NiStream_ResolveLinkID(NiStream *self);

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (!newRefCount) DeleteThis();
    }
};
class NiFloatData : public NiObject {};
class NiKeyBasedInterpolator {
    char interpolationState[24];
};
class NiQuatTransform {
    float translate[3], rotation[4], scale;
};
class BSFixedString { const char* entry; };
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
    struct LinkInfo {
        LinkInfo();
        ~LinkInfo();
        static void* operator new[](size_t size) {
            if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
        }
        NiQuatTransform first, second;
        BSFixedString name;
    };
    LinkInfo* Links;
    unsigned uiNumLinks;
    float fCurrLerp, fDiffLerp;
    unsigned uiLastLerpIdx;
    NiFloatData* spLerpData;
public:
    void LoadBinary(NiStream&);
};

// src: PC_PDB_2019 0x141c49aa0
void BSTreadTransfInterpolator::LoadBinary(NiStream& arStream)
{
    NiKeyBasedInterpolator_LoadBinary(this, arStream);
    arStream.Read(uiNumLinks);
    Links = new LinkInfo[uiNumLinks];
    for (unsigned i = 0; i < uiNumLinks; ++i) {
        NiStream_LoadFixedString(&arStream, Links[i].name);
        NiQuatTransform_LoadBinary(&Links[i].first, arStream);
        NiQuatTransform_LoadBinary(&Links[i].second, arStream);
    }
    NiFloatData* data = static_cast<NiFloatData*>(NiStream_ResolveLinkID(&arStream));
    NiFloatData* old = spLerpData;
    if (old != data) {
        if (data) _InterlockedIncrement(&data->refCount);
        spLerpData = data;
        if (old) old->DecRefCount();
    }
}
}   // namespace f4m_141c49aa0

// @f4 0x141c49d80
// BSTreadTransfInterpolator::CreateObject   bstreadtransfinterpolator.cpp:48
namespace f4m_141c49d90 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiKeyBasedInterpolator : public NiObject {
protected:
    // NiKeyBasedInterpolator::NiKeyBasedInterpolator  // src: PC_PDB_2019 0x141c2cc50
    NiKeyBasedInterpolator();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
public:
    BSTreadTransfInterpolator() : field018(0), field020(0), field028(0), field030(0), field034(0.0f) {}
    static NiObject* CreateObject();

    void* field018;  // src: reasoned (+0x18)
    void* field020;  // src: reasoned (+0x20)
    void* field028;  // src: reasoned (+0x28)
    uint32_t field030;  // src: reasoned (+0x30)
    float field034;  // src: reasoned (+0x34)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c49d90
NiObject* BSTreadTransfInterpolator::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(BSTreadTransfInterpolator), 0, false);
    if (memory) {
        return new (memory) BSTreadTransfInterpolator;
    }
    return 0;
}
}   // namespace f4m_141c49d90

// @f4 0x141c49e40
// BSTreadTransfInterpolator::CreateClone   bstreadtransfinterpolator.cpp:139
namespace f4m_141c49e50 {
extern __declspec(thread) uint32_t etMemContextS;

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
};

// Sets the thread's memory context for the lifetime of the scope.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class NiCloningProcess;
class NiFloatData;

class NiRefObject {
public:
    virtual void* DeleteThis(uint32_t flags);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* p);

    uint32_t m_uiRefCount; // +0x08
};

class NiObject : public NiRefObject {
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiInterpolator : public NiObject {
public:
    float m_fLastTime; // +0x10
};

class NiKeyBasedInterpolator : public NiInterpolator {
protected:
    NiKeyBasedInterpolator();
};

class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
public:
    struct LinkInfo;

    BSTreadTransfInterpolator()
        : Links(0), uiNumLinks(0), fCurrLerp(0.0f), fDiffLerp(0.0f), uiLastLerpIdx(0), spLerpData(0) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSTreadTransfInterpolator* pkDest, NiCloningProcess& kCloning);

    LinkInfo* Links;          // +0x18
    uint32_t uiNumLinks;      // +0x20
    float fCurrLerp;          // +0x24
    float fDiffLerp;          // +0x28
    uint32_t uiLastLerpIdx;   // +0x2C
    NiFloatData* spLerpData;  // +0x30
};

// Creates an empty interpolator of the same type and copies this one's members into it.
NiObject* BSTreadTransfInterpolator::CreateClone(NiCloningProcess& kCloning) // src: PC_PDB_2019 0x141c49e50
{
    MemoryContextScope context(0x74);
    BSTreadTransfInterpolator* pkClone = new BSTreadTransfInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace f4m_141c49e50

// @f4 0x141c49f20
// BSTreadTransfInterpolator::CopyMembers   bstreadtransfinterpolator.cpp:143
namespace f4m_141c49f30 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140042ee0: the engine's global array allocation over its memory manager.
inline void* operator new[](unsigned __int64 apSize)
{
    return MemoryManager::Instance().Allocate(apSize, 0, false);
}

// src: PC_PDB_2019 0x140021bd0: the engine's global array release over its memory manager.
inline void operator delete[](void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global scalar release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class NiCloningProcess;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, the member, the destructor, the assignment and its parameter; a private stand-in of the
// flag-only kit header)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class, members)
class NiQuaternion
{
public:
    static const NiQuaternion IDENTITY;
    static const NiQuaternion ZERO;
    static const float ms_fEpsilon;

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (class, members)
class NiQuatTransform
{
public:
    static const NiPoint3 INVALID_TRANSLATE;
    static const NiQuaternion INVALID_ROTATE;
    static const float INVALID_SCALE;

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes no
// member names are gaps named by their offset)
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTreadTransfInterpolator;
class BSTriShape;
class NiAVObjectPalette;
class NiBoolInterpolator;
class NiCloningProcess;
class NiColorA;
class NiControllerManager;
class NiFloatData;
class NiGeometry;
class NiInterpolator;
class NiKeyBasedInterpolator;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known
// src: PDB 1.10.155 (class, members, the nested enumerations and their enumerators)
class NiAnimationKey
{
public:
    enum KeyContent
    {
        FLOATKEY = 0,
        POSKEY = 1,
        ROTKEY = 2,
        COLORKEY = 3,
        TEXTKEY = 4,
        BOOLKEY = 5,
        NUMKEYCONTENTS = 6
    };
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    float m_fTime;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 59 (overload groups in descending slot order), parameter names, static members, the size, 0x18, gaps named by their offset)
class NiInterpolator : public NiObject
{
protected:
    NiInterpolator();

public:
    virtual ~NiInterpolator();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
    virtual bool IsBoolValueSupported() const;
    virtual bool IsFloatValueSupported() const;
    virtual bool IsQuaternionValueSupported() const;
    virtual bool IsPoint3ValueSupported() const;
    virtual bool IsColorAValueSupported() const;
    virtual bool IsTransformValueSupported() const;
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);
    virtual bool ResolveDependencies(NiAVObjectPalette* pkPalette);
    virtual bool SetUpDependencies();
    virtual bool AlwaysUpdate() const;
    virtual NiBoolInterpolator* IsNiBoolInterpolator();
    virtual void GetActiveTimeRangeImpl(float&, float&) const = 0;

    static const NiRTTI ms_RTTI;
    static const unsigned char INVALID_BOOL;
    static const float INVALID_FLOAT;
    static const NiQuaternion INVALID_QUATERNION;
    static const NiPoint3 INVALID_POINT3;
    static const NiColorA INVALID_COLORA;

    float m_fLastTime;
    unsigned char unknown014[0x4];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 60 to 66 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x18)
class NiKeyBasedInterpolator : public NiInterpolator
{
protected:
    NiKeyBasedInterpolator();

public:
    // NiKeyBasedInterpolator::CopyMembers (src: PDB 1.10.155): the shared map names this address LinkObject, so the
    // call goes through the placeholder name.
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator* pkDest, NiCloningProcess& kCloning);

    virtual ~NiKeyBasedInterpolator();
    virtual unsigned short GetKeyChannelCount() const = 0;
    virtual unsigned int GetKeyCount(unsigned short) const = 0;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short) const = 0;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short) const = 0;
    virtual NiAnimationKey* GetKeyArray(unsigned short) const = 0;
    virtual unsigned char GetKeyStride(unsigned short) const = 0;
    virtual bool GetChannelPosed(unsigned short) const = 0;
private:
    virtual void GetActiveTimeRangeImpl(float& arBegin, float& arEnd) const;

public:
    static const NiRTTI ms_RTTI;
};

class NiFloatKey;

// src: PDB 1.10.155 (base, members, the size, 0x28)
class NiFloatData : public NiObject
{
public:
    unsigned int m_uiNumKeys;
    uint8_t unknown014[0x4];
    NiFloatKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
    uint8_t unknown025[0x3];
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the assignments, Acquire and Release
// with their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldPtr = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldPtr);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 0x141c49f30 (function name); src: PDB 1.10.155 (class, the nested struct, members,
// parameter names, bases and layouts)
// src: PDB 1.10.155 (base, the destructor, the constructors, the overrides declared, parameter names, the members used, at their offsets, static members, the size, 0x38)
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator
{
public:
    struct LinkInfo
    {
        LinkInfo();

        NiQuatTransform Start;
        NiQuatTransform End;
        BSFixedString Name;
    };

    void CopyMembers(BSTreadTransfInterpolator* pkDest, NiCloningProcess& kCloning);

    BSTreadTransfInterpolator(unsigned int auiNumLinks, BSTreadTransfInterpolator::LinkInfo* apLinks, NiFloatData* apLerpData);
    BSTreadTransfInterpolator();

    virtual ~BSTreadTransfInterpolator();
    virtual unsigned short GetKeyChannelCount() const;
    virtual unsigned int GetKeyCount(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short usChannel) const;
    virtual NiAnimationKey* GetKeyArray(unsigned short usChannel) const;
    virtual unsigned char GetKeyStride(unsigned short usChannel) const;
    virtual bool GetChannelPosed(unsigned short usChannel) const;

    static const NiRTTI ms_RTTI;

    BSTreadTransfInterpolator::LinkInfo* Links;
    unsigned int uiNumLinks;
    float fCurrLerp;
    float fDiffLerp;
    unsigned int uiLastLerpIdx;
    NiPointer<NiFloatData> spLerpData;
};

void BSTreadTransfInterpolator::CopyMembers(BSTreadTransfInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_CopyMembers(pkDest, kCloning);
    if (pkDest->Links)
        delete[] pkDest->Links;
    pkDest->uiNumLinks = uiNumLinks;
    pkDest->Links = new LinkInfo[uiNumLinks];
    for (unsigned int uiLink = 0; uiLink < uiNumLinks; ++uiLink)
    {
        pkDest->Links[uiLink].Name = Links[uiLink].Name;
        pkDest->Links[uiLink].Start = Links[uiLink].Start;
        pkDest->Links[uiLink].End = Links[uiLink].End;
    }
    pkDest->spLerpData = spLerpData;
    pkDest->fCurrLerp = fCurrLerp;
    pkDest->fDiffLerp = fDiffLerp;
}
}   // namespace f4m_141c49f30

// @f4 0x141c4a560
// BSTreadTransfInterpolator::LinkInfo::`vector deleting destructor'
namespace f4m_141c4a570 {
// src: PC_PDB_2019 0x141c4a570
// BSTreadTransfInterpolator::LinkInfo's vector deleting destructor: walk the
// link array backwards, destroy each link's name string, then release the block.

class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pcStr;              // +0x00
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    void Deallocate(void* apBlock, bool abFreeMemory);
};

// A derived helper reaches the protected static function without changing MemoryManager itself.
class MemoryManagerAccess : public MemoryManager
{
public:
    static void UpdateInit(char* apBuffer, unsigned int* apInitFence)
    {
        UpdateInitState(apBuffer, apInitFence);
    }
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// The engine's delete settles the memory manager before it releases a block.
inline void operator delete(void* apBlock) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManagerAccess::UpdateInit(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(apBlock, false);
}

namespace BSTreadTransfInterpolator {

struct LinkInfo
{
    uint64_t Start[4];          // NiQuatTransform, +0x00 (32 bytes)
    uint64_t End[4];            // NiQuatTransform, +0x20 (32 bytes)
    BSFixedString Name;         // +0x40
};

} // namespace BSTreadTransfInterpolator

template <class T> void ReleaseLinks(T* apLinks) { delete[] apLinks; }
template void ReleaseLinks<BSTreadTransfInterpolator::LinkInfo>(BSTreadTransfInterpolator::LinkInfo*);
}   // namespace f4m_141c4a570
