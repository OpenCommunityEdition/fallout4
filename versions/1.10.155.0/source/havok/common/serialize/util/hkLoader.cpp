#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1417487d0
// hkLoader::load   hkloader.cpp:35
namespace f4m_1417487e0 {
struct GlobalObject_1417487e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct SelfObject_1417487e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(void* arg, void* result);
};

extern GlobalObject_1417487e0* hkSingleton_s_instance;

void hkLoader_load(SelfObject_1417487e0* self, void* arg)
{
    void* result = hkSingleton_s_instance->unk20();
    self->unk48(arg, result);
}
}   // namespace f4m_1417487e0

// @f4 0x141748810
// hkLoader::load   hkloader.cpp:40
namespace f4m_141748820 {
struct Service_141748820
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* acquire();
};

struct Handler_141748820
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void invoke(void* arg, void* value);
};

extern Service_141748820* hkSingleton_s_instance;

void hkLoader_load_2(Handler_141748820* handler, void* arg)
{
    void* value = hkSingleton_s_instance->acquire();
    handler->invoke(arg, value);
}
}   // namespace f4m_141748820

// @f4 0x141748850
// hkLoader::load   hkloader.cpp:45
namespace f4m_141748860 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, void*, void*);
};

extern unsigned char hkRootLevelContainerClass[];

void hkLoader_load_3(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->vf5(apArg2, hkRootLevelContainerClass, apArg3);
}
}   // namespace f4m_141748860

// @f4 0x141748870
// hkLoader::load   hkloader.cpp:50
namespace f4m_141748880 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, void*, void*);
};

extern unsigned char hkRootLevelContainerClass[];

void hkLoader_load_4(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->vf4(apArg2, hkRootLevelContainerClass, apArg3);
}
}   // namespace f4m_141748880

// @f4 0x141748890
// hkLoader::load   hkloader.cpp:55
namespace f4m_1417488a0 {
struct GlobalObject_1417487e0;

extern GlobalObject_1417487e0* hkSingleton_s_instance;

struct ManagerVtbl_1417488a0
{
    uint8_t unk00[0x20];
    void* (*resolve)(void* self, void* key, void* arg);
};

struct Manager_1417488a0
{
    ManagerVtbl_1417488a0* vtbl;
};

struct TargetVtbl_1417488a0
{
    uint8_t unk00[0x28];
    void* (*apply)(void* self, void* key, void* arg, void* resolved);
};

struct Target_1417488a0
{
    TargetVtbl_1417488a0* vtbl;
};

void* hkLoader_load_5(Target_1417488a0* target, void* key, void* arg)
{
    Manager_1417488a0* manager = (Manager_1417488a0*)hkSingleton_s_instance;
    void* resolved = manager->vtbl->resolve(manager, key, arg);

    return target->vtbl->apply(target, key, arg, resolved);
}
}   // namespace f4m_1417488a0

// @f4 0x1417488e0
// hkLoader::load   hkloader.cpp:62
namespace f4m_1417488f0 {
struct ServiceVtbl_1417488f0
{
    uint8_t unk00[0x20];
    void* (*get)(void* self);
};

struct Service_1417488f0
{
    ServiceVtbl_1417488f0* vtbl;
};

struct CallerVtbl_1417488f0
{
    uint8_t unk00[0x20];
    void* (*dispatch)(void* self, void* arg1, void* arg2, void* value);
};

struct Caller_1417488f0
{
    CallerVtbl_1417488f0* vtbl;
};

extern Service_1417488f0* hkSingleton_s_instance;

void* hkLoader_load_6(Caller_1417488f0* caller, void* arg1, void* arg2)
{
    void* value = hkSingleton_s_instance->vtbl->get(hkSingleton_s_instance);
    return caller->vtbl->dispatch(caller, arg1, arg2, value);
}
}   // namespace f4m_1417488f0

// @f4 0x141748930
// hkLoader::load   hkloader.cpp:69
namespace f4m_141748940 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, void*, void*);
};

struct StackObj28
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void* hkIstream_ctor(void*, void*, void*, void*);
void* hkIstream_dtor(void*);
Object* hkIstream_isOk(void*, void*);

void* hkLoader_load_7(Object2* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    StackObj28 tmp;
    unsigned char tmp2[8];
    hkIstream_ctor(&tmp, apArg2, apArg3, apArg4);
    Object* result2 = (Object*)(hkIstream_isOk(&tmp, tmp2));
    void* value5;
    if (result2->m0 != 0)
    {
        void* result3 = apArg1->vf4(tmp.m10, apArg3, apArg4);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    hkIstream_dtor(&tmp);
    return value5;
}
}   // namespace f4m_141748940

// @f4 0x141748ac0
// hkSerializeUtil::ErrorDetails::ErrorDetails   hkserializeutil.h:37
namespace f4m_141748ad0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkSerializeUtil_ErrorDetails_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141748ad0

// @f4 0x141748b10
// hkArrayBase<hkResource *>::_reserve   hkarray.inl:76
namespace f4m_141748b20 {
struct HashSlot_141748b20
{
    uint32_t value;
};

struct HashTable_141748b20
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141748b20* slot, void* key, HashTable_141748b20* table, int capacity, int mode);

HashSlot_141748b20* hkArrayBase_reserve(HashTable_141748b20* table, HashSlot_141748b20* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141748b20

// @f4 0x141748b60
// hkArrayBase<hkResource *>::_setSize   hkarray.inl:310
namespace f4m_141748b70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141748b70 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141748b70
template <>
void hkArrayBase<Elem_141748b70>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141748b70)));
    }
    m_size = n;
}
}   // namespace f4m_141748b70

// @f4 0x141748bd0
// hkArray<hkResource *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141748be0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141748be0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141748be0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141748be0
template <>
void hkArray<Elem_141748be0, Alloc_141748be0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141748be0::get(), this, newCap, static_cast<int>(sizeof(Elem_141748be0)));
    }
    m_size = n;
}
}   // namespace f4m_141748be0
