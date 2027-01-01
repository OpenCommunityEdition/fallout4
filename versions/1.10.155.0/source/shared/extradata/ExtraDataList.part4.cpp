#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1400872f0
// ExtraDataList::SetCachedScale   extradatalist.cpp:6934
namespace f4m_1400872f0 {
// src: PC_PDB_2019 0x1400872f0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_CACHED_SCALE = 0xb0
};

// src: PDB 1.10.155 (members, the constructor from a type, the destructor, the virtual slots; the size, 0x18)
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    virtual bool CompareForUI(const BSExtraData* apCompare) const;

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (members, the constructor from the two scales; the size, 0x20)
class ExtraCachedScale : public BSExtraData
{
public:
    ExtraCachedScale(float af3DScale, float afRefScale)
        : BSExtraData(EXTRA_CACHED_SCALE), f3DScale(af3DScale), fRefScale(afRefScale)
    {
    }

    float f3DScale;
    float fRefScale;
};

// src: PDB 1.10.155 (methods)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
    void SetCachedScale(float af3DScale, float afRefScale);
};

// Caches the reference's 3D and reference scales (in the game's extra data memory context): when both are set they are
// written into the cached scale data, made and added first if the list has none; otherwise the cached scale data is
// removed. The memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::SetCachedScale(float af3DScale, float afRefScale)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (af3DScale != 0.0f && afRefScale != 0.0f)
    {
        ExtraCachedScale* pCachedScale = static_cast<ExtraCachedScale*>(GetExtraData(EXTRA_CACHED_SCALE));
        if (pCachedScale)
        {
            pCachedScale->f3DScale = af3DScale;
            pCachedScale->fRefScale = afRefScale;
        }
        else
        {
            AddExtra(new ExtraCachedScale(af3DScale, afRefScale));
        }
    }
    else
    {
        RemoveExtra(EXTRA_CACHED_SCALE);
    }
}
}   // namespace f4m_1400872f0

// @f4 0x140087410
// ExtraDataList::SetScale   extradatalist.cpp:6916
namespace f4m_140087410 {
// src: PC_PDB_2019 0x140087410 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_SCALE = 0x2f
};

// src: PDB 1.10.155 (members, the constructor from a type, the destructor, the virtual slots; the size, 0x18)
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    virtual bool CompareForUI(const BSExtraData* apCompare) const;

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (member, the constructor from a scale, CompareImpl; the size, 0x20)
class ExtraScale : public BSExtraData
{
public:
    ExtraScale(float afScale) : BSExtraData(EXTRA_SCALE), fScale(afScale) {}
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    float fScale;
};

// src: PDB 1.10.155 (methods)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
    void SetScale(float afScale);
};

// Sets the reference's scale (in the game's extra data memory context): a scale of 1 needs no extra data and removes
// it; any other scale is written into the scale data, made and added first if the list has none. The memory context's
// other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::SetScale(float afScale)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (afScale != 1.0f)
    {
        ExtraScale* pScaleData = static_cast<ExtraScale*>(GetExtraData(EXTRA_SCALE));
        if (pScaleData)
            pScaleData->fScale = afScale;
        else
            AddExtra(new ExtraScale(afScale));
    }
    else
    {
        RemoveExtra(EXTRA_SCALE);
    }
}
}   // namespace f4m_140087410

// @f4 0x1400884b0
// ExtraDataList::SetLightData   extradatalist.cpp:8209
namespace f4m_1400884b0 {
// src: PC_PDB_2019 0x1400884b0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots, the lock policy)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_LIGHT_DATA = 0x91
};

// ExtraLightDataStruct's static default values (src: PDB 1.10.155: fDefaultFOV, fDefaultFade, fDefaultEndDistanceCap,
// fDefaultShadowDepthBias, fDefaultSpotNearClip, fDefaultVolumetricLightIntensity), read through their placeholders
// since the shared map does not name them
extern float ExtraLightDataStruct_fDefaultFOV;
extern float ExtraLightDataStruct_fDefaultFade;
extern float ExtraLightDataStruct_fDefaultEndDistanceCap;
extern float ExtraLightDataStruct_fDefaultShadowDepthBias;
extern float ExtraLightDataStruct_fDefaultSpotNearClip;
extern float ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

// src: PDB 1.10.155 (members, the default constructor and IsDefault; the size, 0x18)
struct ExtraLightDataStruct
{
    ExtraLightDataStruct()
        : fFOV(ExtraLightDataStruct_fDefaultFOV), fFade(ExtraLightDataStruct_fDefaultFade), fEndDistanceCap(ExtraLightDataStruct_fDefaultEndDistanceCap),
          fShadowDepthBias(ExtraLightDataStruct_fDefaultShadowDepthBias), fSpotNearClip(ExtraLightDataStruct_fDefaultSpotNearClip), fVolumetricLightIntensity(ExtraLightDataStruct_fDefaultVolumetricLightIntensity)
    {
    }

    bool IsDefault() const
    {
        return fFOV == ExtraLightDataStruct_fDefaultFOV && fFade == ExtraLightDataStruct_fDefaultFade && fEndDistanceCap == ExtraLightDataStruct_fDefaultEndDistanceCap &&
               fShadowDepthBias == ExtraLightDataStruct_fDefaultShadowDepthBias && fSpotNearClip == ExtraLightDataStruct_fDefaultSpotNearClip &&
               fVolumetricLightIntensity == ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fSpotNearClip;
    float fVolumetricLightIntensity;
};

// src: PDB 1.10.155 (members and methods this function uses; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (Lock and Unlock with their parameter): the write-lock policy of the shared header's BSAutoLock
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForWrite(); }
    static void Unlock(T& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (members, the constructor from a type, the destructor, the virtual slots; the size, 0x18)
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    virtual bool CompareForUI(const BSExtraData* apCompare) const;

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (members, the default constructor, IsDefault, CompareImpl; the size, 0x30)
class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() : BSExtraData(EXTRA_LIGHT_DATA) {}
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    bool IsDefault() const { return Data.IsDefault(); }

    ExtraLightDataStruct Data;
};

// src: PDB 1.10.155 (members, RemoveExtra, UnlinkExtra and their parameters; the size, 0x18). RemoveExtra as the game's
// own copy shows it (0x140080480): the data's type is unlinked from the list, and the unlinked data deleted on request.
class BaseExtraList
{
public:
    void RemoveExtra(BSExtraData* apExtra, bool abDelete)
    {
        if (apExtra)
        {
            BSExtraData* pRemoved = UnlinkExtra(apExtra->cEtype);
            if (pRemoved && abDelete)
                delete pRemoved;
        }
    }

    BSExtraData* UnlinkExtra(unsigned char aeType);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, methods and their parameters; the
// size, 0x28). RemoveExtra as the game's own copy shows it (0x140046150): the list's lock held for writing around the
// base list's removal.
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);

    void RemoveExtra(BSExtraData* apExtra, bool abDelete)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
        ExtraData.RemoveExtra(apExtra, abDelete);
    }

    void SetLightData(const ExtraLightDataStruct& arLightData);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Sets the reference's light data (in the game's extra data memory context): default data needs no extra data and
// removes it; any other is copied into the light data, made and added first if the list has none, and the light data
// is removed again if what it holds is the default. The memory context's other arguments do not reach the code:
// written false, __FILE__ and __LINE__.
void ExtraDataList::SetLightData(const ExtraLightDataStruct& arLightData)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (!arLightData.IsDefault())
    {
        ExtraLightData* pLightData = static_cast<ExtraLightData*>(GetExtraData(EXTRA_LIGHT_DATA));
        if (!pLightData)
        {
            pLightData = new ExtraLightData();
            AddExtra(pLightData);
        }
        pLightData->Data = arLightData;
        if (pLightData->IsDefault())
            RemoveExtra(pLightData, true);
    }
    else
    {
        RemoveExtra(EXTRA_LIGHT_DATA);
    }
}
}   // namespace f4m_1400884b0

// @f4 0x140092110
// ExtraDataList::SetRadius   extradatalist.cpp:11325
namespace f4m_140092110 {
// src: PC_PDB_2019 0x140092110 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_RADIUS = 0x59
};

// src: PDB 1.10.155 (members, the constructor from a type, the destructor, the virtual slots; the size, 0x18)
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    virtual bool CompareForUI(const BSExtraData* apCompare) const;

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (member, the constructor from a radius, CompareImpl; the size, 0x20)
class ExtraRadius : public BSExtraData
{
public:
    ExtraRadius(float afRadius) : BSExtraData(EXTRA_RADIUS), fRadius(afRadius) {}
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    float fRadius;
};

// src: PDB 1.10.155 (methods)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
    void SetRadius(float afRadius);
};

// Sets the reference's radius (in the game's extra data memory context): a radius of 0 needs no extra data and removes
// it; any other radius is written into the radius data, made and added first if the list has none. The memory
// context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::SetRadius(float afRadius)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (afRadius != 0.0f)
    {
        ExtraRadius* pRadiusData = static_cast<ExtraRadius*>(GetExtraData(EXTRA_RADIUS));
        if (pRadiusData)
            pRadiusData->fRadius = afRadius;
        else
            AddExtra(new ExtraRadius(afRadius));
    }
    else
    {
        RemoveExtra(EXTRA_RADIUS);
    }
}
}   // namespace f4m_140092110

// @f4 0x140092690
// ExtraDataList::SetLightEndDistanceCap   extradatalist.cpp:15586
namespace f4m_140092690 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct BSExtraData
{
    explicit BSExtraData(uint8_t aucType) throw() : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

extern float ExtraLightDataStruct_fDefaultFOV, ExtraLightDataStruct_fDefaultFade, ExtraLightDataStruct_fDefaultEndDistanceCap, ExtraLightDataStruct_fDefaultShadowDepthBias, ExtraLightDataStruct_fDefaultSpotNearClip, ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() throw() : BSExtraData(0x91)
    {
        fFOV = ExtraLightDataStruct_fDefaultFOV;
        fFade = ExtraLightDataStruct_fDefaultFade;
        fEndDistanceCap = ExtraLightDataStruct_fDefaultEndDistanceCap;
        fShadowDepthBias = ExtraLightDataStruct_fDefaultShadowDepthBias;
        fNearClip = ExtraLightDataStruct_fDefaultSpotNearClip;
        fVolumetricIntensity = ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
    }
    virtual ~ExtraLightData() throw();
    static void* operator new(size_t size) throw() { return MemoryManager::Instance().Allocate(size, 0, false); }

    __forceinline bool IsDefault() const throw()
    {
        return ExtraLightDataStruct_fDefaultFOV == fFOV && ExtraLightDataStruct_fDefaultFade == fFade && ExtraLightDataStruct_fDefaultEndDistanceCap == fEndDistanceCap &&
               ExtraLightDataStruct_fDefaultShadowDepthBias == fShadowDepthBias && ExtraLightDataStruct_fDefaultSpotNearClip == fNearClip &&
               ExtraLightDataStruct_fDefaultVolumetricLightIntensity == fVolumetricIntensity;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fNearClip;
    float fVolumetricIntensity;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void SetLightEndDistanceCap(float afEndDistanceCap);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x140092690
void ExtraDataList::SetLightEndDistanceCap(float afEndDistanceCap)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fEndDistanceCap = afEndDistanceCap;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afEndDistanceCap != 0.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fEndDistanceCap = afEndDistanceCap;
        ExtraDataList_AddExtra(this, pExtra);
    }
}
}   // namespace f4m_140092690

// @f4 0x140092d20
// ExtraDataList::SetLightVolumetricIntensity   extradatalist.cpp:15683
namespace f4m_140092d20 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct BSExtraData
{
    explicit BSExtraData(uint8_t aucType) throw() : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

extern float ExtraLightDataStruct_fDefaultFOV, ExtraLightDataStruct_fDefaultFade, ExtraLightDataStruct_fDefaultEndDistanceCap, ExtraLightDataStruct_fDefaultShadowDepthBias, ExtraLightDataStruct_fDefaultSpotNearClip, ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() throw() : BSExtraData(0x91)
    {
        fFOV = ExtraLightDataStruct_fDefaultFOV;
        fFade = ExtraLightDataStruct_fDefaultFade;
        fEndDistanceCap = ExtraLightDataStruct_fDefaultEndDistanceCap;
        fShadowDepthBias = ExtraLightDataStruct_fDefaultShadowDepthBias;
        fNearClip = ExtraLightDataStruct_fDefaultSpotNearClip;
        fVolumetricIntensity = ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
    }
    virtual ~ExtraLightData() throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    __forceinline bool IsDefault() const throw()
    {
        return ExtraLightDataStruct_fDefaultFOV == fFOV && ExtraLightDataStruct_fDefaultFade == fFade && ExtraLightDataStruct_fDefaultEndDistanceCap == fEndDistanceCap &&
               ExtraLightDataStruct_fDefaultShadowDepthBias == fShadowDepthBias && ExtraLightDataStruct_fDefaultSpotNearClip == fNearClip &&
               ExtraLightDataStruct_fDefaultVolumetricLightIntensity == fVolumetricIntensity;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fNearClip;
    float fVolumetricIntensity;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void SetLightVolumetricIntensity(float afVolumetricIntensity);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x140092d20
void ExtraDataList::SetLightVolumetricIntensity(float afVolumetricIntensity)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fVolumetricIntensity = afVolumetricIntensity;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afVolumetricIntensity != 0.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fVolumetricIntensity = afVolumetricIntensity;
        ExtraDataList_AddExtra(this, pExtra);
    }
}
}   // namespace f4m_140092d20

// @f4 0x140094520
// ExtraDataList::SetNorthRotation   extradatalist.cpp:10972
namespace f4m_140094520 {
// The thread's current memory context.
extern __declspec(thread) int etMemContextS;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = savedContext; }

    int savedContext;
};

class BSExtraData;

class MemoryManager {
    friend class BSExtraData;

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory manager's storage and its initialisation fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;


class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    BSExtraData() : pNext(0), usFlags(0), ucType(0) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The north rotation of an interior cell.
class ExtraNorthRotation : public BSExtraData {
public:
    ExtraNorthRotation();
    virtual ~ExtraNorthRotation();

    float fNorthRot;
};

class ExtraDataList {
public:
    enum { kNorthRotation = 0x42 };

    BSExtraData* ExtraDataList_GetExtraData(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aucType);
    void SetNorthRotation(float afVal);
};

// Sets the north rotation extra, or removes it for zero.  src: PC_PDB_2019 0x140094520
void ExtraDataList::SetNorthRotation(float afVal)
{
    MemoryContextTracker tracker(0x5e);
    if (afVal != 0.0f) {
        ExtraNorthRotation* pExtra = static_cast<ExtraNorthRotation*>(ExtraDataList_GetExtraData(kNorthRotation));
        if (pExtra) {
            pExtra->fNorthRot = afVal;
        } else {
            pExtra = new ExtraNorthRotation();
            pExtra->fNorthRot = afVal;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kNorthRotation);
    }
}
}   // namespace f4m_140094520

// @f4 0x1400979b0
// ExtraDataList::SetHeadTrackingWeight   extradatalist.cpp:15738
namespace f4m_1400979b0 {
extern __declspec(thread) uint32_t etMemContextS;
extern const float DAT_142c48d60;

class BSExtraData
{
public:
    BSExtraData(uint8_t aucType)
        : pNext(nullptr)
        , usFlags(0)
        , ucType(aucType)
    {
    }

    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class ExtraHeadTrackingWeight : public BSExtraData
{
public:
    ExtraHeadTrackingWeight()
        : BSExtraData(0x94)
        , fWeight(1.0f)
    {
    }

    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    virtual ~ExtraHeadTrackingWeight();

    float fWeight;
};

class ExtraDataList;
extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, uint8_t aucType);

class ExtraDataList
{
public:
    bool RemoveExtra(uint8_t aucType);
    BSExtraData* AddExtra(BSExtraData* apExtra);

    void SetHeadTrackingWeight(float afWeight);
};

struct MemoryManagerAutoContext
{
    MemoryManagerAutoContext(uint32_t auiContext)
        : uiPrevContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryManagerAutoContext()
    {
        etMemContextS = uiPrevContext;
    }

    uint32_t uiPrevContext;
};

// Sets or removes the head tracking weight extra data entry on this list.
// src: PC_PDB_2019 0x1400979b0
void ExtraDataList::SetHeadTrackingWeight(float afWeight)
{
    MemoryManagerAutoContext autoContext(0x5e);

    if (afWeight == DAT_142c48d60)
    {
        RemoveExtra(0x94);
    }
    else
    {
        ExtraHeadTrackingWeight* pExtra = static_cast<ExtraHeadTrackingWeight*>(ExtraDataList_GetExtraData(this, 0x94));
        if (!pExtra)
        {
            pExtra = new ExtraHeadTrackingWeight();
            AddExtra(pExtra);
        }
        pExtra->fWeight = afWeight;
    }
}
}   // namespace f4m_1400979b0
