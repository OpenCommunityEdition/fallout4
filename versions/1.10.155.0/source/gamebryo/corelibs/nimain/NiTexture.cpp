#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141ba4ae0
// NiTexture::~NiTexture   nitexture.cpp:182
namespace f4m_141ba4af0 {
extern "C" void NiTexture_RemoveTextureFromList(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142e152c8;
extern "C" void* DAT_142c4cc38;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct Cls_141ba4af0 {
    void* vtable;
    uint8_t unk08[8];
    uint8_t unk10[0x20];
    void* unk30;
    void* unk38;
};

struct RefCounted_141ba4af0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" void NiTexture_dtor(Cls_141ba4af0* self)
{
    void* rdx = self->unk38;
    self->vtable = &DAT_142e152c8;
    if (rdx != nullptr) {
        void* rcx = IRendererResourceManager_pInstance;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x21])(rcx, rdx);
        self->unk38 = nullptr;
    }
    NiTexture_RemoveTextureFromList(self);
    void* rcx = self->unk30;
    if (rcx != nullptr) {
        RefCounted_141ba4af0* rc = reinterpret_cast<RefCounted_141ba4af0*>(rcx);
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    BSFixedString_dtor(&self->unk10);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141ba4af0

// @f4 0x141ba5040
// NiTexture::CreateStreaming   nitexture.cpp:145
namespace f4m_141ba5050 {
extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context
extern __declspec(thread) bool NiTextureThreadData_AllowDegrade;       // the thread allows texture degrading

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// sets the thread's memory context for its lifetime
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& arString) throw();

    const char* pString;
};

// src: PC_PDB_2019 (NiObject, 0x10 bytes)
class NiObject
{
public:
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);

    virtual ~NiObject();

protected:
    NiObject() throw();

    uint32_t m_uiRefCount;   // 08
};

namespace BSResource { class Stream; }

// src: PC_PDB_2019 (BSTSmartPointer<BSResource::Stream>, reduced)
class StreamPointer
{
public:
    StreamPointer() : pObject(0) {}
    BSResource::Stream* pObject;
};

namespace BSGraphics { class Texture; }

// src: PC_PDB_2019 (NiTexture, 0x48 bytes)
class NiTexture : public NiObject
{
public:
    NiTexture() : uiFlags(0x400)
    {
        m_bIsDDX = true;
        m_bIsSRGB = true;
        pRendererTexture = 0;
        DesiredDegradeLevel = 0;
        SavedDegradeLevel = 0;
        AddTextureToList();
    }
    virtual ~NiTexture();

    static NiTexture* CreateStreaming(const void* apUserDataIn, void* apUserDataOut, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade) throw();

protected:
    void AddTextureToList() throw();

public:
    BSFixedString m_kName;                  // 10
    uint32_t uiFlags;                       // 18
    NiTexture* m_pkPrev;                    // 20
    NiTexture* m_pkNext;                    // 28
    StreamPointer spStream;                 // 30
    BSGraphics::Texture* pRendererTexture;  // 38
    uint8_t DesiredDegradeLevel;            // 40
    uint8_t SavedDegradeLevel;              // 41
    bool m_bIsDDX : 1;                      // 42
    bool m_bIsSRGB : 1;
};

// the renderer's texture creation interface (slot 27 creates the streamed texture)
class NiTextureCreator
{
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02(); virtual void VirtualSlot03();
    virtual void VirtualSlot04(); virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void CreateStreamingTexture(NiTexture* apTexture, const void* apUserDataIn, void* apUserDataOut) throw();
};

extern NiTextureCreator* IRendererResourceManager_pInstance;
extern const char DAT_142e1541c[];   // "ddx"

// src: PC_PDB_2019 0x141ba5050
NiTexture* NiTexture::CreateStreaming(const void* apUserDataIn, void* apUserDataOut, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade) throw()
{
    MemoryContextScope kContext(42);
    NiTexture* pTexture = new NiTexture;
    pTexture->m_bIsSRGB = abIsSRGB;
    if (aAllowDegrade && NiTextureThreadData_AllowDegrade) {
        pTexture->uiFlags |= 0x40;
    } else {
        pTexture->uiFlags &= ~0x40;
    }
    if (apFileName) {
        BSFixedString kName(apFileName);
        const char* pExtension = 0;
        const char* p = apFileName;
        int c = *p;
        while (c) {
            ++p;
            if (c == '.') {
                pExtension = p;
            }
            c = *p;
        }
        pTexture->m_bIsDDX = pExtension && !_stricmp(pExtension, DAT_142e1541c);
        pTexture->m_kName = kName;
    } else if (abIsDDXHint) {
        pTexture->m_bIsDDX = abIsDDXHint;
    }
    IRendererResourceManager_pInstance->CreateStreamingTexture(pTexture, apUserDataIn, apUserDataOut);
    return pTexture;
}
}   // namespace f4m_141ba5050

// @f4 0x141ba5210
// NiTexture::CreateEmpty   nitexture.cpp:171
namespace f4m_141ba5220 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_142e152c8[];

struct Texture_141ba5220 {
    void* vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t flags;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk40_hi;
    uint8_t state;
};

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void NiObject_ctor(void* object);
void BSFixedString_ctor(void* subobject);
void BSFixedString_op_assign(void* subobject, void* source);
void NiTexture_AddTextureToList(Texture_141ba5220* texture);

Texture_141ba5220* NiTexture_CreateEmpty(void* source, uint8_t flag)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Texture_141ba5220* texture = (Texture_141ba5220*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x48, 0, false);

    if (texture) {
        NiObject_ctor(texture);
        texture->vptr = DAT_142e152c8;
        BSFixedString_ctor(&texture->unk10);
        texture->flags = 0x400;
        (&texture->unk30)[0] = 0;
        texture->state |= 3;
        texture->unk38 = 0;
        texture->unk40 = 0x0; texture->unk40_hi = 0x0;
        NiTexture_AddTextureToList(texture);
    } else {
        texture = 0;
    }

    BSFixedString_op_assign(&texture->unk10, source);
    texture->state &= 0xfd;
    texture->state |= (uint8_t)((flag & 1) << 1);
    texture->flags &= 0xfffffbff;
    return texture;
}
}   // namespace f4m_141ba5220

// @f4 0x141ba52f0
// NiTexture::IsBSTextureArray   nitexture.cpp:197
namespace f4m_141ba5300 {
class NiTexture;

int NiTexture_IsBSTextureArray(const NiTexture*)
{
    return 0;
}
}   // namespace f4m_141ba5300

// @f4 0x141ba5300
// NiTexture::GetMemorySize   nitexture.cpp:273
namespace f4m_141ba5310 {
extern char BSGraphics_gRenderer;

void* BSGraphics_Renderer_GetTextureDataSize(void* table, void* key);

struct Object_141ba5310 {
    char unk00[0x38];
    void* key;  // 38
};

// src: reasoned; BSGraphics_Renderer_GetTextureDataSize in the global table for the object key, or null without a key. Name unknown.
void* NiTexture_GetMemorySize(const Object_141ba5310* object)
{
    void* key = object->key;
    if (key) {
        return BSGraphics_Renderer_GetTextureDataSize(&BSGraphics_gRenderer, key);
    }
    return 0;
}
}   // namespace f4m_141ba5310

// @f4 0x141ba5320
// NiTexture::GetTotalSize   nitexture.cpp:291
namespace f4m_141ba5330 {
extern char BSGraphics_gRenderer;

void* BSGraphics_Renderer_GetTextureTotalSize(void* table, void* key);

struct Object_141ba5330 {
    char unk00[0x38];
    void* key;  // 38
};

// src: reasoned; BSGraphics_Renderer_GetTextureTotalSize in the global table for the object key, or null without a key. Name unknown.
void* NiTexture_GetTotalSize(const Object_141ba5330* object)
{
    void* key = object->key;
    if (key) {
        return BSGraphics_Renderer_GetTextureTotalSize(&BSGraphics_gRenderer, key);
    }
    return 0;
}
}   // namespace f4m_141ba5330

// @f4 0x141ba5340
// NiTexture::GetFormatString   nitexture.cpp:202
namespace f4m_141ba5350 {
struct Renderer_141ba5350 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void vC8();
    virtual void vD0();
    virtual void vD8();
    virtual void vE0();
    virtual void vE8();
    virtual void vF0();
    virtual void vF8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual unsigned int GetFormat(const void* tex);
};

extern "C" {
    extern Renderer_141ba5350* IRendererResourceManager_pInstance;
    extern const char* DAT_143848ad8[];
}

// src: PC_PDB_2019 0x141ba5350
const char* fn_141ba5350(const void* tex) {
    unsigned int fmt = IRendererResourceManager_pInstance->GetFormat(tex);
    unsigned int idx;
    switch (fmt) {
    case 28:
        idx = 6;
        break;
    case 71:
    case 72:
        idx = 1;
        break;
    case 74:
    case 75:
        idx = 2;
        break;
    case 77:
    case 78:
        idx = 3;
        break;
    case 83:
    case 84:
        idx = 4;
        break;
    case 87:
    case 91:
        idx = 5;
        break;
    default:
        idx = 0;
        break;
    }
    return DAT_143848ad8[idx];
}
}   // namespace f4m_141ba5350

// @f4 0x141ba5490
// NiTexture::GetDimensions   nitexture.cpp:334
namespace f4m_141ba54a0 {
extern "C" void BSGraphics_Renderer_GetTextureDimensions(void* self, void* a, void* b, void* c, void* d);
extern "C" void* BSGraphics_gRenderer;

extern "C" void NiTexture_GetDimensions(void* self, uint32_t* out1, uint32_t* out2, uint32_t* out3)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x38);
    if (p != nullptr) {
        BSGraphics_Renderer_GetTextureDimensions(&BSGraphics_gRenderer, p, out1, out2, out3);
        return;
    }
    *out1 = 0;
    *out2 = 0;
    *out3 = 0;
}
}   // namespace f4m_141ba54a0

// @f4 0x141ba54d0
// NiTexture::GetDimensions   nitexture.cpp:361
namespace f4m_141ba54e0 {
struct RenderResource;
struct RenderDevice;

struct Texture
{
    uint8_t textureState[0x38];
    RenderResource* resource;
};

extern RenderDevice BSGraphics_gRenderer;

void BSGraphics_Renderer_GetTextureDimensions_2(RenderDevice* device, RenderResource* resource,
                   uint32_t* width, uint32_t* height, uint32_t* depth, uint32_t* mipLevels);

void NiTexture_GetDimensions_2(const Texture* texture, uint32_t* width, uint32_t* height,
                   uint32_t* depth, uint32_t* mipLevels)
{
    RenderResource* resource = texture->resource;
    if (resource)
        BSGraphics_Renderer_GetTextureDimensions_2(&BSGraphics_gRenderer, resource, width, height, depth, mipLevels);
    else
    {
        *width = 0;
        *height = 0;
        *depth = 0;
        *mipLevels = 0;
    }
}
}   // namespace f4m_141ba54e0

// @f4 0x141ba5520
// NiTexture::GetMinLOD   nitexture.cpp:387
namespace f4m_141ba5530 {
namespace BSGraphics { class Texture; }
class NiTexture
{
public:
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30;
    BSGraphics::Texture* pRendererTexture;
    unsigned short GetMinLOD() const;
};
extern unsigned char BSGraphics_gRenderer[];
extern unsigned short BSGraphics_Renderer_GetTextureMinLOD(void* renderer, BSGraphics::Texture* texture);

// src: PC_PDB_2019 0x141ba5530
unsigned short NiTexture::GetMinLOD() const
{
    unsigned short result = 0;
    if (pRendererTexture)
        result = BSGraphics_Renderer_GetTextureMinLOD(BSGraphics_gRenderer, pRendererTexture);
    return result;
}
}   // namespace f4m_141ba5530

// @f4 0x141ba5540
// NiTexture::SetLoadLevel   nitexture.cpp:244
namespace f4m_141ba5550 {
extern __declspec(thread) unsigned int NiTextureThreadData_iLoadLevel;

// src: reasoned; stores the thread-local value. Name unknown.
void NiTexture_SetLoadLevel(unsigned int value)
{
    NiTextureThreadData_iLoadLevel = value;
}
}   // namespace f4m_141ba5550

// @f4 0x141ba5570
// NiTexture::QLoadLevel   nitexture.cpp:248
namespace f4m_141ba5580 {
extern __declspec(thread) unsigned int NiTextureThreadData_iLoadLevel;

// src: reasoned; the thread-local value. Name unknown.
unsigned int NiTexture_QLoadLevel()
{
    return NiTextureThreadData_iLoadLevel;
}
}   // namespace f4m_141ba5580

// @f4 0x141ba55a0
// NiTexture::SetAllowDegrade   nitexture.cpp:253
namespace f4m_141ba55b0 {
extern __declspec(thread) unsigned char NiTextureThreadData_AllowDegrade;

// src: reasoned; stores the thread-local byte. Name unknown.
void NiTexture_SetAllowDegrade(unsigned char value)
{
    NiTextureThreadData_AllowDegrade = value;
}
}   // namespace f4m_141ba55b0

// @f4 0x141ba55d0
// IsNameDDX   nitexture.cpp:56
namespace f4m_141ba55e0 {
extern unsigned char DAT_142e1541c[];
extern int (*imp_stricmp)(const char*, const char*);

bool IsNameDDX(const char* path)
{
    const char* extension = nullptr;
    int current = *path;
    while (current != 0)
    {
        ++path;
        if (current == '.')
            extension = path;
        current = *path;
    }
    if (extension != nullptr && imp_stricmp(extension, (const char*)DAT_142e1541c) == 0)
        return true;
    return false;
}
}   // namespace f4m_141ba55e0

// @f4 0x141ba5660
// NiTexture::NiTexture   nitexture.inl:17
namespace f4m_141ba5670 {
// src: PC_PDB_2019 0x141ba5670
// NiTexture::NiTexture()

class NiObject {
public:
    virtual void UnknownVirtual();
protected:
    NiObject();
private:
    void* m_pvBaseData;   // offset 8 within the 16-byte base
};

class BSFixedString {
public:
    BSFixedString();
private:
    const char* m_pchString;
};

struct BSTSmartPointerStream {
    void* m_pObject;
};

class NiTexture : public NiObject {
public:
    NiTexture();
protected:
    void AddTextureToList();
private:
    BSFixedString m_kName;             // 0x10
    unsigned int uiFlags;              // 0x18
    NiTexture* m_pkPrev;               // 0x20
    NiTexture* m_pkNext;               // 0x28
    BSTSmartPointerStream spStream;    // 0x30
    void* pRendererTexture;            // 0x38
    unsigned char DesiredDegradeLevel; // 0x40
    unsigned char SavedDegradeLevel;   // 0x41
    bool m_bIsDDX : 1;                 // 0x42 bit 0
    bool m_bIsSRGB : 1;                // 0x42 bit 1
};

NiTexture::NiTexture()
    : m_kName(),
      uiFlags(0x400),
      spStream(),
      m_bIsDDX(true),
      m_bIsSRGB(true),
      pRendererTexture(nullptr),
      DesiredDegradeLevel(0),
      SavedDegradeLevel(0)
{
    AddTextureToList();
}
}   // namespace f4m_141ba5670

// @f4 0x141ba56b0
// NiTexture::`scalar deleting destructor'
namespace f4m_141ba56c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiTexture;

void NiTexture_dtor(NiTexture* object);  // NiTexture's destructor

// src: RTTI (slot 0 of NiTexture's vtable, .?AVNiTexture@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTexture* object, unsigned int flags)
{
    NiTexture_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141ba56c0

// @f4 0x141ba5710
// NiTexture::AddTextureToList   nitexture.inl:45
namespace f4m_141ba5720 {
extern unsigned char NiTexture_ms_kTextureListCriticalSection[];
extern uint64_t NiTexture_ms_pkHead;
extern uint64_t NiTexture_ms_pkTail;

void NiTexture_AddTextureToList(uint64_t arg1)
{
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(NiTexture_ms_kTextureListCriticalSection)));
    const uint64_t value221 = NiTexture_ms_pkHead;
    NiTexture_ms_pkHead = (value221 == 0) ? arg1 : value221;
    const uint64_t value451 = NiTexture_ms_pkTail;
    if (!(value451 == 0)) {
        *reinterpret_cast<uint64_t*>(value451 + 0x28) = arg1;
        const uint64_t value611 = NiTexture_ms_pkTail;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value611;
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    }
    NiTexture_ms_pkTail = arg1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(NiTexture_ms_kTextureListCriticalSection)));
}
}   // namespace f4m_141ba5720

// @f4 0x141ba5780
// NiTexture::GetRTTI   nitexture.h:90
namespace f4m_141ba5790 {
extern char NiTexture_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NiTexture_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NiTexture_GetRTTI() const
{
    return &NiTexture_ms_RTTI;
}
}   // namespace f4m_141ba5790

// @f4 0x141ba5790
// NiTexture::RemoveTextureFromList   nitexture.inl:64
namespace f4m_141ba57a0 {
extern unsigned char NiTexture_ms_kTextureListCriticalSection[];
extern uint64_t NiTexture_ms_pkHead;
extern uint64_t NiTexture_ms_pkTail;

struct ObservedLayout1 {
    uint8_t unknown0[32];
    uint64_t field20;
    uint64_t field28;
};

void NiTexture_RemoveTextureFromList(const ObservedLayout1* typed1)
{
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(NiTexture_ms_kTextureListCriticalSection)));
    const uint64_t value221 = NiTexture_ms_pkHead;
    if (!(value221 != reinterpret_cast<uintptr_t>(typed1))) {
        const uint64_t value311 = typed1->field28;
        NiTexture_ms_pkHead = value311;
    }
    const uint64_t value421 = NiTexture_ms_pkTail;
    if (!(value421 != reinterpret_cast<uintptr_t>(typed1))) {
        const uint64_t value511 = typed1->field20;
        NiTexture_ms_pkTail = value511;
    }
    const uint64_t value621 = typed1->field20;
    if (!(value621 == 0)) {
        const uint64_t value711 = typed1->field28;
        *reinterpret_cast<uint64_t*>(value621 + 0x28) = value711;
    }
    const uint64_t value791 = typed1->field28;
    if (!(value791 == 0)) {
        const uint64_t value881 = typed1->field20;
        *reinterpret_cast<uint64_t*>(value791 + 0x20) = value881;
    }
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(NiTexture_ms_kTextureListCriticalSection)));
}
}   // namespace f4m_141ba57a0

// @f4 0x142aeecc0
// `dynamic initializer for 'NiTexture::ms_RTTI''   nitexture.cpp:24
namespace f4m_142aeecd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTexture_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTexture type by name.  src: STRING "NiTexture"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTexture_ms_RTTI, "NiTexture", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aeecd0

// @f4 0x142aeece0
// `dynamic initializer for 'NiTexture::ms_kTextureListCriticalSection''   nitexture.cpp:28
namespace f4m_142aeecf0 {
extern unsigned char NiTexture_ms_kTextureListCriticalSection[];
extern unsigned char destroy_ms_kTextureListCriticalSection[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void init_ms_kTextureListCriticalSection()
{
    InitializeCriticalSection(&NiTexture_ms_kTextureListCriticalSection);
    atexit_f((void (*)())&destroy_ms_kTextureListCriticalSection);
}
}   // namespace f4m_142aeecf0

// @f4 0x142bfe020
// `dynamic atexit destructor for 'NiTexture::ms_kTextureListCriticalSection''
namespace f4m_142bfe030 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NiTexture_ms_kTextureListCriticalSection;

void destroy_ms_kTextureListCriticalSection_2()
{
    DeleteCriticalSection(&NiTexture_ms_kTextureListCriticalSection);
}
}   // namespace f4m_142bfe030
