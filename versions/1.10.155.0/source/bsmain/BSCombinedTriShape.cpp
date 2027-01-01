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

// @f4 0x141cff900
// BSCombinedTriShape::TextureArrayDescription::Initialize   bscombinedtrishape.cpp:57
namespace f4m_141cff910 {
struct CountTable {
    void BSCombinedTriShape_TextureArrayDescription_Initialize(uint32_t count);
    void BSStaticArray_SetSize();

    uint32_t* counts;
    uint64_t unk08;
    uint64_t total;
    uint64_t pending;
    bool dirty;
};

// Resets the table and zeroes the first count entries.
void CountTable::BSCombinedTriShape_TextureArrayDescription_Initialize(uint32_t count) {
    BSStaticArray_SetSize();
    for (uint32_t i = 0; i < count; ++i) {
        counts[i] = 0;
    }
    total = 0;
    pending = 0;
    dirty = false;
}
}   // namespace f4m_141cff910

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

// @f4 0x141cffd10
// BSCombinedTriShape::LoadBinary   bscombinedtrishape.cpp:217
namespace f4m_141cffd20 {
class BSCombinedTriShape;

void BSCombinedTriShape_LoadBinary(BSCombinedTriShape*)
{
}
}   // namespace f4m_141cffd20

// @f4 0x141cffd20
// BSCombinedTriShape::LinkObject   bscombinedtrishape.cpp:223
namespace f4m_141cffd30 {
struct Object;
struct Type1_1f0;

struct Object
{
	char pad00[0x1e8];
	unsigned __int64 u1e8;
	Type1_1f0* p1f0;
	unsigned int u1f8;
	unsigned int u1fc;
};

struct Type1_1f0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern char BSGraphics_gRenderer[];
void BSTriShape_LinkObject();
unsigned __int64 BSGraphics_Renderer_CreateStructuredBuffer(void*, unsigned int, unsigned int, unsigned char, unsigned char, unsigned __int64, unsigned char, unsigned char);

void BSCombinedTriShape_LinkObject(Object* apThis)
{
	BSTriShape_LinkObject();
	unsigned __int64 r1 = BSGraphics_Renderer_CreateStructuredBuffer(BSGraphics_gRenderer, apThis->u1fc, apThis->u1f8, 1, 1, apThis->p1f0->u8, 0, 0);
	unsigned __int64 v0 = r1;
	apThis->u1e8 = v0;
}
}   // namespace f4m_141cffd30

// @f4 0x141cffd80
// BSCombinedTriShape::RegisterStreamables   bscombinedtrishape.cpp:231
namespace f4m_141cffd90 {
void BSTriShape_RegisterStreamables();

void BSCombinedTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}
}   // namespace f4m_141cffd90

// @f4 0x141cffd90
// BSCombinedTriShape::SaveBinary   bscombinedtrishape.cpp:236
namespace f4m_141cffda0 {
class BSCombinedTriShape;

void BSCombinedTriShape_SaveBinary(BSCombinedTriShape*)
{
}
}   // namespace f4m_141cffda0

// @f4 0x141cffda0
// BSCombinedTriShape::IsEqual   bscombinedtrishape.cpp:242
namespace f4m_141cffdb0 {
class BSCombinedTriShape;

bool BSCombinedTriShape_IsEqual(const BSCombinedTriShape*)
{
    return false;
}
}   // namespace f4m_141cffdb0

// @f4 0x141cffdb0
// BSCombinedTriShape::CreateObject   bscombinedtrishape.cpp:214
namespace f4m_141cffdc0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141cffdc0
{
    explicit ScopedMemoryContext_141cffdc0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141cffdc0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class Object_FUN_141cffe50
{
public:
    Object_FUN_141cffe50() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0x10, true);
    }

    char data[0x220];
};

Object_FUN_141cffe50* BSCombinedTriShape_CreateObject()
{
    ScopedMemoryContext_141cffdc0 context(0x3b);
    return new Object_FUN_141cffe50;
}
}   // namespace f4m_141cffdc0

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

// @f4 0x141d00670
// BSCombinedTriShape::UpdateMaterialData   bscombinedtrishape.cpp:250
namespace f4m_141d00680 {
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& aRhs) throw();
    const char* pString;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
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
    NiPointer& operator=(T* pNew)
    {
        T* pOld = m_pObject;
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

namespace BSGraphics
{
    class StructuredBuffer;
    class Texture;
    class Renderer
    {
    public:
        void WriteToStructuredBuffer(StructuredBuffer* apBuffer, void* apSource, unsigned int auiElementSize, unsigned int auiElementCount) throw();
    };
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_Lock(BSGraphics::Renderer* self) throw();  // Renderer lock
extern void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* self) throw();  // Renderer unlock

namespace BSTextureArray
{
    class StaticTexture : public NiRefObject
    {
    public:
        StaticTexture(unsigned int auiWidth, unsigned int auiHeight, bool abFlag) throw();
        static void* operator new(size_t aSize)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(aSize, 0, false);
        }
        static void operator delete(void*) throw();
        virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
        virtual void SetData(void* apData, unsigned int auiSize);
        BSFixedString Name;
        char pad18[0x48];
    };
}

namespace BSCombinedTriShapeUtil
{
    struct MaterialData
    {
        char pad00[0x40];
        unsigned int TextureIndex[5];
        char pad54[0x8];
    };
    struct CombineObjectsMaterialHandle
    {
        volatile long iRefCount;
        MaterialData* pData;
    };
}

class BSTriShape
{
public:
    virtual ~BSTriShape();
    char pad08[0x168];
};

class BSCombinedTriShape : public BSTriShape
{
public:
    struct TextureArrayInfo
    {
        unsigned int* pIndices;
        void* pad08;
        void* pData;
        unsigned int uiWidth;
        unsigned int uiHeight;
        bool bFlag;
    };

    void UpdateMaterialData(TextureArrayInfo& arInfos);

    void* pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    char WorldDatas[0x18];
    void* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle* pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
};

// src: PC_PDB_2019 0x141d00680
void BSCombinedTriShape::UpdateMaterialData(TextureArrayInfo& arInfos)
{
    for (unsigned int i = 0; i < 5; ++i) {
        TextureArrayInfo& info = (&arInfos)[i];
        if (info.uiWidth) {
            BSTextureArray::StaticTexture* pTexture = new BSTextureArray::StaticTexture(info.uiWidth, info.uiHeight, info.bFlag);
            pTexture->Name = BSFixedString("[BSCombinedTriShape]");
            if (info.pData && pTexture) {
                pTexture->SetData(info.pData, info.uiWidth);
                pStaticTextures[i] = pTexture;
            }
        }
        for (unsigned int j = 0; j < uiNumObjects; ++j)
            pLocalMaterialData->pData[j].TextureIndex[i] = info.pIndices[j];
    }
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_gRenderer.WriteToStructuredBuffer(pMaterialData, pLocalMaterialData->pData, uiMaterialSize, uiNumObjects);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
}
}   // namespace f4m_141d00680

// @f4 0x141d00800
// BSCombinedTriShape::SetSubGeomLocalTransform   bscombinedtrishape.cpp:304
namespace f4m_141d00810 {
// One row of the block: a 32-bit value and three floats.
struct FUN_141d00810_Row
{
    FUN_141d00810_Row& operator=(const FUN_141d00810_Row& o)
    {
        uint32_t v = o.value;
        float    c = o.z;
        float    b = o.y;
        float    a = o.x;
        value = v;
        x = a;
        y = b;
        z = c;
        return *this;
    }

    uint32_t value;
    float    x, y, z;
};

// Reasoned: a 64-byte block (three rows and four 32-bit values).
struct FUN_141d00810_Block
{
    FUN_141d00810_Row rows[3];
    uint32_t          extra[4];
};

// An entry of the owner's table (240 bytes, the block first).
struct FUN_141d00810_Entry
{
    FUN_141d00810_Block block;
    uint8_t             unk40[0xb0];
};

struct FUN_141d00810_Owner
{
    void BSCombinedTriShape_SetSubGeomLocalTransform(const FUN_141d00810_Block& block, uint32_t index);

    uint8_t              unk000[0x1c0];
    FUN_141d00810_Entry* entries; // 0x1c0
};

// Stores the block in the entry at the index.
void FUN_141d00810_Owner::BSCombinedTriShape_SetSubGeomLocalTransform(const FUN_141d00810_Block& block, uint32_t index)
{
    entries[index].block = block;
}
}   // namespace f4m_141d00810

// @f4 0x141d00ce0
// BSCombinedTriShape::SetupCombinedData   bscombinedtrishape.cpp:378
namespace f4m_141d00cf0 {
extern "C" {
void BSCombinedTriShape_UpdateCPUWorldBuffer(void* self);
void BSGraphics_Renderer_WriteToStructuredBuffer(void* a, void* b, void* c, int d, int e);
}

extern char BSGraphics_gRenderer[];

struct Target {
    char pad0[0x1d8];
    void* field1;   // +0x1d8
    void* field2;   // +0x1e0
    char pad1[0x10];
    int field3;     // +0x1f8
};

// BSCombinedTriShape_SetupCombinedData
void BSCombinedTriShape_SetupCombinedData(Target* self) {
    BSCombinedTriShape_UpdateCPUWorldBuffer(self);
    BSGraphics_Renderer_WriteToStructuredBuffer(BSGraphics_gRenderer, self->field2, self->field1, 100, self->field3);
}
}   // namespace f4m_141d00cf0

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

// @f4 0x141d01020
// CreateNS_BSCombinedTriShape::Create   bscombinedtrishape.cpp:214
namespace f4m_141d01030 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSCombinedTriShape_CreateObject();

void CreateNS_BSCombinedTriShape_Create(void)
{
    BSCombinedTriShape_CreateObject();
    return;
}
}   // namespace f4m_141d01030

// @f4 0x141d01040
// <lambda_810dcafcef1a331aaa0cac648b499ff9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141d01050 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_810dcafc_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141d01050

// @f4 0x141d010d0
// <lambda_6c58e5f76bee7762a838e3ddf9cb9f4f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141d010e0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6c58e5f7_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141d010e0

// @f4 0x141d010f0
// <lambda_6c58e5f76bee7762a838e3ddf9cb9f4f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141d01100 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_6c58e5f7(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_141d01100

// @f4 0x141d01150
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::ConstructItems<BSCombinedTriShape::WorldData const &>   bstarray.inl:1352
namespace f4m_141d01160 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class NiBound {
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
public:
    NiBound(const NiBound& other) : m_kCenter(other.m_kCenter), m_fRadius(other.m_fRadius) {
        m_iRadiusAsInt = other.m_iRadiusAsInt;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};


class BSCombinedTriShape {
public:
    struct WorldData {
        NiTransform local, world, previousWorld;
        NiBound localBound, worldBound;
        void* object;
    };
};
typedef BSCombinedTriShape::WorldData WorldData;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x141d01160
void BSTArray<WorldData, BSTArrayHeapAllocator>::ConstructItems<const WorldData&>(
    unsigned aiStartIndex, unsigned aiCount, const WorldData& aP0)
{
    WorldData* next = static_cast<WorldData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) WorldData(aP0);
}
}   // namespace f4m_141d01160

// @f4 0x141d01290
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::CopyTo<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_141d012a0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141d012a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown141d012a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown141d012a0Point {
    float x;
    float y;
    float z;
};

// A rotation, translation and scale.  src: PC_PDB_2019 (NiTransform)
struct Unknown141d012a0Transform {
    __m128 rotate[3];
    Unknown141d012a0Point translate;
    float scale;
};

// A bounding sphere.  src: PC_PDB_2019 (NiBound)
struct Unknown141d012a0Bound {
    Unknown141d012a0Point center;
    float radius;
};

class NiNode;

// The world placement data of one combined shape.  src: PC_PDB_2019 (BSCombinedTriShape::WorldData layout)
struct Unknown141d012a0Record {
    Unknown141d012a0Transform NiLocalTransform;
    Unknown141d012a0Transform CachedParentWorldTransform;
    Unknown141d012a0Transform CachedParentPreviousWorldTransform;
    Unknown141d012a0Bound WorldBound;
    Unknown141d012a0Bound ModelBound;
    // operator= (folded with CopyVectorRecord).  src: f4decomp_symbols.json
    Unknown141d012a0Record& BSCombinedTriShape_WorldData_op_assign(const Unknown141d012a0Record& other);

    const NiNode* pParentNode;
};
// A position in the array.
class Unknown141d012a0Iterator {
public:
    explicit Unknown141d012a0Iterator(Unknown141d012a0Record* item) : item(item) {}
    Unknown141d012a0Record& operator*() const { return *item; }
    Unknown141d012a0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown141d012a0Iterator& other) const { return item != other.item; }

    Unknown141d012a0Record* item;
};

class Unknown141d012a0Array;

// BSTArray<BSCombinedTriShape::WorldData>::SetSize and ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_SetSize(Unknown141d012a0Array* array, uint32_t size);
void BSTArray_ConstructItems(Unknown141d012a0Array* array, uint32_t index, uint32_t count, const Unknown141d012a0Record& item);

// A BSTArray<BSCombinedTriShape::WorldData> on the heap allocator.
class Unknown141d012a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown141d012a0Iterator begin()
    {
        Unknown141d012a0Record* first = nullptr;
        if (size) {
            first = static_cast<Unknown141d012a0Record*>(data);
        }
        return Unknown141d012a0Iterator(first);
    }
    Unknown141d012a0Iterator end()
    {
        Unknown141d012a0Record* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown141d012a0Record*>(data) + size;
        }
        return Unknown141d012a0Iterator(last);
    }

    Unknown141d012a0Record& operator[](uint32_t index) { return static_cast<Unknown141d012a0Record*>(data)[index]; }

    // Copies every record of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo(Unknown141d012a0Array& arDestArray);
};

bool Unknown141d012a0Array::BSTArray_CopyTo(Unknown141d012a0Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++].BSCombinedTriShape_WorldData_op_assign(item);
        }
        BSTArray_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown141d012a0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown141d012a0Record))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++].BSCombinedTriShape_WorldData_op_assign(item);
            } else {
                Unknown141d012a0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown141d012a0Record));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_141d012a0

// @f4 0x141d01410
// BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>::BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141d01420 {
struct Object;
struct Localm18;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* DAT_142c4a948[];
void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);

Object* BSTArray_ctor(Object* apThis, unsigned int auiArg1)
{
	Localm18 kLocalm18;
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	kLocalm18.pVtable = DAT_142c4a948;
	kLocalm18.p8 = apThis;
	BSTArrayBase_InitialReserve(&apThis->k10, &kLocalm18, (unsigned int)auiArg1, 8);
	return apThis;
}
}   // namespace f4m_141d01420

// @f4 0x141d01470
// BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>::BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d01480 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_2(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141d01480

// @f4 0x141d01490
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_141d014a0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // constructor

struct Array_141d014a0
{
    Array_141d014a0* BSTArray_ctor_3(uint32_t count, uint32_t unk);
    void             BSTArray_InitialSetup(uint32_t count, uint32_t unk); // fills the array

    BSTArrayHeapAllocator allocator; // 0x00
    BSTArrayBase          base;      // 0x10
};

// Constructor: an empty array, then filled.
Array_141d014a0* Array_141d014a0::BSTArray_ctor_3(uint32_t count, uint32_t unk)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    BSTArray_InitialSetup(count, unk);
    return this;
}
}   // namespace f4m_141d014a0

// @f4 0x141d014e0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d014f0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d014f0

// @f4 0x141d017a0
// BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>::~BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d017b0 {
struct BSGraphics_Texture;  // BSGraphics::Texture
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGraphics_TexturePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141d017b0

// @f4 0x141d017e0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::~BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d017f0 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSCombinedTriShape_WorldDataArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141d017f0

// @f4 0x141d01840
// BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141d01850 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSCombinedTriShape_TextureFileNameArray_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSCombinedTriShape_TextureFileNameArray_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141d01850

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

// @f4 0x141d01950
// BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141d01960 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BSCombinedTriShape_TextureFileNameArray_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSCombinedTriShape_TextureFileNameArray_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_141d01960

// @f4 0x141d019d0
// BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141d019e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSCombinedTriShape_TextureFileNameArray_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSCombinedTriShape_TextureFileNameArray_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_141d019e0

// @f4 0x141d01a40
// NiPointer<BSTextureArray::StaticTexture>::operator=   nismartpointer.h:143
namespace f4m_141d01a50 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141d01a50

// @f4 0x141d01a80
// NiPointer<BSTextureArray::StaticTexture>::operator=   nismartpointer.h:155
namespace f4m_141d01a90 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141d01a90

// @f4 0x141d01ac0
// BSCombinedTriShape::WorldData::operator=
namespace f4m_141d01ad0 {
namespace vector_record {
struct Triplet {
    float x, y, z;
};
struct Entry {
    uint32_t tag;
    Triplet value;
    void Set(uint32_t newTag, float newX, float newY, float newZ) {
        tag = newTag;
        value.x = newX;
        value.y = newY;
        value.z = newZ;
    }
    void Assign(const Entry& source) {
        Set(source.tag, source.value.x, source.value.y, source.value.z);
    }
};
struct Block {
    Entry entries[3];
    uint32_t words[4];
    void Assign(const Block& source) {
        for (unsigned i = 0; i < 3; ++i)
            entries[i].Assign(source.entries[i]);
        for (unsigned i = 0; i < 4; ++i)
            words[i] = source.words[i];
    }
};
struct Tail {
    uint32_t words[3];
    float value;
    void Assign(const Tail& source) {
        const float savedValue = source.value;
        for (unsigned i = 0; i < 3; ++i)
            words[i] = source.words[i];
        value = savedValue;
    }
};
struct Record {
    Block blocks[3];
    Tail tails[2];
    void* last;
};
}

// src: reasoned from copying the three repeated blocks, two trailers and final pointer-sized field.
vector_record::Record* CopyVectorRecord(vector_record::Record* to, const vector_record::Record* from) {
    to->blocks[0].Assign(from->blocks[0]);
    to->blocks[1].Assign(from->blocks[1]);
    to->blocks[2].Assign(from->blocks[2]);
    to->tails[0].Assign(from->tails[0]);
    to->tails[1].Assign(from->tails[1]);
    to->last = from->last;
    return to;
}
}   // namespace f4m_141d01ad0

// @f4 0x141d01d30
// BSTArrayConstIterator<BSCombinedTriShape::WorldData>::operator!=   bstarray.inl:1595
namespace f4m_141d01d40 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_141d01d40

// @f4 0x141d01d40
// BSStaticArray<unsigned int>::operator[]   bsstaticarray.h:39
namespace f4m_141d01d50 {
// src: reasoned - returns an indexed element from an indirect 32-bit value array.
unsigned int* GetIndirectDwordElement(unsigned int* const* values, unsigned int index)
{
    return *values + index;
}
}   // namespace f4m_141d01d50

// @f4 0x141d01d50
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_141d01d60 {
uint64_t BSTArray_op_at(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    return ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 0xf0) + value1);
}
}   // namespace f4m_141d01d60

// @f4 0x141d01d60
// BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_141d01d70 {
struct Object_141d01d70
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTSmartPointer_op_arrow(const Object_141d01d70* object)
{
    return object->value;
}
}   // namespace f4m_141d01d70

// @f4 0x141d01d70
// BSTArrayConstIterator<BSCombinedTriShape::WorldData>::operator*   bstarray.inl:1602
namespace f4m_141d01d80 {
__int64 BSTArrayConstIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d01d80

// @f4 0x141d01d80
// BSTArrayIterator<BSCombinedTriShape::WorldData>::operator*   bstarray.inl:1707
namespace f4m_141d01d90 {
__int64 BSTArrayIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d01d90

// @f4 0x141d01d90
// BSTArrayConstIterator<BSCombinedTriShape::WorldData>::operator++   bstarray.inl:1627
namespace f4m_141d01da0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* BSTArrayConstIterator_op_increment(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace f4m_141d01da0

// @f4 0x141d01da0
// BSTArrayIterator<BSCombinedTriShape::WorldData>::operator++   bstarray.inl:1729
namespace f4m_141d01db0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* BSTArrayIterator_op_increment(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace f4m_141d01db0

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

// @f4 0x141d01e10
// BSCombinedTriShape::TextureFileNameArray::`scalar deleting destructor'
namespace f4m_141d01e20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSCombinedTriShape_TextureFileNameArray_dtor(void*, int);

void* BSCombinedTriShape_TextureFileNameArray_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSCombinedTriShape_TextureFileNameArray_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d01e20

// @f4 0x141d01e90
// BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141d01ea0 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141d01ea0

// @f4 0x141d01ef0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141d01f00 {
uint64_t BSTArray_ConstructItems(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_Add_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0xf0));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_141d01f00

// @f4 0x141d01f60
// BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d01f70 {
struct BSGraphics_Texture;  // BSGraphics::Texture

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSGraphics_TexturePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSGraphics_Texture*));
}
}   // namespace f4m_141d01f70

// @f4 0x141d01fa0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d01fb0 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSCombinedTriShape_WorldDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace f4m_141d01fb0

// @f4 0x141d01fe0
// BSStaticArray<unsigned int>::AllocateElements   bsstaticarray.h:78
namespace f4m_141d01ff0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void MemoryManager_UpdateInitState(void*,int*);
void* MemoryManager_Allocate(void*,size_t,uint32_t,bool);

struct ArrayOwner_141d01ff0
{
    void* data;
    uint32_t count;
};

void BSStaticArray_AllocateElements(ArrayOwner_141d01ff0* owner)
{
    uint32_t count = owner->count;
    if (count != 0)
    {
        uint64_t bytes = (uint64_t)count << 2;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((void*)&DAT_1438cc980, &DAT_1438cce00);
        owner->data = MemoryManager_Allocate((void*)&DAT_1438cc980, bytes, 0, false);
    }
    else
    {
        owner->data = 0;
    }
}
}   // namespace f4m_141d01ff0

// @f4 0x141d02050
// BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d02060 {
struct BSGraphics_Texture;  // BSGraphics::Texture

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_TexturePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d02060

// @f4 0x141d02080
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d02090 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSCombinedTriShape_WorldDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d02090

// @f4 0x141d020b0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141d020c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

struct __declspec(align(16)) NiMatrix3 {
    float rows[3][4];
};
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};
struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO), radius(0.0f) {}
};

class BSCombinedTriShape {
public:
    struct WorldData {
        NiTransform local, world, previousWorld;
        NiBound localBound, worldBound;
        unsigned char remainingData[16];
        WorldData() {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141d020c0
void BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    BSCombinedTriShape::WorldData* next = static_cast<BSCombinedTriShape::WorldData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSCombinedTriShape::WorldData;
}
}   // namespace f4m_141d020c0

// @f4 0x141d02160
// BSStaticArray<unsigned int>::ConstructElements   bsstaticarray.h:104
namespace f4m_141d02170 {
// Does nothing (an empty override or callback).
void BSStaticArray_ConstructElements()
{
}
}   // namespace f4m_141d02170

// @f4 0x141d02170
// BSStaticArray<unsigned int>::DeallocateElements   bsstaticarray.h:95
namespace f4m_141d02180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_DeallocateElements(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141d02180

// @f4 0x141d02200
// BSCombinedTriShape::GetRTTI   bscombinedtrishape.h:92
namespace f4m_141d02210 {
class NiRTTI;
class BSCombinedTriShape;
extern const NiRTTI BSCombinedTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSCombinedTriShape_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSCombinedTriShape_GetRTTI(const BSCombinedTriShape*)
{
    return &BSCombinedTriShape_ms_RTTI;
}
}   // namespace f4m_141d02210

// @f4 0x141d02210
// BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141d02220 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141d02220 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_141d02220::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace f4m_141d02220

// @f4 0x141d02250
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141d02260 {
// BSTArray_InitialReserve_2: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 240-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141d02260 {
    void BSTArray_InitialReserve_2(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_141d02260::BSTArray_InitialReserve_2(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 240);
}
}   // namespace f4m_141d02260

// @f4 0x141d02290
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_141d022a0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of physics records.  src: reasoned name
class PhysicsRecordArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

void BSTArray_ConstructDefaultItems(PhysicsRecordArray* array, uint32_t first, uint32_t last);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

bool BSTArray_InitialSetup(PhysicsRecordArray* array, uint32_t capacity, uint32_t size)
{
    uint32_t reserveSize = size;
    if (capacity > size)
        reserveSize = capacity;

    array->base.size = 0;
    HeapAllocatorFunctor allocator(array);
    bool allocated = BSTArrayBase_InitialReserve(&array->base, allocator, reserveSize, 240);
    if (allocated && size)
    {
        BSTArray_ConstructDefaultItems(array, 0, size);
        array->base.size = size;
    }
    return allocated;
}
}   // namespace f4m_141d022a0

// @f4 0x141d02320
// BSCombinedTriShape::IsBSCombinedTriShape   bscombinedtrishape.h:113
namespace f4m_141d02330 {
class BSCombinedTriShape;

BSCombinedTriShape* BSCombinedTriShape_IsBSCombinedTriShape(BSCombinedTriShape* self)
{
    return self;
}
}   // namespace f4m_141d02330

// @f4 0x141d02330
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_141d02340 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141d02340

// @f4 0x141d02340
// BSTSmartPointerIntrusiveRefCount<BSCombinedTriShape::TextureFileNameArray>::Release   bstsmartpointer.h:428
namespace f4m_141d02350 {
class MemoryManager;

struct ReferencedResourceStorag141d02350 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSCombinedTriShape_TextureFileNameArray_dtor(ReferencedResourceStorag141d02350* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_141d02350(ReferencedResourceStorag141d02350* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSCombinedTriShape_TextureFileNameArray_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_141d02350

// @f4 0x141d023b0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141d023c0 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSCombinedTriShape_WorldDataArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace f4m_141d023c0

// @f4 0x141d02410
// BSStaticArray<unsigned int>::SetSize   bsstaticarray.h:142
namespace f4m_141d02420 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void BSStaticArray_AllocateElements(Object*);

void BSStaticArray_SetSize(Object* apThis, unsigned int auiArg1)
{
	if ((unsigned int)auiArg1 != apThis->u8)
	{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	}
	apThis->u8 = (unsigned int)auiArg1;
	BSStaticArray_AllocateElements(apThis);
	}
}
}   // namespace f4m_141d02420

// @f4 0x141d02490
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141d024a0 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

class BSCombinedTriShape
{
public:
    // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
    struct WorldData
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141d024a0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_141d024a0

// @f4 0x142af5a40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142af5a50 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142af5a50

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

// @f4 0x142bfec50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bfec60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfec60
