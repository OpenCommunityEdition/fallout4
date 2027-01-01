#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <type_traits>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cff950
// BSCombinedTriShape::TextureArrayInfo::Initialize   bscombinedtrishape.cpp:70
namespace f4m_141cff960 {
class BSCombinedTriShape
{
public:
    struct TextureArrayDescription
    {
        unsigned int* pIndices;
        unsigned int uiCount;
        void* pTextureArray;
        void* pMasterTexture;
        bool bValid;
    };

    struct TextureArrayInfo
    {
        void Initialize(unsigned int auiObjectCount);

        TextureArrayDescription Descs[5];
    };
};

// src: PC_PDB_2019 0x141cff960
void BSCombinedTriShape::TextureArrayInfo::Initialize(unsigned int auiObjectCount)
{
    for (unsigned int i = 0; i < 5; ++i)
    {
        TextureArrayDescription& rDesc = Descs[i];
        if (auiObjectCount != rDesc.uiCount)
        {
            unsigned int* pOld = rDesc.pIndices;
            if (pOld)
            {
                MemoryManager::Instance().Deallocate(pOld, false);
                rDesc.pIndices = 0;
            }
            rDesc.uiCount = auiObjectCount;
            if (auiObjectCount > 0)
            {
                uint64_t uiBytes = static_cast<uint64_t>(auiObjectCount) * sizeof(unsigned int);
                rDesc.pIndices = static_cast<unsigned int*>(MemoryManager::Instance().Allocate(uiBytes, 0, false));
            }
            else
            {
                rDesc.pIndices = 0;
            }
        }

        for (unsigned int j = 0; j < auiObjectCount; ++j)
        {
            rDesc.pIndices[j] = 0;
        }

        rDesc.pTextureArray = 0;
        rDesc.pMasterTexture = 0;
        rDesc.bValid = false;
    }
}
}   // namespace f4m_141cff960

// @f4 0x141cffb30
// BSCombinedTriShape::CopyMembers   bscombinedtrishape.cpp:169
namespace f4m_141cffb40 {
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

static __forceinline void MemoryManagerFree(void* apMem, bool abAligned) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(apMem, abAligned);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw()
    {
        unsigned int newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& rhs) throw()
    {
        T* pOld = m_pObject;
        T* pNew = rhs.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw()
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                T::Delete(pOld);
        }
        return *this;
    }
    T* pPtr;
};

namespace BSGraphics
{
    class StructuredBuffer;
    class Texture;
    class Renderer
    {
    public:
        void IncRef(StructuredBuffer* apBuffer) throw();
        void DecRef(StructuredBuffer* apBuffer) throw();
    };
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSTextureArray
{
    class StaticTexture : public NiRefObject
    {
    };
}

namespace BSCombinedTriShapeUtil
{
    struct CombineObjectsMaterialHandle
    {
        volatile long iRefCount;
        void* pData;

        void IncRef() throw() { _InterlockedIncrement(&iRefCount); }
        void DecRef() throw()
        {
            if (_InterlockedDecrement(&iRefCount) == 0 && pData)
                MemoryManagerFree(pData, true);
        }
    };
}

class NiCloningProcess;

class BSTriShape
{
public:
    virtual ~BSTriShape() throw();
    void CopyMembers(BSTriShape* pkDest, NiCloningProcess& kCloning) throw();
    char pad08[0x168];
};

class BSCombinedTriShape : public BSTriShape
{
public:
    struct TextureFileNameArray
    {
        static void Delete(TextureFileNameArray* apArray) throw();
        volatile long uiRefCount;
    };
    struct WorldData
    {
        char data[0x40];
    };
    struct CombinedData;

    virtual ~BSCombinedTriShape() throw();
    void CopyMembers(BSCombinedTriShape* pkDest, NiCloningProcess& kCloning);

    BSTSmartPointer<TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    BSTArray<WorldData, BSTArrayHeapAllocator> WorldDatas;
    CombinedData* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle* pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
    BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator> EnvMapArray;
};

extern void BSCombinedTriShape_TextureFileNameArray_dtor(BSCombinedTriShape::TextureFileNameArray* self) throw();  // BSCombinedTriShape::TextureFileNameArray::~TextureFileNameArray
extern bool BSTArray_CopyTo(BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>* self, BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>& arDestArray) throw();  // BSTArray<WorldData>::CopyTo

__forceinline void BSCombinedTriShape::TextureFileNameArray::Delete(TextureFileNameArray* apArray) throw()
{
    BSCombinedTriShape_TextureFileNameArray_dtor(apArray);
    MemoryManagerFree(apArray, false);
}

// src: PC_PDB_2019 0x141cffb40
void BSCombinedTriShape::CopyMembers(BSCombinedTriShape* pkDest, NiCloningProcess& kCloning)
{
    BSTriShape::CopyMembers(pkDest, kCloning);
    if (pDynamicData)
        BSGraphics_gRenderer.IncRef(pDynamicData);
    if (pMaterialData)
        BSGraphics_gRenderer.IncRef(pMaterialData);
    if (pLocalMaterialData)
        pLocalMaterialData->IncRef();
    if (pkDest->pDynamicData)
        BSGraphics_gRenderer.DecRef(pkDest->pDynamicData);
    if (pkDest->pMaterialData)
        BSGraphics_gRenderer.DecRef(pkDest->pMaterialData);
    if (pkDest->pLocalMaterialData)
        pkDest->pLocalMaterialData->DecRef();
    pkDest->pDynamicData = pDynamicData;
    pkDest->pMaterialData = pMaterialData;
    pkDest->pLocalMaterialData = pLocalMaterialData;
    BSTArray_CopyTo(&WorldDatas, pkDest->WorldDatas);
    for (int i = 0; i < 5; ++i)
        pkDest->pStaticTextures[i] = pStaticTextures[i];
    for (int i = 0; i < 5; ++i)
        pkDest->pTextureFileNames[i] = pTextureFileNames[i];
}
}   // namespace f4m_141cffb40

// @f4 0x141cffe40
// BSCombinedTriShape::BSCombinedTriShape   bscombinedtrishape.cpp:103
namespace f4m_141cffe50 {
extern "C" {
    void BSTriShape_ctor(void* p);
    void BSTArrayHeapAllocator_ctor(void* p);
    void BSTArrayBase_ctor(void* p);

    extern char DAT_142e34c98[];
}

struct ArrayWrap_141cffe50 {
    uint8_t alloc[0x10];
    uint8_t base[8];

    __forceinline void Init() {
        BSTArrayHeapAllocator_ctor(alloc);
        BSTArrayBase_ctor(base);
    }
};

struct CombinedTriShape_141cffe50 {
    void* vftable;
    uint8_t pad08[0x150];
    uint8_t flag158;
    uint8_t pad159[0x17];
    uint64_t q170[10];
    ArrayWrap_141cffe50 arr1;
    uint64_t q1d8[5];
    ArrayWrap_141cffe50 arr2;

    CombinedTriShape_141cffe50* Ctor();
};

// src: PC_PDB_2019 0x141cffe50
CombinedTriShape_141cffe50* CombinedTriShape_141cffe50::Ctor() {
    BSTriShape_ctor(this);
    vftable = DAT_142e34c98;
    q170[0] = 0; q170[1] = 0; q170[2] = 0; q170[3] = 0; q170[4] = 0;
    q170[5] = 0; q170[6] = 0; q170[7] = 0; q170[8] = 0; q170[9] = 0;
    arr1.Init();
    q1d8[0] = 0; q1d8[1] = 0; q1d8[2] = 0; q1d8[3] = 0; q1d8[4] = 0;
    arr2.Init();
    flag158 = 0xf;
    return this;
}
}   // namespace f4m_141cffe50

// @f4 0x141d004e0
// BSCombinedTriShape::SetTextureFileName   bscombinedtrishape.cpp:162
namespace f4m_141d004f0 {
struct Element_141d004f0
{
    void* data;
};

struct Bucket_141d004f0
{
    uint64_t pad;
    Element_141d004f0* items;   // 0x08
};

struct Owner_141d004f0
{
    char pad[0x170];
    Bucket_141d004f0* buckets[1];   // 0x170
};

void BSFixedString_op_assign(Element_141d004f0* self, const Element_141d004f0* source) throw();

void BSCombinedTriShape_SetTextureFileName(Owner_141d004f0* self, uint32_t bucket, uint32_t index, const Element_141d004f0* source)
{
    BSFixedString_op_assign(&self->buckets[bucket]->items[index], source);
}
}   // namespace f4m_141d004f0

// @f4 0x141d00d30
// BSCombinedTriShape::UpdateWorldBound   bscombinedtrishape.cpp:389
namespace f4m_141d00d40 {
struct NiTransform
{
    float rot[9];
    float translate[3];
    float scale;
    float pad;
};

struct NiBound
{
    uint32_t centerX;
    uint32_t centerY;
    uint32_t centerZ;
    float radius;

    NiBound& operator=(const NiBound& other)
    {
        uint32_t x = other.centerX;
        float r = other.radius;
        centerX = x;
        centerY = other.centerY;
        centerZ = other.centerZ;
        radius = r;
        return *this;
    }
};

extern "C" void NiBound_Update(NiBound& self, const NiBound& local, const NiTransform& transform);
extern "C" void NiBound_Merge(NiBound& self, const NiBound* other);

struct NiAVObject
{
    uint8_t pad[0x70];
    NiTransform worldTransform;
};

struct WorldData
{
    uint8_t pad[0xc0];
    NiBound worldBound;
    NiBound localBound;
    NiAVObject* pObject;
    uint8_t pad2[0x8];
};

struct WorldDataArray
{
    WorldData* data;
    uint32_t size;
    uint32_t capacity;
    uint64_t stats;
};

struct BSCombinedTriShape
{
    uint8_t pad[0xb0];
    NiBound worldBound;
    uint8_t pad2[0x100];
    WorldDataArray worldDatas;
    uint8_t pad3[0x20];
    uint32_t uiNumObjects;

    void BSCombinedTriShape_UpdateWorldBound();
};

void BSCombinedTriShape::BSCombinedTriShape_UpdateWorldBound()
{
    for (uint32_t i = 0; i < uiNumObjects; i++)
    {
        NiBound& bound = worldDatas.data[i].worldBound;
        NiBound_Update(bound, worldDatas.data[i].localBound, worldDatas.data[i].pObject->worldTransform);
        if (i == 0)
        {
            worldBound = bound;
        }
        else
        {
            NiBound_Merge(worldBound, &bound);
        }
    }
}
}   // namespace f4m_141d00d40

// @f4 0x141d00f50
// BSCombinedTriShapeUtil::CreateLocalMaterialData   bscombinedtrishape.cpp:35
namespace f4m_141d00f60 {
// BSCombinedTriShapeUtil_CreateLocalMaterialData: allocates a 16-byte-aligned pool block for a_count 0x5c-byte records followed
// by a small trailer, initialises the trailer (count 1 and a pointer back to the block start)
// and returns the trailer.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, uint64_t a_size, uint32_t a_alignment, bool a_aligned);

struct Record5C
{
    unsigned char pad00[0x5c];
};

struct BlockTrailer
{
    uint32_t count;
    uint32_t pad04;
    void* blockStart;
};

BlockTrailer* BSCombinedTriShapeUtil_CreateLocalMaterialData(uint32_t a_count)
{
    if (DAT_1438cce00.state != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    uint64_t count = a_count;
    Record5C* records = static_cast<Record5C*>(
        MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(Record5C) + sizeof(BlockTrailer), 0x10, true));
    BlockTrailer* trailer = reinterpret_cast<BlockTrailer*>(&records[count]);
    trailer->count = 1;
    trailer->blockStart = records;
    return trailer;
}
}   // namespace f4m_141d00f60

// @f4 0x141d00fc0
// BSCombinedTriShapeUtil::DecRef   bscombinedtrishape.cpp:48
namespace f4m_141d00fd0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct Shared_141d00fd0
{
    volatile long refCount;
    uint32_t pad;
    void* data;
};

void BSCombinedTriShapeUtil_DecRef(Shared_141d00fd0* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0)
    {
        void* data = self->data;
        if (data)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, data, true);
        }
    }
}
}   // namespace f4m_141d00fd0

// @f4 0x141d018c0
// BSCombinedTriShape::TextureFileNameArray::~TextureFileNameArray   bscombinedtrishape.cpp:86
namespace f4m_141d018d0 {
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0f2e0
class MemoryManager {
public:
    void Deallocate(void* allocation, bool aligned);

    // src: reasoned name (returns the process-wide memory manager)
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x141b41e60
class BSFixedString {
public:
    ~BSFixedString();

private:
    // src: reasoned name (pointer to the interned string)
    const char* data;
};

// src: PC_PDB_2019 (base class of TextureFileNameArray)
class BSIntrusiveRefCounted {
protected:
    ~BSIntrusiveRefCounted() {}

    // src: reasoned name (intrusive reference count)
    mutable unsigned int refCount;
};

// src: PC_PDB_2019 0x141d018d0
class BSCombinedTriShape {
public:
    class TextureFileNameArray : public BSIntrusiveRefCounted {
    public:
        ~TextureFileNameArray();

    private:
        BSFixedString* pData;
    };
};

namespace {

// src: reasoned name (array allocation metadata before the first element)
struct __declspec(align(8)) ArrayCookie {
    int count;
};

} // namespace

// src: PC_PDB_2019 0x141d018d0
BSCombinedTriShape::TextureFileNameArray::~TextureFileNameArray()
{
    BSFixedString* data = pData;
    if (!data) {
        return;
    }

    ArrayCookie* allocation = reinterpret_cast<ArrayCookie*>(data) - 1;
    int count = allocation->count;
    BSFixedString* end = data + count;
    while (--count >= 0) {
        (--end)->~BSFixedString();
    }
    MemoryManager::GetSingleton().Deallocate(allocation, false);
}
}   // namespace f4m_141d018d0

// @f4 0x141d01db0
// BSCombinedTriShape::`scalar deleting destructor'
namespace f4m_141d01dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSCombinedTriShape_dtor(void*, int);

void* BSCombinedTriShape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSCombinedTriShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141d01dc0

// @f4 0x142af5a50
// `dynamic initializer for 'BSCombinedTriShape::ms_RTTI''   bscombinedtrishape.cpp:165
namespace f4m_142af5a60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSCombinedTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCombinedTriShape type by name.  src: STRING "BSCombinedTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSCombinedTriShape_ms_RTTI, "BSCombinedTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace f4m_142af5a60
