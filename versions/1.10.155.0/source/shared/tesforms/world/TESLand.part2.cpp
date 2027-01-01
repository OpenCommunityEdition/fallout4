#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include "Setting.h"

// @f4 0x14039ef30
// TESObjectLAND::OutputToFile   tesland.cpp:6090
namespace f4m_14039ef40 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const float DAT_142c56184;
extern const float DAT_1459d6b38[];
extern const float DAT_1459d6b48[];

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class DynamicMemoryManagementPol;

template <class Char, int Capacity, class Policy>
class BSStringT {
public:
    BSStringT() : text(nullptr), stringLength(0), capacity(0) {}

    bool Set(const Char* value, size_t length);
    Char* data() const { return text; }

    const Char* c_str() const { return text ? text : ""; }
    unsigned int length() const
    {
        return stringLength == 0xffff ? static_cast<unsigned int>(strlen(text)) : stringLength;
    }

private:
    Char* text;
    uint16_t stringLength;
    uint16_t capacity;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t offset) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);

    size_t Write(const void* buffer, size_t size)
    {
        const size_t count = DoWrite(buffer, size);
        position += count;
        return count;
    }

protected:
    virtual size_t DoRead(void* buffer, size_t size) = 0;
    virtual size_t DoWrite(const void* buffer, size_t size) = 0;

private:
    size_t position;
};

class NiFile : public NiBinaryStream {
public:
    enum OpenMode { kReadOnly, kWriteOnly, kAppend };
    operator bool() const override;
    void Seek(int64_t offset) override;
    virtual void Seek(int64_t offset, int origin);
    virtual size_t GetFileSize() const;

protected:
    size_t DoRead(void* buffer, size_t size) override;
    size_t DoWrite(const void* buffer, size_t size) override;

private:
    unsigned char fileState[0x160];
};

class BSFile : public NiFile {
public:
    BSFile(const char* fileName, OpenMode mode, size_t bufferSize, bool useArchive);
    ~BSFile() override;
    void Close();

private:
    unsigned char archiveState[0x40];
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void FormSlot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void FormSlot22();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual void FormSlot46();
    virtual void FormSlot47();
    virtual void FormSlot48();
    virtual void FormSlot49();
    virtual void FormSlot50();
    virtual void FormSlot51();
    virtual void FormSlot52();
    virtual void FormSlot53();
    virtual void FormSlot54();
    virtual void FormSlot55();
    virtual void FormSlot56();
    virtual void FormSlot57();
    virtual const char* GetFormEditorID() const;

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESWorldSpace : public TESForm {
public:
    float GetDefaultLandHeight();
};

class TESObjectCELL : public TESForm {
public:
    int GetDataX() const;
    int GetDataY() const;
    TESWorldSpace* GetWorldSpace() const { return (cellFlags & 1) ? nullptr : worldSpace; }

private:
    uint8_t cellComponents[0x20];
    uint16_t cellFlags;
    uint8_t cellData[0x86];
    TESWorldSpace* worldSpace;
};

class TESLandTexture : public TESForm {};

class TESObjectLAND : public TESForm {
public:
    void OutputToFile(const char* suffix);

private:
    enum { kBlockCount = 4, kBlockWidth = 17, kVertexCount = kBlockWidth * kBlockWidth, kTextureCount = 12 };

    struct LoadedLandData {
        uint8_t state[0x20];
        float vertexHeights[kBlockCount][kVertexCount];
        uint8_t textureWeights[kBlockCount][kVertexCount][kTextureCount];
        uint8_t geometryData[0x63e0 - 0x4860];
        TESLandTexture* textures[kBlockCount][kTextureCount];
        int gridX;
        int gridY;
        float baseHeight;
    };

    TESLandTexture* GetTexture(uint8_t block, uint16_t layer) const
    {
        if (block >= kBlockCount || layer >= kTextureCount || !loadedData)
            return nullptr;
        return loadedData->textures[block][layer];
    }

    void GetVertex(unsigned int block, int vertex, NiPoint3& point) const
    {
        if (!loadedData) {
            float height = DAT_142c56184;
            TESWorldSpace* world = parentCell ? parentCell->GetWorldSpace() : nullptr;
            if (world)
                height = world->GetDefaultLandHeight();
            point.x = 0.0f;
            point.y = 0.0f;
            point.z = height;
        } else {
            point.x = static_cast<float>((vertex % kBlockWidth) * 128) + DAT_1459d6b38[block];
            point.y = static_cast<float>((vertex / kBlockWidth) * 128) + DAT_1459d6b48[block];
            point.z = loadedData->vertexHeights[block][vertex];
            point.z += loadedData->baseHeight;
        }
    }

    float GetTexturePercent(uint8_t block, uint16_t vertex, uint16_t layer)
    {
        float weight = 0.0f;
        if (block < kBlockCount && vertex < kVertexCount && layer < kTextureCount && loadedData)
            weight = loadedData->textureWeights[block][vertex][layer] * (1.0f / 255.0f);
        return weight;
    }

    uint8_t landState[0x10];
    TESObjectCELL* parentCell;
    uint8_t cellState[8];
    LoadedLandData* loadedData;
};

static_assert(sizeof(BSFile) == 0x1b0, "BSFile layout");
static_assert(sizeof(TESForm) == 0x20, "TESForm layout");

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);
int FormatBSString(BSString* text, const char* format, ...);

inline int IsEmpty(const char* text)
{
    return !text || !*text;
}

// src: PC_PDB_2019 0x14039ef40
void TESObjectLAND::OutputToFile(const char* suffix)
{
    char fileName[260];
    const int suffixEmpty = IsEmpty(suffix);
    const int separatorEmpty = IsEmpty(suffix);
    TESObjectCELL* cell = parentCell;
    const uint32_t landID = formID;
    const uint32_t cellID = cell->formID;
    FormatTextBuffer(fileName, sizeof(fileName), "Land_%08X_%08X_%d_%d%s%s.txt", cellID, landID,
                     cell->GetDataX(), cell->GetDataY(), (separatorEmpty & 0xff) == 0 ? "_" : "",
                     (suffixEmpty & 0xff) == 0 ? suffix : "");
    BSFile file(fileName, NiFile::kWriteOnly, 10240, false);
    BSString text;
    // The export owns the string buffer until the file has closed.
    char* buffer;

    for (uint8_t block = 0; block < kBlockCount; ++block) {
        text.Set("----------------------------------------\n", 0);
        file.Write(text.c_str(), text.length());
        const unsigned int blockNumber = block;
        FormatBSString(&text, "----------------Block %u----------------\n", blockNumber);
        file.Write(text.c_str(), text.length());
        text.Set("----------------------------------------\n", 0);
        file.Write(text.c_str(), text.length());
        text.Set("-----Textures-----\n", 0);
        file.Write(text.c_str(), text.length());

        for (uint16_t layer = 0; layer < kTextureCount; ++layer) {
            TESLandTexture* texture = GetTexture(block, layer);
            if (texture) {
                const uint32_t textureID = texture->formID;
                FormatBSString(&text, "%u: %08x '%s'\n", layer, textureID, texture->GetFormEditorID());
                file.Write(text.c_str(), text.length());
            } else {
                FormatBSString(&text, "%u:\n", layer);
                file.Write(text.c_str(), text.length());
            }
        }

        text.Set("-----Vertices-----\n", 0);
        file.Write(text.c_str(), text.length());
        for (uint16_t row = 0; row < kBlockWidth; ++row) {
            FormatBSString(&text, "%02u:", row);
            file.Write(text.c_str(), text.length());
            const int rowBase = row * kBlockWidth;
            for (uint16_t column = 0; column < kBlockWidth; ++column) {
                NiPoint3 point;
                GetVertex(blockNumber, rowBase + column, point);
                FormatBSString(&text, " %04.02f", point.z);
                file.Write(text.c_str(), text.length());
            }
            FormatBSString(&text, "\n");
            file.Write(text.c_str(), text.length());
        }

        text.Set("-----Texture percents-----\n", 0);
        file.Write(text.c_str(), text.length());
        for (uint16_t row = 0; row < kBlockWidth; ++row) {
            for (uint16_t column = 0; column < kBlockWidth; ++column) {
                FormatBSString(&text, "%02u, %02u:", row, column);
                file.Write(text.c_str(), text.length());
                for (uint16_t layer = 0; layer < kTextureCount; ++layer) {
                    FormatBSString(&text, " %04.02f", GetTexturePercent(block, column + row * kBlockWidth, layer));
                    file.Write(text.c_str(), text.length());
                }
                FormatBSString(&text, "\n");
                file.Write(text.c_str(), text.length());
            }
        }
        FormatBSString(&text, "\n");
        buffer = text.data();
        file.Write(buffer ? buffer : "", text.length());
    }
    file.Close();
    if (buffer)
        MemoryManager::GetSingleton()->Deallocate(buffer, false);
}
}   // namespace f4m_14039ef40

// @f4 0x1403a08e0
// TESObjectLAND::LoadVertices   tesland.cpp:1339
namespace f4m_1403a08f0 {
extern __declspec(thread) int etMemContextS;
extern uint8_t TES_bLoadingMenuOpen;

class TESObjectLAND;
class TESObjectCELL;
class QueuedFile;

extern "C" TESFile* TESForm_GetFile(void*, int);
bool TESObjectLAND_CreateLandscape(TESObjectLAND*);
bool TESObjectLAND_LoadVerticesIntoArrays(TESObjectLAND*);
void TESObjectLAND_Attach3D(TESObjectLAND*, bool);

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

struct OBJ_LAND
{
    unsigned int iFlags;
};

struct LoadedLandData
{
    void* ppMesh[4];
};

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;

    bool TESObjectLAND_LoadVertices(bool abLoad3D, bool abCreateHavokData);
};

struct TlsGuard
{
    int saved;
    TlsGuard() : saved(etMemContextS) { etMemContextS = 0x69; }
    ~TlsGuard() { etMemContextS = saved; }
};

bool TESObjectLAND::TESObjectLAND_LoadVertices(bool abLoad3D, bool abCreateHavokData)
{
    TlsGuard guard;
    if (TES_bLoadingMenuOpen != 0)
    {
        abLoad3D = false;
    }

    if ((Data.iFlags & 8) != 0)
    {
        if (pLoadedData->ppMesh[0] == 0)
        {
            if (abLoad3D)
            {
                TESObjectLAND_Attach3D(this, abCreateHavokData);
            }
        }
    }
    else if (((uint8_t)(Data.iFlags >> 10) & 1) != 0 || ((Data.iFlags & 0x27) != 0 && TESForm_GetFile(this, -1) != 0))
    {
        TESObjectLAND_CreateLandscape(this);
        bool result = TESObjectLAND_LoadVerticesIntoArrays(this);
        Data.iFlags |= 8;
        if (abLoad3D)
        {
            TESObjectLAND_Attach3D(this, abCreateHavokData);
        }
        return result;
    }
    else
    {
        TESObjectLAND_CreateLandscape(this);
        if (abLoad3D)
        {
            TESObjectLAND_Attach3D(this, abCreateHavokData);
        }
    }

    return true;
}
}   // namespace f4m_1403a08f0

// @f4 0x1403a1fd0
// TESObjectLAND::Detach3D   tesland.cpp:3142
namespace f4m_1403a1fe0 {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class IOTask {
public:
    virtual ~IOTask();

    uint8_t pad08[0x28];
    volatile long iRefCount;
    uint8_t pad34[0xc];
};

class QueuedFile : public IOTask {
public:
    void DecRefCount() {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis();
    }
    void DeleteThis() { delete this; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    volatile long iRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apRhs) {
        T* pOld = pObject;
        if (pOld != apRhs) {
            pObject = apRhs;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class NiAVObject : public NiRefObject {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void SetAppCulled(bool abCulled);
};

class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(uint16_t ausIndex) const { return ausIndex < usSize ? ppChildren[ausIndex] : 0; }

    uint8_t pad10[0x118];
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usSize;
};

class BSGeometry;

class BSShaderProperty : public NiRefObject {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void SetupGeometry(BSGeometry* apGeometry);

    BSGeometry* pOwner;
};

class NiProperty : public NiRefObject {
};

namespace BSGraphics {
    class TriShape;

    class Renderer {
    public:
        void DecRef(TriShape* apShape);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSGeometry {
public:
    void BSGeometry_SetRendererData(BSGraphics::TriShape* apShape);

    void SetShaderProperty(BSShaderProperty* apProperty) {
        spShaderProperty = apProperty;
        if (spShaderProperty && spShaderProperty->pOwner != this)
            spShaderProperty->SetupGeometry(this);
    }

    uint8_t pad00[0x100];
    NiPointer<BSShaderProperty> spShaderProperty;
    uint8_t pad108[0x30];
    NiPointer<NiProperty> spAlphaProperty;
    uint8_t pad140[0x8];
    BSGraphics::TriShape* pRendererData;
};

class BSMultiBoundNode;

class BGSTerrainBlock {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Detach(BSMultiBoundNode* apNode);
};

class BSMultiBoundNode : public NiRefObject {
public:
    uint8_t pad10[0x18];
    BGSTerrainBlock* pBlock;
};

class NiObject;

class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0xc];
    uint32_t formID;
    uint32_t unk18;
    uint32_t unk1c;
};

class TESObjectCELL : public TESForm {
public:
    NiNode* Get3D() const;
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

struct OBJ_LAND {
    uint32_t uiFlags;
};

namespace BSPreCulledObjects {
    void UpdateIDto3DMap(uint32_t auiID, NiAVObject* apObject);
    void RemoveVisibilityCallBackForID(uint32_t auiID);
    void RemoveVisibilityCallBackForObj(NiAVObject* apObject);
}

namespace BSPrecomputedVisibility {
    class MultiCellVisibilityData {
    public:
        void UnregisterDynamicObject(NiAVObject* apObject);
    };
}

extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    struct LoadedLandData {
        NiAVObject* pMesh[4];
        uint8_t pad20[0x6370];
        BSGeometry* pGeometry[4];
        NiPointer<BSMultiBoundNode> spMultiBound;
    };

    void Detach3D();
    bool GetParentCellFlag() const { return (Data.uiFlags >> 10) & 1; }

    OBJ_LAND Data;
    uint32_t pad2c;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

// src: PC_PDB_2019 0x1403a1fe0
void TESObjectLAND::Detach3D()
{
    MemoryContextScope context(0x69);
    spQueuedTextures = 0;
    if (pLoadedData) {
        uint32_t uiID = GetParentCellFlag() ? pParentCell->formID : formID;
        BSPreCulledObjects::UpdateIDto3DMap(uiID, 0);
        BSPreCulledObjects::RemoveVisibilityCallBackForID(uiID);
        if (pLoadedData->pMesh[0]) {
            NiNode* p3D = pParentCell->Get3D();
            NiAVObject* pObject = p3D ? p3D->GetAt(2) : 0;
            DAT_1458d0aa8->UnregisterDynamicObject(pObject);
            BSPreCulledObjects::RemoveVisibilityCallBackForObj(pObject);
        }
        for (int i = 0; i < 4; ++i) {
            if (pLoadedData->pMesh[i])
                pLoadedData->pMesh[i]->SetAppCulled(false);
            pLoadedData->pMesh[i] = 0;
            if (pLoadedData->pGeometry[i] && pLoadedData->pGeometry[i]->pRendererData) {
                pLoadedData->pGeometry[i]->spAlphaProperty = 0;
                BSGraphics_gRenderer.DecRef(pLoadedData->pGeometry[i]->pRendererData);
                pLoadedData->pGeometry[i]->BSGeometry_SetRendererData(0);
                if (pLoadedData->pGeometry[i]->spShaderProperty) {
                    pLoadedData->pGeometry[i]->spShaderProperty->SetupGeometry(0);
                    pLoadedData->pGeometry[i]->SetShaderProperty(0);
                }
            }
        }
        if (pLoadedData->spMultiBound) {
            if (pLoadedData->spMultiBound->pBlock)
                pLoadedData->spMultiBound->pBlock->Detach(pLoadedData->spMultiBound);
            pLoadedData->spMultiBound = 0;
        }
    }
}
}   // namespace f4m_1403a1fe0

// @f4 0x1403a2bd0
// TESObjectLAND::PreloadGrassData   tesland.cpp:4521
namespace f4m_1403a2be0 {
class ScrapHeap;
class NiNode;
class BSTriShape;
class BGSTextureSet;
class BGSMaterialType;
class BGSTransform;
class TESFileArray;
class TESObjectCELL;

// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

// The model load level of this thread.
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1403a2be0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* GetData() { return static_cast<T*>(pBuffer); }

    uint32_t GetItemIndex(const T& aItem)
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == 0xffffffff; ++i) {
            if (GetData()[i] == aItem) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& aItem)
    {
        Unknown1403a2be0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = GetData() + index;
            if (slot) {
                *slot = aItem;
            }
        }
    }
};

// The base of every form component.  src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 TESFileContainer
struct TESFileContainer {
    const TESFileArray* pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObject
class TESObject : public TESForm {
};

// src: PC_PDB_2019 NiNPShortPoint3
struct NiNPShortPoint3 {
    int16_t x;
    int16_t y;
    int16_t z;
};

namespace BGSMod {
namespace Template {
class Item;

// src: PC_PDB_2019 BGSMod::Template::Items (layout)
class Items : public BaseFormComponent {
public:
    BSTArrayHeapAllocator ItemAAllocator;
    BSTArrayBase ItemA;
};
}
}

// src: PC_PDB_2019 BGSPreviewTransform (layout)
class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* pTransform;
};

// src: PC_PDB_2019 BGSSoundTagComponent
class BGSSoundTagComponent : public BaseFormComponent {
};

// src: PC_PDB_2019 TESBoundObject (layout)
class TESBoundObject : public TESObject {
public:
    // src: PC_PDB_2019 TESBoundObject::BOUND_DATA
    struct BOUND_DATA {
        NiNPShortPoint3 BoundMin;
        NiNPShortPoint3 BoundMax;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class QueuedFile;

// src: PC_PDB_2019 TESModel (layout)
class TESModel : public BaseFormComponent {
public:
    void QueueChildData(QueuedFile* apParent, uint32_t auiLoadLevel) const;

    void* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    uint32_t* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
};

// A grass form.  src: PC_PDB_2019 TESGrass (bases)
class TESGrass : public TESBoundObject, public TESModel {
};

static_assert(sizeof(TESBoundObject) == 104, "TESBoundObject");

// A land texture.  src: PC_PDB_2019 TESLandTexture
class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};

// The priority of an IO task.  src: PC_PDB_2019 IO_TASK_PRIORITY
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL = 0
};

// A task of the IO manager; the top byte of its key is its priority.  src: PC_PDB_2019 IOTask (layout)
class IOTask {
public:
    virtual ~IOTask();

    IO_TASK_PRIORITY GetPriority() const { return static_cast<IO_TASK_PRIORITY>(iKey >> 56); }

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount));
        if (newRefCount == 0) {
            delete this;
        }
    }

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    uint32_t eState;
    bool bPausable;
};

// A file queued for loading.  src: PC_PDB_2019 QueuedFile (layout)
class QueuedFile : public IOTask {
public:
    void QueueMe();

    uint32_t eContext;
    QueuedFile* spParent;
    void* pChildren;
    uint32_t uiState;
};

namespace BSModelDB {
// src: PC_PDB_2019 BSModelDB::DBTraits
struct DBTraits {
    // How a model is loaded.  src: PC_PDB_2019 BSModelDB::DBTraits::ArgsType (layout)
    struct ArgsType {
        ArgsType() : eLODFadeMult(1), uiLoadLevel(ModelLoader_uiTextureLoadLevel), bPrepareAfterLoad(false), bFaceGenModel(false), bUseErrorMarker(false), bPerformProcess(false), bCreateFadeNode(false), bLoadTextures(true) {}

        uint32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
}

namespace BSResource {
namespace IEntryDB {
// src: PC_PDB_2019 BSResource::IEntryDB::PostFlushNotify (layout)
class PostFlushNotify {
public:
    virtual ~PostFlushNotify();

    uint32_t State;
    PostFlushNotify* pNext;
};
}
}

// The base of the queued resource collections.  src: PC_PDB_2019 BSQueuedResourceCollectionBase (layout)
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    uint32_t uiBusyCount;
    IO_TASK_PRIORITY ePreviousPriority;
    bool bWarnOnError;
};

// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>.  src: PC_PDB_2019 (layout)
class Unknown1403a2be0Collection : public BSQueuedResourceCollectionBase {
public:
    // src: PC_PDB_2019 BSQueuedResourceCollection<...>::HandleEntry (layout)
    struct HandleEntry {
        void* Handle;
        void* Name;
        uint32_t NextBusy;
    };

    // BSTSmallArray<HandleEntry,2>.  src: PC_PDB_2019 (layout)
    struct HandleArray {
        uint32_t capacityAndFlag;
        union {
            HandleEntry* pHeap;
            HandleEntry local[2];
        };
        BSTArrayBase base;
    };

    HandleArray HandlesA;
    uint32_t BusyList;
};

// The model handles of the grass of a land.  src: PC_PDB_2019 BGSQueuedGrassModelHandles
class BGSQueuedGrassModelHandles : public Unknown1403a2be0Collection {
public:
    void AddRequest(TESGrass* apGrass, const BSModelDB::DBTraits::ArgsType& arArgs);
};

static_assert(sizeof(BGSQueuedGrassModelHandles) == 208, "BGSQueuedGrassModelHandles");

// A reference-counting pointer.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// BGSQueuedGrassModelHandles::BGSQueuedGrassModelHandles(aePriority, apParent).  src: PC_PDB_2019 0x14018f870
BGSQueuedGrassModelHandles* BGSQueuedGrassModelHandles_ctor(void* apThis, IO_TASK_PRIORITY aePriority, QueuedFile* apParent) throw();

// src: PC_PDB_2019 OBJ_LAND
struct OBJ_LAND {
    uint32_t iFlags;
};

// src: PC_PDB_2019 CHAR_NORM
struct CHAR_NORM {
    int8_t x;
    int8_t y;
    int8_t z;
};

// src: PC_PDB_2019 TESChildCell
class TESChildCell {
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 TESObjectLAND (layout)
class TESObjectLAND : public TESForm, public TESChildCell {
public:
    // src: PC_PDB_2019 TESObjectLAND::LoadedLandData (layout)
    struct LoadedLandData {
        NiNode* ppMesh[4];
        float pfHeights[4][289];
        uint8_t pPercentArrays[4][289][12];
        uint8_t pColors[4][289][3];
        CHAR_NORM pNormals[4][289];
        BSTArrayHeapAllocator SaveLoadHfDataAAllocator;
        BSTArrayBase SaveLoadHfDataA;
        BSTriShape* spGeom[4];
        BSTriShape* spBorder;
        float HeightExtents[2];
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int32_t iCellX;
        int32_t iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };

    void PreloadGrassData(QueuedFile* apParent);

    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;
};

static_assert(offsetof(TESObjectLAND::LoadedLandData, pDefQuadTexture) == 25536, "pDefQuadTexture");
static_assert(offsetof(TESObjectLAND, pLoadedData) == 64, "pLoadedData");

// Queues the models of all the grass the land's textures use.
// src: PC_PDB_2019 0x1403a2be0
void TESObjectLAND::PreloadGrassData(QueuedFile* apParent)
{
    if (pLoadedData) {
        BSScrapArray<TESGrass*> addedgrassA;
        for (uint32_t i = 0; i < 4; ++i) {
            TESLandTexture* pTexture = pLoadedData->pDefQuadTexture[i];
            if (pTexture) {
                BSSimpleList<TESGrass*>* pNode = pTexture->GetGrassList();
                while (pNode) {
                    if (!pNode->m_pkNext && !pNode->m_item) {
                        break;
                    }
                    if (addedgrassA.GetItemIndex(pNode->m_item) == 0xffffffff) {
                        addedgrassA.Add(pNode->m_item);
                    }
                    pNode = pNode->m_pkNext;
                }
            }
        }
        for (uint32_t i = 0; i < 4; ++i) {
            for (uint32_t j = 0; j < 12; ++j) {
                TESLandTexture* pTexture = pLoadedData->pQuadTextureArray[i][j];
                if (pTexture) {
                    BSSimpleList<TESGrass*>* pNode = pTexture->GetGrassList();
                    while (pNode) {
                        if (!pNode->m_pkNext && !pNode->m_item) {
                            break;
                        }
                        if (addedgrassA.GetItemIndex(pNode->m_item) == 0xffffffff) {
                            addedgrassA.Add(pNode->m_item);
                        }
                        pNode = pNode->m_pkNext;
                    }
                }
            }
        }
        if (addedgrassA.size != 0) {
            BSModelDB::DBTraits::ArgsType args;
            const uint32_t uiLoadLevel = args.uiLoadLevel;
            void* pMemory = MemoryManager::GlobalAllocate(sizeof(BGSQueuedGrassModelHandles));
            NiPointer<BGSQueuedGrassModelHandles> spHandles(pMemory ? BGSQueuedGrassModelHandles_ctor(pMemory, apParent ? apParent->GetPriority() : IO_TASK_PRIORITY_CRITICAL, apParent) : nullptr);
            for (uint32_t i = 0; i < addedgrassA.size; ++i) {
                addedgrassA.GetData()[i]->QueueChildData(apParent, uiLoadLevel);
                spHandles->AddRequest(addedgrassA.GetData()[i], args);
            }
            spHandles->QueueMe();
        }
    }
}
}   // namespace f4m_1403a2be0

// @f4 0x1403a61e0
// TESObjectLAND::CreateLandscape   tesland.cpp:3386
namespace f4m_1403a61f0 {
// Creates the land's loaded data at the default height when it has none yet, filling the height, colour and
// normal arrays and clearing the texture arrays, in the terrain memory context.
// src: PC_PDB_2019 0x1403a61f0 (function name)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, layouts and the enumeration
// of the stand-in types; untouched ranges are gaps named by their offset)


// Private stand-ins until include/ has the types.
class BSTriShape;
class INISettingCollection;
class NiNode;
class QueuedFile;
class TESLandTexture;
class TESObjectCELL;
class TESWorldSpace;
struct FORM;
struct FORM_GROUP;
template <class T0> class SettingT;

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_TERRAIN = 0x69
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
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

// src: PDB 1.10.155 (members at their offsets, the size, 0x4)
struct OBJ_LAND
{
    unsigned int iFlags;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x3)
struct CHAR_NORM
{
    char cX;
    char cY;
    char cZ;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<QueuedFile> (the parameter names are ours), the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr);
    NiPointer(T0* apObject);
    NiPointer();
    ~NiPointer();
    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr);

    T0* m_pObject;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x8)
class NiPoint2
{
public:
    float x;
    float y;
};

// src: PDB 1.10.155 (the destructor, virtual slot 1, the size, 0x8)
class TESChildCell
{
public:
    virtual ~TESChildCell();
    virtual TESObjectCELL* GetSaveParentCell() const = 0;
};

// src: PDB 1.10.155 (method with its parameter; a private stand-in until include/ has the type)
class TESWorldSpace
{
public:
    float GetDefaultLandHeight();
};

// src: PDB 1.10.155 (bases, the constructor, method GetDataXandY with its parameters, the members used at
// their offsets, the size, 0xf0, gaps named by their offset)
class TESObjectCELL : public TESForm
{
public:
    TESObjectCELL();

    void GetDataXandY(int& arX, int& arY) const;

    unsigned char unknown020[0x20];
    unsigned short sCellFlags;    // 40
    unsigned char unknown042[0x86];
    TESWorldSpace* pWorldSpace;    // c8
    unsigned char unknown0d0[0x20];
};

// src: PDB 1.10.155 (bases, the constructor, the overrides declared, members at their offsets, static members,
// the nested struct, the size, 0x48)
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData;

    TESObjectLAND();

    virtual ~TESObjectLAND();
    virtual TESObjectCELL* GetSaveParentCell() const;

    bool CreateLandscape();

    static bool bStaticsDefined;
    static int iLANDsinuse;
    static int iGrassEvalSize;
    static SettingT<INISettingCollection> sDefaultLandDiffuseTexture;
    static SettingT<INISettingCollection> sDefaultLandNormalTexture;
    static SettingT<INISettingCollection> sDefaultLandSpecularTexture;

    OBJ_LAND Data;                                  // 28
    TESObjectCELL* pParentCell;                     // 30
    NiPointer<QueuedFile> spQueuedTextures;         // 38
    TESObjectLAND::LoadedLandData* pLoadedData;     // 40
};

// src: PDB 1.10.155 (method, members at their offsets, the size, 0x6578)
struct TESObjectLAND::LoadedLandData
{
    static LoadedLandData* Request();

    NiNode* ppMesh[4];                                       // 0000
    float pfHeights[1156];                                   // 0020
    unsigned char pPercentArrays[4][289][12];                // 1230
    unsigned char pColors[4][289][3];                        // 4860
    CHAR_NORM pNormals[4][289];                              // 55ec
    unsigned char unknown6378[0x18];
    NiPointer<BSTriShape> spGeom[4];                         // 6390
    NiPointer<BSTriShape> spBorder;                          // 63b0
    NiPoint2 HeightExtents;                                  // 63b8
    TESLandTexture* pDefQuadTexture[4];                      // 63c0
    TESLandTexture* pQuadTextureArray[4][12];                // 63e0
    int iCellX;                                              // 6560
    int iCellY;                                              // 6564
    float fBaseHeight;                                       // 6568
    TESObjectLAND::LoadedLandData* pNext;                    // 6570
};

bool TESObjectLAND::CreateLandscape()
{
    AutoMemContext memContext(MC_GAME_TERRAIN, false, __FILE__, __LINE__);
    if (pLoadedData)
        return false;

    pLoadedData = LoadedLandData::Request();
    pParentCell->GetDataXandY(pLoadedData->iCellX, pLoadedData->iCellY);

    float fDefaultHeight = -2048.0f;
    if (pParentCell && (pParentCell->sCellFlags & 1) == 0 && pParentCell->pWorldSpace)
        fDefaultHeight = pParentCell->pWorldSpace->GetDefaultLandHeight();

    for (unsigned int uiQuad = 0; uiQuad < 4; ++uiQuad)
    {
        for (unsigned int uiVertex = 0; uiVertex < 289; ++uiVertex)
        {
            pLoadedData->pfHeights[uiQuad * 289 + uiVertex] = fDefaultHeight;
            pLoadedData->pNormals[uiQuad][uiVertex].cX = 0;
            pLoadedData->pNormals[uiQuad][uiVertex].cY = 0;
            pLoadedData->pNormals[uiQuad][uiVertex].cZ = 0x7f;
            pLoadedData->pColors[uiQuad][uiVertex][0] = 0xff;
            pLoadedData->pColors[uiQuad][uiVertex][1] = 0xff;
            pLoadedData->pColors[uiQuad][uiVertex][2] = 0xff;
            memset(pLoadedData->pPercentArrays, 0, sizeof(pLoadedData->pPercentArrays));
        }
        memset(pLoadedData->pQuadTextureArray[uiQuad], 0, sizeof(pLoadedData->pQuadTextureArray[uiQuad]));
    }

    return true;
}
}   // namespace f4m_1403a61f0

// @f4 0x1403a6d30
// TESObjectLAND::MakeLandTriStrips   tesland.cpp:2676
namespace f4m_1403a6d40 {
extern __declspec(thread) int etMemContextS;

void TESObjectLAND_CreateGeometry(void* pLoadedData, unsigned int block);
__declspec(noalias) void TESObjectLAND_GetWorldOffsetForBlock(void* self, NiPoint3* out, int block);

class VTableMesh
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52(int arg);
};

class LandMesh : public VTableMesh
{
public:
    char pad_0008[0x58];
    float x;
    float y;
    float z;
};

class LoadedLandData
{
public:
    uint8_t pad0[0x6390];
    LandMesh* pMeshes[4];
};

class TESObjectLAND
{
public:
    uint8_t pad0[0x40];
    LoadedLandData* pLoadedData;

    void MakeLandTriStrips(unsigned char aiBlock);
};

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() : saved(etMemContextS) { etMemContextS = 0x69; }
    ~TlsGuard() { etMemContextS = saved; }
};

void TESObjectLAND::MakeLandTriStrips(unsigned char aiBlock)
{
    TlsGuard guard;
    TESObjectLAND_CreateGeometry(pLoadedData, aiBlock);
    if (aiBlock < 4 && pLoadedData != 0)
    {
        NiPoint3 blockcenter;
        TESObjectLAND_GetWorldOffsetForBlock(this, &blockcenter, aiBlock);
        float x = blockcenter.x;
        float y = blockcenter.y;
        LandMesh* pMesh = pLoadedData->pMeshes[aiBlock];
        pMesh->x = x;
        float z = blockcenter.z;
        pMesh->y = y;
        pMesh->z = z;
        pLoadedData->pMeshes[aiBlock]->v52(0);
        pLoadedData->pMeshes[aiBlock]->v52(0);
    }
}
}   // namespace f4m_1403a6d40

// @f4 0x1403a7ac0
// TESObjectLAND::LoadedLandData::Request   tesland.cpp:6005
namespace f4m_1403a7ad0 {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

struct LoadedLandData {
    uint8_t unk0[0x6570];
    LoadedLandData* next;
};

extern "C" {
    void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* tlsIdx);
    LoadedLandData* __fastcall TESObjectLAND_LoadedLandData_ctor(void* mem);

    extern BSSpinLock DAT_1459d6b98;
    extern LoadedLandData* DAT_1459d6af8;
    extern uint32_t DAT_1459d6af4;
    extern uint32_t DAT_1459d6af0;
    extern uint32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
}

// src: PC_PDB_2019 0x1403a7ad0
LoadedLandData* __fastcall LoadedLandData_Request_1403a7ad0() {
    LoadedLandData* res = nullptr;
    {
        BSAutoLock<BSSpinLock> guard(DAT_1459d6b98);
        LoadedLandData* head = DAT_1459d6af8;
        ++DAT_1459d6af4;
        if (head) {
            res = head;
            LoadedLandData* next = head->next;
            --DAT_1459d6af0;
            DAT_1459d6af8 = next;
        }
    }
    if (!res) {
        TLSAutoTag tag(0x69);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = DAT_1438cc980.Allocate(0x6578, 0, false);
        LoadedLandData* created = nullptr;
        if (mem) {
            created = TESObjectLAND_LoadedLandData_ctor(mem);
        }
        return created;
    }
    return res;
}
}   // namespace f4m_1403a7ad0

// @f4 0x1403a9ed0
// hknpBSMaterialProperties::~hknpBSMaterialProperties   hknpbsmaterial.h:58
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1403a9ee0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// One of Bethesda's physics materials.  src: PC_PDB_2019 (type name); fields not needed here
struct hknpBSMaterial {
    virtual ~hknpBSMaterial();
    unsigned char pad08[0x10];
};
// Bethesda's table of physics materials.  src: PC_PDB_2019 0x1403a9ee0 (type, field name and type)
struct hknpBSMaterialProperties : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpBSMaterialProperties();

    hkArray<hknpBSMaterial> m_MaterialA;    // +10
};

// The array destroys the materials.  src: PC_PDB_2019 0x1403a9ee0
hknpBSMaterialProperties::~hknpBSMaterialProperties()
{
}
}   // namespace f4m_1403a9ee0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1429cb6e0
// `dynamic initializer for 'bCurrentCellOnly''   tesland.cpp:529
namespace f4m_1429cb6f0 {
// src: PC_PDB_2019 0x1429cb6f0: bCurrentCellOnly. One definition, two functions: its dynamic initializer 0x1429cb6f0 and its atexit
// destructor 0x142b68aa0.
SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);
}   // namespace f4m_1429cb6f0

// @f4 0x1429cb740
// `dynamic initializer for 'bDisableLandTextureLoad''   tesland.cpp:98
namespace f4m_1429cb750 {
// src: PC_PDB_2019 0x1429cb750: bDisableLandTextureLoad. One definition, two functions: its dynamic initializer 0x1429cb750 and its atexit
// destructor 0x142b68ae0.
SettingT<INISettingCollection> bDisableLandTextureLoad("bDisableLandTextureLoad:Display", false);
}   // namespace f4m_1429cb750

// @f4 0x1429cb7a0
// `dynamic initializer for 'bDrawQuadBorders''   tesland.cpp:544
namespace f4m_1429cb7b0 {
// src: PC_PDB_2019 0x1429cb7b0: bDrawQuadBorders. One definition, two functions: its dynamic initializer 0x1429cb7b0 and its atexit
// destructor 0x142b68b20.
SettingT<INISettingCollection> bDrawQuadBorders("bDrawQuadBorders:Landscape", true);
}   // namespace f4m_1429cb7b0

// @f4 0x1429cb820
// `dynamic initializer for 'fLandBorderHeightFt''   tesland.cpp:542
namespace f4m_1429cb830 {
// src: PC_PDB_2019 0x1429cb830: fLandBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb830 and its atexit
// destructor 0x142b68b60.
SettingT<INISettingCollection> fLandBorderHeightFt("fLandBorderHeightFt:Landscape", 1.0f);
}   // namespace f4m_1429cb830

// @f4 0x1429cb890
// `dynamic initializer for 'fLandFriction''   tesland.cpp:538
namespace f4m_1429cb8a0 {
// src: PC_PDB_2019 0x1429cb8a0: fLandFriction. One definition, two functions: its dynamic initializer 0x1429cb8a0 and its atexit
// destructor 0x142b68ba0.
SettingT<INISettingCollection> fLandFriction("fLandFriction:Landscape", 2.5f);
}   // namespace f4m_1429cb8a0

// @f4 0x1429cb900
// `dynamic initializer for 'fLandTextureTilingMult''   tesland.cpp:528
namespace f4m_1429cb910 {
// src: PC_PDB_2019 0x1429cb910: fLandTextureTilingMult. One definition, two functions: its dynamic initializer 0x1429cb910 and its atexit
// destructor 0x142b68be0.
SettingT<INISettingCollection> fLandTextureTilingMult("fLandTextureTilingMult:Landscape", 1.5f);
}   // namespace f4m_1429cb910

// @f4 0x1429cb970
// `dynamic initializer for 'fQuadBorderHeightFt''   tesland.cpp:543
namespace f4m_1429cb980 {
// src: PC_PDB_2019 0x1429cb980: fQuadBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb980 and its atexit
// destructor 0x142b68c20.
SettingT<INISettingCollection> fQuadBorderHeightFt("fQuadBorderHeightFt:Landscape", 0.5f);
}   // namespace f4m_1429cb980

// @f4 0x1429cb9e0
// `dynamic initializer for 'fTexturePctThreshold''   tesland.cpp:531
namespace f4m_1429cb9f0 {
// src: PC_PDB_2019 0x1429cb9f0: fTexturePctThreshold. One definition, two functions: its dynamic initializer 0x1429cb9f0 and its atexit
// destructor 0x142b68c60.
SettingT<INISettingCollection> fTexturePctThreshold("fTexturePctThreshold:Grass", 0.005f);
}   // namespace f4m_1429cb9f0

// @f4 0x1429cba50
// `dynamic initializer for 'iLandBorder1B''   tesland.cpp:534
namespace f4m_1429cba60 {
// src: PC_PDB_2019 0x1429cba60: iLandBorder1B. One definition, two functions: its dynamic initializer 0x1429cba60 and its atexit
// destructor 0x142b68ca0.
SettingT<INISettingCollection> iLandBorder1B("iLandBorder1B:Landscape", 0);
}   // namespace f4m_1429cba60

// @f4 0x1429cbab0
// `dynamic initializer for 'iLandBorder1G''   tesland.cpp:533
namespace f4m_1429cbac0 {
// src: PC_PDB_2019 0x1429cbac0: iLandBorder1G. One definition, two functions: its dynamic initializer 0x1429cbac0 and its atexit
// destructor 0x142b68ce0.
SettingT<INISettingCollection> iLandBorder1G("iLandBorder1G:Landscape", 255);
}   // namespace f4m_1429cbac0

// @f4 0x1429cbb10
// `dynamic initializer for 'iLandBorder1R''   tesland.cpp:532
namespace f4m_1429cbb20 {
// src: PC_PDB_2019 0x1429cbb20: iLandBorder1R. One definition, two functions: its dynamic initializer 0x1429cbb20 and its atexit
// destructor 0x142b68d20.
SettingT<INISettingCollection> iLandBorder1R("iLandBorder1R:Landscape", 255);
}   // namespace f4m_1429cbb20

// @f4 0x1429cbb70
// `dynamic initializer for 'iLandBorder2B''   tesland.cpp:537
namespace f4m_1429cbb80 {
// src: PC_PDB_2019 0x1429cbb80: iLandBorder2B. One definition, two functions: its dynamic initializer 0x1429cbb80 and its atexit
// destructor 0x142b68d60.
SettingT<INISettingCollection> iLandBorder2B("iLandBorder2B:Landscape", 0);
}   // namespace f4m_1429cbb80

// @f4 0x1429cbbd0
// `dynamic initializer for 'iLandBorder2G''   tesland.cpp:536
namespace f4m_1429cbbe0 {
// src: PC_PDB_2019 0x1429cbbe0: iLandBorder2G. One definition, two functions: its dynamic initializer 0x1429cbbe0 and its atexit
// destructor 0x142b68da0.
SettingT<INISettingCollection> iLandBorder2G("iLandBorder2G:Landscape", 0);
}   // namespace f4m_1429cbbe0

// @f4 0x1429cbc30
// `dynamic initializer for 'iLandBorder2R''   tesland.cpp:535
namespace f4m_1429cbc40 {
// src: PC_PDB_2019 0x1429cbc40: iLandBorder2R. One definition, two functions: its dynamic initializer 0x1429cbc40 and its atexit
// destructor 0x142b68de0.
SettingT<INISettingCollection> iLandBorder2R("iLandBorder2R:Landscape", 0);
}   // namespace f4m_1429cbc40

// @f4 0x1429cbc90
// `dynamic initializer for 'iMaxGrassTypesPerTexture''   tesland.cpp:530
namespace f4m_1429cbca0 {
// src: PC_PDB_2019 0x1429cbca0: iMaxGrassTypesPerTexture. One definition, two functions: its dynamic initializer 0x1429cbca0 and its atexit
// destructor 0x142b68e20.
SettingT<INISettingCollection> iMaxGrassTypesPerTexture("iMaxGrassTypesPerTexure:Grass", 2);
}   // namespace f4m_1429cbca0

// @f4 0x1429cbcf0
// `dynamic initializer for 'iQuadBorderB''   tesland.cpp:541
namespace f4m_1429cbd00 {
// src: PC_PDB_2019 0x1429cbd00: iQuadBorderB. One definition, two functions: its dynamic initializer 0x1429cbd00 and its atexit
// destructor 0x142b68e60.
SettingT<INISettingCollection> iQuadBorderB("iQuadBorderB:Landscape", 255);
}   // namespace f4m_1429cbd00

// @f4 0x1429cbd50
// `dynamic initializer for 'iQuadBorderG''   tesland.cpp:540
namespace f4m_1429cbd60 {
// src: PC_PDB_2019 0x1429cbd60: iQuadBorderG. One definition, two functions: its dynamic initializer 0x1429cbd60 and its atexit
// destructor 0x142b68ea0.
SettingT<INISettingCollection> iQuadBorderG("iQuadBorderG:Landscape", 255);
}   // namespace f4m_1429cbd60

// @f4 0x1429cbdb0
// `dynamic initializer for 'iQuadBorderR''   tesland.cpp:539
namespace f4m_1429cbdc0 {
// src: PC_PDB_2019 0x1429cbdc0: iQuadBorderR. One definition, two functions: its dynamic initializer 0x1429cbdc0 and its atexit
// destructor 0x142b68ee0.
SettingT<INISettingCollection> iQuadBorderR("iQuadBorderR:Landscape", 0);
}   // namespace f4m_1429cbdc0

// @f4 0x142b68a90
// `dynamic atexit destructor for 'bCurrentCellOnly''
namespace f4m_142b68aa0 {
// src: PC_PDB_2019 0x1429cb6f0: bCurrentCellOnly. One definition, two functions: its dynamic initializer 0x1429cb6f0 and its atexit
// destructor 0x142b68aa0.
SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);
}   // namespace f4m_142b68aa0

// @f4 0x142b68ad0
// `dynamic atexit destructor for 'bDisableLandTextureLoad''
namespace f4m_142b68ae0 {
// src: PC_PDB_2019 0x1429cb750: bDisableLandTextureLoad. One definition, two functions: its dynamic initializer 0x1429cb750 and its atexit
// destructor 0x142b68ae0.
SettingT<INISettingCollection> bDisableLandTextureLoad("bDisableLandTextureLoad:Display", false);
}   // namespace f4m_142b68ae0

// @f4 0x142b68b10
// `dynamic atexit destructor for 'bDrawQuadBorders''
namespace f4m_142b68b20 {
// src: PC_PDB_2019 0x1429cb7b0: bDrawQuadBorders. One definition, two functions: its dynamic initializer 0x1429cb7b0 and its atexit
// destructor 0x142b68b20.
SettingT<INISettingCollection> bDrawQuadBorders("bDrawQuadBorders:Landscape", true);
}   // namespace f4m_142b68b20

// @f4 0x142b68b50
// `dynamic atexit destructor for 'fLandBorderHeightFt''
namespace f4m_142b68b60 {
// src: PC_PDB_2019 0x1429cb830: fLandBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb830 and its atexit
// destructor 0x142b68b60.
SettingT<INISettingCollection> fLandBorderHeightFt("fLandBorderHeightFt:Landscape", 1.0f);
}   // namespace f4m_142b68b60

// @f4 0x142b68b90
// `dynamic atexit destructor for 'fLandFriction''
namespace f4m_142b68ba0 {
// src: PC_PDB_2019 0x1429cb8a0: fLandFriction. One definition, two functions: its dynamic initializer 0x1429cb8a0 and its atexit
// destructor 0x142b68ba0.
SettingT<INISettingCollection> fLandFriction("fLandFriction:Landscape", 2.5f);
}   // namespace f4m_142b68ba0

// @f4 0x142b68bd0
// `dynamic atexit destructor for 'fLandTextureTilingMult''
namespace f4m_142b68be0 {
// src: PC_PDB_2019 0x1429cb910: fLandTextureTilingMult. One definition, two functions: its dynamic initializer 0x1429cb910 and its atexit
// destructor 0x142b68be0.
SettingT<INISettingCollection> fLandTextureTilingMult("fLandTextureTilingMult:Landscape", 1.5f);
}   // namespace f4m_142b68be0

// @f4 0x142b68c10
// `dynamic atexit destructor for 'fQuadBorderHeightFt''
namespace f4m_142b68c20 {
// src: PC_PDB_2019 0x1429cb980: fQuadBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb980 and its atexit
// destructor 0x142b68c20.
SettingT<INISettingCollection> fQuadBorderHeightFt("fQuadBorderHeightFt:Landscape", 0.5f);
}   // namespace f4m_142b68c20

// @f4 0x142b68c50
// `dynamic atexit destructor for 'fTexturePctThreshold''
namespace f4m_142b68c60 {
// src: PC_PDB_2019 0x1429cb9f0: fTexturePctThreshold. One definition, two functions: its dynamic initializer 0x1429cb9f0 and its atexit
// destructor 0x142b68c60.
SettingT<INISettingCollection> fTexturePctThreshold("fTexturePctThreshold:Grass", 0.005f);
}   // namespace f4m_142b68c60

// @f4 0x142b68c90
// `dynamic atexit destructor for 'iLandBorder1B''
namespace f4m_142b68ca0 {
// src: PC_PDB_2019 0x1429cba60: iLandBorder1B. One definition, two functions: its dynamic initializer 0x1429cba60 and its atexit
// destructor 0x142b68ca0.
SettingT<INISettingCollection> iLandBorder1B("iLandBorder1B:Landscape", 0);
}   // namespace f4m_142b68ca0

// @f4 0x142b68cd0
// `dynamic atexit destructor for 'iLandBorder1G''
namespace f4m_142b68ce0 {
// src: PC_PDB_2019 0x1429cbac0: iLandBorder1G. One definition, two functions: its dynamic initializer 0x1429cbac0 and its atexit
// destructor 0x142b68ce0.
SettingT<INISettingCollection> iLandBorder1G("iLandBorder1G:Landscape", 255);
}   // namespace f4m_142b68ce0

// @f4 0x142b68d10
// `dynamic atexit destructor for 'iLandBorder1R''
namespace f4m_142b68d20 {
// src: PC_PDB_2019 0x1429cbb20: iLandBorder1R. One definition, two functions: its dynamic initializer 0x1429cbb20 and its atexit
// destructor 0x142b68d20.
SettingT<INISettingCollection> iLandBorder1R("iLandBorder1R:Landscape", 255);
}   // namespace f4m_142b68d20

// @f4 0x142b68d50
// `dynamic atexit destructor for 'iLandBorder2B''
namespace f4m_142b68d60 {
// src: PC_PDB_2019 0x1429cbb80: iLandBorder2B. One definition, two functions: its dynamic initializer 0x1429cbb80 and its atexit
// destructor 0x142b68d60.
SettingT<INISettingCollection> iLandBorder2B("iLandBorder2B:Landscape", 0);
}   // namespace f4m_142b68d60

// @f4 0x142b68d90
// `dynamic atexit destructor for 'iLandBorder2G''
namespace f4m_142b68da0 {
// src: PC_PDB_2019 0x1429cbbe0: iLandBorder2G. One definition, two functions: its dynamic initializer 0x1429cbbe0 and its atexit
// destructor 0x142b68da0.
SettingT<INISettingCollection> iLandBorder2G("iLandBorder2G:Landscape", 0);
}   // namespace f4m_142b68da0

// @f4 0x142b68dd0
// `dynamic atexit destructor for 'iLandBorder2R''
namespace f4m_142b68de0 {
// src: PC_PDB_2019 0x1429cbc40: iLandBorder2R. One definition, two functions: its dynamic initializer 0x1429cbc40 and its atexit
// destructor 0x142b68de0.
SettingT<INISettingCollection> iLandBorder2R("iLandBorder2R:Landscape", 0);
}   // namespace f4m_142b68de0

// @f4 0x142b68e10
// `dynamic atexit destructor for 'iMaxGrassTypesPerTexture''
namespace f4m_142b68e20 {
// src: PC_PDB_2019 0x1429cbca0: iMaxGrassTypesPerTexture. One definition, two functions: its dynamic initializer 0x1429cbca0 and its atexit
// destructor 0x142b68e20.
SettingT<INISettingCollection> iMaxGrassTypesPerTexture("iMaxGrassTypesPerTexure:Grass", 2);
}   // namespace f4m_142b68e20

// @f4 0x142b68e50
// `dynamic atexit destructor for 'iQuadBorderB''
namespace f4m_142b68e60 {
// src: PC_PDB_2019 0x1429cbd00: iQuadBorderB. One definition, two functions: its dynamic initializer 0x1429cbd00 and its atexit
// destructor 0x142b68e60.
SettingT<INISettingCollection> iQuadBorderB("iQuadBorderB:Landscape", 255);
}   // namespace f4m_142b68e60

// @f4 0x142b68e90
// `dynamic atexit destructor for 'iQuadBorderG''
namespace f4m_142b68ea0 {
// src: PC_PDB_2019 0x1429cbd60: iQuadBorderG. One definition, two functions: its dynamic initializer 0x1429cbd60 and its atexit
// destructor 0x142b68ea0.
SettingT<INISettingCollection> iQuadBorderG("iQuadBorderG:Landscape", 255);
}   // namespace f4m_142b68ea0

// @f4 0x142b68ed0
// `dynamic atexit destructor for 'iQuadBorderR''
namespace f4m_142b68ee0 {
// src: PC_PDB_2019 0x1429cbdc0: iQuadBorderR. One definition, two functions: its dynamic initializer 0x1429cbdc0 and its atexit
// destructor 0x142b68ee0.
SettingT<INISettingCollection> iQuadBorderR("iQuadBorderR:Landscape", 0);
}   // namespace f4m_142b68ee0

// @f4 0x142b68f10
// `anonymous namespace'::`dynamic atexit destructor for 'sLandFactory''
namespace f4m_142b68f20 {
// Destroys the global ConcreteFormFactory<TESObjectLAND, 75>: clears the factory slot of form type 75 (0x4b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68f20 {
public:
    virtual ~FormFactoryBase_142b68f20() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectLAND;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68f20 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectLAND (form type 75).
extern ConcreteFormFactory<TESObjectLAND, 75> sLandFactory_f;

// Destroys the global factory at shutdown.
void destroy_sLandFactory()
{
    sLandFactory_f.ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68f20
