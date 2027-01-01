#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14038d320
// BGSLocationRefType::BGSLocationRefType   bgslocationreftype.cpp:21
namespace f4m_14038d330 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* DAT_142c839a8[];
void BGSKeyword_ctor(Object* apThis);

Object* BGSLocationRefType_ctor(Object* apThis)
{
	BGSKeyword_ctor(apThis);
	apThis->pVtable = DAT_142c839a8;
	apThis->uiValue = 5;
	return apThis;
}
}   // namespace f4m_14038d330

// @f4 0x14038d350
// BGSLocationRefType::~BGSLocationRefType   bgslocationreftype.cpp:27
namespace f4m_14038d360 {
extern void* DAT_142c839a8[];
void BGSKeyword_ClearData(void* apThis);
void BGSKeyword_dtor(void* apThis);

void BGSLocationRefType_dtor(void** apThis)
{
	*apThis = DAT_142c839a8;
	BGSKeyword_ClearData(apThis);
	BGSKeyword_dtor(apThis);
}
}   // namespace f4m_14038d360

// @f4 0x14038d380
// ConcreteFormFactory<BGSLocationRefType,5>::ConcreteFormFactory<BGSLocationRefType,5>   tesform.h:206
namespace f4m_14038d390 {
class TESForm;
class BGSLocationRefType;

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
ConcreteFormFactory<BGSLocationRefType, 5>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(5, this);
}
}   // namespace f4m_14038d390

// @f4 0x14038d3f0
// ConcreteFormFactory<BGSLocationRefType,5>::~ConcreteFormFactory<BGSLocationRefType,5>   tesform.h:207
namespace f4m_14038d400 {
class TESForm;
class BGSLocationRefType;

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
ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(5);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14038d400

// @f4 0x14038d450
// ConcreteFormFactory<BGSLocationRefType,5>::`scalar deleting destructor'
namespace f4m_14038d460 {
struct MemoryManager;

struct FormFactory
{
    const void* const* vtable;
};

extern const void* const DAT_142c83c08[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(FormFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

FormFactory* ConcreteFormFactory_scalar_deleting_destructor(FormFactory* factory, uint32_t deletionFlags)
{
    factory->vtable = DAT_142c83c08;
    const uint8_t locationReferenceType = 5;
    IFormFactory_UnregisterFormFactory(locationReferenceType);
    IFormFactory_dtor(factory);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14038d460

// @f4 0x14038d4c0
// ConcreteObjectFormFactory<BGSLocationRefType,5,72,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038d4d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLocationRefType;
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

ConcreteFormFactory<BGSLocationRefType, 5>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSLocationRefType, 5>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038d4d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038d530
// BGSLocationRefType::`scalar deleting destructor'
namespace f4m_14038d540 {
void BGSKeyword_ClearData(void* object);
extern const void* const DAT_142c839a8[];
void BGSKeyword_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSLocationRefType; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSLocationRefType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c839a8;
    BGSKeyword_ClearData(object);
    BGSKeyword_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038d540

// @f4 0x14038d5a0
// ConcreteFormFactory<BGSLocationRefType,5>::Create   tesform.h:210
namespace f4m_14038d5b0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for BGSKeyword (src: base of BGSLocationRefType); its constructor is BGSKeyword_ctor.
class BGSKeyword_FUN_140568740
{
public:
    BGSKeyword_FUN_140568740() throw();
    virtual ~BGSKeyword_FUN_140568740();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x28 - 0x1B];
};

// src: RTTI (class name)
class BGSLocationRefType : public BGSKeyword_FUN_140568740
{
public:
    BGSLocationRefType() throw()
    {
        formType = 5;
    }
    virtual ~BGSLocationRefType();
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual BGSKeyword_FUN_140568740* Create();
};

template <>
BGSKeyword_FUN_140568740* ConcreteFormFactory<BGSLocationRefType, 5>::Create()
{
    return new BGSLocationRefType;
}
}   // namespace f4m_14038d5b0

// @f4 0x14038d610
// BGSKeyword::GetFormEditorID   bgskeyword.h:168
namespace f4m_14038d620 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void* BSFixedString_QString(void*);

void BGSKeyword_GetFormEditorID(Object* apArg1)
{
    BSFixedString_QString(&apArg1->m20);
}
}   // namespace f4m_14038d620

// @f4 0x14038d620
// ConcreteFormFactory<BGSLocationRefType,5>::GetFormID   tesform.h:219
namespace f4m_14038d630 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLocationRefType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLocationRefTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5);
}
}   // namespace f4m_14038d630

// @f4 0x14038d630
// ConcreteFormFactory<BGSLocationRefType,5>::GetFormName   tesform.h:215
namespace f4m_14038d640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038d640

// @f4 0x14038d640
// ConcreteObjectFormFactory<BGSLocationRefType,5,72,7>::GetObjectCategory   tesform.h:235
namespace f4m_14038d650 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLocationRefType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLocationRefTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14038d650

// @f4 0x14038d650
// ConcreteObjectFormFactory<BGSLocationRefType,5,72,7>::GetObjectName   tesform.h:233
namespace f4m_14038d660 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038d660

// @f4 0x14038d660
// ConcreteObjectFormFactory<BGSLocationRefType,5,72,7>::GetObjectType   tesform.h:234
namespace f4m_14038d670 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSLocationRefType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSLocationRefTypeFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x48);
}
}   // namespace f4m_14038d670

// @f4 0x1429caff0
// `anonymous namespace'::`dynamic initializer for 'sLocationRefTypeFactory''   bgslocationreftype.cpp:15
namespace f4m_1429cb000 {
extern void* sLocationRefTypeFactory_f;
extern void* DAT_142c83c58[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sLocationRefTypeFactory();
int atexit_f(void (*apFunc)());

void init_sLocationRefTypeFactory()
{
	IFormFactory_RegisterFormFactory(5, &sLocationRefTypeFactory_f);
	sLocationRefTypeFactory_f = DAT_142c83c58;
	atexit_f(destroy_sLocationRefTypeFactory);
}
}   // namespace f4m_1429cb000

// @f4 0x142b68570
// `anonymous namespace'::`dynamic atexit destructor for 'sLocationRefTypeFactory''
namespace f4m_142b68580 {
class BGSLocationRefType;

// Creates forms of one type.  src: RTTI
class IFormFactory
{
public:
    virtual void* Create();
};

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(IFormFactory* factory);

// The factory for one form class and form type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

extern ConcreteFormFactory<BGSLocationRefType, 5> sLocationRefTypeFactory_f;

// At-exit destructor of the location ref type factory: unregisters form type 5.
void destroy_sLocationRefTypeFactory()
{
    sLocationRefTypeFactory_f.ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68580
