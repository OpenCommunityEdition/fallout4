#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include <windows.h>
#include <stdio.h>

// @f4 0x141b2f9a0
// BSInputDevice::GetButtonNameFromID   bsinputdevice.cpp:118
namespace f4m_141b2f9b0 {
struct HashEntry_141b2f9b0
{
    uint32_t key;                     // 0x00
    void* value;                      // 0x08
    HashEntry_141b2f9b0* next;        // 0x10: null when the slot is empty
};

struct HashTable_141b2f9b0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    HashEntry_141b2f9b0* sentinel;    // 0x10: end of a chain
    uint64_t pad18;
    HashEntry_141b2f9b0* entries;     // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
void BSFixedStringCS_op_assign(void* out, void* value);

inline HashEntry_141b2f9b0* Find_141b2f9b0(HashTable_141b2f9b0* table, HashEntry_141b2f9b0* entries, uint32_t hash, uint32_t key)
{
    HashEntry_141b2f9b0* result = 0;
    if (entries)
    {
        HashEntry_141b2f9b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Owner_141b2f9b0
{
    char pad00[0x18];
    HashTable_141b2f9b0 table;        // 0x18

    bool BSInputDevice_GetButtonNameFromID(uint32_t id, void* out);
};

bool Owner_141b2f9b0::BSInputDevice_GetButtonNameFromID(uint32_t id, void* out)
{
    uint32_t key = id;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry_141b2f9b0* entry = Find_141b2f9b0(&table, table.entries, hash, key);
    bool found = entry != 0;
    if (found)
        BSFixedStringCS_op_assign(out, entry->value);
    return found;
}
}   // namespace f4m_141b2f9b0

// @f4 0x141b2fa40
// BSInputDevice::GetButtonIDFromName   bsinputdevice.cpp:132
namespace f4m_141b2fa50 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned __int64 auiData, unsigned int auiSeed);
} // namespace BSCRC32

namespace BSStringPool {
struct Entry;
}

class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
};

struct ButtonNameIDEntry {
    BSFixedStringCS key;
    unsigned int value;
    ButtonNameIDEntry* pNext;
};

class ButtonNameIDHashMap {
public:
    __forceinline ButtonNameIDEntry* Find(const BSFixedStringCS& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        if (!pTable) {
            return nullptr;
        }
        ButtonNameIDEntry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext) {
            return nullptr;
        }
        ButtonNameIDEntry* pFound = nullptr;
        do {
            if (pEntry->key.pData == aKey.pData) {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pFound;
    }

    __forceinline bool GetAt(const BSFixedStringCS& aKey, unsigned int& arValue) const {
        const ButtonNameIDEntry* pEntry = Find(aKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    void* pUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ButtonNameIDEntry* pSentinel;
    void* pUnknown20;
    ButtonNameIDEntry* pTable;
};

class BSInputDevice {
public:
    virtual ~BSInputDevice();

    unsigned int GetButtonIDFromName(const BSFixedStringCS& arButtonName) const;

    int eDeviceType;
    int _DeviceID;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    ButtonNameIDHashMap ButtonNameIDMap;
};

// src: PC_PDB_2019 0x141b2fa50
unsigned int BSInputDevice::GetButtonIDFromName(const BSFixedStringCS& arButtonName) const {
    unsigned int uiID = 0xFFFFFFFF;
    ButtonNameIDMap.GetAt(arButtonName, uiID);
    return uiID;
}
}   // namespace f4m_141b2fa50

// @f4 0x141b2fad0
// BSInputDevice::GetKeyCodeFromID   bsinputdevice.cpp:143
namespace f4m_141b2fae0 {
struct Object;
struct Arg2;
struct Value2;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value2* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, unsigned int arKey, Value2*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x10];
	HashTable0 k10;
};
#pragma pack(pop)

struct Arg2
{
	unsigned int u0;
};

struct Value2
{
	char pad00[0xc];
	unsigned int uc;
};



unsigned char BSInputDevice_GetKeyCodeFromID(Object* apThis, unsigned int auiArg1, Arg2* apArg2)
{
	Value2* hv0;
	bool r0 = Get(apThis->k10, (unsigned int)auiArg1, hv0);
	if (r0)
	{
	apArg2->u0 = hv0->uc;
	}
	return r0;
}
}   // namespace f4m_141b2fae0

// @f4 0x141b2fb70
// BSInputDevice::LoadButtonInfoFromStream   bsinputdevice.cpp:23
namespace f4m_141b2fb80 {
extern "C" {
void memset(void* dst, int val, unsigned int count);
void BSInputDevice_ClearButtonMap(void* device);
void* NiBinaryStream_GetLine(void* stream, char* buffer, unsigned int size);
void BSInputDevice_ParseFileLine(void* device, char* line, int lineNumber);
}

// BSInputDevice::LoadButtonInfoFromStream  // src: PDB 1.10.155
char BSInputDevice_LoadButtonInfoFromStream(void* device, void* arStream)
{
	void** vtable = *(void***)arStream;
	if (((bool(__fastcall*)(void*))vtable[1])(arStream))
	{
		char buffer[1024];
		buffer[0] = 0;
		memset(&buffer[1], 0, 0x3ff);

		int lineNumber = 1;
		BSInputDevice_ClearButtonMap(device);

		if (NiBinaryStream_GetLine(arStream, buffer, 0x400) != nullptr)
		{
			long long mask = 0x100002600i64;
			do
			{
				unsigned char first = (unsigned char)buffer[0];
				if (first != 0)
				{
					if (first == '/')
					{
						if (buffer[1] == '/')
							goto nextLine;
					}
					else if (first <= 0x20 && (mask & (1i64 << first)) != 0)
					{
						goto nextLine;
					}
					BSInputDevice_ParseFileLine(device, buffer, lineNumber);
				}
			nextLine:
				++lineNumber;
			} while (NiBinaryStream_GetLine(arStream, buffer, 0x400) != nullptr);
		}
		return 1;
	}
	return 0;
}
}   // namespace f4m_141b2fb80

// @f4 0x141b2fc80
// BSInputDevice::LoadButtonInfoFromFile   bsinputdevice.cpp:55
namespace f4m_141b2fc90 {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

void BSResourceNiBinaryStream_ctor(void*, unsigned __int64, unsigned int, unsigned int, unsigned char);
unsigned char BSInputDevice_LoadButtonInfoFromStream_f(unsigned __int64, void*);
void BSResourceNiBinaryStream_dtor(void*);

unsigned char BSInputDevice_LoadButtonInfoFromFile(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	if (auiArg1)
	{
	BSResourceNiBinaryStream_ctor(&kLocalm38, auiArg1, 0, 0, 0);
	unsigned char r1 = BSInputDevice_LoadButtonInfoFromStream_f(auiArg0, &kLocalm38);
	unsigned int v0 = (unsigned char)r1;
	BSResourceNiBinaryStream_dtor(&kLocalm38);
	return (unsigned char)(unsigned char)v0;
	}
	return 0;
}
}   // namespace f4m_141b2fc90

// @f4 0x141b2ffa0
// BSInputDevice::ClearButtonMap   bsinputdevice.cpp:155
namespace f4m_141b2ffb0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    const char* data;
};

struct InputButton_141b2ffb0
{
    BSFixedStringCS name;
    char rest[0x38];
};

struct NoOpFunctor_141b2ffb0 { char pad[8]; };
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* value) throw();

struct ButtonEntry_141b2ffb0
{
    uint32_t key;
    InputButton_141b2ffb0* value;       // 0x08
    void* next;                         // 0x10
};

struct NameEntry_141b2ffb0
{
    BSFixedStringCS key;                // 0x00
    uint32_t value;                     // 0x08
    void* next;                         // 0x10
};

template <class Entry>
struct ScatterTable_141b2ffb0
{
    char pad00[0xc];
    uint32_t capacity;      // 0x0c
    uint32_t free;          // 0x10
    uint32_t freeIndex;     // 0x14
    Entry* sentinel;        // 0x18
    char allocator[8];      // 0x20
    Entry* entries;         // 0x28
};

class BSInputDevice
{
public:
    void ClearButtonMap();

    char pad00[0x10];
    ScatterTable_141b2ffb0<ButtonEntry_141b2ffb0> DeviceButtons;    // 0x10
    ScatterTable_141b2ffb0<NameEntry_141b2ffb0> ButtonNameIDMap;    // 0x40
};

// src: PC_PDB_2019 0x141b2ffb0
void BSInputDevice::ClearButtonMap()
{
    ScatterTable_141b2ffb0<ButtonEntry_141b2ffb0>* buttons = &DeviceButtons;
    ButtonEntry_141b2ffb0* entry = buttons->entries;
    if (entry)
    {
        uint32_t remaining = buttons->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                InputButton_141b2ffb0* button = entry->value;
                if (button)
                {
                    button->name.~BSFixedStringCS();
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(button, false);
                }
                entry->next = 0;
            }
            ++entry;
        }
    }
    else
    {
        buttons->capacity = 0;
    }
    buttons->free = buttons->capacity;
    buttons->freeIndex = buttons->capacity;

    ScatterTable_141b2ffb0<NameEntry_141b2ffb0>* names = &ButtonNameIDMap;
    NameEntry_141b2ffb0* name = names->entries;
    if (name)
    {
        uint32_t remaining = names->capacity;
        while (remaining)
        {
            --remaining;
            if (name->next)
            {
                BSTScatterTableKernel_NoOpFunctor(name, &name->value);
                name->next = 0;
                name->key.~BSFixedStringCS();
            }
            ++name;
        }
    }
    else
    {
        names->capacity = 0;
    }
    names->free = names->capacity;
    names->freeIndex = names->capacity;
}
}   // namespace f4m_141b2ffb0

// @f4 0x141b300b0
// BSInputDevice::CreateButtonEvent   bsinputdevice.cpp:167
namespace f4m_141b300c0 {
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

enum INPUT_DEVICE : int;

class BSInputEventQueue {
public:
    void AddButtonEvent(INPUT_DEVICE device, int deviceIndex, int button, float value, float heldTime);
};

extern BSInputEventQueue* DAT_145a5fa60;

class BSFixedStringCS {
    const char* data;
};

class BSInputDevice {
public:
    virtual ~BSInputDevice();

protected:
    void CreateButtonEvent(int buttonId, float deltaTime, bool wasPressed, bool isPressed);

private:
    struct InputButton {
        BSFixedStringCS name;
        float heldTime;
        float repeatDelay;
    };

    struct ButtonMap {
        struct Entry {
            unsigned id;
            InputButton* button;
            Entry* next;
        };

        bool GetAt(unsigned id, InputButton*& button) const
        {
            unsigned crc;
            BSCRC32::GenerateCRC(crc, id, 0);
            const Entry* match = nullptr;
            Entry* entry = entries ? entries + ((capacity - 1) & crc) : nullptr;
            if (entry && entry->next) {
                do {
                    if (entry->id == id) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
            const bool found = match != nullptr;
            if (found)
                button = match->button;
            return found;
        }

        unsigned reserved;
        unsigned capacity;
        unsigned freeCount;
        unsigned lastFree;
        Entry* sentinel;
        uintptr_t allocatorState;
        Entry* entries;
    };

    INPUT_DEVICE device;
    int deviceIndex;
    uintptr_t buttonMapPolicy;
    ButtonMap buttons;
};

// src: PC_PDB_2019 0x141b300c0
void BSInputDevice::CreateButtonEvent(int buttonId, float deltaTime, bool wasPressed, bool isPressed)
{
    float heldTime = 0.0f;
    float value;
    if (!wasPressed) {
        if (!isPressed)
            return;
        value = 1.0f;
    } else {
        value = isPressed ? 1.0f : 0.0f;
    }

    InputButton* button;
    if (buttons.GetAt(buttonId, button)) {
        if (wasPressed) {
            if (isPressed) {
                heldTime = deltaTime + button->heldTime;
                button->heldTime = heldTime;
            } else {
                heldTime = button->heldTime;
                button->heldTime = 0.0f;
            }
        }
    }
    DAT_145a5fa60->AddButtonEvent(device, deviceIndex, buttonId, value, heldTime);
}
}   // namespace f4m_141b300c0

// @f4 0x141b30410
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSInputDevice::InputButton *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_141b30420 {
struct InternedString;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedStringCS_dtor(InternedString* text);

inline void FreeTableMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct StringEntry
{
    uint64_t key;
    InternedString* text;
    StringEntry* next;

    void Clear()
    {
        if (next)
        {
            InternedString* storedText = text;
            if (storedText)
            {
                BSFixedStringCS_dtor(storedText);
                FreeTableMemory(storedText);
            }
            next = 0;
        }
    }
};

struct StringTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringEntry* sentinel;
    void* allocator;
    StringEntry* entries;
};

void BSTScatterTableBase_KillTable(StringTable* table, const void*, bool freeStorage)
{
    StringEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            } while (remaining);
        }
        if (freeStorage)
        {
            FreeTableMemory(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_141b30420

// @f4 0x141b30510
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSInputDevice::InputButton *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_141b30520 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141b30520

// @f4 0x141b307f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSInputDevice::InputButton *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_141b30800 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_141b30800

// @f4 0x141b309b0
// BSInputDevice::InputButton::InputButton   bsinputdevice.h:61
namespace f4m_141b309c0 {
// Builds an interned string field in place.
void BSFixedStringCS_ctor_2(void* field);

// Input binding record: an interned name, a held-down time and a key code.
struct InputButton
{
    void*    unk00;   // 0x00
    uint32_t unk08;   // 0x08
    uint32_t unk0c;   // 0x0c
};

// Initialises the record and clears its two value fields.
InputButton* BSInputDevice_InputButton_ctor(InputButton* self)
{
    BSFixedStringCS_ctor_2(self);
    self->unk08 = 0;
    self->unk0c = 0;
    return self;
}
}   // namespace f4m_141b309c0

// @f4 0x141b30a00
// BSInputDevice::InputButtonClearFunctor::operator()   bsinputdevice.h:67
namespace f4m_141b30a10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*);

void BSInputDevice_InputButtonClearFunctor_op_call(void*, void*, void* object)
{
    if (object != 0) {
        BSFixedStringCS_dtor(object);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141b30a10

// @f4 0x141b30a50
// BSInputDevice::InputButton::`scalar deleting destructor'
namespace f4m_141b30a60 {
struct FixedString
{
    const char* text;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedStringCS_dtor(FixedString* string);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

FixedString* BSInputDevice_InputButton_scalar_deleting_destructor(FixedString* string, uint32_t deleteFlags)
{
    BSFixedStringCS_dtor(string);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, string, false);
    }
    return string;
}
}   // namespace f4m_141b30a60
