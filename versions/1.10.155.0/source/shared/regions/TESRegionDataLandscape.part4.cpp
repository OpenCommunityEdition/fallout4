#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"

// @f4 0x14028cc60
// TESRegionDataLandscape::TESRegionDataLandscape   tesregiondatalandscape.cpp:28
namespace f4m_14028cc70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern __declspec(thread) int etMemContextS;
extern int DAT_1438cce00;
extern unsigned char DAT_142c6a148[];
extern unsigned char DAT_1438cc980[];
Object2* TESTexture_ctor(void*);
void* TESRegionData_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_op_shift_left(void*, const char*);

void* TESRegionDataLandscape_ctor(Object* apArg1)
{
    TESRegionData_ctor(apArg1);
    apArg1->m0 = DAT_142c6a148;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x10, 0, 0);
    Object2* value6;
    if (result3 != 0)
    {
        Object2* result4 = (Object2*)TESTexture_ctor(result3);
        value6 = result4;
    }
    else
    {
        value6 = 0;
    }
    apArg1->m10 = value6;
    int value7 = etMemContextS;
    etMemContextS = 0x62;
    BSFixedString_op_shift_left(&value6->m8, "Trees\\CanopyShadow.dds");
    etMemContextS = value7;
    return apArg1;
}
}   // namespace f4m_14028cc70

// @f4 0x14028ced0
// TESRegionDataLandscape::~TESRegionDataLandscape   tesregiondatalandscape.cpp:54
namespace f4m_14028cee0 {
extern "C" void* DAT_142c6a148;
extern "C" void TESRegionData_dtor(void* self);

struct Cls_14028cee0 {
    void* vtable;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void TESRegionDataLandscape_dtor(Cls_14028cee0* self)
{
    self->vtable = &DAT_142c6a148;
    void* p = self->ptr10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
    }
    TESRegionData_dtor(self);
}
}   // namespace f4m_14028cee0

// @f4 0x14028cf10
// TESRegionDataLandscape::LoadRegionDataLandscape   tesregiondatalandscape.cpp:63
namespace f4m_14028cf20 {
struct TESFile;
struct RegionIcon;

uint32_t TESFile_GetTESChunk(TESFile* file);
void TESTexture_LoadTextureChunk(RegionIcon* icon, TESFile* file);

struct TESRegionDataLandscape
{
    const void* vtable;
    uint32_t regionFlags;
    RegionIcon* icon;

    bool TESRegionDataLandscape_LoadRegionDataLandscape(TESFile* file);
};

bool TESRegionDataLandscape::TESRegionDataLandscape_LoadRegionDataLandscape(TESFile* file)
{
    if (!file)
    {
        return false;
    }

    const uint32_t iconChunk = 'I' | ('C' << 8) | ('O' << 16) | ('N' << 24);
    if (TESFile_GetTESChunk(file) == iconChunk)
    {
        TESTexture_LoadTextureChunk(icon, file);
    }
    return true;
}
}   // namespace f4m_14028cf20

// @f4 0x14028cf60
// TESRegionDataLandscape::GetID   tesregiondatalandscape.cpp:88
namespace f4m_14028cf70 {
class TESRegionDataLandscape;

unsigned int TESRegionDataLandscape_GetID(const TESRegionDataLandscape*)
{
    return 0x5u;
}
}   // namespace f4m_14028cf70

// @f4 0x14028cf70
// TESRegionDataLandscape::GetCanopyShadowTexture   tesregiondatalandscape.cpp:96
namespace f4m_14028cf80 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BSStringT_Set(void* self, const char* str, uint32_t flag);
extern "C" const char DAT_142c4bb83;

extern "C" void TESRegionDataLandscape_GetCanopyShadowTexture(void* self, void* out)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (ptr == nullptr) {
        BSStringT_Set(out, &DAT_142c4bb83, 0);
        return;
    }
    void* result = BSFixedString_QString(reinterpret_cast<uint8_t*>(ptr) + 8);
    BSStringT_Set(out, static_cast<const char*>(result), 0);
}
}   // namespace f4m_14028cf80

// @f4 0x14028cfc0
// TESRegionDataLandscape::SetCanopyShadowTexture   tesregiondatalandscape.cpp:110
namespace f4m_14028cfd0 {
// Stand-in owner for the RTTI class of virtual slot 10 (Q5 flagged until include/ has it).
class TESRegionDataLandscape_14028cfd0 {
public:
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    char* unk10;    // +0x10

    bool TESRegionDataLandscape_SetCanopyShadowTexture(const char** arg);
};

extern "C" int BSFixedString_QLength(char*);
extern "C" const char* BSFixedString_QString(char*);
extern "C" void BSFixedString_op_shift_left(char*, const char*);

extern "C" __declspec(thread) int etMemContextS;

bool TESRegionDataLandscape_14028cfd0::TESRegionDataLandscape_SetCanopyShadowTexture(const char** arg)
{
    if (!this->unk10
        || (BSFixedString_QLength(this->unk10 + 8)
            && _stricmp(BSFixedString_QString(this->unk10 + 8), *arg ? *arg : "") == 0))
        return false;

    const char* name = *arg ? *arg : "";
    char* lock = this->unk10;
    int saved = etMemContextS;
    etMemContextS = 0x62;
    BSFixedString_op_shift_left(lock + 8, name);
    etMemContextS = saved;
    return true;
}
}   // namespace f4m_14028cfd0

// @f4 0x14028d090
// TESRegionDataLandscape::Copy   tesregiondatalandscape.cpp:123
namespace f4m_14028d0a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void TESRegionDataLandscape_ctor_2(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void TESRegionDataLandscape_Copy(void* object)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 24, 0, 0);
    if (result != 0) {
        TESRegionDataLandscape_ctor_2(result, object);
    }
}
}   // namespace f4m_14028d0a0

// @f4 0x14028d0f0
// TESRegionDataLandscape::Blend   tesregiondatalandscape.cpp:133
namespace f4m_14028d100 {
// Makes a copy of this region data: creates a new object of the same kind, copies the source into it with option
// 2, and returns it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual TESRegionData* unknown020();
    virtual TESRegionData* unknown028(TESRegionData* source);
    virtual void unknown030(TESRegionData* source, uint32_t option);
};

// src: RTTI (TESRegionDataLandscape)
class TESRegionDataLandscape : public TESRegionData
{
public:
    TESRegionData* TESRegionDataLandscape_Blend(TESRegionData* source);
};

TESRegionData* TESRegionDataLandscape::TESRegionDataLandscape_Blend(TESRegionData* source)
{
    TESRegionData* copy = unknown020();
    copy->unknown030(source, 2);
    return copy;
}
}   // namespace f4m_14028d100

// @f4 0x14028d2f0
// TESRegionDataLandscape::Validate   tesregiondatalandscape.cpp:202
namespace f4m_14028d300 {
// Whether the landscape region data is loaded: it has a texture at +0x10 whose name BSFixedString_QLength reports as set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSFixedString); its pointer to the pooled string
class BSFixedString
{
public:
    uint32_t BSFixedString_QLength() const;

    void* data;
};

// src: RTTI (TESTexture), textureName after CommonLibF4 FormComponents.h
class TESTexture
{
public:
    virtual ~TESTexture();

    BSFixedString textureName;   // 08
};

// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
};

// src: RTTI (TESRegionDataLandscape; TESRegionData first); its field is named by its offset
class TESRegionDataLandscape : public TESRegionData
{
public:
    bool TESRegionDataLandscape_Validate() const;   // TESRegionData slot 07 of the symbol map's TESRegionDataLandscape vtable

    unsigned char unknown008[0x8];
    TESTexture* unknown010;   // 010
};

bool TESRegionDataLandscape::TESRegionDataLandscape_Validate() const
{
    if (unknown010 && unknown010->textureName.BSFixedString_QLength())
        return true;
    return false;
}
}   // namespace f4m_14028d300

// @f4 0x14028d330
// <lambda_1804a26a62cdd0e4f86c5d1b42782d3c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14028d340 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1804a26a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14028d340

// @f4 0x14028d3c0
// <lambda_ab671488227c4a7a2f27ae40a99b7b31>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14028d3d0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_ab671488_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14028d3d0

// @f4 0x14028d3e0
// <lambda_ab671488227c4a7a2f27ae40a99b7b31>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14028d3f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ab671488(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14028d3f0

// @f4 0x14028d450
// TESRegionDataLandscape::`scalar deleting destructor'
namespace f4m_14028d460 {
// src: the import's mangled name
class MemoryManager
{
public:
    void Deallocate(void* block, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern void* DAT_142c6a148[]; // ??_7TESRegionDataLandscape@@6B@

// An object deleted through its first virtual (the deleting destructor).
class FUN_14028d460_Owned
{
public:
    virtual void DeleteThis(uint32_t flags);
};

// src: RTTI
class TESRegionDataLandscape
{
public:
    TESRegionDataLandscape* TESRegionDataLandscape_scalar_deleting_destructor(uint32_t flags);
    void TESRegionData_dtor(); // TESRegionData destructor

    void**               vtable; // 0x00
    uint64_t             unk08;
    FUN_14028d460_Owned* data;   // 0x10
};

// The scalar deleting destructor.
TESRegionDataLandscape* TESRegionDataLandscape::TESRegionDataLandscape_scalar_deleting_destructor(uint32_t flags)
{
    vtable = DAT_142c6a148;
    if (data)
        data->DeleteThis(1);
    TESRegionData_dtor();
    if (flags & 1)
        MemoryManager::GetSingleton().Deallocate(this, false);
    return this;
}
}   // namespace f4m_14028d460
