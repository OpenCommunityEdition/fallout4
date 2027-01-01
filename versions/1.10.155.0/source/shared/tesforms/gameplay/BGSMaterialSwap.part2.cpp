#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1402d6ac0
// BGSMaterialSwap::GetColorRemappingIndex   bgsmaterialswap.cpp:318
namespace f4m_1402d6ad0 {
extern const float DAT_142c48d68;

void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // BSCRC32::GenerateCRC

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    void* pData;
};

struct Entry
{
    BSFixedString texture;      // 0x00
    float fRemappingIndex;      // 0x08
};

struct MapEntry
{
    BSFixedString key;          // 0x00
    Entry value;                // 0x08
    MapEntry* next;             // 0x18: null when the slot is empty
};

class BGSMaterialSwap
{
public:
    char pad00[0x2c];
    uint32_t capacity;          // 0x2c
    char pad30[8];
    MapEntry* sentinel;         // 0x38
    char pad40[8];
    MapEntry* entries;          // 0x48

    float GetColorRemappingIndex(const BSFixedString& arcBaseMaterial) const;

    MapEntry* Find(const BSFixedString& key, uint32_t hash) const
    {
        MapEntry* result = 0;
        if (entries)
        {
            MapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

};

// src: PC_PDB_2019 0x1402d6ad0
float BGSMaterialSwap::GetColorRemappingIndex(const BSFixedString& arcBaseMaterial) const
{
    Entry kentry;
    kentry.fRemappingIndex = DAT_142c48d68;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, (uint64_t)arcBaseMaterial.pData, 0);
    MapEntry* found = Find(arcBaseMaterial, hash);
    if (found)
        kentry = found->value;
    return kentry.fRemappingIndex;
}
}   // namespace f4m_1402d6ad0

// @f4 0x1402d6ce0
// BGSMaterialSwap::ModMaterialSwaps   bgsmaterialswap.cpp:264
namespace f4m_1402d6cf0 {
// The script context id of the running thread.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's script context id for the life of a scope.
class Unknown1402d6cf0ContextScope {
public:
    explicit Unknown1402d6cf0ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown1402d6cf0ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// A form; only the type byte is used here.  src: modding community (TESForm::formType at 0x1A)
struct Unknown1402d6cf0Form {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

// The event this handler receives.
struct Unknown1402d6cf0Event {
    Unknown1402d6cf0Form* form;
    uint32_t flags;
};

// A position in an Unknown1402d6cf0List.
struct Unknown1402d6cf0Iterator {
    Unknown1402d6cf0Iterator(Unknown1402d6cf0Form** pos) : pos(pos) {}

    Unknown1402d6cf0Form** pos;
};

// A BSTArray of forms.
struct Unknown1402d6cf0List {
    Unknown1402d6cf0Form** Data() { return static_cast<Unknown1402d6cf0Form**>(allocator.data); }
    Unknown1402d6cf0Iterator begin()
    {
        Unknown1402d6cf0Form** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown1402d6cf0Iterator(first);
    }
    Unknown1402d6cf0Iterator end()
    {
        Unknown1402d6cf0Form** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown1402d6cf0Iterator(last);
    }
    uint32_t IndexOf(Unknown1402d6cf0Iterator it) { return (uint32_t)(it.pos - Data()); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(Unknown1402d6cf0Form*));
            --base.size;
        }
    }

    Unknown1402d6cf0Iterator Erase(const Unknown1402d6cf0Iterator& pos)
    {
        uint32_t index = IndexOf(pos);
        RemoveAt(index);
        if (base.size == 0) {
            return Unknown1402d6cf0Iterator(0);
        }
        Unknown1402d6cf0Iterator result(Data() + index);
        return Unknown1402d6cf0Iterator(result);
    }


    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Keeps a list of forms of one type in step with add/remove events; the class is not identified yet.
class Unknown1402d6cf0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual Unknown1402d6cf0List* Unk50();
    virtual void Unk58();
    virtual void Unk60();

    void BGSMaterialSwap_ModMaterialSwaps(const Unknown1402d6cf0Event& event);
};

// Mode 0 replaces the list with the form, mode 1 removes the form, mode 2 adds it; an emptied list is reported.
void Unknown1402d6cf0::BGSMaterialSwap_ModMaterialSwaps(const Unknown1402d6cf0Event& event)
{
    Unknown1402d6cf0Form* form = event.form;
    if (form && form->formType == 0x91) {
        Unknown1402d6cf0ContextScope scope(0x57);
        Unknown1402d6cf0List* list = Unk50();
        if (!list && (event.flags & 0x1800) != 0x800) {
            Unk60();
            list = Unk50();
        }
        if (list) {
        switch (int(event.flags >> 11 & 3)) {
        case 1:
            for (Unknown1402d6cf0Iterator it = list->begin(); it.pos != list->end().pos;) {
                if (*it.pos == form) {
                    it = list->Erase(it);
                } else {
                    ++it.pos;
                }
            }
            break;
        case 0:
            list->Clear();
            // fall through
        case 2: {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
            uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(Unknown1402d6cf0Form*));
            if (index != 0xFFFFFFFF) {
                Unknown1402d6cf0Form** slot = &list->Data()[index];
                if (slot) {
                    *slot = form;
                }
            }
            break;
        }
        default:
            break;
        }
        if (list->base.size == 0) {
            Unk58();
        }
        }
    }
}
}   // namespace f4m_1402d6cf0

// @f4 0x1402d7c70
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSMaterialSwap::Entry>::BSTScatterTableDefaultKVStorage<BSFixedString,BGSMaterialSwap::Entry>   bstscattertable.h:1611
namespace f4m_1402d7c80 {
struct BSStringPool_Entry;

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSStringPool_Entry* pData;
};

namespace BGSMaterialSwap
{
struct Entry
{
    BSFixedString cSwapMaterial;
    float fColorRemappingIndex;
};
}

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage
{
    TKey Key;
    TValue Value;

    BSTScatterTableDefaultKVStorage(const TKey& aKey, const TValue& aValue);
};

// src: PC_PDB_2019 0x1402d7c80
BSTScatterTableDefaultKVStorage<BSFixedString, BGSMaterialSwap::Entry>::BSTScatterTableDefaultKVStorage(const BSFixedString& aKey, const BGSMaterialSwap::Entry& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace f4m_1402d7c80

// @f4 0x1402d7d70
// ConcreteObjectFormFactory<BGSMaterialSwap,145,111,4>::ConcreteObjectFormFactory<BGSMaterialSwap,145,111,4>   tesform.h:231
namespace f4m_1402d7d80 {
// The constructor of ConcreteObjectFormFactory<BGSMaterialSwap, 145, 111, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 145 (0x91); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMaterialSwap;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402d7d80 {
public:
    IFormFactory_1402d7d80(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402d7d80();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1402d7d80* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402d7d80 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402d7d80(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSMaterialSwap, 145, 111, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402d7d80

// @f4 0x1402d7f80
// ConcreteObjectFormFactory<BGSMaterialSwap,145,111,4>::~ConcreteObjectFormFactory<BGSMaterialSwap,145,111,4>
namespace f4m_1402d7f90 {
// The destructor of ConcreteFormFactory<BGSMaterialSwap, 145>: clears the factory slot of form type 145 (0x91), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402d7f90 {
public:
    virtual ~FormFactoryBase_1402d7f90() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSMaterialSwap;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402d7f90 {
public:
    void ConcreteObjectFormFactory_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMaterialSwap, 145>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1402d7f90

// @f4 0x142b625f0
// `anonymous namespace'::`dynamic atexit destructor for 'sMaterialSwapFactory''
namespace f4m_142b62600 {
// Destroys the global ConcreteFormFactory<BGSMaterialSwap, 145>: clears the factory slot of form type 145 (0x91), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62600 {
public:
    virtual ~FormFactoryBase_142b62600() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSMaterialSwap;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62600 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSMaterialSwap (form type 145).
extern ConcreteFormFactory<BGSMaterialSwap, 145> sMaterialSwapFactory_f;

// Destroys the global factory at shutdown.
void destroy_sMaterialSwapFactory()
{
    sMaterialSwapFactory_f.ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62600
