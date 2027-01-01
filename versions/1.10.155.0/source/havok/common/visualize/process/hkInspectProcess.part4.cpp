#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a8daa0
// hkInspectProcess::create   hkinspectprocess.cpp:40
namespace f4m_141a8dab0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkInspectProcess_ctor(uint64_t, uint64_t);

int64_t hkInspectProcess_create(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 != 0) {
    value1 = hkInspectProcess_ctor((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_141a8dab0

// @f4 0x141a8dfa0
// hkInspectProcess::step   hkinspectprocess.cpp:132
namespace f4m_141a8dfb0 {
struct Builder_141a8dfb0 {
    void* unk00;             
    uint32_t unk08;          
    uint32_t unk0c;          
};

struct Object_141a8dfb0 {
    uint64_t unk00;          
    uint64_t unk08;          
};

struct Source_141a8dfb0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    Object_141a8dfb0* entries;
    uint32_t count;          
    uint32_t unk3c;          
};

struct Owner_141a8dfb0 {
    uint64_t unk00;          
    uint64_t unk08;          
    Source_141a8dfb0 source; 
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_clear(Builder_141a8dfb0* builder);
void hkMapBase_clearAndDeallocate(Builder_141a8dfb0* builder, const char* text);
void hkMapBase_dtor(Builder_141a8dfb0* builder);
void hkInspectProcess_writeObject(Owner_141a8dfb0* owner, uint64_t first, uint64_t second, uint32_t flags, Builder_141a8dfb0* builder);

void hkInspectProcess_step(Source_141a8dfb0* source)
{
    Builder_141a8dfb0 builder = { 0, 0, 0xffffffff };

    for (int32_t i = 0; i < (int32_t)source->count; ++i) {
        hkMapBase_clear(&builder);
        const Object_141a8dfb0& entry = source->entries[i];
        hkInspectProcess_writeObject((Owner_141a8dfb0*)((char*)source - 0x10), entry.unk00, entry.unk08, 0, &builder);
    }

    hkMapBase_clearAndDeallocate(&builder, reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc));
    hkMapBase_dtor(&builder);
}
}   // namespace f4m_141a8dfb0

// @f4 0x141a8e040
// hkInspectProcess::init   hkinspectprocess.cpp:81
namespace f4m_141a8e050 {
struct ObjectPair {
    __int64 m0; // +0x0
    __int64 m1; // +0x8
    __int64 m2; // +0x10
};
extern unsigned char hkStructureLayout_MsvcWin32LayoutRules[];
extern unsigned char hkStructureLayout_HostLayoutRules[];
extern unsigned char DAT_143830bfd[];
extern unsigned char DAT_143830bfe[];
extern unsigned char DAT_143830bff[];
extern unsigned char hkInspectProcess_s_specialClassClasses[];
extern unsigned char hkClassClass[];
void hkOArchive_write8u(__int64, int);
void hkOArchive_write8u(__int64, unsigned char);
void hkOArchive_write16u(__int64, int);
void hkOArchive_write32u(__int64, int);
__int64 hkOArchive_write64u(__int64, __int64);
void hkStructureLayout_ctor(__int64, __int64);
__int64 hkPlatformObjectWriter_Cache_get(__int64, __int64, __int64);
void hkInspectProcess_addTopLevelObject(__int64, __int64, __int64, __int64);

void hkInspectProcess_init(__int64 a0)
{
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1021;
    unsigned char v1022;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1059;
    __int64 v1068;
    __int64 v1069;
    unsigned int v1083;
    __int64 v1084;
    unsigned int v1098;
    __int64 v1099;
    unsigned int v1113;
    __int64 v1114;
    unsigned int v1128;
    __int64 v1129;
    __int64 v1143;
    unsigned int v1144;
    __int64 v1158;
    __int64 v1159;
    __int64 v1160;
    __int64 v1161;
    __int64 v1162;
    __int64 v1176;
    __int64 v1177;
    __int64 v1178;
    __int64 v1191;
    __int64 v1192;
    __int64 v1197;
    __int64 v1206;
    unsigned int v1207;
    __int64 v1208;
    unsigned __int64 v1209;
    __int64 v1210;
    __int64 v1211;
    __int64 v1212;
    __int64 v1213;
    __int64 v1214;
    __int64 v_lh0;
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 64) != (__int64)0) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
        v1007 = (unsigned int)((int)47);
        hkOArchive_write32u((__int64)(v1006), (int)((int)(v1007)));
        v1021 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        v1022 = (unsigned char)((unsigned char)32);
        hkOArchive_write8u((__int64)(v1021), (unsigned char)(v1022));
        v1036 = (__int64)((__int64)hkClassClass);
        if ((__int64)*(__int64*)((char*)(v1005) + 72) != (__int64)0) {
            v1037 = (__int64)((__int64)hkStructureLayout_MsvcWin32LayoutRules);
            v1038 = (__int64)((__int64)&v_lh0);
            hkStructureLayout_ctor((__int64)(v1038), (__int64)(v1037));
            v1052 = (__int64)(*(__int64*)((char*)(v1005) + 72));
            v1053 = (__int64)((__int64)&v_lh0);
            v1054 = (__int64)(v1036);
            v1059 = (__int64)hkPlatformObjectWriter_Cache_get((__int64)(v1052), (__int64)(v1054), (__int64)(v1053));
            v1036 = (__int64)(v1059);
        }
        v1068 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        v1069 = (__int64)(v1036);
        hkOArchive_write64u((__int64)(v1068), (__int64)(v1069));
        v1083 = (unsigned int)((unsigned char)(*(unsigned char*)hkStructureLayout_HostLayoutRules));
        v1084 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        hkOArchive_write8u((__int64)(v1084), (int)((int)(v1083)));
        v1098 = (unsigned int)((unsigned char)(*(unsigned char*)DAT_143830bfd));
        v1099 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        hkOArchive_write8u((__int64)(v1099), (int)((int)(v1098)));
        v1113 = (unsigned int)((unsigned char)(*(unsigned char*)DAT_143830bfe));
        v1114 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        hkOArchive_write8u((__int64)(v1114), (int)((int)(v1113)));
        v1128 = (unsigned int)((unsigned char)(*(unsigned char*)DAT_143830bff));
        v1129 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        hkOArchive_write8u((__int64)(v1129), (int)((int)(v1128)));
        v1143 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        v1144 = (unsigned int)((int)4);
        hkOArchive_write16u((__int64)(v1143), (int)((int)(v1144)));
        v1158 = (__int64)((__int64)hkInspectProcess_s_specialClassClasses);
        v1159 = (__int64)((__int64)"!\"#$%");
        do {
            v1160 = (__int64)(*(__int64*)((char*)(v1158)));
            if ((__int64)*(__int64*)((char*)(v1005) + 72) != (__int64)0) {
                v1161 = (__int64)((__int64)hkStructureLayout_MsvcWin32LayoutRules);
                v1162 = (__int64)((__int64)&v_lh0);
                hkStructureLayout_ctor((__int64)(v1162), (__int64)(v1161));
                v1176 = (__int64)(*(__int64*)((char*)(v1158)));
                v1177 = (__int64)(*(__int64*)((char*)(v1005) + 72));
                v1178 = (__int64)((__int64)&v_lh0);
                v1160 = (__int64)hkPlatformObjectWriter_Cache_get((__int64)(v1177), (__int64)(v1176), (__int64)(v1178));
            }
            v1191 = (__int64)(*(__int64*)((char*)(v1005) + 24));
            v1192 = (__int64)(v1160);
            v1197 = (__int64)hkOArchive_write64u((__int64)(v1191), (__int64)(v1192));
            v1158 = (__int64)(v1158 + (__int64)8);
        } while (v1158 < v1159);
        v1206 = (__int64)(*(__int64*)((char*)(v1005) + 64));
        v1207 = (unsigned int)((unsigned int)0);
        if ((int)*(int*)((char*)(v1206) + 72) > (int)(v1207)) {
            v1208 = (__int64)(v1005 + (__int64)(-16));
            v1209 = (unsigned int)(v1207);
            do {
                v1210 = (__int64)(*(__int64*)((char*)(v1206) + 64));
                v1211 = (__int64)(v1208);
                ObjectPair* pair = (ObjectPair*)((char*)(v1210) + v1209);
                v1212 = pair->m2;
                v1213 = pair->m1;
                v1214 = pair->m0;
                hkInspectProcess_addTopLevelObject((__int64)(v1211), (__int64)(v1214), (__int64)(v1213), (__int64)(v1212));
                v1207 = (unsigned int)(v1207 + (unsigned int)1);
                v1209 = (__int64)(v1209 + (__int64)24);
            } while ((int)(v1207) < (int)*(int*)((char*)(v1206) + 72));
        }
    }
    return;
}
}   // namespace f4m_141a8e050

// @f4 0x141a8e290
// hkInspectProcess::addTopLevelObject   hkinspectprocess.cpp:335
namespace f4m_141a8e2a0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkClass_hasVtable(uint64_t, uint64_t);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);

uint64_t hkInspectProcess_addTopLevelObject(int64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4)
{
  int64_t *value1;
  char *value2;
  int64_t value3;
  uint8_t buffer8 [8];

  hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(0x19));
  value3 = argument3;
  if ((*(int64_t *)(*(int64_t *)(argument1 + 0x50) + 0x70) != 0) &&
     (value2 = (char *)hkClass_hasVtable((uint64_t)(argument3), (uint64_t)(buffer8)), *value2 != '\0')) {
    value1 = *(int64_t **)(*(int64_t *)(argument1 + 0x50) + 0x70);
    value3 = ((Callback2R)(*(uint64_t *)(*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument2));
    if (value3 == 0) {
      value3 = argument3;
    }
  }
  hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint8_t)(0x21));
  hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2));
  hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(value3));
  hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument4));
  return 0x19;
}
}   // namespace f4m_141a8e2a0

// @f4 0x141a8e420
// hkInspectProcess::hkInspectProcess   hkinspectprocess.cpp:51
namespace f4m_141a8e430 {
struct hkReferencedObject {
    virtual void release();
    union {
        long initialWord;
        volatile long referenceWord;
        struct { short count; unsigned short sizeFlags; };
    };
    hkReferencedObject() : initialWord(-65535) {}
    void addReference() {
        if (sizeFlags) {
            long before, after;
            do {
                before = referenceWord;
                after = (before & ~0xffffL) | ((before + 1) & 0xffffL);
            } while (_InterlockedCompareExchange(&referenceWord, after, before) != before);
        }
    }
};
struct hkProcess {
    virtual void step();
    bool selectable;
    void* streams[4];
    hkProcess() : selectable(true) {}
};
struct hkVisualDebugger : hkReferencedObject {
    void hkVisualDebugger_addTrackedObjectCallback(void (*callback)(void*, const void*, char, uint64_t, void*), void* owner);
};
void myTrackedObjectCallback_f(void*, const void*, char, uint64_t, void*);
struct hkProcessContext { void* methods; hkVisualDebugger* owner; };
struct Contexts { hkProcessContext** data; int size; int capacity; };
struct Cache { Cache* hkPlatformObjectWriter_Cache_ctor(); char entries[64]; };
struct Allocator { virtual void release(); virtual void* allocate(int bytes); };
struct Router { char localStorage[0x58]; Allocator* heap; };
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct ObjectArray {
    void** data;
    int count, capacity;
    ObjectArray() : data(0), count(0), capacity(0x80000000) {}
};
struct hkInspectProcess : hkReferencedObject, hkProcess {
    virtual void release();
    virtual void step();
    ObjectArray objects;
    hkVisualDebugger* debugger;
    Cache* cache;
    hkInspectProcess(const Contexts& contexts);
};

// src: PC_PDB_2019 0x141a8e430
hkInspectProcess::hkInspectProcess(const Contexts& contexts) {
    debugger = contexts.size > 0 ? contexts.data[0]->owner : 0;
    if (debugger) {
        debugger->addReference();
        debugger->hkVisualDebugger_addTrackedObjectCallback(myTrackedObjectCallback_f, this);
    }
    Router* router = static_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    Cache* memory = static_cast<Cache*>(router->heap->allocate(sizeof(Cache)));
    cache = memory ? memory->hkPlatformObjectWriter_Cache_ctor() : 0;
}
}   // namespace f4m_141a8e430

// @f4 0x141a8e680
// myTrackedObjectCallback   hkinspectprocess.cpp:24
namespace f4m_141a8e690 {
class hkClass;
class hkBool { public: operator bool() const { return m_bool != 0; } char m_bool; };
class hkInspectProcess {
public:
    int addTopLevelObject(void* obj, const hkClass& klass, unsigned __int64 tag);
    int removeTopLevelObject(void* obj);
};

int myTrackedObjectCallback_f(void* obj, const hkClass& klass, hkBool add, unsigned __int64 tag, hkInspectProcess* process) {
    if (add)
        return process->addTopLevelObject(obj, klass, tag);
    return process->removeTopLevelObject(obj);
}
}   // namespace f4m_141a8e690

// @f4 0x141a8e6c0
// _FindMemberItem   hkinspectprocess.cpp:150
namespace f4m_141a8e6d0 {
class hkClass {
public:
    const hkClassMember& getMember(int index) const;
};

// hkClassMember::getStructClass() const; the shared map has no name at this address, so it is declared by address.
const hkClass& hkClassMember_getStructClass(const hkClassMember* apMember);

// src: PC_PDB_2019 0x141a8e6d0
void* _FindMemberItem(void* memberPtr, const hkArray<hkUint16>& memberPath, int curMemberIndex, hkClassMember::Type t, hkClassMember::Type subType, const hkClassMember* member)
{
    switch (t) {
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
        return memberPtr;
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM: {
        // a matrix or transform is stored as rows of four floats
        float* row = (float*)memberPtr + memberPath[curMemberIndex + 1] * 4;
        return _FindMemberItem(row, memberPath, curMemberIndex + 1, hkClassMember::TYPE_VECTOR4, subType, member);
    }
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY: {
        const int index = memberPath[curMemberIndex + 1];
        char* item = *(char**)memberPtr + member->getArrayMemberSize() * index;
        return _FindMemberItem(item, memberPath, curMemberIndex + 1, member->getSubType(), subType, member);
    }
    case hkClassMember::TYPE_POINTER:
        return 0;
    case hkClassMember::TYPE_STRUCT: {
        if (!member || !member->hasClass()) {
            return 0;
        }
        const hkClass* klass = &hkClassMember_getStructClass(member);
        if (!klass) {
            return 0;
        }
        const int index = memberPath[curMemberIndex + 1];
        const hkClassMember& next = klass->getMember(index);
        return _FindMemberItem((char*)memberPtr + next.getOffset(), memberPath, curMemberIndex + 1, next.getType(), subType, &next);
    }
    default:
        return 0;
    }
}
}   // namespace f4m_141a8e6d0
