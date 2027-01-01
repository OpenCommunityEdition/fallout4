#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1403995d0
// TESImageSpace::TESImageSpace   tesimagespace.cpp:31
namespace f4m_1403995e0 {
// addr: 0x1403995e0
// src: PC_PDB_2019 0x1403995e0
// src: RTTI class TESImageSpace (TESImageSpace constructor; member names follow the image space data layout)

extern void TESForm_ctor(void* self);   // TESForm constructor
extern void ImageSpaceBaseData_ctor(void* self);   // ImageSpaceBaseData constructor
extern void TESTexture_ctor(void* self);   // TESTexture constructor
extern void* DAT_142c85348[];            // TESImageSpace vftable

struct NiColor_1403995e0
{
    float r;
    float g;
    float b;
};

struct ImageSpaceHDR_1403995e0
{
    float eyeAdaptSpeed;
    float bloomBlurRadius;
    float bloomThreshold;
    float bloomScale;
    float receiveBloomThreshold;
    float white;
    float sunlightScale;
    float skyScale;
    float eyeAdaptStrength;
};

struct ImageSpaceCinematic_1403995e0
{
    float saturation;
    float brightness;
    float contrast;
};

struct ImageSpaceTint_1403995e0
{
    float amount;
    NiColor_1403995e0 color;
};

struct ImageSpaceDepthOfField_1403995e0
{
    float strength;
    float distance;
    float range;
    float vignetteRadius;
    float vignetteStrength;
    uint32_t mode;
};

struct ImageSpaceBaseData_1403995e0
{
    ImageSpaceHDR_1403995e0 hdr;
    ImageSpaceCinematic_1403995e0 cinematic;
    ImageSpaceTint_1403995e0 tint;
    ImageSpaceDepthOfField_1403995e0 dof;
};

struct TESImageSpace_1403995e0
{
    void** vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x05];
    ImageSpaceBaseData_1403995e0 data;   // 20
    uint8_t lutTexture[0x10];            // 78 TESTexture
    void* spLutTexture;                  // 88 NiPointer<NiTexture>
};

TESImageSpace_1403995e0* TESImageSpace_ctor(TESImageSpace_1403995e0* self)
{
    TESForm_ctor(self);
    self->vtable = DAT_142c85348;
    ImageSpaceBaseData_ctor(&self->data);
    TESTexture_ctor(self->lutTexture);
    self->spLutTexture = 0;
    self->formType = 0x5c;
    NiColor_1403995e0* tintColor = &self->data.tint.color;
    tintColor->r = 0.0f;
    tintColor->g = 0.0f;
    tintColor->b = 0.0f;
    self->data.hdr.eyeAdaptSpeed = 3.0f;
    self->data.hdr.bloomBlurRadius = 7.0f;
    self->data.hdr.bloomThreshold = 0.6f;
    self->data.hdr.bloomScale = 0.5f;
    self->data.hdr.receiveBloomThreshold = 0.15f;
    self->data.hdr.white = 0.15f;
    self->data.hdr.skyScale = 1.5f;
    self->data.hdr.sunlightScale = 1.8f;
    self->data.hdr.eyeAdaptStrength = 3.0f;
    self->data.cinematic.saturation = 0.9f;
    self->data.cinematic.brightness = 1.5f;
    self->data.cinematic.contrast = 1.1f;
    self->data.tint.amount = 0.0f;
    self->data.dof.strength = 0.0f;
    self->data.dof.distance = 0.0f;
    self->data.dof.range = 0.0f;
    self->data.dof.vignetteStrength = 0.0f;
    self->data.dof.mode = 0;
    return self;
}
}   // namespace f4m_1403995e0

// @f4 0x140399690
// TESImageSpace::~TESImageSpace   tesimagespace.cpp:43
namespace f4m_1403996a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    unsigned char m78; // +0x78
    uint8_t pad79[0xf];
    Object2* m88; // +0x88
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142c85348[];
void TESForm_dtor(void*);
void TESForm_ClearData(void*);
void TESTexture_dtor(void*);

void TESImageSpace_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c85348;
    if (apArg1->m88 != 0)
    {
        Object2* value = apArg1->m88;
        apArg1->m88 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    TESForm_ClearData(apArg1);
    if (apArg1->m88 != 0)
    {
        Object2* value4 = apArg1->m88;
        if (_InterlockedDecrement((long*)&apArg1->m88->m8) == 0)
        {
            value4->vf1();
        }
    }
    TESTexture_dtor(&apArg1->m78);
    TESForm_dtor(apArg1);
}
}   // namespace f4m_1403996a0

// @f4 0x140399b10
// TESImageSpace::InitializeData   tesimagespace.cpp:51
namespace f4m_140399b20 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void TESImageSpace_InitializeData(Object* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace f4m_140399b20

// @f4 0x140399b80
// TESImageSpace::MakeDefaultInterior   tesimagespace.cpp:156
namespace f4m_140399b90 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void TESImageSpace_MakeDefaultInterior(Object* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace f4m_140399b90

// @f4 0x140399bf0
// TESImageSpace::MakeDefaultExterior   tesimagespace.cpp:161
namespace f4m_140399c00 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void TESImageSpace_MakeDefaultExterior(Object* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace f4m_140399c00

// @f4 0x140399c60
// TESImageSpace::GetImagespaceLUTTexture   tesimagespace.cpp:196
namespace f4m_140399c70 {
// src: PC_PDB_2019 0x140399c70 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_142c5a490[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
bool BSStringT_Set(uint8_t*, uint8_t*, uint64_t);
uint32_t BSFixedString_QLength(uint8_t*);
uint8_t* BSStringT_op_add(uint8_t*, uint8_t*);
uint8_t* BSFixedString_QString(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSFixedString_ctor(uint8_t*);
void BSFixedString_ctor_2(uint8_t*, uint8_t*);

uint8_t* TESImageSpace_GetImagespaceLUTTexture(uint8_t* self, uint8_t* a1)
{
    uint64_t l18[2];
    uint64_t v0;
    uint32_t r0;
    uint8_t* r1;
    uint64_t t2;
    r0 = BSFixedString_QLength((self + 0x80));
    if ((r0 == 0)) {
        BSFixedString_ctor(a1);
        return a1;
    } else {
        *(uint64_t*)((uint8_t*)l18) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l18 + 0x8) = 0;
        BSStringT_Set(((uint8_t*)l18), DAT_142c5a490, (uint64_t)0);
        r1 = BSFixedString_QString((self + 0x80));
        BSStringT_op_add(((uint8_t*)l18), r1);
        t2 = *(uint64_t*)((uint8_t*)l18);
        BSFixedString_ctor_2(a1, (uint8_t*)((t2 != (uint64_t)0) ? t2 : (uint64_t)DAT_142c4bb83));
        if ((t2 != (uint64_t)0)) {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t2, false);
            v0 = t2;
        } else {
            v0 = (uint64_t)0;
        }
        return a1;
    }
}
}   // namespace f4m_140399c70

// @f4 0x140399d30
// TESImageSpace::GetImageSpaceLUTData   tesimagespace.cpp:210
namespace f4m_140399d40 {
extern "C" void* TESImageSpace_GetImagespaceLUTTexture(void* self, void* out);
extern "C" void BSFixedString_op_assign(void* self, void* p);
extern "C" void BSFixedString_dtor(void* out);

struct Local140399d40 { void* a; };

struct Self140399d40 {
    void* f00; void* f08; void* f10; void* f18; float f20;
};

Self140399d40* TESImageSpace_GetImageSpaceLUTData(Self140399d40* self, Self140399d40* out)
{
    Local140399d40 local;
    void* p = TESImageSpace_GetImagespaceLUTTexture(self, &local);
    BSFixedString_op_assign(out, p);
    BSFixedString_dtor(&local);
    out->f20 = 1.0f;
    *(long long*)((char*)out + 0x24) = 0;
    *(int*)((char*)out + 0x2c) = 0;
    return out;
}
}   // namespace f4m_140399d40

// @f4 0x140399d80
// ConcreteFormFactory<TESImageSpace,92>::ConcreteFormFactory<TESImageSpace,92>   tesform.h:206
namespace f4m_140399d90 {
class TESForm;
class TESImageSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpace, 92>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(92, this);
}
}   // namespace f4m_140399d90

// @f4 0x140399df0
// ConcreteFormFactory<TESImageSpace,92>::~ConcreteFormFactory<TESImageSpace,92>   tesform.h:207
namespace f4m_140399e00 {
class TESForm;
class TESImageSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(92);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140399e00

// @f4 0x140399e50
// ConcreteFormFactory<TESImageSpace,92>::`scalar deleting destructor'
namespace f4m_140399e60 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESImageSpace (form type 0x5c).
struct TESImageSpaceFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c855a8; // ConcreteFormFactory<TESImageSpace, 92> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESImageSpaceFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESImageSpace,92> (scalar deleting destructor)
TESImageSpaceFormFactory* TESImageSpaceFormFactory_DeletingDestructor(TESImageSpaceFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c855a8;
    IFormFactory_UnregisterFormFactory(0x5c);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140399e60

// @f4 0x140399ec0
// ConcreteObjectFormFactory<TESImageSpace,92,59,6>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140399ed0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESImageSpace;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESImageSpace, 92>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESImageSpace, 92>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140399ed0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140399f30
// TESImageSpace::`scalar deleting destructor'
namespace f4m_140399f40 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESImageSpace_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESImageSpace_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESImageSpace_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140399f40

// @f4 0x140399f90
// ConcreteFormFactory<TESImageSpace,92>::Create   tesform.h:210
namespace f4m_140399fa0 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void* MemoryManager_Allocate(Cache* cache, int size, int a3, int a4);
void TESImageSpace_ctor(void* entry);

// Allocates a 0xC0-byte cache entry and hands it to the initializer.
void ConcreteFormFactory_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* entry = MemoryManager_Allocate(&DAT_1438cc980, 0x90, 0, 0);
    if (entry)
        TESImageSpace_ctor(entry);
}
}   // namespace f4m_140399fa0

// @f4 0x140399fe0
// ConcreteFormFactory<TESImageSpace,92>::GetFormID   tesform.h:219
namespace f4m_140399ff0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESImageSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5c);
}
}   // namespace f4m_140399ff0

// @f4 0x140399ff0
// ConcreteFormFactory<TESImageSpace,92>::GetFormName   tesform.h:215
namespace f4m_14039a000 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14039a000

// @f4 0x14039a000
// ConcreteObjectFormFactory<TESImageSpace,92,59,6>::GetObjectCategory   tesform.h:235
namespace f4m_14039a010 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESImageSpaceFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_14039a010

// @f4 0x14039a010
// ConcreteObjectFormFactory<TESImageSpace,92,59,6>::GetObjectName   tesform.h:233
namespace f4m_14039a020 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14039a020

// @f4 0x14039a020
// ConcreteObjectFormFactory<TESImageSpace,92,59,6>::GetObjectType   tesform.h:234
namespace f4m_14039a030 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESImageSpaceFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3b);
}
}   // namespace f4m_14039a030

// @f4 0x1429cb340
// `anonymous namespace'::`dynamic initializer for 'sImageSpaceFactory''   tesimagespace.cpp:26
namespace f4m_1429cb350 {
extern void *sImageSpaceFactory_f;
extern const unsigned __int64 DAT_142c855f8;

void __fastcall IFormFactory_RegisterFormFactory(unsigned __int8 type, void *factory);
void __fastcall atexit_f(void (*destructor)(void));
void __fastcall destroy_sImageSpaceFactory(void);

void __fastcall init_sImageSpaceFactory(void)
{
	IFormFactory_RegisterFormFactory(0x5Cu, &sImageSpaceFactory_f);
	sImageSpaceFactory_f = (void *)&DAT_142c855f8;
	atexit_f(destroy_sImageSpaceFactory);
}
}   // namespace f4m_1429cb350
