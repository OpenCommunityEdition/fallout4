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
