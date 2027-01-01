#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include <stdarg.h>
#include <stddef.h>
#include <windows.h>
#include "BSTArray.h"
#include "Setting.h"
#include <ctype.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include <intrin.h>

// @f4 0x1404e5aa0
// ConcreteFormFactory<Script,22>::ConcreteFormFactory<Script,22>   tesform.h:206
namespace f4m_1404e5ab0 {
class TESForm;
class Script;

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
ConcreteFormFactory<Script, 22>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(22, this);
}
}   // namespace f4m_1404e5ab0

// @f4 0x1404e5ba0
// BSSimpleList<ACTION_OBJECT *>::~BSSimpleList<ACTION_OBJECT *>   bssimplelist.inl:40
namespace f4m_1404e5bb0 {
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
}   // namespace f4m_1404e5bb0

// @f4 0x1404e5e20
// ConcreteFormFactory<Script,22>::~ConcreteFormFactory<Script,22>   tesform.h:207
namespace f4m_1404e5e30 {
class TESForm;
class Script;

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
ConcreteFormFactory<Script, 22>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(22);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404e5e30

// @f4 0x1404e5f70
// BSSimpleList<ACTION_OBJECT *>::`scalar deleting destructor'
namespace f4m_1404e5f80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSSimpleList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSSimpleList_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404e5f80

// @f4 0x1404e60f0
// ConcreteFormFactory<Script,22>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404e6100 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class Script;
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

ConcreteFormFactory<Script, 22>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<Script, 22>* object, unsigned int flags)
{
    object->ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404e6100
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e6160
// ConcreteObjectFormFactory<Script,22,66,9>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404e6170 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class Script;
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

ConcreteFormFactory<Script, 22>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<Script, 22>* object, unsigned int flags)
{
    object->ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404e6170
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e6390
// BSSimpleList<ACTION_OBJECT *>::AddHead   bssimplelist.inl:93
namespace f4m_1404e63a0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1404e63a0

// @f4 0x1404e6430
// BSSimpleList<ACTION_OBJECT *>::AddTail   bssimplelist.inl:237
namespace f4m_1404e6440 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1404e6440 {
    explicit ListNode1404e6440(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1404e6440* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode1404e6440* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1404e6440::BSSimpleList_AddTail(void* const& value, ListNode1404e6440* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1404e6440* node = this;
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
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode1404e6440), 0, false);
        node->next = memory ? new (memory) ListNode1404e6440(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1404e6440

// @f4 0x1404e6780
// ConcreteFormFactory<Script,22>::Create   tesform.h:210
namespace f4m_1404e6790 {
class MemoryManager;
class Script;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern Script* Script_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<Script, static_cast<ENUM_FORM_ID>(22)> {
public:
    virtual ~ConcreteFormFactory();
    virtual Script* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
Script* ConcreteFormFactory<Script, static_cast<ENUM_FORM_ID>(22)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x80;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return Script_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404e6790

// @f4 0x1404e6800
// ConcreteFormFactory<Script,22>::GetFormID   tesform.h:219
namespace f4m_1404e6810 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: Script factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetScriptFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x16);
}
}   // namespace f4m_1404e6810

// @f4 0x1404e6810
// ConcreteFormFactory<Script,22>::GetFormName   tesform.h:215
namespace f4m_1404e6820 {
class ScriptFactory
{
public:
    virtual ~ScriptFactory();
    virtual const char* ConcreteFormFactory_GetFormName() const;

private:
    const char* formName;
};

const char* ScriptFactory::ConcreteFormFactory_GetFormName() const
{
    return formName;
}
}   // namespace f4m_1404e6820

// @f4 0x1404e6820
// BSSimpleList<ACTION_OBJECT *>::GetItem   bssimplelist.inl:80
namespace f4m_1404e6830 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_1404e6830

// @f4 0x1404e6880
// BSSimpleList<ACTION_OBJECT *>::GetNext   bssimplelist.inl:86
namespace f4m_1404e6890 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e6890

// @f4 0x1404e68c0
// ConcreteObjectFormFactory<Script,22,66,9>::GetObjectCategory   tesform.h:235
namespace f4m_1404e68d0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: Script factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetScriptFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_1404e68d0

// @f4 0x1404e68d0
// ConcreteObjectFormFactory<Script,22,66,9>::GetObjectName   tesform.h:233
namespace f4m_1404e68e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e68e0

// @f4 0x1404e68e0
// ConcreteObjectFormFactory<Script,22,66,9>::GetObjectType   tesform.h:234
namespace f4m_1404e68f0 {
class Script;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<Script, 22, 66, 9> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<Script, 22, 66, 9>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 66;
}
}   // namespace f4m_1404e68f0

// @f4 0x1404e68f0
// Script::GetReferencedObjectList   tesscript.h:261
namespace f4m_1404e6900 {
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
    uint64_t unk58;
    uint8_t unk60;
};

void* Script_GetReferencedObjectList(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_1404e6900

// @f4 0x1404e6920
// Script::GetText   tesscript.h:202
namespace f4m_1404e6930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* Script_GetText(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1404e6930

// @f4 0x1404e6930
// Script::GetVariableList   tesscript.h:254
namespace f4m_1404e6940 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void* Script_GetVariableList(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_1404e6940

// @f4 0x1404e6940
// Script::GetVariableList   tesscript.h:255
namespace f4m_1404e6950 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void* Script_GetVariableList_2(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_1404e6950

// @f4 0x1404e6960
// BSSimpleList<ACTION_OBJECT *>::IsEmpty   bssimplelist.inl:46
namespace f4m_1404e6970 {
class StandInClass {
public:
    bool BSSimpleList_IsEmpty_3();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::BSSimpleList_IsEmpty_3()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace f4m_1404e6970

// @f4 0x1404e6a30
// Script::QParentQuest   tesscript.h:247
namespace f4m_1404e6a40 {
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
    void* unk58;
};

void* Script_QParentQuest(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1404e6a40

// @f4 0x1404e6b80
// BSSimpleList<ACTION_OBJECT *>::RemoveAll   bssimplelist.inl:19
namespace f4m_1404e6b90 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_scalar_deleting_destructor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_RemoveAll_4(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_scalar_deleting_destructor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_1404e6b90

// @f4 0x1404e6e40
// BSSimpleList<ACTION_OBJECT *>::RemoveHead   bssimplelist.inl:190
namespace f4m_1404e6e50 {
// BSSimpleList_RemoveHead: removes the first item of a simple list whose head node is kept in place: the second node's item and
// link move into the head, and that node is handed to the given deleter (with its context) or, without one, destroyed
// (BSSimpleList_dtor) and its memory returned to the heap. An empty list just clears the head's item. The list and its
// nodes are private stand-ins in own words; MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_dtor(ListNode* node);   // the node's destructor

struct SimpleList
{
    void BSSimpleList_RemoveHead(NodeDeleter deleter, void* context);

    ListNode head;
};

void SimpleList::BSSimpleList_RemoveHead(NodeDeleter deleter, void* context)
{
    ListNode* second = head.next;
    if (second)
    {
        head.next = second->next;
        head.item = second->item;
        second->next = 0;
        if (deleter)
        {
            deleter(second, context);
        }
        else
        {
            BSSimpleList_dtor(second);
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        head.item = 0;
    }
}
}   // namespace f4m_1404e6e50
