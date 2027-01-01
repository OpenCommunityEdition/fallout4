#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x141bbf9c0
// RecurseAndAddObjectsToPalette   nidefaultavobjectpalette.cpp:259
namespace f4m_141bbf9d0 {
class NiAVObject;
class NiDefaultAVObjectPalette;

class NiObjectNET
{
public:
    uint8_t pad00[0x10];
    uint8_t m_kName[0x10];
};

class NiAVObject : public NiObjectNET
{
public:
    uint8_t pad20[0x108];
    NiAVObject** m_ppkChildren;
    uint16_t pad130;
    uint16_t m_usNumChildren;
    uint8_t pad134[0x154];
};

class NiAVObjectPalette
{
public:
    virtual ~NiAVObjectPalette();
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    uint8_t pad08[8];
    uint8_t m_kHash[0x30];
    NiAVObject* m_pkScene;
};

extern "C" const char* BSFixedString_QString(void* name);
void RecurseAndAddObjectsToPalette_f(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette);

// src: PC_PDB_2019 0x141bbf9d0
void RecurseAndAddObjectsToPalette(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette)
{
    if (!apObj3D)
        return;
    if (!apPalette)
        return;

    if (BSFixedString_QString((uint8_t*)apObj3D + 0x10))
    {
        void** vtable = *(void***)apPalette;
        ((void (__fastcall *)(NiDefaultAVObjectPalette*, const char*, NiAVObject*))vtable[0x148 / 8])(
            apPalette, (const char*)((uint8_t*)apObj3D + 0x10), apObj3D);
    }

    void** objVtable = *(void***)apObj3D;
    NiAVObject* parent = ((NiAVObject* (__fastcall *)(NiAVObject*))objVtable[0x20 / 8])(apObj3D);
    if (parent)
    {
        uint32_t index = 0;
        uint32_t count = parent->m_usNumChildren;
        if (index < count)
        {
            do
            {
                RecurseAndAddObjectsToPalette_f(parent->m_ppkChildren[index], apPalette);
                ++index;
                count = parent->m_usNumChildren;
            } while (index < count);
        }
    }
}
}   // namespace f4m_141bbf9d0

// @f4 0x141bbfa60
// RecurseAndRemoveObjectsFromPalette   nidefaultavobjectpalette.cpp:275
namespace f4m_141bbfa70 {
struct NameString;
const char* BSFixedString_QString(NameString* name);

class NiNode;

class NameVisitor {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void VisitName(NameString* name, uint32_t flags);
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();

    uint64_t unk08;
    NameString* name;
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        NiAVObject* GetAt(uint32_t index) const { return data[index]; }
        uint16_t GetSize() const { return size; }

        void* vtable;
        NiAVObject** data;
        uint16_t capacity;
        uint16_t size;
    };

    uint8_t unk018[0x108];
    ChildArray children;
};

// Visits the names of the object and its whole subtree.
void RecurseAndRemoveObjectsFromPalette_f(NiAVObject* object, NameVisitor* visitor) {
    if (object && visitor) {
        if (BSFixedString_QString(reinterpret_cast<NameString*>(&object->name))) {
            visitor->VisitName(reinterpret_cast<NameString*>(&object->name), 0);
        }
        NiNode* node = object->GetAsNiNode();
        if (node) {
            for (uint32_t i = 0; i < node->children.GetSize(); ++i) {
                RecurseAndRemoveObjectsFromPalette_f(node->children.GetAt(i), visitor);
            }
        }
    }
}
}   // namespace f4m_141bbfa70

// @f4 0x141bc0510
// NiDefaultAVObjectPalette::CreateObject   nidefaultavobjectpalette.cpp:81
namespace f4m_141bc0520 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern char DAT_14384965c[];

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kDefaultAVObjectPalette = 0x3b
};

extern __declspec(thread) char DAT_tls_pad_0[0x400];
extern __declspec(thread) char DAT_tls_pad_1[0x400];
extern __declspec(thread) char DAT_tls_pad_2[0x1c0];
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    __forceinline explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    __forceinline ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    NiObject();
};

class NiAVObject;
class NiDefaultAVObjectPalette;

extern "C" void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(NiDefaultAVObjectPalette* self);

struct ScatterEntry
{
    void* m_next;
    unsigned char m_pad[0x10];
};

struct ScatterKernel
{
    unsigned char m_traits;
    unsigned char m_hashPolicy;
    unsigned char m_pad02[2];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
};

struct ScatterBase
{
    ScatterKernel m_kernel;
    unsigned char m_heap[7];
    unsigned char m_pad1f;
    void* pTable;
};

class NiDefaultAVObjectPalette : public NiObject
{
public:
    static NiObject* CreateObject();
    virtual ~NiDefaultAVObjectPalette();

private:
    __declspec(nothrow) __forceinline NiDefaultAVObjectPalette()
    {
        void* table;
        unsigned int size = 1;
        int countdown = 0x1f;
        do
        {
            if (countdown-- == 0)
                break;
            size += size;
        } while (size < 0x25);

        m_table.m_kernel.uiSize = size;
        m_table.m_kernel.uiFree = size;
        m_table.m_kernel.pTerminator = DAT_14384965c;
        m_table.m_kernel.uiLastFree = size;

        table = MemoryManager::Instance().Allocate((size_t)size * 24, 0, false);
        m_table.pTable = table;
        if (table != nullptr && m_table.m_kernel.uiSize != 0)
        {
            ScatterEntry* entry = reinterpret_cast<ScatterEntry*>(
                reinterpret_cast<char*>(table) + 0x10);
            unsigned int i = m_table.m_kernel.uiSize;
            while (i-- != 0)
            {
                entry->m_next = nullptr;
                ++entry;
            }
        }

        m_pkScene = nullptr;
        NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(this);
    }

    unsigned char m_hashTraits[8];
    ScatterBase m_table;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc0520
NiObject* NiDefaultAVObjectPalette::CreateObject()
{
    AutoMemContext context(kDefaultAVObjectPalette);
    return new NiDefaultAVObjectPalette;
}
}   // namespace f4m_141bc0520

// @f4 0x141bc0890
// NiDefaultAVObjectPalette::ResetAndFillFromScenegraph   nidefaultavobjectpalette.cpp:291
namespace f4m_141bc08a0 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct EntryPool;
struct EntryTable
{
    void* owner;
    void* allocator;
    Entry* chainEnd;
    uint32_t allocationPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    void* keyPolicy;
    void* valuePolicy;
    Entry* entries;
    EntryPool* pool;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** value);
void BSFixedString_dtor(Entry* entry);
void RecurseAndAddObjectsToPalette_f(EntryPool* pool, EntryTable* table);

void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(EntryTable* table)
{
    if (table->pool)
    {
        Entry* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            }
        }
        else
        {
            table->capacity = 0;
        }
        const uint32_t capacity = table->capacity;
        uint32_t& freeCount = table->freeCount;
        uint32_t& freeHint = table->freeHint;
        freeCount = capacity;
        freeHint = capacity;
        RecurseAndAddObjectsToPalette_f(table->pool, table);
    }
}
}   // namespace f4m_141bc08a0

// @f4 0x142aef490
// `dynamic initializer for 'NiDefaultAVObjectPalette::ms_RTTI''   nidefaultavobjectpalette.cpp:25
namespace f4m_142aef4a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiDefaultAVObjectPalette_ms_RTTI;
extern TypeInfo NiAVObjectPalette_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDefaultAVObjectPalette type by name.  src: STRING "NiDefaultAVObjectPalette"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiDefaultAVObjectPalette_ms_RTTI, "NiDefaultAVObjectPalette", &NiAVObjectPalette_ms_RTTI);
}
}   // namespace f4m_142aef4a0
