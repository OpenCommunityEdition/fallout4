#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417fb1d0
// hkVtableClassRegistry::registerVtable   hkvtableclassregistry.cpp:22
namespace f4m_1417fb1e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(void*, void*, void*, void*);

void hkVtableClassRegistry_registerVtable(Object* apArg1, void* apArg2, void* apArg3)
{
    hkMapBase_insert(&apArg1->m10, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}
}   // namespace f4m_1417fb1e0

// @f4 0x1417fb1f0
// hkVtableClassRegistry::registerList   hkvtableclassregistry.cpp:40
namespace f4m_1417fb200 {
struct Item_1417fb200 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    void* target;                
};

struct Context_1417fb200 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* target, void* value);
};

void hkVtableClassRegistry_registerList(Context_1417fb200* context, Item_1417fb200** items, void** values)
{
    Item_1417fb200** item = items;
    void** valueSlot = values;
    while (*item != 0) {
        void* value = *valueSlot;
        if (value == 0)
            break;
        void* target = (*item)->target;
        if (target != 0)
            context->unk20(target, value);
        ++item;
        ++valueSlot;
    }
}
}   // namespace f4m_1417fb200

// @f4 0x1417fb250
// hkVtableClassRegistry::merge   hkvtableclassregistry.cpp:55
namespace f4m_1417fb260 {
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable);
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

    void merge(const hkVtableClassRegistry& mergeFrom);

protected:
    hkPointerMap<const void*, const hkClass*> m_map;
};

// Merges all entries from mergeFrom, overwriting local entries.
// src: PC_PDB_2019 0x1417fb260
void hkVtableClassRegistry::merge(const hkVtableClassRegistry& mergeFrom)
{
    hkPointerMap<const void*, const hkClass*>::Iterator iter = mergeFrom.m_map.getIterator();
    while (mergeFrom.m_map.isValid(iter))
    {
        m_map.insert(mergeFrom.m_map.getKey(iter), mergeFrom.m_map.getValue(iter));
        iter = mergeFrom.m_map.getNext(iter);
    }
}
}   // namespace f4m_1417fb260

// @f4 0x1417fb320
// hkVtableClassRegistrycreate   hkvtableclassregistry.cpp:68
namespace f4m_1417fb330 {
struct hkMapInit {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkMapInit() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
};

class hkVtableClassRegistry : public hkReferencedObject {
public:
    hkVtableClassRegistry() : m_map() {}
    virtual ~hkVtableClassRegistry() {}

    hkMapInit m_map;
};

hkVtableClassRegistry* hkVtableClassRegistrycreate_f() {
    return new hkVtableClassRegistry();
}
}   // namespace f4m_1417fb330

// @f4 0x142ae1ea0
// `dynamic initializer for 'hkSingletonRegisterhkVtableClassRegistry''   hkvtableclassregistry.cpp:68
namespace f4m_142ae1eb0 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_143830ce8;
    extern float hkSingletonRegisterhkVtableClassRegistry_f;
}

void init_hkSingletonRegisterhkVtableClassRegistry() {
    void* temp = hkSingletonInitList_f;
    DAT_143830ce8 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkVtableClassRegistry_f;
}
}   // namespace f4m_142ae1eb0
