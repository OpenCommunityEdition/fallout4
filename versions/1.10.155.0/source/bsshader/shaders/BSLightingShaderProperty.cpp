#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiTransform.h"
#include <cstdint>
#include <new>
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x1427cc230
// BSLightingShaderProperty::CopyMembers   bslightingshaderproperty.cpp:708
namespace f4m_1427cc240 {
// src: PC_PDB_2019 0x1427cc240

class NiCloningProcess;

class NiColor
{
public:
    float r, g, b;
};

class NiColorA
{
public:
    float r, g, b, a;
};

class BSShaderProperty
{
public:
    void CopyMembers(BSShaderProperty* pDest, NiCloningProcess& arCloneData);

    uint8_t pad00[0x30];
    unsigned long long uiFlags;         // 0x30
    uint8_t pad38[0x38];
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void CopyMembers(BSLightingShaderProperty* pDest, NiCloningProcess& arCloneData);
    void ReplaceEmitColor(NiColor* pColor);

    NiColorA kProjectedUVParams;        // 0x70
    NiColorA kProjectedUVColor;         // 0x80
    uint8_t pad90[0x28];                // 0x90
    NiColor* pEmitColor;                // 0xb8
    uint8_t padC0[8];                   // 0xc0 (rootName)
    float fEmitColorScale;              // 0xc8
};

void BSLightingShaderProperty::CopyMembers(BSLightingShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderProperty::CopyMembers(pDest, arCloneData);

    if ((uiFlags & 0x400000) > 0) {
        *pDest->pEmitColor = *pEmitColor;
    } else {
        pDest->ReplaceEmitColor(pEmitColor);
    }

    pDest->kProjectedUVParams = kProjectedUVParams;
    pDest->kProjectedUVColor = kProjectedUVColor;
    pDest->fEmitColorScale = fEmitColorScale;
}
}   // namespace f4m_1427cc240

// @f4 0x1427cc2f0
// BSLightingShaderProperty::CreateObject   bslightingshaderproperty.cpp:202
namespace f4m_1427cc300 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSLightingShaderProperty_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_1427cc300 {
    uint32_t prev;

    AutoTag_1427cc300(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag_1427cc300()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr_1427cc300()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xe8-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag_1427cc300()
{
    AutoTag_1427cc300 guard(0x3b);
    void* obj = MemoryManager_Allocate(GetMemMgr_1427cc300(), 0xe8, 0, false);
    if (obj) {
        return BSLightingShaderProperty_ctor(obj);
    }
    return 0;
}
}   // namespace f4m_1427cc300

// @f4 0x1427cc380
// BSLightingShaderProperty::LoadBinary   bslightingshaderproperty.cpp:205
namespace f4m_1427cc390 {
class NiObjectGroup;
class NiSearchPath;
class NiTimeController;
class NiExtraDataContainer;
class BSFadeNode;
class BSEffectShaderData;
class BSRenderPass;
class NiSourceTexture;
class BSShaderProperty;

template <class T> class NiPointer {
    T* object;
};

class BSStreamHeader {
public:
    unsigned int version;

private:
    char author[64];
    char processScript[64];
    char exportScript[64];
    char sourceFile[260];
};

template <class T, size_t N> struct BSTSmallArrayHeapAllocator {
    unsigned int capacityAndFlags;
    union {
        T inlineData[N];
        T* heapData;
    };
};

template <class T, size_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {};

template <class T> class NiTLargeArray {
    virtual ~NiTLargeArray();
    T* data;
    unsigned int capacity;
    unsigned int used;
    unsigned int size;
    unsigned int growBy;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t offset) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);

    void Read(void* data, size_t length) { absoluteCurrentPos += DoRead(data, length); }

protected:
    virtual size_t DoRead(void* data, size_t length) = 0;
    virtual size_t DoWrite(const void* data, size_t length) = 0;

private:
    size_t absoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();
    void ReadLinkID();
    void LoadFixedString(BSFixedString& value);
    unsigned int GetBSVersion() const { return m_BSStreamHeader.version; }

    template <class T> void Load(T& value) { m_pkIstr->Read(&value, sizeof(value)); }

private:
    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiPointer<NiObject>> m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiPointer<NiObject>> m_kTopObjects;
    NiTLargeArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
};

class NiColor {
public:
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    NiColor& operator=(const NiColor& color)
    {
        r = color.r;
        g = color.g;
        b = color.b;
        return *this;
    }
    void LoadBinary(NiStream& stream);

private:
    float r, g, b;
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;
    virtual void CopyMembers(const BSShaderMaterial* source);
    virtual unsigned int ComputeCRC32(unsigned int seed, bool includeTextures) const;
    virtual BSShaderMaterial* GetDefault() const;
    virtual unsigned int GetFeature() const;
    virtual unsigned int GetType() const;
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty* property);
    virtual bool IsCopy(const BSShaderMaterial* material) const;
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
    static BSLightingShaderMaterialBase* CreateOnScrapHeap(unsigned int feature);
    virtual bool HasTextureSet() const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiSourceTexture** textures) const;
    virtual void SaveBinary(NiStream& stream);
    virtual void LoadBinary(NiStream& stream);
};

class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};
class NiProperty : public NiObjectNET {};
class NiShadeProperty : public NiProperty {};

class BSShaderProperty : public NiShadeProperty {
public:
    virtual void LoadBinary(NiStream& stream);
    void SetMaterial(BSShaderMaterial* material, bool copy);

protected:
    enum ShaderFlag { OwnEmittance = 22 };
    bool GetFlag(ShaderFlag flag) const { return (ulFlags & (1ULL << flag)) > 0; }

    struct RenderPassArray { BSRenderPass* first; };
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int clearRenderPassesLock;
};

class BSLightingShaderProperty : public BSShaderProperty {
public:
    void LoadBinary(NiStream& stream) override;

private:
    float refractionAndLighting[4];
    float debugTint[4];
    RenderPassArray shadowRenderPassLists[3];
    BSRenderPass* depthRenderPass;
    RenderPassArray auxiliaryRenderPasses;
    NiColor* pEmitColor;
    BSFixedString rootName;
    float fEmitColorScale;
};

static_assert(sizeof(BSShaderProperty) == 0x70, "Shader property layout");

// src: PC_PDB_2019 0x1427cc390
void BSLightingShaderProperty::LoadBinary(NiStream& stream)
{
    unsigned int feature;
    stream.Load(feature);
    BSLightingShaderMaterialBase* material = BSLightingShaderMaterialBase::CreateOnScrapHeap(feature);
    SetMaterial(nullptr, false);
    pMaterial = material;
    BSShaderProperty::LoadBinary(stream);
    stream.ReadLinkID();

    NiColor emitColor;
    emitColor.LoadBinary(stream);
    if (pEmitColor && GetFlag(OwnEmittance))
        *pEmitColor = emitColor;

    stream.Load(fEmitColorScale);
    if (stream.GetBSVersion() >= 125)
        stream.LoadFixedString(rootName);
    material->LoadBinary(stream);
}
}   // namespace f4m_1427cc390

// @f4 0x1427cc4a0
// BSLightingShaderProperty::LinkObject   bslightingshaderproperty.cpp:241
namespace f4m_1427cc4b0 {
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
    uint32_t saved;
};

class ScrapHeap
{
public:
    void Deallocate(void* apMem) throw();
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

public:
    static __forceinline MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
    ScrapHeap* GetThreadScrapHeap() throw();
};


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator!() const throw() { return m_pObject == 0; }
    T* m_pObject;
};

class BSTextureSet : public NiObject
{
};

struct BSShaderTextureSet : public BSTextureSet
{
};

BSShaderTextureSet* BSShaderTextureSet_Construct(BSShaderTextureSet* apSet) throw();

class NiStream
{
public:
    NiObject* GetObjectFromLinkID() throw();
    char pad000[0x208];
    char m_acFileName[0x104];
};

class BSFixedString
{
public:
    unsigned int QLength() const throw();
    const char* pString;
};

class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    void Destroy() throw() { this->~BSShaderMaterial(); }
};

class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    void LoadTextureSet(const char* apcFilename, BSTextureSet* apTextureSet, bool abDoXenonSpecularCheck) throw();
    char pad008[0x70];
    NiPointer<BSTextureSet> spTextureSet;
};

class BSShaderProperty;
extern void BSShaderProperty_LinkObject(BSShaderProperty* self, NiStream& kStream) throw();

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique) throw();
    bool GetFlag(unsigned __int64 auiFlag) const throw() { return (Flags & auiFlag) > 0; }
    volatile long m_uiRefCount;
    BSFixedString m_kName;
    char pad018[0x18];
    unsigned __int64 Flags;
    char pad038[0x20];
    BSShaderMaterial* pMaterial;
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void LinkObject(NiStream& kStream);
};

// src: PC_PDB_2019 0x1427cc4b0
void BSLightingShaderProperty::LinkObject(NiStream& kStream)
{
    ScopedMemoryContext kContext(0x1c);
    BSShaderProperty_LinkObject(this, kStream);
    BSLightingShaderMaterialBase* pLightingMaterial = static_cast<BSLightingShaderMaterialBase*>(pMaterial);
    pLightingMaterial->spTextureSet = static_cast<BSTextureSet*>(kStream.GetObjectFromLinkID());
    BSShaderMaterial* pOldMaterial = pMaterial;
    pMaterial = 0;
    SetMaterial(pOldMaterial, false);
    if (pOldMaterial) {
        pOldMaterial->Destroy();
        MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pOldMaterial);
    }
    if (!m_kName.QLength() && !GetFlag(0x1000000)) {
        if (!static_cast<BSLightingShaderMaterialBase*>(pMaterial)->spTextureSet) {
            void* pMem = MemoryManager::GetSingleton().Allocate(0x60, 0, false);
            static_cast<BSLightingShaderMaterialBase*>(pMaterial)->spTextureSet = pMem ? BSShaderTextureSet_Construct(static_cast<BSShaderTextureSet*>(pMem)) : 0;
        }
        static_cast<BSLightingShaderMaterialBase*>(pMaterial)->LoadTextureSet(kStream.m_acFileName, 0, !GetFlag(0x1000));
    }
}
}   // namespace f4m_1427cc4b0

// @f4 0x1427cc650
// BSLightingShaderProperty::RegisterStreamables   bslightingshaderproperty.cpp:270
namespace f4m_1427cc660 {
extern "C" bool BSShaderProperty_RegisterStreamables(void* self, void* arg);

struct Cls_1427cc660 {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x60];
    uint8_t unk_c0;
};

struct Vtbl_1427cc660 {
    uint8_t unk00[0x38];
    void* (__fastcall* fn38)(void* self, void* arg);
};

struct Vtbl2_1427cc660 {
    uint8_t unk00[0xe8];
    void* (__fastcall* fnE8)(void* self, void* arg);
};

extern "C" bool BSLightingShaderProperty_RegisterStreamables(Cls_1427cc660* self, void* arg)
{
    if (!BSShaderProperty_RegisterStreamables(self, arg)) {
        return false;
    }
    void* p = self->unk58;
    if (p != nullptr) {
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x78);
        if (q != nullptr) {
            Vtbl2_1427cc660* vtbl = *reinterpret_cast<Vtbl2_1427cc660**>(q);
            vtbl->fnE8(q, arg);
        }
    }
    Vtbl_1427cc660* vtbl = *reinterpret_cast<Vtbl_1427cc660**>(arg);
    vtbl->fn38(arg, &self->unk_c0);
    return true;
}
}   // namespace f4m_1427cc660

// @f4 0x1427cc6c0
// BSLightingShaderProperty::SaveBinary   bslightingshaderproperty.cpp:280
namespace f4m_1427cc6d0 {

// src: PC_PDB_2019 (class name)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    // Reads size bytes into buffer and returns the count read.  src: reasoned name
    virtual uint64_t ReadBytes(void* buffer, uint32_t size);
    // Writes size bytes from buffer and returns the count written.  src: reasoned name
    virtual uint64_t WriteBytes(const void* buffer, uint32_t size);

    uint64_t position;
};

// Appends count values to the stream.  src: PC_PDB_2019 (template name)
template <class T>
inline void NiBinaryStreamSave(NiBinaryStream& stream, const T* data, uint32_t count)
{
    stream.position += stream.WriteBytes(data, count * sizeof(T));
}

// src: PC_PDB_2019 (class name)
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    // Writes the link id of a saved object.  src: reasoned name
    virtual void SaveLinkID(NiObject* object);

    // src: PC_PDB_2019 0x141bb9af0
    void SaveFixedString(const BSFixedString& string);

    uint32_t version;
    uint32_t unk0C;
    uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068;
    uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8;
    uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128;
    uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8;
    uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8;
    uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248;
    uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278;
    uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8;
    uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8;
    uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308;
    uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338;
    uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368;
    uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390;
    NiBinaryStream* istr;
    NiBinaryStream* ostr;
};

// Appends one value to the stream's output.  src: PC_PDB_2019 (template name)
template <class T>
inline void NiStreamSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStreamSave(*stream.ostr, &value, 1);
}

// src: PC_PDB_2019 (class name)
class NiColor
{
public:
    // src: PC_PDB_2019 0x141ba9a10
    void SaveBinary(NiStream& stream);

    float r;
    float g;
    float b;
};

// src: PC_PDB_2019 (class name)
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    // src: modding community
    virtual uint32_t GetFeature() const;
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    // src: reasoned name
    virtual void SaveBinary(NiStream& stream);

    uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030;
    uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060;
    uint64_t unk068; uint64_t unk070;
    NiObject* textureSet;
};

// src: PC_PDB_2019 (class name)
class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    // src: PC_PDB_2019 0x1427bb7e0
    virtual void SaveBinary(NiStream& stream);

    uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030;
    uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050;
    BSShaderMaterial* material;
};

// src: PC_PDB_2019 (class name)
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual void SaveBinary(NiStream& stream);

    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
    uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0;
    NiColor* emitColor;
    BSFixedString rootName;
    float emitColorScale;
};

// src: PC_PDB_2019 0x1427cc6d0
void BSLightingShaderProperty::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, material->GetFeature());
    BSShaderProperty::SaveBinary(stream);
    stream.SaveLinkID(material->textureSet);
    if (emitColor) {
        emitColor->SaveBinary(stream);
    } else {
        NiStreamSaveBinary(stream, 0.0f);
        NiStreamSaveBinary(stream, 0.0f);
        NiStreamSaveBinary(stream, 0.0f);
    }
    NiStreamSaveBinary(stream, emitColorScale);
    if (stream.version >= 0x7D) {
        stream.SaveFixedString(rootName);
    }
    material->SaveBinary(stream);
}
}   // namespace f4m_1427cc6d0

// @f4 0x1427cc810
// BSLightingShaderProperty::IsEqual   bslightingshaderproperty.cpp:305
namespace f4m_1427cc820 {
class BSLightingShaderProperty;

bool BSLightingShaderProperty_IsEqual(const BSLightingShaderProperty*)
{
    return false;
}
}   // namespace f4m_1427cc820

// @f4 0x1427cc820
// BSLightingShaderProperty::PostLinkObject   bslightingshaderproperty.cpp:310
namespace f4m_1427cc830 {
struct BSLightingShaderProperty;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS;
void BSShaderProperty_PostLinkObject(BSLightingShaderProperty* property, NiStream* stream) throw();

void BSLightingShaderProperty_PostLinkObject(BSLightingShaderProperty* property, NiStream* stream) {
    const unsigned int kShaderPropertyContext = 0x1C;
    const unsigned int previousContext = etMemContextS;
    etMemContextS = kShaderPropertyContext;
    BSShaderProperty_PostLinkObject(property, stream);
    etMemContextS = previousContext;
}
}   // namespace f4m_1427cc830

// @f4 0x1427cc870
// BSLightingShaderProperty::BSLightingShaderProperty   bslightingshaderproperty.cpp:327
namespace f4m_1427cc880 {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0;
    uint8_t pad8[0x68];
    void* volatile m70;
    void* volatile m78;
    int volatile m80;
    int volatile m84;
    int volatile m88;
    int volatile m8c;
    void* volatile m90;
    void* volatile m98;
    void* volatile ma0;
    void* volatile ma8;
    void* volatile mb0;
    void* volatile mb8;
    unsigned char mc0;
    uint8_t padc1[0x7];
    uint64_t volatile mc8;
    int volatile md0;
    int volatile md4;
    uint32_t volatile md8;
    uint8_t paddc[0x4];
    int volatile me0;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
};

extern "C" {
extern unsigned char DAT_1430859f8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
extern int NiColor_BLACK;
extern int DAT_145c0a04c;
extern int DAT_145c0a050;
extern void* BSLightingShaderMaterialBase_pLightingDefault;
Object2* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor(void*);
void BSShaderProperty_ctor(void*);
void BSShaderProperty_SetFlag(void*, int, unsigned char);
void BSShaderProperty_SetMaterial(void*, void*, int);
}

void* BSLightingShaderProperty_ctor(Object* apArg1)
{
    BSShaderProperty_ctor(apArg1);
    apArg1->m0 = DAT_1430859f8;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->m80 = 0x3f19999a;
    apArg1->m84 = 0x3f333333;
    apArg1->m88 = 0x3f4ccccd;
    apArg1->m8c = 0x3f800000;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    BSFixedString_ctor(&apArg1->mc0);
    apArg1->mc8 = 0x3f800000;
    apArg1->md0 = 0x3f800000;
    apArg1->md4 = 0x3f800000;
    apArg1->md8 = 0xffffffff;
    apArg1->me0 = 0xffff;
    BSShaderProperty_SetMaterial(apArg1, BSLightingShaderMaterialBase_pLightingDefault, 0);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result5 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0xc, 0, 0);
    Object2* value6;
    if (result5 != 0)
    {
        result5->m0 = NiColor_BLACK;
        result5->m4 = DAT_145c0a04c;
        result5->m8 = DAT_145c0a050;
        value6 = result5;
    }
    else
    {
        value6 = 0;
    }
    apArg1->mb8 = value6;
    BSShaderProperty_SetFlag(apArg1, 0x16, 1);
    BSShaderProperty_SetFlag(apArg1, 0x1f, 1);
    BSShaderProperty_SetFlag(apArg1, 0x20, 1);
    return apArg1;
}
}   // namespace f4m_1427cc880

// @f4 0x1427ccab0
// BSLightingShaderProperty::QShader   bslightingshaderproperty.cpp:543
namespace f4m_1427ccac0 {
class BSLightingShaderProperty;

unsigned int BSLightingShaderProperty_QShader(const BSLightingShaderProperty*)
{
    return 8u;
}
}   // namespace f4m_1427ccac0

// @f4 0x1427ccac0
// BSLightingShaderProperty::InitINISettings   bslightingshaderproperty.cpp:551
namespace f4m_1427ccad0 {
extern float DAT_1438c4c28;
extern float DAT_1438c4c40;
extern float DAT_1438c4c58;
extern float DAT_1438c4c70;
extern float DAT_1438c4c88;
extern float DAT_1438c4ce8;
extern float DAT_1438c4ca0;
extern float BSLightingShaderProperty_fSpecularLODFadeStart;
extern float BSLightingShaderProperty_fSpecularLODFadeEnd;
extern float BSLightingShaderProperty_fEnvmapLODFadeStart;
extern float BSLightingShaderProperty_fEnvmapLODFadeEnd;
extern float BSLightingShaderProperty_fDecalLODFadeStart;
extern float BSLightingShaderProperty_fDecalLODFadeEnd;
extern float BSLightingShaderProperty_fEyeEnvmapLODEnd;

void BSLightingShaderProperty_InitINISettings()
{
    float a = DAT_1438c4c28;
    float b = DAT_1438c4c40;
    float c = DAT_1438c4c58;
    float d = DAT_1438c4c70;
    float e = DAT_1438c4c88;
    float f = DAT_1438c4ce8;
    float g = DAT_1438c4ca0;

    BSLightingShaderProperty_fSpecularLODFadeStart = a;
    BSLightingShaderProperty_fSpecularLODFadeEnd = b;
    BSLightingShaderProperty_fEnvmapLODFadeStart = c;
    BSLightingShaderProperty_fEnvmapLODFadeEnd = d;
    BSLightingShaderProperty_fDecalLODFadeStart = e;
    BSLightingShaderProperty_fDecalLODFadeEnd = g;
    BSLightingShaderProperty_fEyeEnvmapLODEnd = f;
}
}   // namespace f4m_1427ccad0

// @f4 0x1427ccb40
// BSLightingShaderProperty::SetupGeometry   bslightingshaderproperty.cpp:725
namespace f4m_1427ccb50 {
// src: reasoned name

void BSLightingShaderProperty_MakeValidForRendering();

bool BSLightingShaderProperty_SetupGeometry()
{
    BSLightingShaderProperty_MakeValidForRendering();
    return 1;
}
}   // namespace f4m_1427ccb50

// @f4 0x1427ccde0
// BSLightingShaderProperty::ClearUnusedMaterialValues   bslightingshaderproperty.cpp:1071
namespace f4m_1427ccdf0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1427ccdf0_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint32_t NiColor_WHITE;
extern uint32_t DAT_143848c24;
extern uint32_t DAT_143848c28;

uint64_t BSLightingShaderProperty_ClearUnusedMaterialValues(uint64_t arg1)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg1 + 0x30);
    if (!((value211 & 1) > 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value151 + 0x60);
        *reinterpret_cast<uint32_t*>(value151 + 0x8c) = 0;
        const uint32_t value401 = NiColor_WHITE;
        *reinterpret_cast<uint32_t*>(value151 + 0x38) = value401;
        const uint32_t value491 = DAT_143848c24;
        *reinterpret_cast<uint32_t*>(value151 + 0x3c) = value491;
        const uint32_t value581 = DAT_143848c28;
        *reinterpret_cast<uint32_t*>(value151 + 0x88) = 0;
        *reinterpret_cast<uint32_t*>(value151 + 0x40) = value581;
        if (!(value301 == 0)) {
            *reinterpret_cast<uint64_t*>(value151 + 0x60) = static_cast<uint64_t>(0);
            const uint32_t atomicValue821 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value301)->value));
            if (!(atomicValue821 != 0)) {
                const uint64_t value881 = *reinterpret_cast<const uint64_t*>(value301);
                reinterpret_cast<DispatchInterface1427ccdf0_5b*>(value301)->Invoke();
            }
        }
    }
    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!((value941 & 0x8000) > 0)) {
        if (!((static_cast<uint8_t>(value941) & 4) > 0)) {
            *reinterpret_cast<uint32_t*>(value151 + 0x84) = 0;
        }
    }
    const uint8_t value1161 = *reinterpret_cast<const uint8_t*>(arg1 + 0x30);
    if (!((value1161 & 16) > 0)) {
        *reinterpret_cast<uint32_t*>(value151 + 0xb8) = 0;
    }
    return value941;
}
}   // namespace f4m_1427ccdf0

// @f4 0x1427cd1f0
// BSLightingShaderProperty::LoadTextureSet   bslightingshaderproperty.cpp:2748
namespace f4m_1427cd200 {
class BSShaderMaterial;

void BSLightingShaderMaterialBase_LoadTextureSet(BSShaderMaterial* material, uint32_t unk1, uint32_t unk2, bool unk3);

// A lighting shader property: flags at 0x30, its material at 0x58.  src: modding community (F4SE BSShaderProperty)
class BSLightingShaderProperty {
public:
    void LoadTextureSet(uint32_t unk1);

    char unk00[0x30];
    uint64_t flags;
    char unk38[0x20];
    BSShaderMaterial* shaderMaterial;
};

// Loads the material's textures (callers usually pass 0).  src: modding community (F4SE 0.6.23)
void BSLightingShaderProperty::LoadTextureSet(uint32_t unk1)
{
    BSLightingShaderMaterialBase_LoadTextureSet(shaderMaterial, unk1, 0, (flags & 0x1000) <= 0);
}
}   // namespace f4m_1427cd200

// @f4 0x1427cd210
// BSLightingShaderProperty::FindPerPixelLighting   bslightingshaderproperty.cpp:2821
namespace f4m_1427cd220 {
extern unsigned char BSLightingShaderProperty_ms_RTTI[];

class NiRTTI
{
public:
	const char* m_pcName;
	const NiRTTI* m_pkBaseRTTI;
};

class NiAVObject;
class NiNode;
class BSGeometry;
class BSFadeNode;
class BSMultiBoundNode;
class NiSwitchNode;
class NiCollisionObject;
class NiTimeController;
class NiExtraDataContainer;
class NiProperty;

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class U>
class NiTArray
{
public:
	virtual ~NiTArray();
	T* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiObject : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI();
	virtual const NiNode* IsNode();
	virtual NiNode* IsNode_2();
	virtual NiSwitchNode* IsSwitchNode();
	virtual BSFadeNode* IsFadeNode();
	virtual BSMultiBoundNode* IsMultiBoundNode();
	virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
	BSFixedString m_kName;
	NiPointer<NiTimeController> m_spControllers;
	NiExtraDataContainer* pExtra;
};

struct NiBound
{
	NiPoint3 m_kCenter;
	float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
	NiNode* m_pkParent;
	NiTransform m_kLocal;
	NiTransform m_kWorld;
	NiBound m_kWorldBound;
	NiTransform m_kPreviousWorld;
	NiPointer<NiCollisionObject> m_spCollisionObject;
	unsigned __int64 m_uFlags;
	unsigned __int64 uiUserData;
	float fFadeAmount;
	unsigned char eMultType;
	unsigned char cMeshLODFadingLevel;
	unsigned char ucCurrentMeshLODLevel;
	unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
	unsigned int DirtyState;
	float fMeshLODFadeAmount;
};

class BSGeometry : public NiAVObject
{
public:
	NiBound kModelBound;
	NiPointer<NiProperty> spProperties[2];
};

class NiProperty : public NiObjectNET
{
};

class BSShaderProperty : public NiProperty
{
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
	static BSLightingShaderProperty* FindPerPixelLighting(NiNode* apNode);
	static BSLightingShaderProperty* FindPerPixelLighting_Recurse(NiNode* apNode);
};

// src: PC_PDB_2019 0x1427cd220
BSLightingShaderProperty* BSLightingShaderProperty::FindPerPixelLighting(NiNode* apNode)
{
	unsigned short childCount = apNode->m_kChildren.m_usSize;
	if (childCount == 0)
		return 0;

	unsigned int childIndex = childCount - 1;
	for (;;)
	{
		NiAVObject* child = apNode->m_kChildren.m_pBase[childIndex].m_pObject;
		if (child != 0)
		{
			NiNode* childNode = child->IsNode_2();
			BSGeometry* childGeometry = child->IsGeometry();
			if (childNode != 0 && childGeometry == 0)
			{
				if (childNode->m_kChildren.m_usSize > 0)
				{
					NiAVObject* firstChild = childNode->m_kChildren.m_pBase[0].m_pObject;
					if (firstChild != 0)
						childGeometry = firstChild->IsGeometry();
				}
			}
			if (childGeometry != 0)
			{
				NiProperty* property = childGeometry->spProperties[1].m_pObject;
				if (property != 0 && property->GetRTTI() == (const NiRTTI*)BSLightingShaderProperty_ms_RTTI)
					return static_cast<BSLightingShaderProperty*>(property);
			}
			if (childIndex == 0)
				break;
			--childIndex;
			continue;
		}
		if (childIndex == 0)
			break;
		--childIndex;
	}
	return FindPerPixelLighting_Recurse(apNode);
}
}   // namespace f4m_1427cd220

// @f4 0x1427cd2f0
// BSLightingShaderProperty::FindPerPixelLighting_Recurse   bslightingshaderproperty.cpp:2777
namespace f4m_1427cd300 {
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSLightingShaderProperty;

class NiRTTI;

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;

class BSShaderProperty : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    static BSLightingShaderProperty* FindPerPixelLighting_Recurse(NiNode* apNode);
};

class NiAVObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();

    BSFixedString kName;
    void* pControllers;
    void* pExtraData;
    uint64_t unk28;
    NiNode* pParent;
    uint64_t unk38;
    NiTransform kLocal;
    NiTransform kWorld;
    NiTransform kPreviousWorld;
    NiPoint3 kWorldBoundCenter;
    float fWorldBoundRadius;
    uint64_t uiFlags;
    uint64_t unk118;
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

protected:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    unsigned int GetChildCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_kChildren.GetAt(auiIndex); }

    NiTObjectArray m_kChildren;
    uint32_t uiDirtyState;
    float fMeshLODFadeAmount;
};

class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* QShaderProperty() const { return pShaderProperty; }

    NiPoint3 kModelBoundCenter;
    float fModelBoundRadius;
    void* pAlphaProperty;
    BSShaderProperty* pShaderProperty;
};

// src: PC_PDB_2019 0x1427cd300
BSLightingShaderProperty* BSLightingShaderProperty::FindPerPixelLighting_Recurse(NiNode* apNode)
{
    BSLightingShaderProperty* pResult = 0;
    if (apNode->GetChildCount() == 0)
    {
        return 0;
    }

    unsigned int uiChildCount = apNode->GetChildCount();
    for (unsigned int uiIndex = 0; uiIndex < uiChildCount; ++uiIndex)
    {
        if (pResult)
        {
            return pResult;
        }

        NiAVObject* pChild = apNode->GetAt(uiIndex);
        if (pChild)
        {
            if (pChild->IsNode())
            {
                pResult = FindPerPixelLighting_Recurse(static_cast<NiNode*>(pChild));
            }
            else if (pChild->IsGeometry())
            {
                BSShaderProperty* pProperty = static_cast<BSGeometry*>(pChild)->QShaderProperty();
                if (pProperty && pProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
                {
                    return static_cast<BSLightingShaderProperty*>(pProperty);
                }
            }
        }
    }

    return pResult;
}
}   // namespace f4m_1427cd300

// @f4 0x1427cd3d0
// BSLightingShaderProperty::GetRootName   bslightingshaderproperty.cpp:564
namespace f4m_1427cd3e0 {
struct Obj { char m_pad[1]; };
Obj* BSLightingShaderProperty_GetRootName(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_1427cd3e0

// @f4 0x1427cd3e0
// BSLightingShaderProperty::SetRefractionRecurse   bslightingshaderproperty.cpp:2697
namespace f4m_1427cd3f0 {
struct Type;extern Type BSLightingShaderProperty_ms_RTTI;struct Node;struct Object;
struct Property{virtual void v0();virtual void v1();virtual Type* GetType();void* p8;void* p10;void* p18;void* p20;void* p28;unsigned __int64 flags:32;void BSShaderProperty_SetFlag(unsigned,bool);void BSShaderProperty_MakeUnique();void BSLightingShaderProperty_SetRefractionPower(float);unsigned __int64 GetFlags(){return flags;}};
struct Object{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual Node* AsNode();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual Object* AsGeometry();void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;Property* property;};
struct Node{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;Object** children;unsigned short capacity,count;};
void BSLightingShaderProperty_SetRefractionRecurse(Object*o,bool enabled,float value,bool other){if(!o)return;if(o->AsGeometry()){Property*p=o->AsGeometry()->property;if(p){p->BSShaderProperty_SetFlag(2,enabled);if(p->GetType()==&BSLightingShaderProperty_ms_RTTI&&(p->GetFlags()&0x8000ui64)<=0){p->BSShaderProperty_MakeUnique();p->BSShaderProperty_SetFlag(13,enabled);p->BSLightingShaderProperty_SetRefractionPower(value);}}}else{Node*n=o->AsNode();if(n){unsigned count=n->count;for(unsigned i=0;i<count;++i){Object*c=n->children[i];if(c)BSLightingShaderProperty_SetRefractionRecurse(c,enabled,value,other);}}}}
}   // namespace f4m_1427cd3f0

// @f4 0x1427cd510
// BSLightingShaderProperty::DetermineBaseTechnique   bslightingshaderproperty.cpp:1117
namespace f4m_1427cd520 {
// src: PC_PDB_2019 0x1427cd520

class BSGeometry;

class BSLightingShaderProperty {
public:
    uint8_t unk00[0x30];
    uint64_t flags;

    uint32_t DetermineBaseTechnique(BSGeometry* apGeom) const;
};

uint32_t BSLightingShaderProperty::DetermineBaseTechnique(BSGeometry*) const {
    uint64_t f = flags;
    bool b01 = (f & 0x2ULL) > 0;
    bool b12 = (f & 0x1000ULL) > 0;
    bool b61 = (f & 0x2000000000000000ULL) > 0;
    bool b07 = (f & 0x80ULL) > 0;
    bool b38 = (f & 0x4000000000ULL) > 0;
    bool b18 = (f & 0x40000ULL) > 0;
    bool b10 = (f & 0x400ULL) > 0;
    bool b21 = (f & 0x200000ULL) > 0;
    bool b14 = (f & 0x4000ULL) > 0;
    bool b46 = (f & 0x400000000000ULL) > 0;
    bool b33 = (f & 0x200000000ULL) > 0;
    bool b34 = (f & 0x400000000ULL) > 0;
    bool b23 = (f & 0x800000ULL) > 0;
    bool b56 = (f & 0x100000000000000ULL) > 0;
    bool b53 = (f & 0x20000000000000ULL) > 0;
    bool b37 = (f & 0x2000000000ULL) > 0;
    bool b17 = (f & 0x20000ULL) > 0;

    uint32_t tech = 0;
    uint32_t sub = 0;
    if (b37) {
        sub = 1;
    }
    if (b01) {
        sub |= 2;
    }
    if (b12) {
        sub |= 4;
    }
    if (b23) {
        sub |= 8;
    }
    if (b53) {
        sub |= 0x10;
    }
    if (b07) {
        tech = 1;
    }
    if (b38) {
        tech = 2;
    }
    if (b10) {
        tech = 4;
    }
    if (b21) {
        tech = 5;
    }
    if (b18) {
        tech = 6;
    }
    if (b14) {
        tech = 8;
    }
    if (b46) {
        tech = 0x13;
    }
    if (b33) {
        tech = 0x12;
    }
    if (b56) {
        tech = 0xb;
    }
    if (b61) {
        tech = 0xc;
    }
    if (b34) {
        tech = 0xd;
    }
    if (b17) {
        tech = 0x10;
    }
    return (tech << 8) | sub;
}
}   // namespace f4m_1427cd520

// @f4 0x1427cd6f0
// BSLightingShaderProperty::DetermineUtilityShaderDecl   bslightingshaderproperty.cpp:1180
namespace f4m_1427cd700 {
// An object carrying a 64-bit flag word at +0x30.  src: reasoned name
struct FlagOwner
{
    uint8_t m_auGap00[0x30];
    uint64_t m_uFlags;  // 0x30
};

// src: reasoned name — maps the flag word to a small feature mask.
uint32_t BSLightingShaderProperty_DetermineUtilityShaderDecl(FlagOwner* self)
{
    uint64_t flags = self->m_uFlags;
    uint32_t mask = ((flags & 0x1000) <= 0) ? 0x1a : 2;

    if ((flags & 2) > 0)
        mask |= 4;
    if ((flags & 0x2000000000ULL) > 0)
        mask |= 1;
    if ((flags & 0x4000) > 0)
        mask |= 0x20;
    if ((flags & 0x20000) > 0)
        mask |= 0x40;

    if ((flags & 0x2000000000000000ULL) > 0 && (flags & 0x1000000000000000ULL) <= 0)
        mask |= 1u << 26;
    if ((flags & 0x2000000000000000ULL) > 0 && (flags & 0x1000000000000000ULL) > 0)
        mask |= 1u << 30;

    return mask;
}
}   // namespace f4m_1427cd700

// @f4 0x1427cf7b0
// BSLightingShaderProperty::AddToDebugTintTable   bslightingshaderproperty.cpp:2873
namespace f4m_1427cf7c0 {
// src: PC_PDB_2019 0x1427cf7c0

class NiColor
{
public:
    float r;    // 0x00
    float g;    // 0x04
    float b;    // 0x08
};

template <class T, class U>
struct ArrayEqualFunctor
{
};

template <class T, class Allocator>
class BSTArray
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(allocator.data)[index];
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(functor, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
            *pEntry = arValue;
    }
    return index;
}

template <class T, class EqualFunctor, class Allocator, class U>
unsigned int Find(BSTArray<T, Allocator> const& arArray, U const& arValue, unsigned int aStartIndex, EqualFunctor const& aFunctor);

extern BSTArray<NiColor, BSTArrayHeapAllocator> BSLightingShaderProperty_DebugTintColorTableS;

class BSLightingShaderProperty
{
public:
    static unsigned int AddToDebugTintTable(NiColor const& aColor);
};

unsigned int BSLightingShaderProperty::AddToDebugTintTable(NiColor const& aColor)
{
    ArrayEqualFunctor<NiColor, NiColor> equal;
    uint32_t index = Find(BSLightingShaderProperty_DebugTintColorTableS, aColor, 0, equal);
    if (index == uint32_t(-1))
        index = AppendValue(BSLightingShaderProperty_DebugTintColorTableS, aColor);
    return index;
}
}   // namespace f4m_1427cf7c0

// @f4 0x1427cf850
// BSLightingShaderProperty::UpdateStencilRef   bslightingshaderproperty.cpp:3051
namespace f4m_1427cf860 {
extern "C" uint64_t BSShaderManager_GetShader(uint32_t id);

struct Node_1427cf860 {
    uint8_t* unk00;
    uint64_t unk08;
    uint8_t unk10[0x28];
    Node_1427cf860* unk38;
};

struct List_1427cf860 {
    uint8_t unk00[0x38];
    Node_1427cf860* head;
};

extern "C" void BSLightingShaderProperty_UpdateStencilRef(List_1427cf860* self, uint16_t value)
{
    Node_1427cf860* node = self->head;
    if (node == nullptr) {
        return;
    }
    do {
        uint64_t id = BSShaderManager_GetShader(4);
        if (node->unk08 == id) {
            uint8_t* p = node->unk00;
            if (p != nullptr) {
                p[7] = static_cast<uint8_t>(value);
            }
        }
        node = node->unk38;
    } while (node != nullptr);
}
}   // namespace f4m_1427cf860

// @f4 0x1427cf8a0
// BSLightingShaderProperty::AcceptsEffectData   bslightingshaderproperty.cpp:2936
namespace f4m_1427cf8b0 {
class BSLightingShaderProperty
{
public:
    bool AcceptsEffectData() const;

private:
    char m_kUnused00[0x30];        // +0x00
    unsigned long long m_uiFlags;  // +0x30
};

bool BSLightingShaderProperty::AcceptsEffectData() const
{
    bool bAccept = true;

    if ((m_uiFlags & 0x8000) > 0 || (m_uiFlags & 4) > 0)
        bAccept = false;

    return bAccept;
}
}   // namespace f4m_1427cf8b0

// @f4 0x1427cf8c0
// BSLightingShaderProperty::ForEachTexture   bslightingshaderproperty.cpp:2952
namespace f4m_1427cf8d0 {
struct ShaderTexture;

// Visitor over shader textures: Visit returns <= 0 to stop the walk.
class TextureVisitor
{
public:
    virtual ~TextureVisitor();
    virtual int Visit(ShaderTexture* texture);
};

// Shader material; slot 11 fills out with up to max textures and returns how many.
class ShaderMaterial
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual uint32_t GetTextures(ShaderTexture** out, uint32_t max);
};

// Extra texture set of the property: three optional textures.
struct ExtraTextures
{
    uint8_t headerData[0x10];
    ShaderTexture* first;   // 0x10
    ShaderTexture* second;  // 0x18
    ShaderTexture* third;   // 0x20
};

// BSLightingShaderProperty: the extra textures at 0x50 and the material at 0x58.
struct LightingShaderProperty
{
    uint8_t headerData[0x50];
    ExtraTextures* extraTextures;  // 0x50
    ShaderMaterial* material;      // 0x58
};

// Visits the material's textures and then the extra ones; stops at the first result <= 0 and returns it.
int BSLightingShaderProperty_ForEachTexture(LightingShaderProperty* property, TextureVisitor* visitor)
{
    int result = 1;
    ShaderTexture* textures[20];
    uint32_t count = property->material->GetTextures(textures, 20);
    for (uint32_t i = 0; i < count; ++i)
    {
        result = visitor->Visit(textures[i]);
        if (result <= 0)
            return result;
    }

    ExtraTextures* extra = property->extraTextures;
    if (extra)
    {
        if (extra->first)
        {
            result = visitor->Visit(extra->first);
            if (result <= 0)
                return result;
        }
        if (extra->second)
        {
            result = visitor->Visit(extra->second);
            if (result <= 0)
                return result;
        }
        if (extra->third)
        {
            result = visitor->Visit(extra->third);
            if (result <= 0)
                return result;
        }
    }
    return result;
}
}   // namespace f4m_1427cf8d0

// @f4 0x1427cf9b0
// BSLightingShaderProperty::ComputeCRC32   bslightingshaderproperty.cpp:3009
namespace f4m_1427cf9c0 {
struct NiAlphaProperty;

class BSLightingShaderProperty
{
public:
    unsigned int ComputeCRC32(NiAlphaProperty* apAlphaProperty) const;
};

struct NiColorA_1427cf9c0 {
    float r;
    float g;
    float b;
    float a;
};

struct FlagBits_1427cf9c0 {
    uint16_t unk00 : 1;
    uint16_t unk01 : 4;
    uint16_t unk05 : 4;
    uint16_t unk09 : 1;
    uint16_t unk0a : 3;
    uint8_t unk02;
};

struct FlagsObject_1427cf9c0 {
    uint8_t unk00[0x28];
    FlagBits_1427cf9c0 flags;
};

extern "C" {
extern FlagsObject_1427cf9c0* NiAlphaProperty_ms_spDefault;
void BSCRC32_GenerateCRC(void*, const void*, uint32_t, uint32_t);
}

struct VirtualObject_1427cf9c0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t arg, bool flag) = 0;
    uint8_t unknown08[0x28];
    uint32_t unk30;
};

struct MainObject_1427cf9c0 {
    uint8_t unk00[0x58];
    VirtualObject_1427cf9c0* unk58;
    uint8_t unk60[0x10];
    NiColorA_1427cf9c0 kProjectedUVParams;
    NiColorA_1427cf9c0 kProjectedUVColor;
    uint8_t unk90[0x28];
    NiColorA_1427cf9c0* pEmitColor;
    uint8_t unkC0[8];
    float unkC8;
    float unkCC;
    float unkD0;
    float unkD4;
};

struct Data_1427cf9c0 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    uint8_t unk3c;
    uint8_t unk3d;
    uint16_t pad3e;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint8_t unk4c;
    uint8_t pad4d[3];
};

// src: PC_PDB_2019 0x1427cf9c0
unsigned int BSLightingShaderProperty::ComputeCRC32(NiAlphaProperty* apAlphaProperty) const
{
    Data_1427cf9c0 db;
    db.unk10 = 0.0f;
    db.unk14 = 0.0f;
    db.unk18 = 0.0f;
    db.unk1c = 0.0f;
    db.unk20 = 0.0f;
    db.unk24 = 0.0f;
    db.unk28 = 0.0f;
    db.unk2c = 0.0f;
    db.unk30 = 0.0f;
    db.unk34 = 0.0f;
    db.unk38 = 0.0f;

    MainObject_1427cf9c0* self = (MainObject_1427cf9c0*)this;
    VirtualObject_1427cf9c0* vobj = self->unk58;
    uint32_t seed = vobj->unk18(vobj->unk30, false);
    NiColorA_1427cf9c0* source = self->pEmitColor;

    db.unk00 = self->unkC8;
    db.unk04 = self->unkCC;
    db.unk08 = self->unkD0;
    db.unk0c = self->unkD4;
    db.unk10 = source->r;
    db.unk14 = source->g;
    db.unk18 = source->b;
    db.unk20 = self->kProjectedUVParams.g;
    db.unk1c = self->kProjectedUVParams.r;
    db.unk28 = self->kProjectedUVParams.a;
    db.unk24 = self->kProjectedUVParams.b;
    db.unk30 = self->kProjectedUVColor.g;
    db.unk2c = self->kProjectedUVColor.r;
    db.unk38 = self->kProjectedUVColor.a;
    db.unk34 = self->kProjectedUVColor.b;

    FlagsObject_1427cf9c0* effective = apAlphaProperty ? (FlagsObject_1427cf9c0*)apAlphaProperty : NiAlphaProperty_ms_spDefault;
    db.unk3c = effective->flags.unk02;
    db.unk3d = effective->flags.unk09;
    db.unk40 = effective->flags.unk0a;
    db.unk44 = effective->flags.unk01;
    db.unk48 = effective->flags.unk05;
    db.unk4c = effective->flags.unk00;

    uint32_t result;
    BSCRC32_GenerateCRC(&result, &db, 0x50, seed);
    return result;
}
}   // namespace f4m_1427cf9c0

// @f4 0x1427cfb30
// BSLightingShaderProperty::DoClearRenderPasses   bslightingshaderproperty.cpp:2996
namespace f4m_1427cfb40 {
uint64_t BSShaderProperty_RenderPassArray_Clear(uint64_t);
uint64_t BSRenderPass_dtor(uint64_t);
uint64_t BSRenderPass_op_delete(uint64_t, uint32_t);

uint64_t BSLightingShaderProperty_DoClearRenderPasses(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0x90;
    uint64_t loopValue2 = static_cast<uint64_t>(2);
    for (;;) {
        const uint64_t callResult351 = BSShaderProperty_RenderPassArray_Clear(loopValue1);
        loopValue1 = (loopValue1 + 8);
        loopValue2 = (loopValue2 - 1);
        if (loopValue2 != 0) {
            continue;
        } else {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa8);
            loopValue1 = value491;
            if (loopValue1 == 0) {
                return callResult351;
            } else {
                BSRenderPass_dtor(loopValue1);
                const uint64_t callResult751 = BSRenderPass_op_delete(loopValue1, static_cast<uint32_t>(loopValue2 + 0x58));
                *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = loopValue2;
                return callResult751;
            }
        }
    }
}
}   // namespace f4m_1427cfb40

// @f4 0x1427cfbc0
// <lambda_f7a9a51fa56ad48107c9d3eba840bf39>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1427cfbd0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f7a9a51f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1427cfbd0

// @f4 0x1427cfc50
// <lambda_a8c9704881a290d1b5934f0960663082>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1427cfc60 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a8c97048_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427cfc60

// @f4 0x1427cfc70
// <lambda_a8c9704881a290d1b5934f0960663082>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1427cfc80 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_a8c97048(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427cfc80

// @f4 0x1427cfca0
// BSCRC32::CRC<`BSLightingShaderProperty::ComputeCRC32'::`2'::Databuffer>   bscrc32.h:107
namespace f4m_1427cfcb0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-80 handle for the object and value.
uint32_t BSCRC32_CRC(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, object, 80, value);
    return handle.value;
}
}   // namespace f4m_1427cfcb0

// @f4 0x1427cfcd0
// BSCRC32::CRC<`BSLightingShaderProperty::ComputeCRC32'::`2'::Databuffer,BSIntToType<80> >   bscrc32.h:71
namespace f4m_1427cfce0 {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x50-byte object, continuing from seed.
uint32_t BSCRC32_CRC_2(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, object, 0x50, seed);
    return result;
}
}   // namespace f4m_1427cfce0

// @f4 0x1427cfec0
// BSTArray<NiColor,BSTArrayHeapAllocator>::BSTArray<NiColor,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427cfed0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427cfed0

// @f4 0x1427cff00
// BSTArray<NiColor,BSTArrayHeapAllocator>::~BSTArray<NiColor,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1427cff10 {
struct NiColor;  // NiColor
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiColor, BSTArrayHeapAllocator>
struct NiColorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiColorArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1427cff10

// @f4 0x1427cff90
// BSLightingShaderProperty::`scalar deleting destructor'
namespace f4m_1427cffa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderProperty_dtor(void*, int);

void* BSLightingShaderProperty_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderProperty_dtor(apArg1, apArg2);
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
}   // namespace f4m_1427cffa0

// @f4 0x1427cfff0
// BSTArray<NiColor,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427d0000 {
// NiColor
struct NiColor {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiColor, BSTArrayHeapAllocator>
struct NiColorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiColor& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiColorArray::Add(const NiColor& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiColor));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiColor*>(data)[index]) NiColor(item);
    }
    return index;
}
}   // namespace f4m_1427d0000

// @f4 0x1427d0070
// BSTArray<NiColor,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427d0080 {
struct NiColor;  // NiColor

// BSTArray<NiColor, BSTArrayHeapAllocator>
struct NiColorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiColorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiColor) */);
}
}   // namespace f4m_1427d0080

// @f4 0x1427d00b0
// BSTArray<NiColor,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427d00c0 {
struct NiColor;  // NiColor

// BSTArray<NiColor, BSTArrayHeapAllocator>
struct NiColorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiColorArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1427d00c0

// @f4 0x1427d00e0
// BSTArray<NiColor,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1427d00f0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1427d00f0

// @f4 0x1427d00f0
// BSLightingShaderProperty::GetBaseTexture   bslightingshaderproperty.h:83
namespace f4m_1427d0100 {
struct Inner_1427d0100
{
    uint8_t unk00[0x48];
    void* value; // 0x48
};

struct Object_1427d0100
{
    void* BSLightingShaderProperty_GetBaseTexture() const;

    uint8_t unk00[0x58];
    Inner_1427d0100* inner; // 0x58
};

// Returns the inner object's value.
void* Object_1427d0100::BSLightingShaderProperty_GetBaseTexture() const
{
    return inner->value;
}
}   // namespace f4m_1427d0100

// @f4 0x1427d0100
// NiAlphaProperty::GetDefault   nialphaproperty.inl:145
namespace f4m_1427d0110 {
extern void* NiAlphaProperty_ms_spDefault;

void* NiAlphaProperty_GetDefault()
{
    return NiAlphaProperty_ms_spDefault;
}
}   // namespace f4m_1427d0110

// @f4 0x1427d0110
// BSShaderManager::GetInterior   bsshadermanager.h:500
namespace f4m_1427d0120 {
extern uint8_t DAT_146721bc4;

uint32_t BSShaderManager_GetInterior()
{
    return DAT_146721bc4;
}
}   // namespace f4m_1427d0120

// @f4 0x1427d0120
// BSLightingShaderProperty::GetMaterialType   bslightingshaderproperty.h:297
namespace f4m_1427d0130 {
class BSLightingShaderProperty;

unsigned int BSLightingShaderProperty_GetMaterialType(const BSLightingShaderProperty*)
{
    return 2u;
}
}   // namespace f4m_1427d0130

// @f4 0x1427d0130
// BSLightingShaderProperty::GetRTTI   bslightingshaderproperty.h:58
namespace f4m_1427d0140 {
struct NiRTTI;
extern const NiRTTI BSLightingShaderProperty_ms_RTTI;

class BSLightingShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderProperty::GetRTTI() const
{
    return &BSLightingShaderProperty_ms_RTTI;
}
}   // namespace f4m_1427d0140

// @f4 0x1427d0140
// BSLightingShaderProperty::GetSpecularColor   bslightingshaderproperty.h:404
namespace f4m_1427d0150 {
// Returns the linked node's position (+0x38) scaled by its scale (+0x8c). Real name unknown.

// src: Gamebryo (NiPoint3)
struct NiPoint3
{
    NiPoint3& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float x, y, z;
};

struct ScaledNode1427d0150
{
    char unk00[0x38];
    NiPoint3 position;   // 38
    char unk44[0x8c - 0x44];
    float scale;         // 8c
};

struct NodeOwner1427d0150
{
    NiPoint3 GetScaledPosition() const;

    char unk00[0x58];
    ScaledNode1427d0150* node;   // 58
};

NiPoint3 NodeOwner1427d0150::GetScaledPosition() const
{
    NiPoint3 result = node->position;
    result *= node->scale;
    return result;
}
}   // namespace f4m_1427d0150

// @f4 0x1427d0190
// BSLightingShaderUniqueFeatures::GetUniqueFeatureMask   bslightingshadercommon.h:104
namespace f4m_1427d01a0 {
int BSLightingShaderUniqueFeatures_GetUniqueFeatureMask(int value) { return value << 8; }
}   // namespace f4m_1427d01a0

// @f4 0x1427d01a0
// BSEffectShaderData::QAlpha   bseffectshaderdata.h:335
namespace f4m_1427d01b0 {
uint32_t BSEffectShaderData_QAlpha(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x83);
}
}   // namespace f4m_1427d01b0

// @f4 0x1427d01b0
// BSEffectShaderData::QAlphaDestBlend   bseffectshaderdata.h:255
namespace f4m_1427d01c0 {
struct UnkObject {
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
    uint32_t unk70;
    int unk74;
};

int BSEffectShaderData_QAlphaDestBlend(UnkObject* self) {
    return self->unk74;
}
}   // namespace f4m_1427d01c0

// @f4 0x1427d01c0
// BSShaderPropertyLightData::QAnyShadowAccumFlag   bsshaderpropertylightdata.h:132
namespace f4m_1427d01d0 {
// An object with an unsigned count at +0x4.
struct Counted_1427d01d0
{
	unsigned int unk00;
	unsigned int m_count;  // 04

	int BSShaderPropertyLightData_QAnyShadowAccumFlag();
};

// Is the count above zero?
int Counted_1427d01d0::BSShaderPropertyLightData_QAnyShadowAccumFlag()
{
	return m_count > 0;
}
}   // namespace f4m_1427d01d0

// @f4 0x1427d01d0
// BSEffectShaderData::QBaseTextureProjectedUVs   bseffectshaderdata.h:320
namespace f4m_1427d01e0 {
uint32_t BSEffectShaderData_QBaseTextureProjectedUVs(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x80);
}
}   // namespace f4m_1427d01e0

// @f4 0x1427d01e0
// BSEffectShaderData::QBlockOutTexture   bseffectshaderdata.h:94
namespace f4m_1427d01f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BSEffectShaderData_QBlockOutTexture(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1427d01f0

// @f4 0x1427d01f0
// BSFadeNode::QCurrentDecalFade   bsfadenode.h:295
namespace f4m_1427d0200 {
float BSFadeNode_QCurrentDecalFade(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1a4);
}
}   // namespace f4m_1427d0200

// @f4 0x1427d0200
// BSShaderAccumulator::QDepthPassIndex   bsshaderaccumulator.h:241
namespace f4m_1427d0210 {
uint32_t BSShaderAccumulator_QDepthPassIndex(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x580);
}
}   // namespace f4m_1427d0210

// @f4 0x1427d0210
// BSLightingShaderMaterialEnvmap::QEnvTexture   bslightingshadermaterial.h:304
namespace f4m_1427d0220 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* BSLightingShaderMaterialEnvmap_QEnvTexture(Obj* self) { return self->m_value; }
}   // namespace f4m_1427d0220

// @f4 0x1427d0220
// BSEffectShaderData::QGrayscaleToAlpha   bseffectshaderdata.h:300
namespace f4m_1427d0230 {
// Stand-in for the object whose byte at +0x7e is read.
struct ByteTarget {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* unk60;    // +0x60
    void* unk68;    // +0x68
    void* unk70;    // +0x70
    uint8_t unk78;  // +0x78
    uint8_t unk79;  // +0x79
    uint8_t unk7a;  // +0x7a
    uint8_t unk7b;  // +0x7b
    uint8_t unk7c;  // +0x7c
    uint8_t unk7d;  // +0x7d
    uint8_t unk7e;  // +0x7e
    uint8_t unk7f;  // +0x7f
};

uint8_t BSEffectShaderData_QGrayscaleToAlpha(ByteTarget* self)
{
    return self->unk7e;
}
}   // namespace f4m_1427d0230

// @f4 0x1427d0230
// BSEffectShaderData::QGrayscaleToColor   bseffectshaderdata.h:290
namespace f4m_1427d0240 {
// Stand-in for the object whose byte at +0x7d is read.
struct ByteView7d {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* unk60;    // +0x60
    void* unk68;    // +0x68
    void* unk70;    // +0x70
    uint8_t unk78;  // +0x78
    uint8_t unk79;  // +0x79
    uint8_t unk7a;  // +0x7a
    uint8_t unk7b;  // +0x7b
    uint8_t unk7c;  // +0x7c
    uint8_t unk7d;  // +0x7d
    uint8_t unk7e;  // +0x7e
    uint8_t unk7f;  // +0x7f
};

uint8_t BSEffectShaderData_QGrayscaleToColor(ByteView7d* self)
{
    return self->unk7d;
}
}   // namespace f4m_1427d0240

// @f4 0x1427d0240
// BSEffectShaderData::QIgnoreBaseGeometryTextureAlpha   bseffectshaderdata.h:327
namespace f4m_1427d0250 {
uint32_t BSEffectShaderData_QIgnoreBaseGeometryTextureAlpha(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x81);
}
}   // namespace f4m_1427d0250

// @f4 0x1427d0250
// BSEffectShaderData::QIgnoreTextureAlpha   bseffectshaderdata.h:310
namespace f4m_1427d0260 {
// Stand-in for the object whose byte at +0x7f is read.
struct ByteView7f {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* unk60;    // +0x60
    void* unk68;    // +0x68
    void* unk70;    // +0x70
    uint8_t unk78;  // +0x78
    uint8_t unk79;  // +0x79
    uint8_t unk7a;  // +0x7a
    uint8_t unk7b;  // +0x7b
    uint8_t unk7c;  // +0x7c
    uint8_t unk7d;  // +0x7d
    uint8_t unk7e;  // +0x7e
    uint8_t unk7f;  // +0x7f
};

uint8_t BSEffectShaderData_QIgnoreTextureAlpha(ByteView7f* self)
{
    return self->unk7f;
}
}   // namespace f4m_1427d0260

// @f4 0x1427d0260
// BSEffectShaderData::QLighting   bseffectshaderdata.h:331
namespace f4m_1427d0270 {
uint32_t BSEffectShaderData_QLighting(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x82);
}
}   // namespace f4m_1427d0270

// @f4 0x1427d0270
// BSShadowLight::QMapCount   bsshadowlight.h:154
namespace f4m_1427d0280 {
struct Obj {
    char m_pad_0x0[0x190];
    int m_value;
};

int BSShadowLight_QMapCount(Obj* self) { return self->m_value; }
}   // namespace f4m_1427d0280

// @f4 0x1427d0280
// BSLightingShaderProperty::QMaterialAlpha   bslightingshaderproperty.h:363
namespace f4m_1427d0290 {
struct Inner1427d0290 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    float value; // 0x80
};

struct Self1427d0290 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    Inner1427d0290* inner; // 0x58
};

// src: reasoned - reads a float at +0x80 of the object held at +0x58.
float BSLightingShaderProperty_QMaterialAlpha(Self1427d0290* self)
{
    return self->inner->value;
}
}   // namespace f4m_1427d0290

// @f4 0x1427d0290
// BSEffectShaderData::QPaletteTexture   bseffectshaderdata.h:84
namespace f4m_1427d02a0 {
// Returns the 8 bytes stored at offset 0x18 of the object passed in rcx.
void * BSEffectShaderData_QPaletteTexture(void * object)
{
    return *(void **)((char *)object + 0x18);
}
}   // namespace f4m_1427d02a0

// @f4 0x1427d02a0
// BSFadeNode::QPreviousShaderLODLevel   bsfadenode.h:298
namespace f4m_1427d02b0 {
float BSFadeNode_QPreviousShaderLODLevel(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1bc);
}
}   // namespace f4m_1427d02b0

// @f4 0x1427d02b0
// BSShaderPropertyLightData::QShadowAccumFlags   bsshaderpropertylightdata.h:57
namespace f4m_1427d02c0 {
// Reader of a 32-bit field at offset 4 of the object in rcx.
class Object
{
public:
    int32_t unk00;
    int32_t value;
};

int32_t BSShaderPropertyLightData_QShadowAccumFlags(Object *self)
{
    return self->value;
}
}   // namespace f4m_1427d02c0

// @f4 0x1427d02c0
// BSLightingShaderProperty::QSmoothness   bslightingshaderproperty.h:368
namespace f4m_1427d02d0 {
struct Inner1427d02d0 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    float value; // 0x88
};

struct Self1427d02d0 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    Inner1427d02d0* inner; // 0x58
};

// src: reasoned - reads a float at +0x88 of the object held at +0x58.
float BSLightingShaderProperty_QSmoothness(Self1427d02d0* self)
{
    return self->inner->value;
}
}   // namespace f4m_1427d02d0

// @f4 0x1427d02d0
// BSShaderAccumulator::QZPrePass   bsshaderaccumulator.h:151
namespace f4m_1427d02e0 {
uint32_t BSShaderAccumulator_QZPrePass(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0xb1);
}
}   // namespace f4m_1427d02e0

// @f4 0x1427d02e0
// BSLightingShaderProperty::ReplaceEmitColor   bslightingshaderproperty.h:590
namespace f4m_1427d02f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    uint8_t pad34[0x84];
    void* mb8; // +0xb8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void BSShaderProperty_SetFlag(Object*, int, int);

void BSLightingShaderProperty_ReplaceEmitColor(Object* apArg1, void* apArg2)
{
    if ((unsigned __int64)(apArg1->m30 & 0x400000) > 0)
    {
        void* value3 = apArg1->mb8;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg1->mb8;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value3 = value;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
    }
    apArg1->mb8 = apArg2;
    BSShaderProperty_SetFlag(apArg1, 0 + 0x16, 0);
}
}   // namespace f4m_1427d02f0

// @f4 0x1427d0360
// BSLightingShaderProperty::SetMaterialAlpha   bslightingshaderproperty.h:424
namespace f4m_1427d0370 {
struct Inner1427d0370 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    float value; // 0x80
};

struct Self1427d0370 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    Inner1427d0370* inner; // 0x58
};

// src: reasoned - writes a float at +0x80 of the object held at +0x58.
void BSLightingShaderProperty_SetMaterialAlpha(Self1427d0370* self, float value)
{
    self->inner->value = value;
}
}   // namespace f4m_1427d0370

// @f4 0x142b49c60
// `dynamic initializer for 'BSLightingShaderProperty::DebugTintColorTableS''   bslightingshaderproperty.cpp:103
namespace f4m_142b49c70 {
extern unsigned char BSLightingShaderProperty_DebugTintColorTableS[];
extern unsigned char DAT_146721928[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_DebugTintColorTableS();

void init_DebugTintColorTableS()
{
    BSTArrayHeapAllocator_ctor(BSLightingShaderProperty_DebugTintColorTableS);
    BSTArrayBase_ctor(DAT_146721928);
    atexit_f(destroy_DebugTintColorTableS);
}
}   // namespace f4m_142b49c70

// @f4 0x142b49ca0
// `dynamic initializer for 'BSLightingShaderProperty::ms_RTTI''   bslightingshaderproperty.cpp:101
namespace f4m_142b49cb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderProperty type by name.  src: STRING "BSLightingShaderProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderProperty_ms_RTTI, "BSLightingShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace f4m_142b49cb0

// @f4 0x142c07ff0
// `dynamic atexit destructor for 'BSLightingShaderProperty::DebugTintColorTableS''
namespace f4m_142c08000 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSLightingShaderProperty_DebugTintColorTableS;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_DebugTintColorTableS()
{
    if (BSLightingShaderProperty_DebugTintColorTableS.heap.data) {
        BSTArray_DestructItems(&BSLightingShaderProperty_DebugTintColorTableS, 0, BSLightingShaderProperty_DebugTintColorTableS.base.size);
        BSLightingShaderProperty_DebugTintColorTableS.heap.Deallocate();
        BSLightingShaderProperty_DebugTintColorTableS.base.size = 0;
    }
    BSTArrayBase_dtor(&BSLightingShaderProperty_DebugTintColorTableS.base);
    BSTArrayHeapAllocator_dtor(&BSLightingShaderProperty_DebugTintColorTableS.heap);
}
}   // namespace f4m_142c08000

// @f4 0x142c08520
// `BSLightingShaderProperty::GetRenderPasses'::`117'::`dynamic atexit destructor for 'strBoneTintingED''
namespace f4m_142c08530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strBoneTintingED_f;
void BSFixedString_dtor(void *object);

void GetRenderPasses_117_destroy_strBoneTintingED() { BSFixedString_dtor(&strBoneTintingED_f); }
}   // namespace f4m_142c08530
