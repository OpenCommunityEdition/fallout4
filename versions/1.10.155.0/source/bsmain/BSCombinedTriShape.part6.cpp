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

// @f4 0x141d02320
// BSCombinedTriShape::IsBSCombinedTriShape   bscombinedtrishape.h:113
namespace f4m_141d02330 {
class BSCombinedTriShape;

BSCombinedTriShape* BSCombinedTriShape_IsBSCombinedTriShape(BSCombinedTriShape* self)
{
    return self;
}
}   // namespace f4m_141d02330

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
