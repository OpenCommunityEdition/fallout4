#include "f4_common.h"
#include "Setting.h"
#include <cstring>
#include "MemoryManager.h"

// @f4 0x140b9dbb0
// PipboySpecialMenu::UpdateData   pipboyspecialmenu.cpp:35
namespace f4m_140b9dbc0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType { kUndefined = 0, kArray = 9, kDisplayObject = 10 };

    Value() : objectInterface(nullptr), type(kUndefined) {}
    ~Value() {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data);
            objectInterface = nullptr;
        }
        type = kUndefined;
    }

    ValueType GetType() const { return static_cast<ValueType>(type & 0x8f); }

    bool GetMember(const char* name, Value* result) const {
        return objectInterface->GetMember(data, name, result, GetType() == kDisplayObject);
    }

private:
    bool IsManaged() const {
        struct TypeBits {
            unsigned tagAndFlags : 6;
            unsigned managed : 1;
            unsigned remainingFlags : 25;
        };
        TypeBits bits;
        std::memcpy(&bits, &type, sizeof(bits));
        return bits.managed != 0;
    }

    class ObjectInterface {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        void ObjectRelease(Value*, void*);
    };

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uintptr_t auxiliaryData;
};
}
}

using Scaleform::GFx::Value;

class PipboyObject;
class PipboyArray {
public:
    unsigned GetSize() const;
    const PipboyObject* operator[](unsigned index) const { return entries[index]; }

private:
    void* valueStorage[3];
    PipboyObject** entries;
};

class PipboySpecialData {
public:
    void* groupStorage[0xa0 / sizeof(void*)];
    PipboyArray* entries;
};

class PipboyDataManager {
public:
    void* precedingGroups[0x1d8 / sizeof(void*)];
    PipboySpecialData special;
};

class PipboySubMenu {
public:
    virtual ~PipboySubMenu();
    virtual void UpdateData();

protected:
    Value* menuObject;
    Value* movieRoot;
};

class PipboySpecialMenu : public PipboySubMenu {
public:
    void UpdateData() override;
};

struct UpdateSpecialEntry {
    Value& list;
    unsigned& index;
    Value& item;
    void lambda_6d65ffce_op_call(const PipboyObject* entry) const;  // Copy one SPECIAL entry to the movie.
};

extern PipboyDataManager* DAT_1458d0af0;

class ScopedSpecialHeap {
public:
    ScopedSpecialHeap() : previousHeap(etMemContextS) { etMemContextS = kPipboyHeap; }
    ~ScopedSpecialHeap() { etMemContextS = previousHeap; }

private:
    enum { kPipboyHeap = 0x42 };
    unsigned previousHeap;
};

// src: PC_PDB_2019 0x140b9dbc0
void PipboySpecialMenu::UpdateData()
{
    PipboyDataManager* const manager = DAT_1458d0af0;
    ScopedSpecialHeap heap;
    Value list;
    Value entry;
    menuObject->GetMember("SPECIALList", &list);
    if (list.GetType() == Value::kArray) {
        unsigned movieIndex = 0;
        UpdateSpecialEntry update = {list, movieIndex, entry};
        for (unsigned index = 0; index < manager->special.entries->GetSize(); ++index) {
            update.lambda_6d65ffce_op_call((*manager->special.entries)[index]);
        }
    }
}
}   // namespace f4m_140b9dbc0

// @f4 0x140b9dd40
// <lambda_6d65ffcea9bc19737baf5ca45b88adb5>::operator()   pipboyspecialmenu.cpp:49
namespace f4m_140b9dd50 {
// Fills the next element of a Scaleform array from one Pipboy entry
// (text, value, modifier, description) and advances the element index.

struct GFxValue;
void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

struct MemberValue
{
    void*    vtable;
    uint64_t unk08[2];
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};


void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const FixedText* text);
extern FixedText PipboySpecialData_SpecialNameKeySC;
extern FixedText PipboySpecialData_SpecialValueKeySC;
extern FixedText PipboySpecialData_SpecialModifierKeySC;
extern FixedText PipboySpecialData_SpecialDescriptionKeySC;
extern const char DAT_142c4bb83[];
extern char DAT_1438cc980[];
extern int DAT_1438cce00;

struct TextBuffer;
void MemoryManager_UpdateInitState(void* heap, int* state);
bool BSStringT_Set(TextBuffer* buffer, const char* text, uint32_t length);
bool Value_ObjectInterface_GetElement(void* objInterface, void* data, uint32_t index, GFxValue* out);

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(memory, false);
}

struct TextBuffer
{
    char*    data;               // 00
    uint16_t length;             // 08
    uint16_t capacity;           // 0A

    const char* c_str() const { return data ? data : DAT_142c4bb83; }
};

struct OwnedText
{
    char* data;

    OwnedText(const TextBuffer& source)
    {
        const char* text = source.c_str();
        TextBuffer buffer;
        buffer.data = 0;
        buffer.length = 0;
        buffer.capacity = 0;
        BSStringT_Set(&buffer, text, 0);
        data = buffer.data;
    }

    ~OwnedText()
    {
        if (data)
            HeapFree(data);
    }

    const char* c_str() const { return data ? data : DAT_142c4bb83; }
};


struct TextBase_FUN_141b427e0 : FixedText
{
    ~TextBase_FUN_141b427e0();
};

struct TextCopy_FUN_141b42770 : TextBase_FUN_141b427e0
{
    TextCopy_FUN_141b42770(const TextCopy_FUN_141b42770& source);
};

struct TextRef_FUN_141b427c0 : TextBase_FUN_141b427e0
{
    TextRef_FUN_141b427c0(const FixedText& source);
    const char* c_str() const { return BSFixedStringCS_QString(this); }
};
void GFx_Movie_CreateObject(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void GFx_Movie_CreateArray(void* movie, GFxValue* out);
bool Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* objInterface, GFxValue* val, void* data);
bool Value_ObjectInterface_PushBack(void* objInterface, void* data, const GFxValue* val);
ObjectWithValue28* PipboyObject_GetMember(PipboyObject* object, FixedText* name);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    GFxValue(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
};

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct ElementContext
{
    GFxValue* list;              // 00
    uint32_t* index;             // 08
    GFxValue* element;           // 10
};

int lambda_6d65ffce_op_call(ElementContext* ctx, PipboyObject* object)
{
    Value_ObjectInterface_GetElement(ctx->list->pObjectInterface, ctx->list->value.pData, *ctx->index, ctx->element);
    ctx->element->SetMember("text", TextRef_FUN_141b427c0(FindMember<TextCopy_FUN_141b42770>(object, PipboySpecialData_SpecialNameKeySC)->GetValue()).c_str());
    ctx->element->SetMember("value", FindMember<int32_t>(object, PipboySpecialData_SpecialValueKeySC)->value);
    ctx->element->SetMember("modifier", FindMember<int32_t>(object, PipboySpecialData_SpecialModifierKeySC)->value);
    ctx->element->SetMember("description", OwnedText(FindMember<TextBuffer>(object, PipboySpecialData_SpecialDescriptionKeySC)->value).c_str());
    ++*ctx->index;
    return 1;
}
}   // namespace f4m_140b9dd50
