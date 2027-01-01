#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1416e6870
// BShkNonTransformController::ConstructionInfo::ParseName   bshknontransformcontroller.cpp:100
namespace f4m_1416e6880 {
class NiAVObject;
class BShkNonTransformController {
public:
    class ConstructionInfo {
    public:
        const hkStringPtr& rName;
        NiAVObject* pRoot;
        unsigned int uiSource;
        char cTypeA[32];
        char cParamA[32];
        char cTargetA[64];
        void ParseName();
    protected:
        static bool SetString(char* dest, const char* src, unsigned int len, unsigned int size);
    };
};

// src: PC_PDB_2019 0x1416e6880
void BShkNonTransformController::ConstructionInfo::ParseName()
{
    const hkStringPtr& input = rName;
    char* targetText = cTargetA;
    char* parameterText = cParamA;
    char* typeText = cTypeA;
    cTargetA[0] = 0;
    cParamA[0] = 0;
    cTypeA[0] = 0;
    const char* text = input;
    const char* first = 0;
    const char* second = 0;
    const char* cursor = text;
    for (;;) {
        char ch = *cursor;
        if (!ch) return;
        if (ch == ':') { first = cursor; break; }
        ++cursor;
    }
    const char* targetStart = first + 1;
    cursor = first + 1;
    for (; *cursor; ++cursor) {
        if (*cursor == ':') { second = cursor; break; }
    }
    if (first && SetString(typeText, text, (unsigned int)(first - text), 32))
    {
        if (second)
        {
            SetString(targetText, targetStart, (unsigned int)(second - targetStart), 64);
            SetString(parameterText, second + 1, 31, 32);
        }
        else
        {
            SetString(targetText, targetStart, 63, 64);
        }
    }
}
}   // namespace f4m_1416e6880

// @f4 0x1416e6980
// BShkNonTransformController::ConstructionInfo::SetString   bshknontransformcontroller.cpp:177
namespace f4m_1416e6990 {
bool BSStringUtilities_FindStrippedEnds(const char* text, size_t* start, size_t* end);

// Copies a string into a local buffer, trims it and copies the trimmed text out when it fits.
bool BShkNonTransformController_ConstructionInfo_SetString(char* dest, const char* source, uint32_t sourceLength, uint32_t destSize)
{
    dest[0] = 0;

    bool result = sourceLength < 0x7f;
    if (result)
    {
        char buffer[0x80];
        size_t copyLength = sourceLength;
        strncpy_s(buffer, copyLength + 1, source, copyLength);
        buffer[copyLength] = 0;

        size_t start;
        size_t end;
        result = BSStringUtilities_FindStrippedEnds(buffer, &start, &end);
        if (result)
        {
            size_t length = end - start + 1;
            result = length < destSize - 1;
            if (result)
            {
                strncpy_s(dest, length + 1, buffer + start, length);
                dest[length] = 0;
            }
        }
    }
    return result;
}
}   // namespace f4m_1416e6990

// @f4 0x1416e6a50
// BShkNonTransformController::Create   bshknontransformcontroller.cpp:55
namespace f4m_1416e6a60 {
struct ConstructionInfo
{
    void* m0;
    void* m8;
    int m10;
    char name[128];
};

struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual Object2* vf1();
};

struct Object2
{
    virtual void* vf0(uint32_t);
    virtual bool vf1(ConstructionInfo*);
};

void* BSTSingletonImplicit_QInstance() throw();
void BShkNonTransformController_ConstructionInfo_ParseName(ConstructionInfo*) throw();
Object* BSTFactoryManager_GetFactory(void*, void*) throw();
void* BSFixedString_ctor(BSFixedString*, const char*) throw();
void BSFixedString_dtor(BSFixedString*) throw();

Object2* BShkNonTransformController_Create(void* apArg1, int apArg2, void* apArg3)
{
    ConstructionInfo tmp;
    tmp.m0 = apArg1;
    BShkNonTransformController_ConstructionInfo_ParseName(&tmp);
    tmp.m10 = apArg2;
    tmp.m8 = apArg3;
    BSFixedString tmp3;
    void* result2 = BSFixedString_ctor(&tmp3, tmp.name);
    Object2* value6 = 0;
    void* result3 = BSTSingletonImplicit_QInstance();
    Object* result4 = BSTFactoryManager_GetFactory(result3, result2);
    if (result4 != 0)
    {
        value6 = result4->vf1();
    }
    BSFixedString_dtor(&tmp3);
    if (value6 != 0)
    {
        if (!value6->vf1(&tmp))
        {
            value6->vf0(1);
            value6 = 0;
        }
    }
    return value6;
}
}   // namespace f4m_1416e6a60

// @f4 0x1416e6b20
// BShkNonTransformController::Create   bshknontransformcontroller.cpp:68
namespace f4m_1416e6b30 {
struct Context_1416e6b30
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    char name[4];
};

struct BSFixedString_1416e6b30
{
    const char* data;
};

struct Handler_1416e6b30
{
    virtual void release(int flags) = 0;
    virtual bool accepts(Context_1416e6b30* context) = 0;
};

struct Resolver_1416e6b30
{
    virtual void unk00() = 0;
    virtual Handler_1416e6b30* resolve() = 0;
};

BSFixedString_1416e6b30* BSFixedString_ctor(BSFixedString_1416e6b30* string, const char* text);
void BSFixedString_dtor(BSFixedString_1416e6b30* string);
void* BSTSingletonImplicit_QInstance();
Resolver_1416e6b30* BSTFactoryManager_GetFactory(void* manager, BSFixedString_1416e6b30* name);

Handler_1416e6b30* BShkNonTransformController_Create_2(Context_1416e6b30* context)
{
    BSFixedString_1416e6b30 name;
    BSFixedString_1416e6b30* namePtr = BSFixedString_ctor(&name, context->name);
    Handler_1416e6b30* handler = 0;
    Resolver_1416e6b30* resolver = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), namePtr);
    if (resolver != 0)
        handler = resolver->resolve();
    BSFixedString_dtor(&name);
    if (handler != 0)
    {
        if (!handler->accepts(context))
        {
            void** vtable = *(void***)handler;
            ((void(*)(Handler_1416e6b30*, int))vtable[0])(handler, 1);
            handler = 0;
        }
    }
    return handler;
}
}   // namespace f4m_1416e6b30

// @f4 0x1416e6bc0
// BShkNonTransformController::FindTarget   bshknontransformcontroller.cpp:35
namespace f4m_1416e6bd0 {
class BSFixedString;
class BSUtilities;
class BShkNonTransformController;
class NiAVObject;
class BSUtilities {
public:
    static NiAVObject * GetObjectByName(NiAVObject *, BSFixedString const &, bool, bool);
};
class BShkNonTransformController {
public:
    virtual bool FindTarget(char const * apName, NiAVObject * apRoot);
};

uint64_t BSFixedString_ctor(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

inline uint32_t decref_16(uint8_t * v1, uint8_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v3);
    if (count == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v1 + 8))(v1);
    }
    return count;
}

// src: PC_PDB_2019 0x1416e6bd0
bool BShkNonTransformController::FindTarget(char const * apName, NiAVObject * apRoot)
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)apName;
    uint8_t * a2 = (uint8_t *)apRoot;
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint64_t home_10;

    if ((a1 != (char *)0x0) && (*a1 != '\0')) {
        v2 = (uint8_t *)BSFixedString_ctor((uint8_t *)(&home_10),a1);
        v3 = ((uint8_t *)(BSUtilities::GetObjectByName((NiAVObject *)(a2), *(BSFixedString const *)(v2), true, true)));
        v1 = *(uint8_t **)(self + 0x10);
        if (v1 != v3) {
            if (v3 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 8));
            }
            *(uint8_t **)(self + 0x10) = v3;
            if (v1 != (uint8_t *)0x0) {
                v3 = v1 + 8;
                decref_16(v1, v3);
            }
        }
        BSFixedString_dtor((uint8_t *)(&home_10));
    }
    return *(int64_t *)(self + 0x10) != 0;
}
}   // namespace f4m_1416e6bd0

// @f4 0x1416e6c40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BShkNonTransformController> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashM   bstscattertable.h:342
namespace f4m_1416e6c50 {
struct Resource;
struct ResourceKey;

struct ResourceEntry
{
    const ResourceKey* key;
    Resource* resource;
    ResourceEntry* next;
};

struct ResourceTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ResourceEntry* chainEnd;

    bool BSTScatterTableKernel_GetAt(ResourceEntry* entries, uint32_t hash, const ResourceKey* const& key, Resource*& result);
};

bool ResourceTable::BSTScatterTableKernel_GetAt(ResourceEntry* entries, uint32_t hash, const ResourceKey* const& key, Resource*& result)
{
    ResourceEntry* found = 0;
    if (entries)
    {
        size_t bucket = size_t(capacity - 1) & size_t(hash);
        ResourceEntry* entry = entries + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }

    bool present = found != 0;
    if (present)
        result = found->resource;
    return present;
}
}   // namespace f4m_1416e6c50

// @f4 0x1416e6cd0
// BSTCreateFactoryManager<BSFixedString,BShkNonTransformController,32>::Create   bstcreatefactory.h:79
namespace f4m_1416e6ce0 {
class BSFixedString;
class FactoryManager_1416e6ce0;

class FactoryCreator_1416e6ce0
{
public:
    virtual ~FactoryCreator_1416e6ce0();
    virtual void* Create();
};

FactoryManager_1416e6ce0* BSTSingletonImplicit_QInstance();
FactoryCreator_1416e6ce0* BSTFactoryManager_GetFactory(FactoryManager_1416e6ce0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1416e6ce0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1416e6ce0* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1416e6ce0

// @f4 0x1416e6d20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BShkNonTransformController> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashM   bstscattertable.h:301
namespace f4m_1416e6d30 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1416e6d30

// @f4 0x1416e6d80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BShkNonTransformController> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMap   bstscattertable.h:1133
namespace f4m_1416e6d90 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416e6d90 { uint64_t key; void* value; Entry_1416e6d90* next; };

struct Table_1416e6d90 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416e6d90* sentinel;
    uint8_t pad18[0x300];
    Entry_1416e6d90* entries;

    __forceinline Entry_1416e6d90* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1416e6d90* result = 0;
        if (entries) {
            Entry_1416e6d90* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_1416e6d90(Table_1416e6d90* table, const uint64_t& key, void*& value)
{
    Entry_1416e6d90* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1416e6d90

// @f4 0x1416e6e20
// BSTFactoryManager<BSFixedString,IBSTCreator<BShkNonTransformController>,32,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_1416e6e30 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416e6e30 { uint64_t key; void* value; Entry_1416e6e30* next; };

struct Table_1416e6e30 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416e6e30* sentinel;
    uint8_t pad18[0x300];
    Entry_1416e6e30* entries;

    __forceinline Entry_1416e6e30* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1416e6e30* result = 0;
        if (entries) {
            Entry_1416e6e30* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1416e6e30 {
    uint8_t pad0[0x8];
    Table_1416e6e30 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1416e6e30(Owner_1416e6e30* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1416e6e30* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1416e6e30
