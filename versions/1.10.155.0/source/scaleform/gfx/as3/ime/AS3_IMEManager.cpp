#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1424196e0
// Scaleform::Ptr<Scaleform::GFx::AS3::IMEManager>::Ptr<Scaleform::GFx::AS3::IMEManager>   sf_refcount.h:397
namespace f4m_1424196f0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1424196f0

// @f4 0x142419840
// Scaleform::GFx::AS3::IMEManager::IMEManager   as3_imemanager.cpp:39
namespace f4m_142419850 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x58];
    void* m80; // +0x80
    bool pad88[0x18];
    uint32_t ma0; // +0xa0
    uint8_t pada4[0xc];
    int mb0; // +0xb0
    uint8_t padb4[0x4];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x1f];
    void* __restrict md8; // +0xd8
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142f1a0c0[];
void Value_ObjectInterface_ObjectRelease(void*, Object2*, void*) throw();
void GFx_ASIMEManager_ctor(void*);

void* AS3_IMEManager_ctor(Object* apArg1)
{
    GFx_ASIMEManager_ctor(apArg1);
    apArg1->m0 = DAT_142f1a0c0;
    Object2* sub;
    sub = (Object2*)&apArg1->mb8;
    sub->m0 = 0;
    (&sub->m8)[0] = 0;
    (&apArg1->md8)[0] = 0;
    apArg1->ma0 = 3;
    apArg1->m80 = 0;
    apArg1->m20 = 0;
    apArg1->mb0 = 0;
    if (0 != (((uint8_t)(sub->m8 >> 6) & 1)))
    {
        auto t1 = sub->m10;
        Value_ObjectInterface_ObjectRelease(sub->m0, sub, t1);
        sub->m0 = 0;
    }
    sub->m8 = 1;
    return apArg1;
}
}   // namespace f4m_142419850

// @f4 0x1424198f0
// Scaleform::GFx::AS3::NotifyLoadInitCandidateList::NotifyLoadInitCandidateList   as3_imemanager.cpp:189
namespace f4m_142419900 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* volatile m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142d274a0[];
extern bool DAT_142f1a1c8[];
void Scaleform_RefCountImpl_AddRef(void*, void*, Object2*, void*);

Object* AS3_NotifyLoadInitCandidateList_ctor(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4)
{
    (&apArg1->m0)[0] = DAT_142d274a0;
    (&apArg1->m8)[0] = 1;
    (&apArg1->m10)[0] = apArg2;
    (&apArg1->m0)[0] = DAT_142f1a1c8;
    (&apArg1->m18)[0] = apArg3;
    
    if (apArg3 != 0)
    {
        (&apArg3->m20)[0] = ((apArg3->m20) + 1) & 0x8fbfffff;
    }
    if (apArg4 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg4, apArg2, apArg3, apArg4);
    }
    (&apArg1->m20)[0] = apArg4;
    return apArg1;
}
}   // namespace f4m_142419900

// @f4 0x142419a20
// Scaleform::GFx::ASIMEManager::~ASIMEManager   gfx_asimemanager.h:60
namespace f4m_142419a30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    uint8_t pad20[0x8];
    void* m28; // +0x28
    unsigned int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
    uint8_t pad40[0x18];
    void* m58; // +0x58
    unsigned int m60; // +0x60
    uint8_t pad64[0x4];
    void* m68; // +0x68
    uint8_t pad70[0x18];
    void* m88; // +0x88
    void* m90; // +0x90
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned int m8; // +0x8
};


extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142f1a010[];
void* Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);

void GFx_ASIMEManager_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142f1a010;
    if (apArg1->m90 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m90);
    }
    if (apArg1->m88 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m88);
    }
    if ((((uint8_t)(apArg1->m60 >> 6) & 1)) != 0)
    {
        Value_ObjectInterface_ObjectRelease(apArg1->m58, &apArg1->m58, apArg1->m68);
        apArg1->m58 = 0;
    }
    apArg1->m60 = 0;
    if ((((uint8_t)((&apArg1->m30)[0] >> 6) & 1)) != 0)
    {
        Value_ObjectInterface_ObjectRelease(apArg1->m28, &apArg1->m28, apArg1->m38);
        apArg1->m28 = 0;
    }
    (&apArg1->m30)[0] = 0;
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    Object4* sub2 = (Object4*)(((unsigned __int64)apArg1->m10) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub2->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub2);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142419a30

// @f4 0x142419b00
// Scaleform::GFx::AS3::IMEManager::~IMEManager   as3_imemanager.h:83
namespace f4m_142419b10 {
extern uint8_t DAT_142f1a0c0;

void Scaleform_RefCountImpl_Release(void* object);
void Value_ObjectInterface_ObjectRelease(void* first, void* second, void* third);
void GFx_ASIMEManager_dtor(void* object);

struct Handle_142419b10
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0C;
    void* unk10;
};

struct Owner_142419b10
{
    void* vtable;
    char pad08[0xB0];
    Handle_142419b10 handle;
    char padC8[0x8];
    void* unkD8;
    char padE0[0x8];
};

void AS3_IMEManager_dtor(Owner_142419b10* self)
{
    self->vtable = &DAT_142f1a0c0;

    void* child = self->unkD8;
    if (child != 0)
        Scaleform_RefCountImpl_Release(child);

    Handle_142419b10* handle = &self->handle;
    if ((uint8_t)(handle->flags >> 6) & 1)
    {
        Value_ObjectInterface_ObjectRelease(handle->unk00, handle, handle->unk10);
        handle->unk00 = 0;
    }

    handle->flags = 0;
    GFx_ASIMEManager_dtor(self);
}
}   // namespace f4m_142419b10

// @f4 0x142419b80
// Scaleform::GFx::AS3::NotifyLoadInitCandidateList::~NotifyLoadInitCandidateList
namespace f4m_142419b90 {
uint64_t Scaleform_RefCountImplCore_dtor(uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t AS3_NotifyLoadInitCandidateList_dtor(uint64_t arg1)
{
    uint64_t result;
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value91 == 0)) {
        Scaleform_RefCountImpl_Release(value91);
    }
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        if (!((static_cast<uint8_t>(value231) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value231 - 0x1;
        } else {
            const uint32_t value581 = *reinterpret_cast<const uint32_t*>(value231 + 0x20);
            if (!((value581 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value231 + 0x20) = (value581 - 1);
                AS3_RefCountBaseGC_ReleaseInternal(value231);
            }
        }
    }
    result = Scaleform_RefCountImplCore_dtor(arg1);
    return result;
}
}   // namespace f4m_142419b90

// @f4 0x142419c50
// Scaleform::RefCountBase<Scaleform::GFx::ASIMEManager,513>::`scalar deleting destructor'
namespace f4m_142419c60 {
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
}   // namespace f4m_142419c60

// @f4 0x142419c90
// Scaleform::RefCountBase<Scaleform::GFx::AS3::NotifyLoadInitC,2>::`scalar deleting destructor'
namespace f4m_142419ca0 {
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

void* Scaleform_RefCountBase_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419ca0

// @f4 0x142419cd0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,513>::`scalar deleting destructor'
namespace f4m_142419ce0 {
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

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419ce0

// @f4 0x142419d10
// Scaleform::GFx::ASIMEManager::`scalar deleting destructor'
namespace f4m_142419d20 {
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
void GFx_ASIMEManager_dtor(void* apThis);

void* GFx_ASIMEManager_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	GFx_ASIMEManager_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419d20

// @f4 0x142419d50
// Scaleform::GFx::AS3::IMEManager::`scalar deleting destructor'
namespace f4m_142419d60 {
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
void AS3_IMEManager_dtor(void* apThis);

void* AS3_IMEManager_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	AS3_IMEManager_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419d60

// @f4 0x142419d90
// Scaleform::GFx::AS3::NotifyLoadInitC::`scalar deleting destructor'
namespace f4m_142419da0 {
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

void* AS3_NotifyLoadInitC_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419da0

// @f4 0x142419dd0
// Scaleform::GFx::AS3::NotifyLoadInitCandidateList::`scalar deleting destructor'
namespace f4m_142419de0 {
uint64_t Scaleform_RefCountImplCore_dtor(uint64_t);
class DispatchInterface142419de0_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t AS3_NotifyLoadInitCandidateList_scalar_deleting_destructor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value291 == 0)) {
        if (!((static_cast<uint8_t>(value291) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value291 - 0x1;
        } else {
            const uint32_t value531 = *reinterpret_cast<const uint32_t*>(value291 + 0x20);
            if (!((value531 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value291 + 0x20) = (value531 - 1);
                AS3_RefCountBaseGC_ReleaseInternal(value291);
            }
        }
    }
    Scaleform_RefCountImplCore_dtor(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value871 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
        reinterpret_cast<DispatchInterface142419de0_64*>(value871)->Invoke(arg1);
    }
    return arg1;
}
}   // namespace f4m_142419de0

// @f4 0x142419e50
// Scaleform::GFx::URLBuilder::`scalar deleting destructor'
namespace f4m_142419e60 {
struct Object;
class Type_146577eb0;

struct Object
{
	void** pVtable;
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
extern void* DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor();

Object* GFx_URLBuilder_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142eb8ff8;
	Scaleform_RefCountImplCore_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142419e60

// @f4 0x142419ea0
// Scaleform::GFx::ASIMEManager::ASRootMovieCreated   gfx_asimemanager.h:77
namespace f4m_142419eb0 {
extern void Scaleform_RefCountNTSImpl_Release(void* object);

// src: reasoned - releases the referenced object when the stored pointer is nonnull.
void ReleaseOptionalObject(const void*, void* const* object)
{
    if (*object)
        Scaleform_RefCountNTSImpl_Release(*object);
}
}   // namespace f4m_142419eb0

// @f4 0x142419eb0
// Scaleform::GFx::AS3::IMEManager::ASRootMovieCreated   as3_imemanager.cpp:269
namespace f4m_142419ec0 {
extern const char DAT_142f16e18[];

struct GFxValue_142419ec0
{
  void* pObjectInterface;
  unsigned int Type;
  unsigned int reserved;
  union
  {
    char* pString;
    unsigned __int64 storage[2];
  } mValue;
};

struct ASValue_142419ec0
{
  int Flags;
  unsigned int reserved;
  union
  {
    void* pWeakProxy;
    unsigned __int64 storage;
  } Bonus;
  unsigned __int64 data[2];
};

struct ASStringNode_142419ec0
{
  char reserved[0x18];
  unsigned int refCount;
};

struct ASString_142419ec0
{
  ASStringNode_142419ec0* node;
};

struct Namespace_142419ec0
{
  char reserved[0x20];
  unsigned int refCount;
};

struct Multiname_142419ec0
{
  void* reserved;
  Namespace_142419ec0* nameSpace;
  ASValue_142419ec0 name;
};

struct SpriteLayout_142419ec0
{
  unsigned int table[0x1b];
  unsigned char reserved;
  unsigned char entryIndex;
  unsigned char reservedTail[2];
};

struct Entry_142419ec0
{
  void* reserved;
  unsigned __int64 fallback;
  unsigned __int64 primary;
};

struct VM_142419ec0
{
  char reserved0[0xa8];
  unsigned char HandleException;
  char reserved1[0xff];
  Namespace_142419ec0* globalNamespace;
};

struct MovieRoot_142419ec0
{
  char reserved0[0x48];
  VM_142419ec0* vm;
  char reserved1[0x318];
  void* strings;
};

struct Movie_142419ec0
{
  char reserved[0x18];
  MovieRoot_142419ec0* root;
};

struct FunctionHandler_142419ec0;

namespace Scaleform
{
template <class T>
struct Ptr
{
  T* pObject;
  Ptr(const Ptr& other);
};

namespace GFx
{
struct Sprite;

namespace AS3
{
struct IMEManager
{
  char reserved0[0x18];
  Ptr<Movie_142419ec0> pMovie;
  char reserved1[0x68];
  Ptr<FunctionHandler_142419ec0> CustomFuncLanguageBar;

  virtual void ASRootMovieCreated(Ptr<Sprite> spr);
};
}
}
}

struct InvokeObject_142419ec0
{
  virtual void unused0() = 0;
  virtual void unused1() = 0;
  virtual void unused2() = 0;
  virtual unsigned char* Invoke(ASString_142419ec0* name, Multiname_142419ec0* multiname, ASValue_142419ec0* result) = 0;
};

extern "C"
{
void GFx_Movie_CreateFunction(Movie_142419ec0*, GFxValue_142419ec0*, FunctionHandler_142419ec0*, void*);
void AS3_MovieRoot_GFxValue2ASValue(MovieRoot_142419ec0*, GFxValue_142419ec0*, ASValue_142419ec0*);
void Value_ObjectInterface_ObjectRelease(void*, GFxValue_142419ec0*, char*);
void AS3_VM_OutputAndIgnoreException(VM_142419ec0*);
void AS3_RefCountBaseGC_ReleaseInternal(Namespace_142419ec0*);
void AS3_Value_ReleaseInternal(ASValue_142419ec0*);
void AS3_Value_ReleaseWeakRef(ASValue_142419ec0*);
void Scaleform_RefCountNTSImpl_Release(void*);
ASStringNode_142419ec0* GFx_ASStringManager_CreateStringNode(void*, const char*);
void GFx_ASStringNode_ReleaseNode(ASStringNode_142419ec0*);
void AS3_Value_ctor(ASValue_142419ec0*, ASString_142419ec0*);
void AS3_Multiname_ctor(Multiname_142419ec0*, Namespace_142419ec0*, ASValue_142419ec0*);
}

// src: PC_PDB_2019 0x142419ec0
void Scaleform::GFx::AS3::IMEManager::ASRootMovieCreated(Scaleform::Ptr<Scaleform::GFx::Sprite> spr)
{
  FunctionHandler_142419ec0* functionHandler = CustomFuncLanguageBar.pObject;
  Movie_142419ec0* movie = pMovie.pObject;
  GFxValue_142419ec0 function;
  ASValue_142419ec0 asFunction;
  ASValue_142419ec0 name;
  Multiname_142419ec0 multiname;
  Scaleform::GFx::AS3::IMEManager* thisa;
  MovieRoot_142419ec0* movieRoot;
  VM_142419ec0* vm;

  function.pObjectInterface = nullptr;
  function.Type = 0;
  asFunction.Flags = 0;
  asFunction.Bonus.pWeakProxy = nullptr;
  movieRoot = movie->root;
  vm = movieRoot->vm;
  GFx_Movie_CreateFunction(movie, &function, functionHandler, nullptr);
  AS3_MovieRoot_GFxValue2ASValue(movieRoot, &function, &asFunction);

  char* callbackData = reinterpret_cast<char*>(&reinterpret_cast<SpriteLayout_142419ec0*>(spr.pObject)->table[reinterpret_cast<SpriteLayout_142419ec0*>(spr.pObject)->entryIndex]);
  if (callbackData != nullptr)
  {
    thisa = reinterpret_cast<Scaleform::GFx::AS3::IMEManager*>(GFx_ASStringManager_CreateStringNode(movieRoot->strings, DAT_142f16e18));
    ++reinterpret_cast<ASStringNode_142419ec0*>(thisa)->refCount;
    AS3_Value_ctor(&name, reinterpret_cast<ASString_142419ec0*>(&thisa));
    AS3_Multiname_ctor(&multiname, movieRoot->vm->globalNamespace, &name);

    int nameFlags = name.Flags;
    if ((nameFlags & 0x1f) > 9)
    {
      unsigned char nameTag = static_cast<unsigned char>(static_cast<unsigned int>(nameFlags) >> 9);
      if ((nameTag & 1) != 0)
        AS3_Value_ReleaseWeakRef(&name);
      else
        AS3_Value_ReleaseInternal(&name);
    }

    ASStringNode_142419ec0* stringNode = reinterpret_cast<ASStringNode_142419ec0*>(thisa);
    if (--stringNode->refCount == 0)
      GFx_ASStringNode_ReleaseNode(stringNode);

    Entry_142419ec0* entry = reinterpret_cast<Entry_142419ec0*>(callbackData);
    unsigned __int64 functionAddress = entry->primary;
    unsigned __int64 normalizedAddress = functionAddress;
    if (functionAddress == 0)
      normalizedAddress = entry->fallback;
    if ((normalizedAddress & 1) != 0)
      --normalizedAddress;
    if (normalizedAddress != 0)
    {
      if (functionAddress == 0)
        functionAddress = entry->fallback;
      if ((functionAddress & 1) != 0)
        --functionAddress;
      InvokeObject_142419ec0* invokeObject = reinterpret_cast<InvokeObject_142419ec0*>(functionAddress);
      if (*invokeObject->Invoke(reinterpret_cast<ASString_142419ec0*>(&thisa), &multiname, &asFunction) == 0 && vm->HandleException != 0)
        AS3_VM_OutputAndIgnoreException(vm);
    }

    int multinameFlags = multiname.name.Flags;
    if ((multinameFlags & 0x1f) > 9)
    {
      unsigned char multinameTag = static_cast<unsigned char>(static_cast<unsigned int>(multinameFlags) >> 9);
      if ((multinameTag & 1) != 0)
        AS3_Value_ReleaseWeakRef(&multiname.name);
      else
        AS3_Value_ReleaseInternal(&multiname.name);
    }

    Namespace_142419ec0* object = multiname.nameSpace;
    if (object != nullptr && (reinterpret_cast<unsigned __int64>(object) & 1) == 0)
    {
      unsigned int refCount = object->refCount;
      if ((refCount & 0x3fffff) != 0)
      {
        object->refCount = refCount - 1;
        AS3_RefCountBaseGC_ReleaseInternal(object);
      }
    }
  }

  int functionFlags = asFunction.Flags;
  if ((functionFlags & 0x1f) > 9)
  {
    unsigned char functionTag = static_cast<unsigned char>(static_cast<unsigned int>(functionFlags) >> 9);
    if ((functionTag & 1) != 0)
      AS3_Value_ReleaseWeakRef(&asFunction);
    else
      AS3_Value_ReleaseInternal(&asFunction);
  }

  unsigned char functionType = static_cast<unsigned char>(function.Type >> 6);
  if ((functionType & 1) != 0)
  {
    Value_ObjectInterface_ObjectRelease(function.pObjectInterface, &function, function.mValue.pString);
    function.pObjectInterface = nullptr;
  }
  function.Type = 0;

  if (spr.pObject != nullptr)
    Scaleform_RefCountNTSImpl_Release(spr.pObject);
}
}   // namespace f4m_142419ec0

// @f4 0x14241a0b0
// Scaleform::GFx::ASIMEManager::AcquireCandidateList   gfx_asimemanager.h:139
namespace f4m_14241a0c0 {
// Always false (a trivial override).
bool GFx_ASIMEManager_AcquireCandidateList()
{
    return false;
}
}   // namespace f4m_14241a0c0

// @f4 0x14241a780
// Scaleform::GFx::ASIMEManager::BroadcastDisplayStatusWindow   gfx_asimemanager.h:109
namespace f4m_14241a790 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_BroadcastDisplayStatusWindow()
{
}
}   // namespace f4m_14241a790

// @f4 0x14241a790
// Scaleform::GFx::AS3::IMEManager::BroadcastDisplayStatusWindow   as3_imemanager.cpp:477
namespace f4m_14241a7a0 {
void AS3_IMEManager_DispatchEvent(void*, void*, const char*, const char*);

void AS3_IMEManager_BroadcastDisplayStatusWindow(void* apArg1, void* apArg2)
{
    AS3_IMEManager_DispatchEvent(apArg1, apArg2, "DisplayStatusWindow", "StatusWindow");
}
}   // namespace f4m_14241a7a0

// @f4 0x14241a7b0
// Scaleform::GFx::ASIMEManager::BroadcastIMEConversion   gfx_asimemanager.h:85
namespace f4m_14241a7c0 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_BroadcastIMEConversion()
{
}
}   // namespace f4m_14241a7c0

// @f4 0x14241a7c0
// Scaleform::GFx::AS3::IMEManager::BroadcastIMEConversion   as3_imemanager.cpp:484
namespace f4m_14241a7d0 {
// Does nothing (an empty override or callback).
void AS3_IMEManager_BroadcastIMEConversion()
{
}
}   // namespace f4m_14241a7d0

// @f4 0x14241a7d0
// Scaleform::GFx::ASIMEManager::BroadcastRemoveStatusWindow   gfx_asimemanager.h:106
namespace f4m_14241a7e0 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_BroadcastRemoveStatusWindow()
{
}
}   // namespace f4m_14241a7e0

// @f4 0x14241a7e0
// Scaleform::GFx::AS3::IMEManager::BroadcastRemoveStatusWindow   as3_imemanager.cpp:472
namespace f4m_14241a7f0 {
void AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls AS3_IMEManager_DispatchEvent with the method "RemoveStatusWindow" of the object "StatusWindow".  src: STRING "StatusWindow", "RemoveStatusWindow"
void StatusWindowRemoveStatusWindow(void* first, void* second)
{
    AS3_IMEManager_DispatchEvent(first, second, "RemoveStatusWindow", "StatusWindow");
}
}   // namespace f4m_14241a7f0

// @f4 0x14241a800
// Scaleform::GFx::ASIMEManager::BroadcastSetConversionStatus   gfx_asimemanager.h:103
namespace f4m_14241a810 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_BroadcastSetConversionStatus()
{
}
}   // namespace f4m_14241a810

// @f4 0x14241a810
// Scaleform::GFx::AS3::IMEManager::BroadcastSetConversionStatus   as3_imemanager.cpp:467
namespace f4m_14241a820 {
void AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls AS3_IMEManager_DispatchEvent with the method "SetConversionStatus" of the object "StatusWindow".  src: STRING "StatusWindow", "SetConversionStatus"
void StatusWindowSetConversionStatus(void* first, void* second)
{
    AS3_IMEManager_DispatchEvent(first, second, "SetConversionStatus", "StatusWindow");
}
}   // namespace f4m_14241a820

// @f4 0x14241a830
// Scaleform::GFx::ASIMEManager::BroadcastSetCurrentInputLanguage   gfx_asimemanager.h:97
namespace f4m_14241a840 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_BroadcastSetCurrentInputLanguage()
{
}
}   // namespace f4m_14241a840

// @f4 0x14241a840
// Scaleform::GFx::AS3::IMEManager::BroadcastSetCurrentInputLanguage   as3_imemanager.cpp:452
namespace f4m_14241a850 {
void AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls AS3_IMEManager_DispatchEvent with the method "SetCurrentInputLanguage" of the object "LangBar".  src: STRING "LangBar", "SetCurrentInputLanguage"
void LangBarSetCurrentInputLanguage(void* first, void* second)
{
    AS3_IMEManager_DispatchEvent(first, second, "SetCurrentInputLanguage", "LangBar");
}
}   // namespace f4m_14241a850

// @f4 0x14241a860
// Scaleform::GFx::ASIMEManager::BroadcastSetIMEName   gfx_asimemanager.h:100
namespace f4m_14241a870 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_BroadcastSetIMEName()
{
}
}   // namespace f4m_14241a870

// @f4 0x14241a870
// Scaleform::GFx::AS3::IMEManager::BroadcastSetIMEName   as3_imemanager.cpp:457
namespace f4m_14241a880 {
void AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls AS3_IMEManager_DispatchEvent with the method "SetIMEName" of the object "LangBar".  src: STRING "LangBar", "SetIMEName"
void LangBarSetIMEName(void* first, void* second)
{
    AS3_IMEManager_DispatchEvent(first, second, "SetIMEName", "LangBar");
}
}   // namespace f4m_14241a880

// @f4 0x14241a890
// Scaleform::GFx::ASIMEManager::BroadcastSetSupportedIMEs   gfx_asimemanager.h:94
namespace f4m_14241a8a0 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_BroadcastSetSupportedIMEs()
{
}
}   // namespace f4m_14241a8a0

// @f4 0x14241a8a0
// Scaleform::GFx::AS3::IMEManager::BroadcastSetSupportedIMEs   as3_imemanager.cpp:447
namespace f4m_14241a8b0 {
void AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls AS3_IMEManager_DispatchEvent with the method "SetSupportedIMENames" of the object "LangBar".  src: STRING "LangBar", "SetSupportedIMENames"
void LangBarSetSupportedIMENames(void* first, void* second)
{
    AS3_IMEManager_DispatchEvent(first, second, "SetSupportedIMENames", "LangBar");
}
}   // namespace f4m_14241a8b0

// @f4 0x14241a8c0
// Scaleform::GFx::ASIMEManager::BroadcastSetSupportedLanguages   gfx_asimemanager.h:91
namespace f4m_14241a8d0 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_BroadcastSetSupportedLanguages()
{
}
}   // namespace f4m_14241a8d0

// @f4 0x14241a8d0
// Scaleform::GFx::AS3::IMEManager::BroadcastSetSupportedLanguages   as3_imemanager.cpp:442
namespace f4m_14241a8e0 {
void AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls AS3_IMEManager_DispatchEvent with the method "SetSupportedLanguages" of the object "LangBar".  src: STRING "LangBar", "SetSupportedLanguages"
void LangBarSetSupportedLanguages(void* first, void* second)
{
    AS3_IMEManager_DispatchEvent(first, second, "SetSupportedLanguages", "LangBar");
}
}   // namespace f4m_14241a8e0

// @f4 0x14241a8f0
// Scaleform::GFx::ASIMEManager::BroadcastSwitchLanguage   gfx_asimemanager.h:88
namespace f4m_14241a900 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_BroadcastSwitchLanguage()
{
}
}   // namespace f4m_14241a900

// @f4 0x14241a900
// Scaleform::GFx::AS3::IMEManager::BroadcastSwitchLanguage   as3_imemanager.cpp:462
namespace f4m_14241a910 {
void AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls AS3_IMEManager_DispatchEvent with the method "SetCurrentLanguage" of the object "StatusWindow".  src: STRING "StatusWindow", "SetCurrentLanguage"
void StatusWindowSetCurrentLanguage(void* first, void* second)
{
    AS3_IMEManager_DispatchEvent(first, second, "SetCurrentLanguage", "StatusWindow");
}
}   // namespace f4m_14241a910

// @f4 0x14241a920
// Scaleform::GFx::IMEManagerBase::CheckCandListExists   gfx_imemanager.h:460
namespace f4m_14241a930 {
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
    uint8_t unk58;
};

unsigned int GFx_IMEManagerBase_CheckCandListExists(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14241a930

// @f4 0x14241aba0
// Scaleform::GFx::AS3::NotifyLoadInitCandidateList::ErrorEventCallback   as3_imemanager.cpp:259
namespace f4m_14241abb0 {
// Does nothing (an empty override or callback).
void AS3_NotifyLoadInitCandidateList_ErrorEventCallback()
{
}
}   // namespace f4m_14241abb0

// @f4 0x14241ac80
// Scaleform::GFx::AS3::IMEManager::GetIMEMoviePath   as3_imemanager.cpp:118
namespace f4m_14241ac90 {
uint64_t Scaleform_String_op_assign(uint64_t, uint64_t);

extern unsigned char DAT_142c4bb83[];

bool AS3_IMEManager_GetIMEMoviePath(uint64_t arg1, uint64_t arg2)
{
    Scaleform_String_op_assign(arg2, reinterpret_cast<uintptr_t>(DAT_142c4bb83));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value2 & 0xfffffffffffffffcULL));
    return (value3 & 0x7fffffffffffffffULL) != 0;
}
}   // namespace f4m_14241ac90

// @f4 0x14241acd0
// Scaleform::GFx::StateBag::GetURLBuilder   gfx_loader.h:1359
namespace f4m_14241ace0 {
class DispatchInterface14241ace0_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t GFx_StateBag_GetURLBuilder(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14241ace0_11*>(arg1)->Invoke(13);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_14241ace0

// @f4 0x14241acf0
// Scaleform::GFx::ASIMEManager::HandleFocus   gfx_asimemanager.h:133
namespace f4m_14241ad00 {
// GFx_ASIMEManager_HandleFocus: unknown purpose; returns 0.
int GFx_ASIMEManager_HandleFocus()
{
    return 0;
}
}   // namespace f4m_14241ad00

// @f4 0x14241b330
// Scaleform::GFx::ASIMEManager::IMECommand   gfx_asimemanager.h:80
namespace f4m_14241b340 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_IMECommand()
{
}
}   // namespace f4m_14241b340

// @f4 0x14241b340
// Scaleform::GFx::AS3::IMEManager::IMECommand   as3_imemanager.h:253
namespace f4m_14241b350 {
// Does nothing (an empty override or callback).
void AS3_IMEManager_IMECommand()
{
}
}   // namespace f4m_14241b350

// @f4 0x14241b350
// Scaleform::GFx::AS3::IMEManager::Init   as3_imemanager.h:90
namespace f4m_14241b360 {
// Returns the fixed value 0x1; what the value means is not known yet.
int AS3_IMEManager_Init()
{
    return 0x1;
}
}   // namespace f4m_14241b360

// @f4 0x14241b770
// Scaleform::GFx::ASIMEManager::Invoke   gfx_asimemanager.h:124
namespace f4m_14241b780 {
// Always false (a trivial override).
bool GFx_ASIMEManager_Invoke()
{
    return false;
}
}   // namespace f4m_14241b780

// @f4 0x14241ba30
// Scaleform::GFx::AS3::IMEManager::IsCandidateList   as3_imemanager.h:243
namespace f4m_14241ba40 {
// Always false (a trivial override).
bool AS3_IMEManager_IsCandidateList()
{
    return false;
}
}   // namespace f4m_14241ba40

// @f4 0x14241ba40
// Scaleform::GFx::ASIMEManager::IsCandidateListLoaded   gfx_asimemanager.h:111
namespace f4m_14241ba50 {
// Always false (a trivial override).
bool GFx_ASIMEManager_IsCandidateListLoaded()
{
    return false;
}
}   // namespace f4m_14241ba50

// @f4 0x14241baf0
// Scaleform::GFx::AS3::IMEManager::IsLangBar   as3_imemanager.h:249
namespace f4m_14241bb00 {
// Always false (a trivial override).
bool AS3_IMEManager_IsLangBar()
{
    return false;
}
}   // namespace f4m_14241bb00

// @f4 0x14241bb00
// Scaleform::GFx::AS3::IMEManager::IsStatusWindow   as3_imemanager.h:246
namespace f4m_14241bb10 {
// Always false (a trivial override).
bool AS3_IMEManager_IsStatusWindow()
{
    return false;
}
}   // namespace f4m_14241bb10

// @f4 0x14241bb10
// Scaleform::GFx::ASIMEManager::IsTextFieldFocused   gfx_asimemanager.h:114
namespace f4m_14241bb20 {
// Always false (a trivial override).
bool GFx_ASIMEManager_IsTextFieldFocused()
{
    return false;
}
}   // namespace f4m_14241bb20

// @f4 0x14241bcc0
// Scaleform::GFx::AS3::NotifyLoadInitCandidateList::LoadEventCallback   as3_imemanager.cpp:219
namespace f4m_14241bcd0 {
// Does nothing (an empty override or callback).
void AS3_NotifyLoadInitCandidateList_LoadEventCallback()
{
}
}   // namespace f4m_14241bcd0

// @f4 0x14241bcd0
// Scaleform::GFx::ASIMEManager::OnOpenCandidateList   gfx_asimemanager.h:138
namespace f4m_14241bce0 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_OnOpenCandidateList()
{
}
}   // namespace f4m_14241bce0

// @f4 0x14241bce0
// Scaleform::GFx::AS3::IMEManager::OnOpenCandidateList   as3_imemanager.cpp:63
namespace f4m_14241bcf0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable volatile int RefCount; // +0x08

    void Release() const;
};

namespace GFx {

class Sprite;

class TextField : public RefCountNTSImpl {
public:
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280();
    virtual int GetType() const; // +0x288

    void SetCandidateListFont(Sprite* psprite);
};

} // namespace GFx

struct WeakPtrProxy {
    unsigned int RefCount;   // +0x00
    unsigned int pad04;
    GFx::TextField* pObject; // +0x08

    void Release() {
        if (--RefCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
    GFx::TextField* GetObjectAddRef() {
        GFx::TextField* obj = pObject;
        if (obj) {
            int rc = obj->RefCount;
            if (rc == 0) {
                return 0;
            }
            obj->RefCount = rc + 1;
            ++obj->RefCount;
            obj->Release();
            return obj;
        }
        return 0;
    }
};

struct WeakPtr_14241bcf0 {
    WeakPtrProxy* pProxy;

    __forceinline GFx::TextField* GetPtr() {
        GFx::TextField* res = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                res = pProxy->GetObjectAddRef();
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }
};

struct FocusGroup_14241bcf0 {
    WeakPtr_14241bcf0 LastFocused; // +0x00
    char pad08[0x58];
}; // size 0x60

struct MovieImpl_14241bcf0 {
    char pad00[0x2978];
    FocusGroup_14241bcf0 FocusGroups[15]; // +0x2978
    char pad2F18[0x3C];
    unsigned char ControllerToGroup[16];  // +0x2F54
};

namespace GFx {
namespace AS3 {
class IMEManager {
public:
    char pad00[0x20];
    MovieImpl_14241bcf0* pMovie; // +0x20
    char pad28[0x58];
    TextField* pTextField;       // +0x80

    Sprite* GetCandidateListSprite();
    void SetCandidateListFont_14241bcf0();
};

void IMEManager::SetCandidateListFont_14241bcf0() {
    if (!pMovie) {
        return;
    }
    TextField* ptf = pTextField;
    if (!ptf) {
        TextField* focused = pMovie->FocusGroups[pMovie->ControllerToGroup[0]].LastFocused.GetPtr();
        if (!focused) {
            return;
        }
        if (focused->GetType() == 4) {
            ptf = focused;
            focused->Release();
        } else {
            focused->Release();
            return;
        }
    }
    Sprite* spr = GetCandidateListSprite();
    if (spr) {
        ptf->SetCandidateListFont(spr);
    }
}
}
}

}
}   // namespace f4m_14241bcf0

// @f4 0x14241bdd0
// Scaleform::GFx::AS3::IMEManager::OnShutdown   as3_imemanager.h:256
namespace f4m_14241bde0 {
// Does nothing (an empty override or callback).
void AS3_IMEManager_OnShutdown()
{
}
}   // namespace f4m_14241bde0

// @f4 0x14241bde0
// Scaleform::GFx::AS3::NotifyLoadInitCandidateList::OpenEventCallback   as3_imemanager.cpp:191
namespace f4m_14241bdf0 {
// Does nothing (an empty override or callback).
void AS3_NotifyLoadInitCandidateList_OpenEventCallback()
{
}
}   // namespace f4m_14241bdf0

// @f4 0x14241bdf0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>::Release   as3_abc_type.h:310
namespace f4m_14241be00 {
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t, uint64_t);

void AS3_SPtr_Release(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1) = value1 - 0x1;
            return;
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            AS3_RefCountBaseGC_ReleaseInternal(value1, arg1);
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_14241be00

// @f4 0x14241be20
// Scaleform::GFx::AS3::IMEManager::Reset   as3_imemanager.cpp:481
namespace f4m_14241be30 {
struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
	char pad28[0x58];
	unsigned __int64 u80;
};


void AS3_IMEManager_Reset(Object* apThis)
{
	apThis->u80 = 0;
	apThis->u20 = 0;
}
}   // namespace f4m_14241be30

// @f4 0x14241be30
// Scaleform::GFx::ASIMEManager::SetActiveMovie   gfx_asimemanager.h:144
namespace f4m_14241be40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void GFx_ASIMEManager_SetActiveMovie(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14241be40

// @f4 0x14241be40
// Scaleform::GFx::AS3::IMEManager::SetActiveMovie   as3_imemanager.h:158
namespace f4m_14241be50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void AS3_IMEManager_SetActiveMovie(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14241be50

// @f4 0x14241be50
// Scaleform::GFx::AS3::IMEManager::SetCompositionString   as3_imemanager.h:214
namespace f4m_14241be60 {
// Always false (a trivial override).
bool AS3_IMEManager_SetCompositionString()
{
    return false;
}
}   // namespace f4m_14241be60

// @f4 0x14241be60
// Scaleform::GFx::ASIMEManager::SetIMEManager   gfx_asimemanager.h:146
namespace f4m_14241be70 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void GFx_ASIMEManager_SetIMEManager(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14241be70

// @f4 0x14241be70
// Scaleform::GFx::ASIMEManager::SetIMEMoviePath   gfx_asimemanager.h:141
namespace f4m_14241be80 {
// Does nothing (an empty override or callback).
void GFx_ASIMEManager_SetIMEMoviePath()
{
}
}   // namespace f4m_14241be80

// @f4 0x14241be80
// Scaleform::GFx::AS3::IMEManager::SetIMEMoviePath   as3_imemanager.cpp:113
namespace f4m_14241be90 {
extern "C" void Scaleform_String_op_assign(void* self, const char* text);
// src: PC_PDB_2019 0x14241be90
void AS3_IMEManager_SetIMEMoviePath(void* self, const char* text) { Scaleform_String_op_assign((char*)self + 0x10, text); }
}   // namespace f4m_14241be90

// @f4 0x14241be90
// Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx::SetMessage   as3_obj_gfx_imeeventex.h:87
namespace f4m_14241bea0 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void GFx_ASString_op_assign(void*);

void fl_gfx_IMEEventEx_SetMessage(Object* apArg1)
{
    GFx_ASString_op_assign(&apArg1->m60);
}
}   // namespace f4m_14241bea0

// @f4 0x14241bea0
// Scaleform::GFx::AS3::LoadQueueEntry::SetNotifyLoadInitCInterface   as3_movieroot.h:194
namespace f4m_14241beb0 {
struct RefCountedResource;
void Scaleform_RefCountImpl_AddRef(RefCountedResource* resource);
void Scaleform_RefCountImpl_Release(RefCountedResource* resource);

struct ResourceReference
{
    RefCountedResource* resource;

    void Retain() const
    {
        if (resource)
            Scaleform_RefCountImpl_AddRef(resource);
    }

    void Release() const
    {
        if (resource)
            Scaleform_RefCountImpl_Release(resource);
    }
};

struct ResourceOwner
{
    ResourceReference& StoredResource()
    {
        return *reinterpret_cast<ResourceReference*>(reinterpret_cast<unsigned char*>(this) + 0x50);
    }


    void AS3_LoadQueueEntry_SetNotifyLoadInitCInterface(ResourceReference& incoming);
};

void ResourceOwner::AS3_LoadQueueEntry_SetNotifyLoadInitCInterface(ResourceReference& incoming)
{
    incoming.Retain();
    StoredResource().Release();
    StoredResource().resource = incoming.resource;
    incoming.Release();
}
}   // namespace f4m_14241beb0

// @f4 0x14241bef0
// Scaleform::GFx::ASIMEManager::ShutDown   gfx_asimemanager.h:63
namespace f4m_14241bf00 {
// GFx_ASIMEManager_ShutDown: clears the pointer at +0x20.
// src: reasoned (name unknown)
struct Object_14241bf00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    value;  // 20

    void GFx_ASIMEManager_ShutDown();
};

void Object_14241bf00::GFx_ASIMEManager_ShutDown()
{
    value = 0;
}
}   // namespace f4m_14241bf00

// @f4 0x14241bf00
// Scaleform::GFx::AS3::IMEManager::ShutDown   as3_imemanager.h:87
namespace f4m_14241bf10 {
void Value_ObjectInterface_ObjectRelease(void* first, void* second, void* third);

struct Handle_14241bf10
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0C;
    void* unk10;
};

struct Owner_14241bf10
{
    char pad00[0x20];
    void* unk20;
};

struct Holder_14241bf10
{
    char pad00[0xB8];
    Handle_14241bf10 handle;
};

void AS3_IMEManager_ShutDown(Owner_14241bf10* self)
{
    Handle_14241bf10* handle = &((Holder_14241bf10*)self)->handle;
    if ((uint8_t)(handle->flags >> 6) & 1)
    {
        Value_ObjectInterface_ObjectRelease(handle->unk00, handle, handle->unk10);
        handle->unk00 = 0;
        handle->flags = 0;
        self->unk20 = 0;
    }
    else
    {
        handle->flags = 0;
        self->unk20 = 0;
    }
}
}   // namespace f4m_14241bf10

// @f4 0x142b37db0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b37dc0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b37dc0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b37dc0
