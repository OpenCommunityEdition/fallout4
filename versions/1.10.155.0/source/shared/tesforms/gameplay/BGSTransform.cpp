#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1402e0980
// BGSTransform::BGSTransform   bgstransform.cpp:25
namespace f4m_1402e0990 {
extern "C" {
extern const unsigned char DAT_142c6e028[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void TESForm_ctor(void* self);   // TESForm base constructor  // src: PDB 1.10.155
void BGSTransform_InitializeData(void* self);   // transform setup  // src: PDB 1.10.155
}

struct BGSTransformData
{
    NiPoint3 Position;
    NiPoint3 Rotation;
    float fScale;
    float MinZoom;
    float MaxZoom;
};

struct BGSTransform
{
    const unsigned char* vftable;
    unsigned char gap[0x12];
    unsigned char cFormType;
    unsigned char gap2[5];
    BGSTransformData Data;

    BGSTransform();
};

BGSTransform::BGSTransform()   // src: PDB 1.10.155
{
    TESForm_ctor(this);
    vftable = DAT_142c6e028;
    Data.Position.x = NiPoint3_ZERO;
    Data.Position.y = DAT_145c08da4;
    Data.Position.z = DAT_145c08da8;
    Data.Rotation.x = NiPoint3_ZERO;
    Data.Rotation.y = DAT_145c08da4;
    Data.Rotation.z = DAT_145c08da8;
    float* zoom = &Data.fScale;
    zoom[0] = 1.0f;
    zoom[1] = -1.0f;
    zoom[2] = 1.0f;
    BGSTransform_InitializeData(this);
    cFormType = 7;
}
}   // namespace f4m_1402e0990

// @f4 0x1402e0a20
// BGSTransform::InitializeData   bgstransform.cpp:32
namespace f4m_1402e0a30 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Values
{
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
    float unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    float unknown020;
};

struct Container
{
    uint8_t unknown000[0x20];
    Values unknown020;
};

void BGSTransform_InitializeData(Container* object)
{
    Values* values = &object->unknown020;
    if (values == nullptr)
        return;

    float* fields = &values->unknown000;
    fields[0] = NiPoint3_ZERO;
    fields[1] = DAT_145c08da4;
    fields[2] = DAT_145c08da8;
    fields[3] = NiPoint3_ZERO;
    fields[4] = DAT_145c08da4;
    fields[5] = DAT_145c08da8;
    values->unknown018 = 1.0f;
    values->unknown01c = -1.0f;
    values->unknown020 = 1.0f;
}
}   // namespace f4m_1402e0a30

// @f4 0x1402e0da0
// <lambda_ae0c2dea822859c63a68da0455161820>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402e0db0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ae0c2dea_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e0db0

// @f4 0x1402e0e30
// <lambda_ba6c15d336646712ac3c846372beced1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402e0e40 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_ba6c15d3_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402e0e40

// @f4 0x1402e0e50
// <lambda_ba6c15d336646712ac3c846372beced1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402e0e60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ba6c15d3(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402e0e60

// @f4 0x1402e0e90
// ConcreteFormFactory<BGSTransform,7>::ConcreteFormFactory<BGSTransform,7>   tesform.h:206
namespace f4m_1402e0ea0 {
class TESForm;
class BGSTransform;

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
ConcreteFormFactory<BGSTransform, 7>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(7, this);
}
}   // namespace f4m_1402e0ea0

// @f4 0x1402e0f70
// ConcreteFormFactory<BGSTransform,7>::~ConcreteFormFactory<BGSTransform,7>   tesform.h:207
namespace f4m_1402e0f80 {
class TESForm;
class BGSTransform;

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
ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(7);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402e0f80

// @f4 0x1402e0fe0
// ConcreteFormFactory<BGSTransform,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e0ff0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTransform;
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

ConcreteFormFactory<BGSTransform, 7>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSTransform, 7>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e0ff0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e1050
// ConcreteObjectFormFactory<BGSTransform,7,112,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e1060 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTransform;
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

ConcreteFormFactory<BGSTransform, 7>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSTransform, 7>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e1060
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e10c0
// BGSTransform::`scalar deleting destructor'
namespace f4m_1402e10d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTransform_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESForm_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402e10d0

// @f4 0x1402e1120
// ConcreteFormFactory<BGSTransform,7>::Create   tesform.h:210
namespace f4m_1402e1130 {
class MemoryManager;
class BGSTransform;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSTransform* BGSTransform_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTransform, static_cast<ENUM_FORM_ID>(7)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSTransform* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSTransform* ConcreteFormFactory<BGSTransform, static_cast<ENUM_FORM_ID>(7)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x48;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSTransform_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402e1130

// @f4 0x1402e1170
// ConcreteFormFactory<BGSTransform,7>::GetFormID   tesform.h:219
namespace f4m_1402e1180 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTransform factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTransformFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x7);
}
}   // namespace f4m_1402e1180

// @f4 0x1402e1180
// ConcreteFormFactory<BGSTransform,7>::GetFormName   tesform.h:215
namespace f4m_1402e1190 {
struct Object_1402e1190
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_GetFormName(const Object_1402e1190* object)
{
    return object->value;
}
}   // namespace f4m_1402e1190

// @f4 0x1402e1190
// ConcreteObjectFormFactory<BGSTransform,7,112,4>::GetObjectCategory   tesform.h:235
namespace f4m_1402e11a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSTransform factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSTransformFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402e11a0

// @f4 0x1402e11a0
// ConcreteObjectFormFactory<BGSTransform,7,112,4>::GetObjectName   tesform.h:233
namespace f4m_1402e11b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e11b0

// @f4 0x1402e11b0
// ConcreteObjectFormFactory<BGSTransform,7,112,4>::GetObjectType   tesform.h:234
namespace f4m_1402e11c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSTransform factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSTransformFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x70);
}
}   // namespace f4m_1402e11c0

// @f4 0x1429c0e30
// `anonymous namespace'::`dynamic initializer for 'sTransformFactory''   bgstransform.cpp:20
namespace f4m_1429c0e40 {
extern void* sTransformFactory_f;
extern void* DAT_142c6e2d8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sTransformFactory();
int atexit_f(void (*apFunc)());

void init_sTransformFactory()
{
	IFormFactory_RegisterFormFactory(7, &sTransformFactory_f);
	sTransformFactory_f = DAT_142c6e2d8;
	atexit_f(destroy_sTransformFactory);
}
}   // namespace f4m_1429c0e40
