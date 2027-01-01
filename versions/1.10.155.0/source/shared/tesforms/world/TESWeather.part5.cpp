#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <algorithm>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x14048e340
// TESFile::GetChunkDataStructArrayStream<TESWeather::SpellData>   tesfile.h:665
namespace f4m_14048e350 {
struct Object;

struct Object
{
    uint8_t pad0[0x2b0];
    unsigned short m2b0; // +0x2b0
    uint8_t pad2b2[0x6];
    int m2b8; // +0x2b8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned short m18; // +0x18
};

unsigned char TESFile_GetChunkData(Object*, void*, int);
void* TESWeather_SpellData_LoadFrom(void*, void*);
void* BSStreamer_ScrapAllocator_Allocate(void*, void*, int);
void* BSStreamer_ScrapAllocator_Free(void*);

int TESFile_GetChunkDataStructArrayStream(Object* apArg1, void* apArg2, int apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg1->m2b8;
    BSStreamer_ScrapAllocator_Allocate(&tmp, apArg2, apArg3);
    int value2 = apArg1->m2b0;
    int value3 = apArg1->m2b8;
    tmp.m10 = tmp.m0;
    tmp.m18 = value2;
    unsigned char result2 = TESFile_GetChunkData(apArg1, tmp.m0, value3);
    void* value8 = apArg2;
    if (result2 != 0 && apArg3 != 0)
    {
        void* cur = apArg2;
        unsigned __int64 cur2 = (unsigned int)apArg3;
        do
        {
            TESWeather_SpellData_LoadFrom(cur, &tmp);
            cur = (uint8_t*)cur + 0x10;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value8 = cur;
    }
    BSStreamer_ScrapAllocator_Free(&tmp);
    return result2;
}
}   // namespace f4m_14048e350

// @f4 0x14048e830
// ConcreteFormFactory<TESWeather,57>::ConcreteFormFactory<TESWeather,57>   tesform.h:206
namespace f4m_14048e840 {
class TESForm;
class TESWeather;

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
ConcreteFormFactory<TESWeather, 57>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(57, this);
}
}   // namespace f4m_14048e840

// @f4 0x14048e990
// BSSimpleList<TESWeather::WeatherSound *>::~BSSimpleList<TESWeather::WeatherSound *>   bssimplelist.inl:40
namespace f4m_14048e9a0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14048e9a0

// @f4 0x14048ea90
// ConcreteFormFactory<TESWeather,57>::~ConcreteFormFactory<TESWeather,57>   tesform.h:207
namespace f4m_14048eaa0 {
class TESForm;
class TESWeather;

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
ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(57);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14048eaa0

// @f4 0x14048ec70
// BSSimpleList<TESWeather::WeatherSound *>::`scalar deleting destructor'
namespace f4m_14048ec80 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14048ec80 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls14048ec80* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls14048ec80* Cls14048ec80::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14048ec80

// @f4 0x14048ecd0
// ConcreteFormFactory<TESWeather,57>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14048ece0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWeather;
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

ConcreteFormFactory<TESWeather, 57>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESWeather, 57>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14048ece0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048ed40
// ConcreteObjectFormFactory<TESWeather,57,55,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14048ed50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWeather;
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

ConcreteFormFactory<TESWeather, 57>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESWeather, 57>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14048ed50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048eed0
// BSSimpleList<TESWeather::WeatherSound *>::AddTail   bssimplelist.inl:237
namespace f4m_14048eee0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode14048eee0 {
    explicit ListNode14048eee0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode14048eee0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode14048eee0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode14048eee0::BSSimpleList_AddTail(void* const& value, ListNode14048eee0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode14048eee0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode14048eee0), 0, false);
        node->next = memory ? new (memory) ListNode14048eee0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_14048eee0

// @f4 0x14048f020
// ConcreteFormFactory<TESWeather,57>::Create   tesform.h:210
namespace f4m_14048f030 {
class MemoryManager;
class TESWeather;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWeather* TESWeather_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWeather, static_cast<ENUM_FORM_ID>(57)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWeather* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWeather* ConcreteFormFactory<TESWeather, static_cast<ENUM_FORM_ID>(57)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xfc8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESWeather_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14048f030

// @f4 0x14048f080
// ConcreteFormFactory<TESWeather,57>::GetFormID   tesform.h:219
namespace f4m_14048f090 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWeatherFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x39);
}
}   // namespace f4m_14048f090

// @f4 0x14048f090
// ConcreteFormFactory<TESWeather,57>::GetFormName   tesform.h:215
namespace f4m_14048f0a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048f0a0

// @f4 0x14048f0b0
// BSSimpleList<TESWeather::WeatherSound *>::GetItem   bssimplelist.inl:80
namespace f4m_14048f0c0 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_14048f0c0

// @f4 0x14048f0d0
// BSSimpleList<TESWeather::WeatherSound *>::GetNext   bssimplelist.inl:86
namespace f4m_14048f0e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048f0e0

// @f4 0x14048f0e0
// ConcreteObjectFormFactory<TESWeather,57,55,7>::GetObjectCategory   tesform.h:235
namespace f4m_14048f0f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESWeatherFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14048f0f0

// @f4 0x14048f0f0
// ConcreteObjectFormFactory<TESWeather,57,55,7>::GetObjectName   tesform.h:233
namespace f4m_14048f100 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048f100

// @f4 0x14048f100
// ConcreteObjectFormFactory<TESWeather,57,55,7>::GetObjectType   tesform.h:234
namespace f4m_14048f110 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESWeatherFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x37);
}
}   // namespace f4m_14048f110

// @f4 0x14048f1a0
// BSSimpleList<TESWeather::WeatherSound *>::RemoveAll   bssimplelist.inl:19
namespace f4m_14048f1b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    typedef void (*NodeDisposer)(ListNode* node, void* context);

    void* value;
    ListNode* next;

    void BSSimpleList_RemoveAll(NodeDisposer dispose, void* context);
};

void ListNode::BSSimpleList_RemoveAll(NodeDisposer dispose, void* context)
{
    while (next)
    {
        ListNode* following = next->next;
        next->next = 0;
        if (dispose)
            dispose(next, context);
        else
        {
            ListNode* detached = next;
            if (detached)
            {
                detached->BSSimpleList_RemoveAll(0, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, detached, false);
            }
        }
        next = following;
    }
    value = 0;
}
}   // namespace f4m_14048f1b0
