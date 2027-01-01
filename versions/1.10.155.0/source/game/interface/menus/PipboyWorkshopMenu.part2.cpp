#include "f4_common.h"


// @f4 0x140ba0560
// <lambda_8ab4c5760bd1ef4f3f62ab9b631c4a3f>::operator()   pipboyworkshopmenu.cpp:29
namespace f4m_140ba0570 {
// Copies one Pipboy entry (a few named values plus an array of sub-entries)
// into a new Scaleform object and appends it to a Scaleform array.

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

extern FixedText PipboyWorkshopData_OwnedKeySC;
extern FixedText PipboyWorkshopData_TextKeySC;
extern FixedText PipboyWorkshopData_MapMarkerIDKeySC;
extern FixedText PipboyWorkshopData_RatingKeySC;
extern FixedText PipboyWorkshopData_RaiderKeySC;
extern FixedText PipboyWorkshopData_ValueKeySC;
extern FixedText PipboyWorkshopData_WorkshopDataListKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformTextKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformRatingKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformRaiderKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformValueKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC;

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const FixedText* text);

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
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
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

struct EntryContext
{
    void**    movie;             // 00
    GFxValue* list;              // 08
};

inline MemberEntry* FindEntry(PipboyObject* object, const char* key, uint32_t hash)
{
    MemberEntry* entry = &object->entries[hash & (object->capacity - 1)];
    if (entry && entry->next) {
        while (entry->key != key) {
            entry = entry->next;
            if (!entry || entry == object->sentinel) {
                entry = 0;
                break;
            }
        }
    } else {
        entry = 0;
    }
    return entry;
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

int lambda_8ab4c576_op_call(EntryContext* ctx, PipboyObject* object)
{
    if (FindMember<bool>(object, PipboyWorkshopData_OwnedKeySC)->value) {
        GFxValue entry;
        GFx_Movie_CreateObject(*ctx->movie, &entry, 0, 0, 0);

        entry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformTextKeySC), TextRef_FUN_141b427c0(FindMember<TextCopy_FUN_141b42770>(object, PipboyWorkshopData_TextKeySC)->GetValue()).c_str());
        entry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC), FindMember<uint32_t>(object, PipboyWorkshopData_MapMarkerIDKeySC)->value);
        entry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRatingKeySC), FindMember<int32_t>(object, PipboyWorkshopData_RatingKeySC)->value);
        entry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRaiderKeySC), FindMember<bool>(object, PipboyWorkshopData_RaiderKeySC)->value);

        ObjectWithValue28* items = PipboyObject_GetMember(object, &PipboyWorkshopData_WorkshopDataListKeySC);
        GFxValue list;
        GFx_Movie_CreateArray(*ctx->movie, &list);
        for (uint32_t i = 0; i < ReadValue28(items); ++i) {
            GFxValue item;
            GFx_Movie_CreateObject(*ctx->movie, &item, 0, 0, 0);
            PipboyObject* sub = items->items[i];
            item.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformValueKeySC), FindMember<uint32_t>(sub, PipboyWorkshopData_ValueKeySC)->value);
            item.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformTextKeySC), TextRef_FUN_141b427c0(FindMember<TextCopy_FUN_141b42770>(sub, PipboyWorkshopData_TextKeySC)->GetValue()).c_str());
            item.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRatingKeySC), FindMember<int32_t>(sub, PipboyWorkshopData_RatingKeySC)->value);
            entry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRaiderKeySC), FindMember<bool>(object, PipboyWorkshopData_RaiderKeySC)->value);
            list.PushBack(item);
        }
        entry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC), list);
        ctx->list->PushBack(entry);
    }
    return 1;
}
}   // namespace f4m_140ba0570
