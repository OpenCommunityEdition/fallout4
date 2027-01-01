#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1423a1a30
// Scaleform::GFx::ImageFileInfoKeyData::ImageFileInfoKeyData   gfx_imageresource.cpp:43
namespace f4m_1423a1a40 {
struct ImageFileInfo
{
    uint8_t reserved0[0x8];
    int refCount;
};

struct ImageFileInfoKeyData
{
    void* volatile vtable;
    volatile int refCount;
    void* pFileOpener;
    void* pImageCreator;
    void* pImageHeap;
    ImageFileInfo* pFileInfo;
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142f00d48[];
void* Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);

ImageFileInfoKeyData* GFx_ImageFileInfoKeyData_ctor(ImageFileInfoKeyData* thisObj, ImageFileInfo* pfileInfo, void* pfileOpener, void* pimageCreator, void* pimageHeap)
{
    thisObj->vtable = DAT_142d274a0;
    (&thisObj->refCount)[0] = 1;
    thisObj->vtable = DAT_142f00d48;
    thisObj->pFileOpener = 0;
    thisObj->pImageCreator = 0;
    (&thisObj->pFileInfo)[0] = 0;
    if (pfileInfo != 0)
    {
        ++pfileInfo->refCount;
    }
    ImageFileInfo* oldFileInfo = thisObj->pFileInfo;
    if (oldFileInfo != 0)
    {
        Scaleform_RefCountNTSImpl_Release(oldFileInfo);
    }
    thisObj->pFileInfo = pfileInfo;
    if (pfileOpener != 0)
    {
        Scaleform_RefCountImpl_AddRef(pfileOpener);
    }
    void* oldFileOpener = thisObj->pFileOpener;
    if (oldFileOpener != 0)
    {
        Scaleform_RefCountImpl_Release(oldFileOpener);
    }
    thisObj->pFileOpener = pfileOpener;
    if (pimageCreator != 0)
    {
        Scaleform_RefCountImpl_AddRef(pimageCreator);
    }
    void* oldImageCreator = thisObj->pImageCreator;
    if (oldImageCreator != 0)
    {
        Scaleform_RefCountImpl_Release(oldImageCreator);
    }
    (&thisObj->pImageCreator)[0] = pimageCreator;
    thisObj->pImageHeap = pimageHeap;
    return thisObj;
}
}   // namespace f4m_1423a1a40

// @f4 0x1423a1b30
// Scaleform::GFx::ImageFileInfoKeyData::~ImageFileInfoKeyData
namespace f4m_1423a1b40 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned __int64 u28;
};

void Scaleform_RefCountNTSImpl_Release(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(Object*);

void GFx_ImageFileInfoKeyData_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	Scaleform_RefCountNTSImpl_Release(v0);
	}
	unsigned __int64 v1 = apThis->u18;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	unsigned __int64 v2 = apThis->u10;
	if (v2)
	{
	Scaleform_RefCountImpl_Release(v2);
	}
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace f4m_1423a1b40

// @f4 0x1423a1b80
// Scaleform::Ptr<Scaleform::GFx::ImageFileInfo>::operator=   sf_refcount.h:455
namespace f4m_1423a1b90 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1423a1b90

// @f4 0x1423a1c30
// Scaleform::RefCountBase<Scaleform::GFx::ImageFileInfoKeyData,2>::`scalar deleting destructor'
namespace f4m_1423a1c40 {
class MemoryHeap
{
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423a1c40

// @f4 0x1423a1c70
// Scaleform::GFx::ImageFileInfoKeyData::`scalar deleting destructor'
namespace f4m_1423a1c80 {
struct Object;
class Type_146577eb0;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned __int64 u28;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(Object*);

Object* GFx_ImageFileInfoKeyData_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	Scaleform_RefCountNTSImpl_Release(v0);
	}
	unsigned __int64 v1 = apThis->u18;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	unsigned __int64 v2 = apThis->u10;
	if (v2)
	{
	Scaleform_RefCountImpl_Release(v2);
	}
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423a1c80

// @f4 0x1423a1ce0
// Scaleform::GFx::ImageFileKeyInterface::`scalar deleting destructor'
namespace f4m_1423a1cf0 {
void op_delete(void *object);

extern void *DAT_142eca020;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *GFx_ImageFileKeyInterface_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eca020;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1423a1cf0

// @f4 0x1423a1d10
// Scaleform::GFx::ImageFileKeyInterface::AddRef   gfx_imageresource.cpp:96
namespace f4m_1423a1d20 {
extern void Scaleform_RefCountImpl_AddRef(void* value);

void GFx_ImageFileKeyInterface_AddRef(void*, void* value)
{
    Scaleform_RefCountImpl_AddRef(value);
}
}   // namespace f4m_1423a1d20

// @f4 0x1423a1d20
// Scaleform::GFx::ImageResource::CreateImageFileKey   gfx_imageresource.cpp:158
namespace f4m_1423a1d30 {
class MemoryHeap {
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
    virtual void* Alloc(uint64_t size, uint64_t flags);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const uint8_t ImageFileKeyInterface_Instance_f[];

struct MovieDef;
struct LoadContext;
struct LoadOptions;

struct MovieImpl {
    MovieImpl* GFx_ImageFileInfoKeyData_ctor(MovieDef* def, LoadContext* context, LoadOptions* options, MemoryHeap* heap);
    void Scaleform_RefCountImpl_Release();
};

struct MoviePtr {
    MoviePtr(const MoviePtr& other);
    MoviePtr* GFx_ResourceKey_ctor(const void* type, MovieImpl* movie);

    __forceinline MoviePtr() {}

    void* object;
};

// Creates a movie instance on the given heap (or the global one).
MoviePtr GFx_ImageResource_CreateImageFileKey(MovieDef* def, LoadContext* context, LoadOptions* options, MemoryHeap* heap) {
    MemoryHeap* target = heap ? heap : Scaleform_Memory_pGlobalHeap;
    void* memory = target->Alloc(0x30, 0);
    MovieImpl* movie = memory ? static_cast<MovieImpl*>(memory)->GFx_ImageFileInfoKeyData_ctor(def, context, options, heap) : 0;
    MoviePtr result;
    result.GFx_ResourceKey_ctor(ImageFileKeyInterface_Instance_f, movie);
    if (movie) {
        movie->Scaleform_RefCountImpl_Release();
    }
    return result;
}
}   // namespace f4m_1423a1d30

// @f4 0x1423a1dd0
// Scaleform::GFx::ImageFileKeyInterface::GetFileURL   gfx_imageresource.cpp:145
namespace f4m_1423a1de0 {
struct Arg1;
struct Type1_28;

struct Arg1
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x20];
	unsigned __int64 u20;
};



unsigned __int64 GFx_ImageFileKeyInterface_GetFileURL(void*, Arg1* apArg1)
{

	return (apArg1->p28->u20 & 0xfffffffffffffffc) + 0xc;
}
}   // namespace f4m_1423a1de0

// @f4 0x1423a1df0
// Scaleform::GFx::ImageFileInfoKeyData::GetHashCode   gfx_imageresource.cpp:67
namespace f4m_1423a1e00 {
uint64_t GFx_ResourceFileInfo_GetHashCode(void* value); // hashes the value

// src: reasoned
struct Key_1423a1e00
{
    uint64_t GFx_ImageFileInfoKeyData_GetHashCode() const;

    uint8_t  unk00[0x10];
    uint64_t a;     // 0x10
    uint64_t b;     // 0x18
    uint64_t c;     // 0x20
    void*    value; // 0x28
};

// The key's hash: the value's hash mixed with the three words.
uint64_t Key_1423a1e00::GFx_ImageFileInfoKeyData_GetHashCode() const
{
    uint64_t x = a;
    uint64_t y = b;
    uint64_t z = c;
    uint64_t h = GFx_ResourceFileInfo_GetHashCode(value);
    return h ^ ((z ^ y ^ x) >> 7) ^ z ^ y ^ x;
}
}   // namespace f4m_1423a1e00

// @f4 0x1423a1e40
// Scaleform::GFx::ImageFileKeyInterface::GetHashCode   gfx_imageresource.cpp:117
namespace f4m_1423a1e50 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
};

unsigned __int64 GFx_ResourceFileInfo_GetHashCode(unsigned __int64);

unsigned __int64 GFx_ImageFileKeyInterface_GetHashCode(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u10;
	unsigned __int64 v1 = apArg1->u18;
	unsigned __int64 v2 = apArg1->u20;
	unsigned __int64 r0 = GFx_ResourceFileInfo_GetHashCode(apArg1->u28);
	return (((r0 ^ (((v2 ^ v1) ^ v0) >> 7)) ^ v2) ^ v1) ^ v0;
}
}   // namespace f4m_1423a1e50

// @f4 0x1423a1e90
// Scaleform::GFx::ImageFileKeyInterface::GetKeyType   gfx_imageresource.cpp:111
namespace f4m_1423a1ea0 {
// Returns the fixed type code 2.
int GFx_ImageFileKeyInterface_GetKeyType()
{
    return 2;
}
}   // namespace f4m_1423a1ea0

// @f4 0x1423a1ea0
// Scaleform::Ptr<Scaleform::GFx::ImageFileInfoKeyData>::GetPtr   sf_refcount.h:530
namespace f4m_1423a1eb0 {
struct Object_1423a1eb0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Ptr_GetPtr(const Object_1423a1eb0* object)
{
    return object->value;
}
}   // namespace f4m_1423a1eb0

// @f4 0x1423a1eb0
// Scaleform::GFx::ImageFileKeyInterface::KeyEquals   gfx_imageresource.cpp:123
namespace f4m_1423a1ec0 {
// src: PC_PDB_2019 0x1423a1ec0

namespace Scaleform {

class MemoryHeap;

class String {
public:
    struct DataDesc {
        uintptr_t Size;
        int32_t RefCount;
        char Data[1];
    };

    union {
        DataDesc* pData;
        uintptr_t HeapTypeBits;
    };

    inline DataDesc* GetData() const {
        return (DataDesc*)(HeapTypeBits & ~(uintptr_t)3);
    }

    inline bool operator==(const String& str) const {
        return strcmp(GetData()->Data, str.GetData()->Data) == 0;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;

    inline bool operator==(const Ptr<T>& other) const {
        return pObject == other.pObject;
    }

    inline T* operator->() const {
        return pObject;
    }
};

namespace GFx {

class ResourceKey;
class FileOpener;
class ImageCreator;

class ResourceFileInfo {
public:
    virtual ~ResourceFileInfo();
    uint32_t RefCount;
    char pad10[0x14];
    String FileName; // offset 0x20
};

class ImageFileInfo : public ResourceFileInfo {
};

class ImageFileInfoKeyData {
public:
    virtual ~ImageFileInfoKeyData();
    uint32_t RefCount;
    uint32_t pad0c;
    Ptr<FileOpener> pFileOpener;       // 0x10
    Ptr<ImageCreator> pImageCreator;   // 0x18
    MemoryHeap* pHeap;                 // 0x20
    Ptr<ImageFileInfo> pFileInfo;      // 0x28
};

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface();
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ImageFileKeyInterface : public ResourceKey::KeyInterface {
public:
    virtual bool KeyEquals(void* hdata, const ResourceKey& other);
};

bool ImageFileKeyInterface::KeyEquals(void* hdata, const ResourceKey& other) {
    if (this != other.pKeyInterface)
        return false;

    ImageFileInfoKeyData* pthis = (ImageFileInfoKeyData*)hdata;
    ImageFileInfoKeyData* pother = (ImageFileInfoKeyData*)other.hKeyData;

    return pthis->pFileOpener == pother->pFileOpener &&
           pthis->pImageCreator == pother->pImageCreator &&
           pthis->pHeap == pother->pHeap &&
           pthis->pFileInfo->FileName == pother->pFileInfo->FileName;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423a1ec0

// @f4 0x1423a1f20
// Scaleform::GFx::ImageFileKeyInterface::Release   gfx_imageresource.cpp:103
namespace f4m_1423a1f30 {
extern void Scaleform_RefCountImpl_Release(void* value);

void GFx_ImageFileKeyInterface_Release(void*, void* value)
{
    Scaleform_RefCountImpl_Release(value);
}
}   // namespace f4m_1423a1f30

// @f4 0x142b31ab0
// Scaleform::GFx::`dynamic initializer for 'ImageFileKeyInterface_Instance''   gfx_imageresource.cpp:91
namespace f4m_142b31ac0 {
void Scaleform_GFx_destroy_ImageFileKeyInterface_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void Scaleform_GFx_init_ImageFileKeyInterface_Instance()
{
    atexit_f(Scaleform_GFx_destroy_ImageFileKeyInterface_Instance);
}
}   // namespace f4m_142b31ac0

// @f4 0x142c01b70
// Scaleform::GFx::`dynamic atexit destructor for 'ImageFileKeyInterface_Instance''
namespace f4m_142c01b80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca020;
extern void* ImageFileKeyInterface_Instance_f;

void Scaleform_GFx_destroy_ImageFileKeyInterface_Instance()
{
    ImageFileKeyInterface_Instance_f = &DAT_142eca020;
}
}   // namespace f4m_142c01b80
