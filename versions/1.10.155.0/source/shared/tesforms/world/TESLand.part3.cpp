#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include <math.h>

// @f4 0x14039ddb0
// TESObjectLAND::AdjustTextureArrays   tesland.cpp:3739
namespace f4m_14039ddc0 {
class TESGrass;
class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};
class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void* block);
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned*);
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();
};
class TESObjectLAND {
public:
    struct LoadedLandData {
        class NiNode* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][289][3];
        signed char pNormals[4][289][3];
        struct SavedShapes : BSTArrayHeapAllocator, BSTArrayBase {} SaveLoadHfDataA;
        class BSTriShape* spGeom[4];
        class BSTriShape* spBorder;
        struct { float x, y; } HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX, iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };
    char formAndCell[0x28];
    unsigned char Data[8];
    class TESObjectCELL* pParentCell;
    class QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;
    static void RemoveTextureFromArrays(unsigned char, unsigned short, LoadedLandData*, bool);
    void SetNewDefaultTexture(unsigned char, unsigned short);
    float GetTexturePercent(unsigned char block, unsigned short vertex, unsigned short index) {
        float percent = 0.0f;
        if (block < 4 && vertex < 289 && index < 12 && pLoadedData)
            percent = pLoadedData->pPercentArrays[block][vertex][index] / 255.0f;
        return percent;
    }
    void AdjustTextureArrays();
};

// src: PC_PDB_2019 0x14039ddc0
void TESObjectLAND::AdjustTextureArrays() {
    const unsigned short verticesPerBlock = 17 * 17;
    const unsigned short layersPerBlock = 12;
    const unsigned char numBlocks = 4;
    const float inverseVertexCount = 1.0f / verticesPerBlock;
    const float minimumCoverage = 0.001f;
    const float grassPenalty = 1000.0f;
    const float unusedDefault = -2000.0f;
    if (!pLoadedData) return;
    for (unsigned char block = 0; block < numBlocks; ++block) {
        for (unsigned short tex = 0; tex < layersPerBlock; ++tex) {
            if (pLoadedData->pQuadTextureArray[block][tex]) {
                float total = 0.0f;
                if (block < numBlocks && tex < layersPerBlock && pLoadedData) {
                    for (unsigned short vertex = 0; vertex < verticesPerBlock; ++vertex)
                        total += GetTexturePercent(block, vertex, tex);
                }
                const float meanCoverage = total * inverseVertexCount;
                if (meanCoverage < minimumCoverage)
                    pLoadedData->pQuadTextureArray[block][tex] = 0;
            }
        }
        unsigned short count = layersPerBlock;
        for (unsigned short tex = 0; tex < count; ++tex) {
            while (!pLoadedData->pQuadTextureArray[block][tex] && tex < count) {
                RemoveTextureFromArrays(block, tex, pLoadedData, true);
                --count;
            }
        }
        MemoryManager* memory = MemoryManager::GetSingleton();
        const size_t textureSlots = count + 1;
        const size_t bytes = textureSlots * sizeof(float);
        float* usage = static_cast<float*>(memory->GetThreadScrapHeap()->Allocate(bytes, 8));
        memset(usage, 0, bytes);
        for (unsigned short vertex = 0; vertex < verticesPerBlock; ++vertex) {
            float sum = 0.0f;
            for (unsigned short tex = 0; tex < count; ++tex) {
                float percent = GetTexturePercent(block, vertex, tex);
                usage[tex] += percent;
                sum += percent;
            }
            if (sum < 1.0f) {
                const float defaultPercent = 1.0f - sum;
                usage[count] += defaultPercent;
            }
        }
        const unsigned short noTexture = 0xffff;
        unsigned short best = noTexture;
        TESLandTexture* texture = block < numBlocks && pLoadedData ? pLoadedData->pDefQuadTexture[block] : 0;
        BSSimpleList<TESGrass*>* grass = texture ? texture->GetGrassList() : 0;
        float bestScore = usage[count];
        const float defaultMean = bestScore * inverseVertexCount;
        if (defaultMean < minimumCoverage) bestScore = unusedDefault;
        else {
            bool defaultHasGrass = grass && grass->m_item;
            bestScore -= defaultHasGrass ? grassPenalty : 0.0f;
        }
        for (unsigned short tex = 0; tex < count; ++tex) {
            TESLandTexture* layer = block < numBlocks && tex < layersPerBlock && pLoadedData ? pLoadedData->pQuadTextureArray[block][tex] : 0;
            BSSimpleList<TESGrass*>* layerGrass = layer ? layer->GetGrassList() : 0;
            const bool layerHasGrass = layerGrass && layerGrass->m_item;
            const float penalty = layerHasGrass ? grassPenalty : 0.0f;
            float score = usage[tex] - penalty;
            if (score > bestScore) {
                bestScore = score;
                best = tex;
            }
        }
        if (best != noTexture) SetNewDefaultTexture(block, best);
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(usage);
    }
}
}   // namespace f4m_14039ddc0

// @f4 0x14039e280
// TESObjectLAND::SetNewDefaultTexture   tesland.cpp:3864
namespace f4m_14039e290 {
class TESLandTexture;
class TESObjectCELL;

// src: PC_PDB_2019 (TESChildCell: an interface with a vtable, 8 bytes)
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 (TESObjectLAND : TESForm, TESChildCell; 0x48 bytes)
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    // src: reasoned layout of the loaded data (only the quad texture tables and the per-vertex alphas are used here)
    struct LoadedLandData
    {
        unsigned char ucPad0000[0x1230];
        unsigned char ucQuadTextureAlpha[4][289][12];     // 0x1230
        unsigned char ucPad4860[0x63c0 - 0x4860];
        TESLandTexture* pDefQuadTexture[4];               // 0x63c0
        TESLandTexture* pQuadTextureArray[4][12];         // 0x63e0
    };

    void SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex);

    // src: reasoned name (one vertex's alpha of a quad texture, 0..1; 0 when out of range or unloaded)
    float GetQuadTextureAlpha(unsigned char acBlock, unsigned short asVertex, unsigned short asTexture) const
    {
        float fAlpha = 0.0f;
        if (asVertex < 289 && asTexture < 12 && pLoadedData)
            fAlpha = pLoadedData->ucQuadTextureAlpha[acBlock][asVertex][asTexture] * (1.0f / 255.0f);
        return fAlpha;
    }

    unsigned char Data[8];          // 0x28 OBJ_LAND (not used here)
    TESObjectCELL* pParentCell;     // 0x30
    void* spQueuedTextures;         // 0x38 NiPointer<QueuedFile> (not used here)
    LoadedLandData* pLoadedData;    // 0x40
};

// src: PC_PDB_2019 0x14039e290
void TESObjectLAND::SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex)
{
    if (acBlock < 4 && asNewDefaultIndex < 12 && pLoadedData)
    {
        TESLandTexture* pOldDefault = pLoadedData->pDefQuadTexture[acBlock];
        pLoadedData->pDefQuadTexture[acBlock] = pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex];
        pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex] = pOldDefault;
        for (unsigned short i = 0; i < 289; ++i)
        {
            float fTotal = 0.0f;
            for (unsigned short j = 0; j < 12; ++j)
                fTotal += GetQuadTextureAlpha(acBlock, i, j);
            float fNewAlpha = 1.0f - fTotal;
            if (fNewAlpha < 0.0f)
                fNewAlpha = 0.0f;
            pLoadedData->ucQuadTextureAlpha[acBlock][i][asNewDefaultIndex] = (unsigned char)(fNewAlpha * 255.0f);
        }
    }
}
}   // namespace f4m_14039e290

// @f4 0x1403a18e0
// TESObjectLAND::Attach3D   tesland.cpp:2837
namespace f4m_1403a18f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t tlsIndex);

extern __declspec(thread) int32_t etMemContextS;

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3& operator=(const NiPoint3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

extern void* tes_f;
extern void* DAT_1458d0aa8;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern NiPoint3 NiPoint3_ZERO;
extern void UpdateGrassVisibility();

struct TESObjectLAND;
struct TESObjectCELL;
struct NiAVObject;
struct hknpBSMaterialProperties;

struct HeightBounds {
    float minZ;
    float maxZ;
};

struct NiUpdateData {
    float time;
    uint32_t pad04;
    void* camera;
    uint32_t flags10;
    uint32_t flags14;
    uint32_t flags18;

    NiUpdateData() : time(0.0f), camera(0), flags10(0), flags14(0), flags18(0) {}
};

struct LandCallback {
    void (*callback)();
    TESObjectCELL* cell;
};

extern bool TES_IsCellLoaded(void* manager, TESObjectCELL* cell, bool flag);
extern void* TESObjectCELL_GetChildNode(TESObjectCELL* cell, uint32_t index);
extern bool TESForm_IsCreated(TESObjectLAND* land);
extern void* TESObjectLAND_GetMainTexture(TESObjectLAND* land, uint8_t quad, uint16_t vert);
extern void TESObjectLAND_UpdateCullState(TESObjectLAND* land);
extern void TESObjectLAND_GetMinMaxBlockHeight(TESObjectLAND* land, HeightBounds* outBounds, uint32_t quad);
extern void TESObjectLAND_CreateCellHfCollision(TESObjectLAND* land, void* unk, uint16_t* materialIds, hknpBSMaterialProperties* props, uint32_t count, bool flag);
extern void TESObjectLAND_MakeLandTriStrips(TESObjectLAND* land, uint8_t quad);
extern uint32_t TESLandTexture_GetHavokMaterialType(void* textureSet);
extern int32_t TESObjectCELL_GetDataX(TESObjectCELL* cell);
extern int32_t TESObjectCELL_GetDataY(TESObjectCELL* cell);
extern NiAVObject* TESObjectCELL_Get3D(TESObjectCELL* cell);
extern void NiAVObject_Update(NiAVObject* object, NiUpdateData* updateData);
extern uint16_t bhkUtilFunctions_AddTagForMaterial(hknpBSMaterialProperties* props, uint32_t materialId);
extern void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(void* manager, void* obj);
extern void BSPreCulledObjects_UpdateIDto3DMap(uint32_t formId, NiAVObject* node);
extern void BSPreCulledObjects_AddVisibilityCallBackForID(uint32_t formId, const LandCallback* cb);
extern void BSPreCulledObjects_AddVisibilityCallBackForObj(void* obj, const LandCallback* cb);

struct AllocContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previous;
    }
};

struct hkMemoryAllocator {
    virtual void VFunc00() = 0;
    virtual void* BlockAlloc(int32_t numBytes) = 0;
};

struct hkMemoryRouter {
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
    hkMemoryAllocator* heap;
};

struct hkReferencedObject {
    virtual void VFunc00() {}
    virtual void VFunc08() {}
    virtual void VFunc10() {}
    virtual void DeleteThisAndDeallocate() {}

    union {
        struct {
            uint16_t referenceCount;
            uint16_t memSizeAndFlags;
        };
        long refCountAndFlags;
    };

    hkReferencedObject() {
        referenceCount = 1;
        memSizeAndFlags = 0xffff;
    }

    void RemoveReference() {
        if (memSizeAndFlags != 0) {
            long oldVal;
            union {
                struct {
                    uint32_t refCount : 16;
                    uint32_t flags : 16;
                };
                long raw;
            } nextVal;
            do {
                oldVal = refCountAndFlags;
                nextVal.raw = oldVal;
                nextVal.refCount = nextVal.refCount - 1;
            } while (_InterlockedCompareExchange(&refCountAndFlags, nextVal.raw, oldVal) != oldVal);
            if (nextVal.refCount == 0) {
                DeleteThisAndDeallocate();
            }
        }
    }
};

struct hkArrayBase {
    void* data;
    uint32_t size;
    uint32_t capacityAndFlags;

    hkArrayBase() : data(0), size(0), capacityAndFlags(0x80000000u) {}
};

struct hknpBSMaterialProperties : hkReferencedObject {
    hkArrayBase materials;

    hknpBSMaterialProperties() {}
};

struct BSMultiBoundShape {
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc98() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc178() = 0;
    virtual void SetCenter(const NiPoint3& center) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiPoint3 center;
    uint32_t pad2C;
    NiPoint3 halfExtents;
};

struct BSMultiBound {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSMultiBoundShape* shape;
};

struct NiAVObject {
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual NiAVObject* GetMultiBoundNode() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc98() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc160() = 0;
    virtual void SetAppCulled(bool culled) = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc178() = 0;
    virtual void VFunc180() = 0;
    virtual void VFunc188() = 0;
    virtual void VFunc190() = 0;
    virtual void VFunc198() = 0;
    virtual void VFunc1A0() = 0;
    virtual void VFunc1A8() = 0;
    virtual void VFunc1B0() = 0;
    virtual void VFunc1B8() = 0;
    virtual void VFunc1C0() = 0;
    virtual void VFunc1C8() = 0;
    virtual void VFunc1D0() = 0;
    virtual void VFunc1D8() = 0;
    virtual void VFunc1E0() = 0;
    virtual void VFunc1E8() = 0;
    virtual void VFunc1F0() = 0;
    virtual void VFunc1F8() = 0;
    virtual void VFunc200() = 0;
    virtual void VFunc208(bool flag, void* shape) = 0;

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
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint8_t flags;
    uint8_t pad109;
    uint16_t pad10A;
    uint32_t pad10C;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** children;
    uint16_t maxChildren;
    uint16_t numChildren;
    uint32_t pad134;
    uint64_t unk138;
    BSMultiBound* multiBound;

    void Update() {
        NiUpdateData updateData;
        NiAVObject_Update(this, &updateData);
    }
};

struct TESObjectCELL {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formId;

    NiAVObject* GetLandNode() {
        NiAVObject* cellNode = TESObjectCELL_Get3D(this);
        if (cellNode && 2 < cellNode->numChildren) {
            return cellNode->children[2];
        }
        return 0;
    }
};

struct LoadedLandData {
    NiAVObject* quadNodes[4];          // +0x0000
    NiPoint3 vertexPositions[4][289];  // +0x0020 .. +0x364F
    uint8_t vertexNormals[4][289][3];  // +0x3650 .. +0x43DB
    uint8_t vertexColors[4][289][3];   // +0x43DC .. +0x5167
    float vertexHeights[4][289];       // +0x5168 .. +0x6377
    uint64_t unk6378;
    uint64_t unk6380;
    uint64_t unk6388;
    void* quadShapes[4];               // +0x6390
    void* defaultTextures[4];          // +0x63B0
    void* quadTextures[4][6];          // +0x63D0
    float quadMinMax[4][2];            // +0x6490
    uint64_t unk64B0;
    uint64_t unk64B8;
    uint64_t unk64C0;
    uint64_t unk64C8;
    uint64_t unk64D0;
    uint64_t unk64D8;
    uint64_t unk64E0;
    uint64_t unk64E8;
    uint64_t unk64F0;
    uint64_t unk64F8;
    uint64_t unk6500;
    uint64_t unk6508;
    uint64_t unk6510;
    uint64_t unk6518;
    uint64_t unk6520;
    uint64_t unk6528;
    uint64_t unk6530;
    uint64_t unk6538;
    uint64_t unk6540;
    uint64_t unk6548;
    uint64_t unk6550;
    uint64_t unk6558;
    int32_t coordX;                    // +0x6560
    int32_t coordY;                    // +0x6564
};

struct TESObjectLAND {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formId;             // +0x14
    uint64_t unk18;
    uint64_t unk20;
    uint32_t landFlags;          // +0x28
    uint32_t pad2C;
    TESObjectCELL* parentCell;   // +0x30
    uint64_t unk38;
    LoadedLandData* loadedData;  // +0x40

    bool IsFlag10() const {
        return ((landFlags >> 10) & 1) != 0;
    }

    int32_t GetCoordX() const {
        if (loadedData) {
            return loadedData->coordX;
        }
        return parentCell ? TESObjectCELL_GetDataX(parentCell) : 0;
    }

    int32_t GetCoordY() const {
        if (loadedData) {
            return loadedData->coordY;
        }
        return parentCell ? TESObjectCELL_GetDataY(parentCell) : 0;
    }

    void TESObjectLAND_Attach3D(bool createPhysics);
};

void TESObjectLAND::TESObjectLAND_Attach3D(bool createPhysics) {
    if (!loadedData) {
        return;
    }

    AllocContextScope allocScope;
    allocScope.Enter(0x69);

    if (!parentCell || !TESObjectCELL_Get3D(parentCell)) {
        allocScope.Leave();
        return;
    }

    if (TESForm_IsCreated(this) && !IsFlag10()) {
        if (TES_IsCellLoaded(tes_f, parentCell, true)) {
            void* obj = TESObjectCELL_GetChildNode(parentCell, 2);
            BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(DAT_1458d0aa8, obj);
            LandCallback cb;
            cb.callback = &UpdateGrassVisibility;
            cb.cell = parentCell;
            BSPreCulledObjects_AddVisibilityCallBackForObj(obj, &cb);
        }
    } else {
        uint32_t targetId = IsFlag10() ? parentCell->formId : formId;
        NiAVObject* landNode = parentCell->GetLandNode();
        BSPreCulledObjects_UpdateIDto3DMap(targetId, landNode);
        LandCallback cb;
        cb.callback = &UpdateGrassVisibility;
        cb.cell = parentCell;
        BSPreCulledObjects_AddVisibilityCallBackForID(targetId, &cb);
    }

    hknpBSMaterialProperties* materialProperties = 0;
    if (createPhysics) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* mem = router->heap->BlockAlloc(sizeof(hknpBSMaterialProperties));
        materialProperties = mem ? new (mem) hknpBSMaterialProperties() : 0;
    }

    if (!loadedData->quadNodes[0]) {
        bool savedAppCulled[4];
        memset(savedAppCulled, 0, sizeof(savedAppCulled));
        HeightBounds totalBounds = { FLT_MAX, -FLT_MAX };
        void* quadShapes[4];
        uint16_t materialIds[4][289];

        for (uint8_t quad = 0; quad < 4; ++quad) {
            NiAVObject* landNode = parentCell->GetLandNode();
            loadedData->quadNodes[quad] = landNode ? landNode->children[quad] : 0;
            if (loadedData->quadNodes[quad]) {
                savedAppCulled[quad] = (loadedData->quadNodes[quad]->flags & 1) != 0;
                loadedData->quadNodes[quad]->SetAppCulled(true);
                TESObjectLAND_MakeLandTriStrips(this, quad);
                quadShapes[quad] = loadedData->quadShapes[quad];
                loadedData->quadNodes[quad]->VFunc208(false, quadShapes[quad]);

                if (createPhysics) {
                    for (uint16_t vert = 0; vert < 289; ++vert) {
                        void* texSet = TESObjectLAND_GetMainTexture(this, quad, vert);
                        uint32_t matId = 0;
                        if (texSet) {
                            matId = TESLandTexture_GetHavokMaterialType(texSet);
                        }
                        materialIds[quad][vert] = bhkUtilFunctions_AddTagForMaterial(materialProperties, matId);
                    }
                }

                BSMultiBoundShape* quadShape = loadedData->quadNodes[quad]->multiBound->shape;
                HeightBounds quadBounds;
                TESObjectLAND_GetMinMaxBlockHeight(this, &quadBounds, quad);
                quadShape->halfExtents.x = 1024.0f;
                float maxZ = quadBounds.maxZ;
                float minZ = quadBounds.minZ;
                NiPoint3& quadHalfExtents = quadShape->halfExtents;
                quadHalfExtents = NiPoint3(quadHalfExtents.x, 1024.0f, (maxZ - minZ) * 0.5f);

                NiPoint3 center = NiPoint3_ZERO;
                float baseX = static_cast<float>(GetCoordX() * 4096) + 1024.0f;
                center.x = baseX + static_cast<float>((static_cast<int32_t>(quad) % 2) * 2048);
                float baseY = static_cast<float>(GetCoordY() * 4096) + 1024.0f;
                center.y = baseY + static_cast<float>((quad >> 1) * 2048);
                center.z = (maxZ + minZ) * 0.5f;
                quadShape->SetCenter(center);

                if (totalBounds.minZ > minZ) {
                    totalBounds.minZ = minZ;
                }
                if (totalBounds.maxZ < maxZ) {
                    totalBounds.maxZ = maxZ;
                }
            }
        }

        NiAVObject* cellNode = TESObjectCELL_Get3D(parentCell);
        NiAVObject* boundNode = cellNode->GetMultiBoundNode();
        if (boundNode) {
            BSMultiBoundShape* shape = boundNode->multiBound->shape;
            HeightBounds cellBounds = totalBounds;
            float maxZ = cellBounds.maxZ + 4096.0f;
            NiPoint3& cellHalfExtents = shape->halfExtents;
            cellHalfExtents = NiPoint3(cellHalfExtents.x, shape->halfExtents.y, (maxZ - cellBounds.minZ) * 0.5f);
            NiPoint3 center;
            center.x = shape->center.x;
            center.y = shape->center.y;
            center.z = (cellBounds.minZ + maxZ) * 0.5f;
            shape->SetCenter(center);
        }

        if (createPhysics) {
            TESObjectLAND_CreateCellHfCollision(this, 0, &materialIds[0][0], materialProperties, 0x484, false);
        }

        landFlags |= 8;

        for (uint32_t quad = 0; quad < 4; ++quad) {
            if (loadedData->quadNodes[quad] != 0) {
                NiAVObject* const& quadNode = loadedData->quadNodes[quad];
                quadNode->SetAppCulled(savedAppCulled[quad]);
                NiUpdateData updateData;
                NiAVObject_Update(loadedData->quadNodes[quad], &updateData);
            }
        }
    }

    TESObjectLAND_UpdateCullState(this);

    if (createPhysics) {
        materialProperties->RemoveReference();
    }

    allocScope.Leave();
}
}   // namespace f4m_1403a18f0

// @f4 0x1403a3aa0
// TESObjectLAND::GetMinMaxBlockHeight   tesland.cpp:5237
namespace f4m_1403a3ab0 {
class NiPoint2
{
public:
    NiPoint2() throw() {}
    float x;
    float y;
};

class TESWorldSpace
{
public:
    float GetDefaultLandHeight() throw();
};

class TESObjectCELL
{
public:
    char pad00[0x40];
    uint32_t flags;                     // 0x40
    char pad44[0xc8 - 0x44];
    TESWorldSpace* pWorldSpace;         // 0xc8
};

class LoadedLandData
{
public:
    char pad00[0x20];
    float fHeights[16 * 0x121];         // 0x20
    char pad_after[0x6568 - 0x20 - 16 * 0x121 * 4];
    float fOffset;                      // 0x6568
};

extern const float DAT_142c56184;

class TESObjectLAND
{
public:
    NiPoint2 GetMinMaxBlockHeight(int iblock);

    char pad00[0x30];
    TESObjectCELL* pParentCell;         // 0x30
    char pad38[0x40 - 0x38];
    LoadedLandData* pLoadedData;    // 0x40
};

// src: PC_PDB_2019 0x1403a3ab0
NiPoint2 TESObjectLAND::GetMinMaxBlockHeight(int iblock)
{
    NiPoint2 result;
    result.x = 3.402823466e+38f;
    result.y = -3.402823466e+38f;
    if (iblock < 16)
    {
        for (int64_t i = 0; i < 0x121; ++i)
        {
            float fHeight;
            LoadedLandData* pData = pLoadedData;
            if (!pData)
            {
                fHeight = DAT_142c56184;
                TESObjectCELL* pCell = pParentCell;
                if (pCell && !(pCell->flags & 1) && pCell->pWorldSpace)
                    fHeight = pCell->pWorldSpace->GetDefaultLandHeight();
            }
            else
            {
                fHeight = pData->fHeights[iblock * 0x121 + i] + pData->fOffset;
            }
            if (result.x > fHeight)
                result.x = fHeight;
            if (fHeight > result.y)
                result.y = fHeight;
        }
    }
    return result;
}
}   // namespace f4m_1403a3ab0

// @f4 0x1403a3b60
// TESObjectLAND::GetMinMaxLandHeight   tesland.cpp:5263
namespace f4m_1403a3b70 {
struct FloatPair_1403a3b70 {
    float min;                          
    float max;                          
};

struct Bounds_1403a3b70 {
    uint8_t unk00[0x63b8];              
    FloatPair_1403a3b70 extent;         
};

struct Child_1403a3b70 {
    uint8_t unk00[0x40];                
    uint8_t flags;                      
    uint8_t unk41[0x87];                
    void* unkc8;                        
};

struct Object_1403a3b70 {
    uint8_t unk00[0x28];                
    uint8_t flags;                      
    uint8_t unk29[7];                   
    Child_1403a3b70* child;             
    uint8_t unk38[8];                   
    Bounds_1403a3b70* bounds;           
};

extern float DAT_142c48d68;
extern float DAT_142c4b1f4;
extern float DAT_142c56184;

void TESObjectLAND_GetMinMaxBlockHeight(Object_1403a3b70* obj, FloatPair_1403a3b70* out, int index);
float TESWorldSpace_GetDefaultLandHeight(void* arg);

FloatPair_1403a3b70* TESObjectLAND_GetMinMaxLandHeight(Object_1403a3b70* obj, FloatPair_1403a3b70* out)
{
    if (!obj->bounds)
    {
        out->min = 3.4028234663852886e38f;
        out->max = -3.4028234663852886e38f;
        return out;
    }
    if (DAT_142c48d68 == obj->bounds->extent.min || DAT_142c4b1f4 == obj->bounds->extent.max)
    {
        if (obj->flags & 1)
        {
            for (int i = 0; i < 4; ++i)
            {
                FloatPair_1403a3b70 local;
                TESObjectLAND_GetMinMaxBlockHeight(obj, &local, i);
                if (local.min < obj->bounds->extent.min)
                    obj->bounds->extent.min = local.min;
                if (local.max > obj->bounds->extent.max)
                    obj->bounds->extent.max = local.max;
            }
        }
        else
        {
            float first = DAT_142c56184;
            Child_1403a3b70* firstChild = obj->child;
            if (firstChild && !(firstChild->flags & 1) && firstChild->unkc8)
                first = TESWorldSpace_GetDefaultLandHeight(firstChild->unkc8);
            float second = DAT_142c56184;
            Child_1403a3b70* secondChild = obj->child;
            if (secondChild && !(secondChild->flags & 1) && secondChild->unkc8)
                second = TESWorldSpace_GetDefaultLandHeight(secondChild->unkc8);
            FloatPair_1403a3b70 local;
            local.max = first;
            local.min = second;
            obj->bounds->extent = local;
        }
    }
    *out = obj->bounds->extent;
    return out;
}
}   // namespace f4m_1403a3b70

// @f4 0x1403a6390
// TESObjectLAND::InitDistantTextureBlending   tesland.cpp:5598
namespace f4m_1403a63a0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiPoint2 {
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
};
struct TexCoord {
  float x, y, z, w;
  TexCoord(const TexCoord &t) : x(t.x), y(t.y), z(t.z), w(t.w) {}
};
struct NiTexture {
  virtual ~NiTexture();
  virtual void DeleteThis();
  volatile long references;
  unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
  unsigned long DecRefCount() {
    unsigned long count = _InterlockedDecrement(&references);
    if (!count)
      DeleteThis();
    return count;
  }
};
struct TextureRef {
  NiTexture *ptr;
  void operator=(NiTexture *texture) {
    NiTexture *previous = ptr;
    if (previous != texture) {
      if (texture)
        texture->IncRefCount();
      ptr = texture;
      if (previous)
        previous->DecRefCount();
    }
  }
};
struct TerrainMaterial {
  char shaderParameters[0x158];
  TextureRef diffuse, normal, noise;
  TexCoord uv;
};
struct ShaderProperty {
  char propertyState[0x58];
  TerrainMaterial *material;
};
struct BSGeometry {
  char geometryState[0x138];
  ShaderProperty *shader;
};
struct SceneObject;
struct ObjectMethods {
  void *objectQueries[8];
  BSGeometry *(*asGeometry)(SceneObject *);
};
struct SceneObject {
  ObjectMethods *methods;
};
struct TerrainNode {
  char nodeState[0x128];
  SceneObject **children;
  unsigned short capacity, extent;
  SceneObject *childAt(unsigned short index) const {
    if (extent <= index)
      return 0;
    return children[index];
  }
};
struct LandData {
  TerrainNode *quadrants[4];
  char surfaceData[0x6540];
  int cellX, cellY;
};
struct TESObjectLAND {
  char formState[0x40];
  LandData *data;
};
struct TerrainBlock {
  char blockState[0x40];
  unsigned flags;
  unsigned levelState;
  short x, y;
};
struct TerrainTile {
  TerrainBlock *block;
};
struct TES;
struct WorldSpace;
struct TerrainManager;
extern NiPoint3 NiPoint3_ZERO;
extern NiPoint2 NiPoint2_ZERO;
extern TexCoord NiColorA_BLACK;
extern TES *tes_f;
extern NiTexture *DAT_146541ff8;
extern WorldSpace *TES_GetWorldSpace(TES *);
extern TerrainManager *TESWorldSpace_GetTerrainManager(WorldSpace *, bool);
extern TerrainTile *BGSTerrainManager_GetChunkForPoint(TerrainManager *, const NiPoint3 &, unsigned);
extern NiTexture *BGSTerrainChunk_GetTexture(TerrainTile *, unsigned);
extern NiTexture *BGSTerrainChunk_QNoiseTexture();
extern NiTexture *BGSTerrainChunk_QDetailNormalTexture();

void TESObjectLAND_InitDistantTextureBlending(TESObjectLAND *land) {
  NiPoint3 center = NiPoint3_ZERO;
  center.x = (land->data->cellX + 0.5f) * 4096.0f;
  center.y = (land->data->cellY + 0.5f) * 4096.0f;
  TerrainManager *manager =
      TES_GetWorldSpace(tes_f)
          ? TESWorldSpace_GetTerrainManager(TES_GetWorldSpace(tes_f), false)
          : 0;
  TerrainTile *tile = manager ? BGSTerrainManager_GetChunkForPoint(manager, center, 0) : 0;
  NiTexture *diffuse = tile ? BGSTerrainChunk_GetTexture(tile, 0) : 0;
  NiTexture *normal = BGSTerrainChunk_QNoiseTexture();
  NiTexture *noise = BGSTerrainChunk_QDetailNormalTexture();
  NiPoint2 offset = NiPoint2_ZERO;
  for (int i = 0; i < 4; ++i) {
    TerrainNode *node = land->data->quadrants[i];
    if (!node || !manager)
      continue;
    SceneObject *child = node->childAt(0);
    ShaderProperty *shader = child->methods->asGeometry(child)->shader;
    if (!shader)
      continue;
    TerrainMaterial *material = shader->material;
    if (material->diffuse.ptr && material->diffuse.ptr != DAT_146541ff8)
      continue;
    material->diffuse = diffuse;
    if (normal)
      material->normal = normal;
    else
      material->normal = DAT_146541ff8;
    if (noise)
      material->noise = noise;
    else
      material->noise = DAT_146541ff8;
    TexCoord uv = NiColorA_BLACK;
    switch (i) {
    case 0:
      offset = NiPoint2(0, 0);
      break;
    case 1:
      offset = NiPoint2(0.5f, 0);
      break;
    case 2:
      offset = NiPoint2(0, 0.5f);
      break;
    case 3:
      offset = NiPoint2(0.5f, 0.5f);
      break;
    }
    if (tile) {
      LandData *data = land->data;
      TerrainBlock *block = tile->block;
      float cx = static_cast<float>(data->cellX),
            cy = static_cast<float>(data->cellY);
      float scale = 1.0f / ((block->flags >> 21) & 0x3fcu);
      uv.x = (cx - block->x + offset.x) * scale;
      uv.y = (cy - block->y + offset.y) * scale;
      while (uv.x > 1)
        uv.x -= 1;
      while (uv.x < 0)
        uv.x += 1;
      while (uv.y > 1)
        uv.y -= 1;
      while (uv.y < 0)
        uv.y += 1;
      material->uv = uv;
    }
  }
}
}   // namespace f4m_1403a63a0

// @f4 0x1403a7180
// TESObjectLAND::LoadedLandData::InitSDM   tesland.cpp:5778
namespace f4m_1403a7190 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~AutoMemContext() throw() { etMemContextS = previous; }
};
static inline MemoryManager *GetMemoryManager() throw() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
static inline void *Allocate(size_t size) throw() {
  return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
}
template <class T> static inline T *AllocateArray(size_t count) throw() {
  return static_cast<T *>(Allocate(count * sizeof(T)));
}
class BGSTextureSet {
public:
  char data[0x350];
  BGSTextureSet() throw();
  static void *operator new(size_t size) throw() { return Allocate(size); }
};
class BGSMaterialType;
class TESLandTexture {
public:
  char form[0x20];
  BGSTextureSet *pTextureSet;
  char surfaceData[8];
  BGSMaterialType *pMaterialType;
  char rest[0x18];
  TESLandTexture() throw();
  static void *operator new(size_t size) throw() { return Allocate(size); }
};
class BGSDefaultObjectManager {
public:
  char form[0x10];
  unsigned iFormFlags;
  char objects[0xbc];
  BGSMaterialType *pDefaultMaterial;
  bool IsInitialized() const { return (iFormFlags >> 3) & 1; }
};
struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float a, float b) : x(a), y(b) {}
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct NiColorA {
  float r, g, b, a;
  NiColorA() throw() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
  NiColorA(float fr, float fg, float fb, float fa) throw()
      : r(fr), g(fg), b(fb), a(fa) {}
  static void *operator new[](size_t size) throw() { return Allocate(size); }
};
extern int BSsprintf(char *, size_t, const char *, ...) throw();
extern void BGSTextureSet_SetBGSTextureFilename(BGSTextureSet *, int, const char *) throw();
extern BGSDefaultObjectManager &BSTSingletonImplicit_QInstance() throw();
extern const char *DAT_1436e9738, *DAT_1436e9750, *DAT_1436e9768;
extern float DAT_1436e97b0;
extern unsigned short *DAT_1459d6b10;
extern NiPoint3 *DAT_1459d6b18[4];
extern float DAT_1459d6b38[4];
extern float DAT_1459d6b48[4];
extern NiColorA *DAT_1459d6b58;
extern NiPoint3 *DAT_1459d6b60;
extern NiPoint2 *DAT_1459d6b68;
extern unsigned char *DAT_1459d6b70;
extern TESLandTexture *DAT_1459d6b78;
extern BGSTextureSet *DAT_1459d6b80;
class TESObjectLAND {
public:
  class LoadedLandData {
  public:
    static void InitSDM() throw();
  };
};
// src: PC_PDB_2019 0x1403a7190
void TESObjectLAND::LoadedLandData::InitSDM() throw() {
  AutoMemContext context(0x69);
  if (!DAT_1459d6b78) {
    char strname[260];
    DAT_1459d6b80 = new BGSTextureSet;
    BSsprintf(strname, 260, "Landscape\\%s", DAT_1436e9738);
    BGSTextureSet_SetBGSTextureFilename(DAT_1459d6b80, 0, strname);
    BSsprintf(strname, 260, "Landscape\\%s", DAT_1436e9750);
    BGSTextureSet_SetBGSTextureFilename(DAT_1459d6b80, 1, strname);
    BSsprintf(strname, 260, "Landscape\\%s", DAT_1436e9768);
    BGSTextureSet_SetBGSTextureFilename(DAT_1459d6b80, 7, strname);
    DAT_1459d6b78 = new TESLandTexture;
    DAT_1459d6b78->pTextureSet = DAT_1459d6b80;
    if (BSTSingletonImplicit_QInstance().IsInitialized())
      DAT_1459d6b78->pMaterialType = BSTSingletonImplicit_QInstance().pDefaultMaterial;
    DAT_1459d6b10 = AllocateArray<unsigned short>(16 * 16 * 6);
    int index = 0;
    for (short y = 0; y < 16; ++y) {
      for (short x = 0; x < 16; ++x) {
        if ((x ^ y) & 1) {
          DAT_1459d6b10[index++] = (y + 1) * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x + 1;
          DAT_1459d6b10[index++] = y * 17 + x + 1;
          DAT_1459d6b10[index++] = (y + 1) * 17 + x + 1;
          DAT_1459d6b10[index++] = (y + 1) * 17 + x;
        } else {
          DAT_1459d6b10[index++] = (y + 1) * 17 + x + 1;
          DAT_1459d6b10[index++] = (y + 1) * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x + 1;
          DAT_1459d6b10[index++] = (y + 1) * 17 + x + 1;
        }
      }
    }
    float tiles = DAT_1436e97b0;
    if (tiles == 0.0f)
      tiles = 16.0f;
    float scale = 4.0f / tiles;
    DAT_1459d6b58 = new NiColorA[17 * 17];
    DAT_1459d6b60 = AllocateArray<NiPoint3>(17 * 17);
    DAT_1459d6b70 = AllocateArray<unsigned char>(17 * 17);
    DAT_1459d6b68 = AllocateArray<NiPoint2>(17 * 17);
    int vertex = 0;
    for (short y = 0; y < 17; ++y) {
      for (short x = 0; x < 17; ++x) {
        DAT_1459d6b58[vertex] = NiColorA(1.0f, 1.0f, 1.0f, 0.0f);
        NiPoint3 &normal = DAT_1459d6b60[vertex];
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 1.0f;
        DAT_1459d6b70[vertex] = 1;
        DAT_1459d6b68[vertex] = NiPoint2((float)x / scale, (float)y / scale);
        ++vertex;
      }
    }
    DAT_1459d6b38[0] = -2048.0f;
    DAT_1459d6b48[0] = -2048.0f;
    DAT_1459d6b38[1] = 0.0f;
    DAT_1459d6b48[1] = -2048.0f;
    DAT_1459d6b38[2] = -2048.0f;
    DAT_1459d6b48[2] = 0.0f;
    DAT_1459d6b38[3] = 0.0f;
    DAT_1459d6b48[3] = 0.0f;
    for (int quad = 0; quad < 4; ++quad) {
      DAT_1459d6b18[quad] = AllocateArray<NiPoint3>(17 * 17);
      int quadVertex = 0;
      for (short y = 0; y < 17; ++y) {
        for (short x = 0; x < 17; ++x) {
          NiPoint3 &point = DAT_1459d6b18[quad][quadVertex++];
          float fy = (float)(y * 128) + DAT_1459d6b48[quad];
          float fx = (float)(x * 128) + DAT_1459d6b38[quad];
          point.y = fy;
          point.z = -2048.0f;
          point.x = fx;
        }
      }
    }
  }
}
}   // namespace f4m_1403a7190

// @f4 0x1403a9240
// <lambda_1dca6b4ef4f64af8fa91de6574cafcae>::operator()   tesland.cpp:1033
namespace f4m_1403a9250 {
// addr: 0x1403a9250
// src: reasoned, PC_PDB_2019 0x1403a9250
// TESLand height loading lambda, accumulates deltas into the height grid and tracks min and max

struct LoadedLandData_1403a9250
{
    char pad00[0x20];
    float fHeights[0x18e6];   // 0x20
    float fMinHeight;         // 0x63b8
    float fMaxHeight;         // 0x63bc
};

class TESLand_1403a9250
{
public:
    char pad00[0x40];
    LoadedLandData_1403a9250* pLoadedData;   // 0x40
};

struct HeightLambda_1403a9250
{
    TESLand_1403a9250* pThis;   // 0x00
    uint32_t* puiIndex;         // 0x08
    float* pfHeight;            // 0x10
    const char** ppData;        // 0x18
    float* pfValue;             // 0x20

    void lambda_1dca6b4e_op_call(uint32_t auiCount) const;
};

void HeightLambda_1403a9250::lambda_1dca6b4e_op_call(uint32_t auiCount) const
{
    float* pDest = &pThis->pLoadedData->fHeights[*puiIndex];
    for (uint32_t i = 0; i < auiCount; ++i)
    {
        *pfHeight += (float)**ppData;
        ++*ppData;
        modff(*pfHeight, pfValue);
        *pfValue *= 8.0f;
        if (*pfValue < pThis->pLoadedData->fMinHeight)
            pThis->pLoadedData->fMinHeight = *pfValue;
        else if (*pfValue > pThis->pLoadedData->fMaxHeight)
            pThis->pLoadedData->fMaxHeight = *pfValue;
        pDest[i] = *pfValue;
    }
}
}   // namespace f4m_1403a9250
