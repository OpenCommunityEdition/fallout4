#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1406b29e0
// AutoRegisterCreator<BGSPackageDataTopic,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataTopic,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >   bstcreatefactory.h:124
namespace f4m_1406b29f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef4b8;
// vtable of AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef4d8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataTopic(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef4b8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142cef4d8;
    return creator;
}
}   // namespace f4m_1406b29f0

// @f4 0x1406b2a30
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic,IPackageDat   bstfactory.h:205
namespace f4m_1406b2a40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef4b8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataTopic(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef4b8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b2a40

// @f4 0x1406b2a90
// BGSPackageDataTopic::BGSPackageDataTopic
namespace f4m_1406b2aa0 {
extern "C" void BSFixedString_ctor_2(void* member);
extern "C" void BGSTopicSubtypeUnion_ctor(void* member);

// The base and derived class virtual tables.  src: RTTI (class key)
extern "C" uint8_t DAT_142cee258[];
extern "C" uint8_t DAT_142cef428[];

// An eight-byte payload that also exposes its address for the null test.  src: reasoned name
union Payload8 {
    uint64_t value;
    char bytes[8];
};

// The package data base: vtable first, then the eight-byte payload.  src: reasoned name
struct PackageDataBase {
    void* vtable;    // 0x00
    Payload8 payload;  // 0x08
    char field10[1]; // 0x10
};

// Initializes the base payload and the derived state.  src: reasoned name
PackageDataBase* PackageDataTopic_Init(PackageDataBase* self)
{
    *(void**)self = DAT_142cee258;
    self->payload.value = 1;

    char* payload = self->payload.bytes;
    if (payload != NULL)
        BSFixedString_ctor_2(payload);

    *(void**)self = DAT_142cef428;
    BGSTopicSubtypeUnion_ctor(self->field10);
    return self;
}
}   // namespace f4m_1406b2aa0

// @f4 0x1406b2b10
// BGSPackageDataTopic::~BGSPackageDataTopic
namespace f4m_1406b2b20 {
extern "C" void BGSTopicSubtypeUnion_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142cee258;
extern "C" void* DAT_142cee048;

struct BGSNamedPackageData_1406b2b20 {
    void* vtable;
    uint64_t flags;
    uint64_t unk10;
};

extern "C" void BGSPackageDataTopic_dtor(BGSNamedPackageData_1406b2b20* self)
{
    BGSTopicSubtypeUnion_dtor(&self->unk10);
    self->flags &= 0xFFFFFFFFFFFFFFFCULL;
    self->vtable = &DAT_142cee258;
    BSFixedString_dtor(&self->flags);
    self->vtable = &DAT_142cee048;
}
}   // namespace f4m_1406b2b20

// @f4 0x1406b2b50
// AutoRegisterCreator<BGSPackageDataTopic,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406b2b60 {
class IPackageData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataTopic_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b2b60

// @f4 0x1406b2ba0
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406b2bb0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataTopic_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b2bb0

// @f4 0x1406b2bf0
// BSTDerivedCreator<BGSPackageDataTopic,IPackageData>::`scalar deleting destructor'
namespace f4m_1406b2c00 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataTopic, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataTopic_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b2c00

// @f4 0x1406b2c40
// BGSPackageDataTopic::`scalar deleting destructor'
namespace f4m_1406b2c50 {
extern "C" void BGSTopicSubtypeUnion_dtor(void* base);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

extern "C" uint8_t DAT_142cee258[];
extern "C" uint8_t DAT_142cee048[];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The package-data object.  src: reasoned name
struct PackageData
{
    void* m_pVtable;      // 0x00
    uint64_t m_uField08;  // 0x08
    uint8_t m_auBase10[0x8];  // 0x10
};

// src: reasoned name — the deleting destructor for the package data.
void* BGSPackageDataTopic_scalar_deleting_destructor(PackageData* self, uint32_t flags)
{
    BGSTopicSubtypeUnion_dtor(self->m_auBase10);

    self->m_uField08 &= ~(uint64_t)3;
    void* string = &self->m_uField08;

    self->m_pVtable = DAT_142cee258;
    BSFixedString_dtor(string);

    self->m_pVtable = DAT_142cee048;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_1406b2c50

// @f4 0x1406b2cc0
// BSTDerivedCreator<BGSPackageDataTopic,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406b2cd0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor_2(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSTopicSubtypeUnion;
extern void BGSTopicSubtypeUnion_ctor(BGSTopicSubtypeUnion*) throw();
class BGSTopicSubtypeUnion {
    int mode;
    union { unsigned generalTopicSubtype; unsigned specificTopicID; };
public:
    BGSTopicSubtypeUnion() { BGSTopicSubtypeUnion_ctor(this); }
};

class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData> {
public:
    virtual ~BGSPackageDataTopic();
private:
    BGSTopicSubtypeUnion Data;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406b2cd0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::Create() const;
}   // namespace f4m_1406b2cd0

// @f4 0x1406b2d50
// BSTDerivedCreator<BGSPackageDataTopic,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406b2d60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406b2d60
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b2d70
// BGSPackageDataTopic::QType   bgspackagedatatopic.h:78
namespace f4m_1406b2d80 {
class BSFixedString;
extern const BSFixedString BGSPackageDataTopic_Type;

class BGSPackageDataTopic {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataTopic::GetTypeName() const
{
    return BGSPackageDataTopic_Type;
}
}   // namespace f4m_1406b2d80

// @f4 0x1406b2d80
// BGSPackageDataTopic::QTypeS   bgspackagedatatopic.h:79
namespace f4m_1406b2d90 {
extern void* BGSPackageDataTopic_Type;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03030.
void* BGSPackageDataTopic_QTypeS()
{
    return &BGSPackageDataTopic_Type;
}
}   // namespace f4m_1406b2d90
