#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419c5440
// hkVisualDebugger::capture   hkvisualdebugger.cpp:193
namespace f4m_1419c5450 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142dc3d58;
extern uint8_t * hkContainerTempAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern int64_t * hkSingleton_s_instance;
void hkReferencedObject_removeReference(uint8_t *);
int hkError_messageReport(int, char *, char *, int);
uint8_t hkErrStream_ctor(uint8_t *, uint8_t *, int);
void hkErrStream_dtor(uint8_t *);
uint8_t * hkOstream_op_shift_left(uint8_t *, char *);
uint8_t * hkOArchive_getStreamWriter(uint8_t *);
uint64_t hkMemoryTrackStreamReader_ctor(uint8_t *, uint8_t *, uint32_t, bool);
void hkVisualDebugger_createRequiredAndDefaultProcessList(uint8_t *, uint8_t *, uint8_t *);
void hkVisualDebugger_createClient(uint8_t *, uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

inline bool IsOk(uint8_t *s) { uint8_t r[8]; return *(char *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)s + 0x20)))(s,r) != 0; }
struct StrArr {
    char *m_data; int m_size; int m_capacityAndFlags;
    StrArr(char *p, int size, int cap) : m_data(p), m_size(size), m_capacityAndFlags(cap | 0x80000000) {}
};
struct StrBuf {
    StrArr m_string; char m_storage[128];
    StrBuf() : m_string(m_storage, 0, 128) { m_string.m_size = 1; m_storage[0] = 0; }
};
void hkVisualDebugger_capture(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t * v1;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *this_02;
    uint8_t *v3;
    uint8_t *v4;

    (*(vfunc_t *)(*(vfunc_t **)(*hkSingleton_s_instance + 0x50)))(hkSingleton_s_instance,0xbebefec4,"Capturing to memory stream");
    v1 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    this_00 = (uint8_t *)(**(vfunc_t **)(**(int64_t **)((int64_t)v1 + 0x58) + 8)) (*(int64_t **)((int64_t)v1 + 0x58),0x20);
    if (this_00 != (uint8_t *)0x0) {
        *(uint32_t *)(this_00 + 8) = 0xffff0001;
        *(uint8_t ***)this_00 = (uint8_t **)(&DAT_142dc3d58);
        *(uint8_t **)(this_00 + 0x10) = a1;
        *(uint32_t *)(this_00 + 0x18) = 1;
    }
    else {
        this_00 = (uint8_t *)0x0;
    }
    v1 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    this_01 = (uint8_t *)(**(vfunc_t **)(**(int64_t **)((int64_t)v1 + 0x58) + 8)) (*(int64_t **)((int64_t)v1 + 0x58),0x28);
    if (this_01 != (uint8_t *)0x0) {
        this_02 = (uint8_t *)hkMemoryTrackStreamReader_ctor(this_01,a2,2,true);
    }
    else {
        this_02 = (uint8_t *)0x0;
    }
    if (this_00 != (uint8_t *)0x0) {
        if (IsOk(this_00) && (this_02 != (uint8_t *)0x0)) {
            if (IsOk(this_02)) {
                {
                    char s218 [512];
                    uint8_t s2c8[32];
                    hkErrStream_ctor(s2c8,(uint8_t *)(s218),0x200);
                    hkOstream_op_shift_left((uint8_t *)s2c8,"Capturing simulation state to memory stream.");
                    hkError_messageReport(-1,s218,"hkVisualDebugger.cpp",200);
                    hkErrStream_dtor(s2c8);
                }
                hkVisualDebugger_createClient(self,(uint8_t *)0x0,(uint8_t *)this_02,(uint8_t *)this_00);
                hkReferencedObject_removeReference(this_00);
                hkReferencedObject_removeReference(this_02);
                {
                v4 = (uint8_t *)((int64_t)(*(int *)(self + 0x28) + -1) * 0x10 + *(int64_t *)(self + 0x20));
                StrBuf m_s2a8;
                hkVisualDebugger_createRequiredAndDefaultProcessList(self,v4,(uint8_t *)&m_s2a8);
                {
                    char s218 [512];
                    uint8_t s2c8[32];
                    hkErrStream_ctor(s2c8,(uint8_t *)(s218),0x200);
                    hkOstream_op_shift_left((uint8_t *)s2c8,m_s2a8.m_string.m_data);
                    hkError_messageReport(-1,s218,"hkVisualDebugger.cpp",0xd5);
                    hkErrStream_dtor(s2c8);
                }
                v3 = hkOArchive_getStreamWriter(*(uint8_t **)(*(int64_t *)(v4 + 8) + 0x30));
                (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v3 + 0x30)))(v3);
                m_s2a8.m_string.m_size = 0;
                if ((int)m_s2a8.m_string.m_capacityAndFlags >= 0) {
                    (**(vfunc_t **)(hkContainerTempAllocator_s_alloc + 0x20)) (&hkContainerTempAllocator_s_alloc,m_s2a8.m_string.m_data,m_s2a8.m_string.m_capacityAndFlags & 0x3fffffff);
                }
                }
                goto LAB_1419c56ce;
            }
        }
    }
    {
                    char s218 [512];
                    uint8_t s2c8[32];
                    hkErrStream_ctor(s2c8,(uint8_t *)(s218),0x200);
                    hkOstream_op_shift_left((uint8_t *)s2c8,"Could not create memory stream for writing.");
                    hkError_messageReport(-1,s218,"hkVisualDebugger.cpp",0xdc);
                    hkErrStream_dtor(s2c8);
                }
LAB_1419c56ce:

    (*(void (**)(int64_t *))(*hkSingleton_s_instance + 0x58))(hkSingleton_s_instance);
    return;
}
}   // namespace f4m_1419c5450

// @f4 0x1419c56f0
// hkVisualDebugger::endCapture   hkvisualdebugger.cpp:227
namespace f4m_1419c5700 {
struct Slot_1419c5700 {
    void* unk00;
    void* unk08;
};

struct Container_1419c5700 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Slot_1419c5700* slots;
    uint32_t count;
};

void hkVisualDebugger_deleteClient(Container_1419c5700* container, int index);

void hkVisualDebugger_endCapture(Container_1419c5700* container)
{
    int index = static_cast<int>(container->count) - 1;
    for (; index >= 0; --index)
    {
        if (container->slots[index].unk00 == 0)
            hkVisualDebugger_deleteClient(container, index);
    }
}
}   // namespace f4m_1419c5700

// @f4 0x1419c5750
// hkVisualDebugger::shutdown   hkvisualdebugger.cpp:76
namespace f4m_1419c5760 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_1419c5760;
struct hkVisualDebugger;
struct Object3_1419c5760;

struct Object_1419c5760
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, const char*);
    virtual void vf11();
};

struct hkVisualDebugger
{
    void shutdown();
    uint8_t pad0[0x10];
    Object3_1419c5760* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
};

struct Object3_1419c5760
{
    virtual void* vf0(int);
};

extern Object_1419c5760* hkSingleton_s_instance;
void* hkError_messageReport(int, void*, const char*, int);
void* hkErrStream_ctor(void*, void*, int);
void* hkErrStream_dtor(void*);
void* hkOstream_op_shift_left(void*, const char*);
void* hkVisualDebugger_deleteClient(void*, int);
void* hkVisualDebugger_writeStep(void*, int, float);

// src: PC_PDB_2019 0x1419c5760
void hkVisualDebugger::shutdown()
{
    hkSingleton_s_instance->vf10(0x1293adef, "Shutting down Visual Debugger..");
    int value10 = this->m28 - 1;
    {
        unsigned char tmp[512];
        unsigned char tmp2[32];
        if (((int)(this->m28 - 1)) >= 0)
        {
            int value2 = this->m28 - 1;
            int cur = value2;
            do
            {
                hkVisualDebugger_writeStep(this, cur, 0.0f);
                hkVisualDebugger_deleteClient(this, cur);
                hkErrStream_ctor(tmp2, tmp, 0x200);
                hkOstream_op_shift_left(tmp2, "Client deleted.");
                hkError_messageReport(-1, tmp, "hkVisualDebugger.cpp", 0x56);
                hkErrStream_dtor(tmp2);
                cur = cur - 1;
            } while ((cur) >= 0);
            value10 = cur;
        }
        if (this->m10 != 0)
        {
            this->m10->vf0(1);
            this->m10 = 0;
            hkErrStream_ctor(tmp2, tmp, 0x200);
            hkOstream_op_shift_left(tmp2, "Server deleted.");
            hkError_messageReport(-1, tmp, "hkVisualDebugger.cpp", 0x5d);
            hkErrStream_dtor(tmp2);
        }
    }
    hkSingleton_s_instance->vf11();
}
}   // namespace f4m_1419c5760

// @f4 0x1419c5870
// hkVisualDebugger::clearDefaultAndRequiredProcesses   hkvisualdebugger.cpp:382
namespace f4m_1419c5880 {
class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

template <typename T>
class hkArray {
public:
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVisualDebugger {
public:
    void clearDefaultAndRequiredProcesses();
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
    uint64_t unk70;
    hkArray<hkStringPtr> m_defaultProcesses;    // 78
    hkArray<hkStringPtr> m_requiredProcesses;   // 88
};

// src: PC_PDB_2019 0x1419c5880
void hkVisualDebugger::clearDefaultAndRequiredProcesses() {
    m_defaultProcesses.clear();
    m_requiredProcesses.clear();
}
}   // namespace f4m_1419c5880

// @f4 0x1419c5900
// hkVisualDebugger::addDefaultProcess   hkvisualdebugger.cpp:388
namespace f4m_1419c5910 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor(void*);
void hkStringPtr_op_assign(void*, void*);
void hkArrayUtil_reserveMore(void*, Object2*, int);

void hkVisualDebugger_addDefaultProcess(Object* apArg1, void* apArg2)
{
    Object2* sub = (Object2*)&apArg1->m78;
    if (sub->m8 == (sub->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, sub, 8);
    }
    if (((uint8_t*)sub->m0 + (__int64)sub->m8 * 8) != 0)
    {
        hkStringPtr_ctor((uint8_t*)sub->m0 + (__int64)sub->m8 * 8);
    }
    void* value4 = (uint8_t*)sub->m0 + (__int64)sub->m8 * 8;
    sub->m8 = sub->m8 + 1;
    hkStringPtr_op_assign(value4, apArg2);
}
}   // namespace f4m_1419c5910

// @f4 0x1419c5ae0
// hkVisualDebugger::addRequiredProcess   hkvisualdebugger.cpp:411
namespace f4m_1419c5af0 {
// src: RTTI
class Allocator;
struct ElementArray_1419c75b0;
struct Element_1419c75b0;

extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,ElementArray_1419c75b0*,uint32_t);
void hkStringPtr_ctor(Element_1419c75b0*);
void hkStringPtr_op_assign(void* item, void* source);

struct Object_1419c5af0 {
    void* items;          
    int32_t size;         
    uint32_t capacityBits;
};

struct Owner_1419c5af0 {
    uint8_t unk00[0x88];
    Object_1419c5af0 array; 
};

void hkVisualDebugger_addRequiredProcess(Owner_1419c5af0* owner, void* source)
{
    Object_1419c5af0* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (ElementArray_1419c75b0*)array, 8);

    void** slot = (void**)((char*)array->items + (int64_t)array->size * 8);
    if (slot != 0)
        hkStringPtr_ctor((Element_1419c75b0*)slot);

    void** target = (void**)((char*)array->items + (int64_t)array->size * 8);
    int32_t newSize = array->size + 1;
    array->size = newSize;
    hkStringPtr_op_assign(target, source);
}
}   // namespace f4m_1419c5af0

// @f4 0x1419c5b60
// hkVisualDebugger::addTrackedObject   hkvisualdebugger.cpp:416
namespace f4m_1419c5b70 {
// Havok 2014.1 hkVisualDebugger.h
struct hkVisualDebuggerClient
{
	class hkSocket* m_socket;
	class hkServerProcessHandler* m_processHandler;
};

struct hkVisualDebuggerTrackedObject
{
	void* m_ptr;
	const class hkClass* m_class;
	hkUlong m_tag;
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userCallbackHandle);

class hkProcessContext;

class hkVisualDebugger : public hkReferencedObject
{
public:
	void addTrackedObject(void* obj, const hkClass& klass, const char* group, hkUlong tagId);

protected:
	class hkSocket* m_server;
	bool s_SuppressPollForNewClients;
	hkArray<hkVisualDebuggerClient> m_clients;
	hkArray<hkProcessContext*> m_contexts;
	hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
	hkArray<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;
	hkArray<void*> m_trackCallbackHandles;
	const hkVtableClassRegistry* m_classReg;
};

// src: PC_PDB_2019 0x1419c5b70
void hkVisualDebugger::addTrackedObject(void* obj, const hkClass& klass, const char* group, hkUlong tagId)
{
	hkVisualDebuggerTrackedObject& to = m_trackedObjects.expandOne();
	to.m_ptr = obj;
	to.m_class = &klass;
	to.m_tag = tagId;

	for (int i = 0; i < m_trackCallbacks.getSize(); ++i)
	{
		(m_trackCallbacks[i])(obj, &klass, true, tagId, m_trackCallbackHandles[i]);
	}
}
}   // namespace f4m_1419c5b70

// @f4 0x1419c5c30
// hkVisualDebugger::removeTrackedObject   hkvisualdebugger.cpp:428
namespace f4m_1419c5c40 {
class hkClass;
typedef unsigned __int64 hkUlong;

// src: Havok (hkBool, one byte)
class hkBool
{
public:
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

// src: Havok (hkMemUtil::memCpyOneAligned: copy one element in aligned words)
namespace hkMemUtil
{
    template <int ELEMENTSIZE, int ALIGNMENT>
    void memCpyOneAligned(void* dst, const void* src)
    {
        int i = 0;
        do {
            reinterpret_cast<__int64*>(dst)[i] = reinterpret_cast<const __int64*>(src)[i];
        } while (++i < int(ELEMENTSIZE / sizeof(__int64)));
    }
}

// src: Havok (hkArray, the parts used here)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void removeAt(int index)
    {
        m_size--;
        if (m_size != index)
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: Havok (hkVisualDebuggerTrackedObject)
struct hkVisualDebuggerTrackedObject
{
    void* m_ptr;              // 00
    const hkClass* m_class;   // 08
    hkUlong m_tag;            // 10
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userHandle);

// src: PC_PDB_2019 (hkVisualDebugger, fields this function uses)
class hkVisualDebugger
{
public:
    void removeTrackedObject(void* obj);

    void callTrackCallbacks(void* obj, const hkClass* klass, hkBool wasAdded, hkUlong tagId)
    {
        for (int c = 0; c < m_trackCallbacks.getSize(); ++c)
            (m_trackCallbacks[c])(obj, klass, wasAdded, tagId, m_trackCallbackHandles[c]);
    }

    void* m_vtable;                                                   // 00 hkReferencedObject
    unsigned int m_memSizeAndRefCount;                                // 08
    void* m_server;                                                   // 10
    bool s_SuppressPollForNewClients;                                 // 18
    hkArray<void*> m_clients;                                         // 20 hkVisualDebuggerClient, not used here
    hkArray<void*> m_contexts;                                        // 30
    hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;          // 40
    hkArray<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;  // 50
    hkArray<void*> m_trackCallbackHandles;                            // 60
};

// src: PC_PDB_2019 0x1419c5c40
void hkVisualDebugger::removeTrackedObject(void* obj)
{
    for (int i = 0; i < m_trackedObjects.getSize(); ++i) {
        if (m_trackedObjects[i].m_ptr == obj) {
            m_trackedObjects.removeAt(i);

            callTrackCallbacks(obj, 0, false, 0);
            return;
        }
    }
}
}   // namespace f4m_1419c5c40

// @f4 0x1419c5d20
// hkVisualDebugger::createRequiredAndDefaultProcessList   hkvisualdebugger.cpp:134
namespace f4m_1419c5d30 {
class hkProcessHandler {
public:
    virtual ~hkProcessHandler();
    virtual void registerProcess(const char*, int);
    virtual int getProcessId(const char*) = 0;
    virtual const char* getProcessName(int) = 0;
    virtual void getProcessByName();
    virtual void getProcessesByType();
    virtual void selectProcess(int) = 0;
    virtual hkResult createProcess(int) = 0;
};
class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler {};
struct hkVisualDebuggerClient {
    void* m_socket;
    hkServerProcessHandler* m_processHandler;
};
class hkVisualDebugger : public hkReferencedObject {
    char serverAndContextState[104];
    hkArray<hkStringPtr> m_defaultProcesses;
    hkArray<hkStringPtr> m_requiredProcesses;
public:
    void createRequiredAndDefaultProcessList(hkVisualDebuggerClient&, hkStringBuf&);
};

// src: PC_PDB_2019 0x1419c5d30
void hkVisualDebugger::createRequiredAndDefaultProcessList(hkVisualDebuggerClient& vdbClient, hkStringBuf& viewerNames) {
    viewerNames = "Turning on the following viewers: [";
    for (int i = 0; i < m_requiredProcesses.getSize(); ++i) {
        int id = vdbClient.m_processHandler->getProcessId(m_requiredProcesses[i]);
        if (id >= 0) {
            viewerNames.appendJoin(" ", m_requiredProcesses[i]);
            vdbClient.m_processHandler->createProcess(id);
        }
    }
    for (int i = 0; i < m_defaultProcesses.getSize(); ++i) {
        int id = vdbClient.m_processHandler->getProcessId(m_defaultProcesses[i]);
        if (id >= 0 && m_requiredProcesses.indexOf(m_defaultProcesses[i]) == -1) {
            viewerNames.appendJoin(" ", m_defaultProcesses[i]);
            vdbClient.m_processHandler->createProcess(id);
        }
    }
    viewerNames += "]";
}
}   // namespace f4m_1419c5d30

// @f4 0x1419c6750
// hkVisualDebugger::addContext   hkvisualdebugger.cpp:69
namespace f4m_1419c6760 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkVisualDebugger_addContext(int64_t argument1,int64_t *argument2)
{
  ((Callback2V)(*(uint64_t *)(*argument2 + 0x10)))((uint64_t)(argument2), (uint64_t)(argument1));
  if (*(uint32_t *)(argument1 + 0x38) == (*(uint32_t *)(argument1 + 0x3c) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(argument1 + 0x30), (uint64_t)(8));
  }
  *(int64_t **)(*(int64_t *)(argument1 + 0x30) + (int64_t)*(int *)(argument1 + 0x38) * 8) = argument2;
  *(int *)(argument1 + 0x38) = *(int *)(argument1 + 0x38) + 1;
  return;
}
}   // namespace f4m_1419c6760

// @f4 0x1419c6830
// hkVisualDebugger::addTrackedObjectCallback   hkvisualdebugger.cpp:444
namespace f4m_1419c6840 {
class hkClass;

extern "C" {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
}

class hkVisualDebugger : public hkReferencedObject {
public:
    typedef void (*TrackedObjectCallback)(void*, const hkClass*, hkBool, unsigned __int64, void*);

    uint8_t pad10[0x40];
    hkArray<TrackedObjectCallback> m_trackCallbacks;
    hkArray<void*> m_trackCallbackHandles;

    void addTrackedObjectCallback(TrackedObjectCallback callback, void* userHandle);
};

// src: PC_PDB_2019 0x1419c6840
void hkVisualDebugger::addTrackedObjectCallback(
    void (*callback)(void*, const hkClass*, hkBool, unsigned __int64, void*),
    void* userHandle)
{
    m_trackCallbacks._pushBack(hkContainerHeapAllocator_s_alloc, callback);
    m_trackCallbackHandles._pushBack(hkContainerHeapAllocator_s_alloc, userHandle);
}
}   // namespace f4m_1419c6840

// @f4 0x1419c68d0
// hkVisualDebugger::removeTrackedObjectCallback   hkvisualdebugger.cpp:450
namespace f4m_1419c68e0 {
class hkVisualDebugger : public hkReferencedObject
{
public:
    typedef void(__cdecl* TrackedObjectCallback)(void*, const hkClass*, hkBool, unsigned __int64, void*);

    void removeTrackedObjectCallback(TrackedObjectCallback callback);

    void* m_server;
    void* m_unk18;
    hkArrayBase<void*> m_clients;
    hkArrayBase<void*> m_contexts;
    hkArrayBase<void*> m_trackedObjects;
    hkArrayBase<TrackedObjectCallback> m_trackCallbacks;
    hkArrayBase<void*> m_trackCallbackHandles;
};

// src: PC_PDB_2019 0x1419c68e0
void hkVisualDebugger::removeTrackedObjectCallback(TrackedObjectCallback callback)
{
    int index = m_trackCallbacks.indexOf(callback);
    if (index >= 0)
    {
        m_trackCallbacks.removeAt(index);
        m_trackCallbackHandles.removeAt(index);
    }
}
}   // namespace f4m_1419c68e0

// @f4 0x1419c6950
// hkVisualDebugger::SupressPollForNewClient   hkvisualdebugger.cpp:294
namespace f4m_1419c6960 {
class hkVisualDebugger {
public:
    void SupressPollForNewClient(bool);
};

void hkVisualDebugger::SupressPollForNewClient(bool value)
{
    *reinterpret_cast<bool*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x18) = value;
}
}   // namespace f4m_1419c6960

// @f4 0x1419c6960
// hkVisualDebugger::deleteClient   hkvisualdebugger.cpp:240
namespace f4m_1419c6970 {
// Havok 2014.1 hkSocket.h
class hkSocket : public hkReferencedObject
{
};

// Havok 2014.1 hkServerProcessHandler.h
class hkServerProcessHandler : public hkReferencedObject
{
};

// Havok 2014.1 hkVisualDebugger.h
struct hkVisualDebuggerClient
{
	class hkSocket* m_socket;
	class hkServerProcessHandler* m_processHandler;
};

struct hkVisualDebuggerTrackedObject
{
	void* m_ptr;
	const class hkClass* m_class;
	hkUlong m_tag;
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userCallbackHandle);

class hkProcessContext;

class hkVisualDebugger : public hkReferencedObject
{
public:

protected:
	void deleteClient(int i);

	class hkSocket* m_server;
	bool s_SuppressPollForNewClients;
	hkArray<hkVisualDebuggerClient> m_clients;
	hkArray<hkProcessContext*> m_contexts;
	hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
	hkArray<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;
	hkArray<void*> m_trackCallbackHandles;
	const hkVtableClassRegistry* m_classReg;
};

// src: PC_PDB_2019 0x1419c6970
void hkVisualDebugger::deleteClient(int i)
{
	hkVisualDebuggerClient& client = m_clients[i];
	if (client.m_processHandler)
	{
		client.m_processHandler->removeReference();
	}
	if (client.m_socket)
	{
		client.m_socket->removeReference();
	}
	m_clients.removeAt(i);
}
}   // namespace f4m_1419c6970

// @f4 0x1419c6ca0
// hkVisualDebugger::writeStep   hkvisualdebugger.cpp:324
namespace f4m_1419c6cb0 {
// src: PC_PDB_2019 0x1419c6cb0

class hkStreamWriter {
public:
    virtual ~hkStreamWriter();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void dummy4();
    virtual void dummy5();
    virtual void flush();
};

class hkOArchive {
public:
    hkStreamWriter* getStreamWriter();
};

extern "C" {
    void hkOArchive_write32u(hkOArchive* archive, unsigned int val);
    void hkOArchive_write8u(hkOArchive* archive, unsigned char val);
    void hkOArchive_writeFloat32(hkOArchive* archive, float val);
}

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    int m_memSizeAndFlags;
    int m_referenceCount;
};

class hkProcessHandler {
public:
    virtual ~hkProcessHandler();
};

class hkProcess {
public:
    virtual ~hkProcess();
    virtual int getProcessTag();
    virtual int getType();
    virtual void getConsumableCommands();
    virtual void consumeCommand();
    virtual bool isOk();
    virtual void dummy6();
    virtual void step(float);

    bool m_selectable;
    void* m_inStream;
    hkOArchive* m_outStream;
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess {
};

class hkSocket;

struct hkVisualDebuggerClient {
    hkSocket* m_socket;
    hkServerProcessHandler* m_processHandler;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline T& operator[](int i) { return m_data[i]; }
};

class hkVisualDebugger : public hkReferencedObject {
protected:
    void writeStep(int i, float t);

    hkSocket* m_server;
    bool s_SuppressPollForNewClients;
    hkArray<hkVisualDebuggerClient> m_clients;
};

void hkVisualDebugger::writeStep(int i, float t)
{
    hkVisualDebuggerClient& client = m_clients[i];
    if (client.m_processHandler->isOk())
    {
        hkOArchive* stream = client.m_processHandler->m_outStream;
        hkOArchive_write32u(stream, 5);
        hkOArchive_write8u(stream, 0);
        hkOArchive_writeFloat32(stream, t);
        stream->getStreamWriter()->flush();
    }
}
}   // namespace f4m_1419c6cb0

// @f4 0x1419c72b0
// hkVisualDebugger::`scalar deleting destructor'
namespace f4m_1419c72c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVisualDebugger_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419c72c0(hkObj* self, uint32_t flags) {
    hkVisualDebugger_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419c72c0

// @f4 0x1419c7bf0
// hkStopwatch::getElapsedSeconds   hkstopwatch.inl:94
namespace f4m_1419c7c00 {
extern uint64_t hkStopwatch_getTickCounter(void);
extern uint64_t hkStopwatch_getTicksPerSecond(void);
extern void hkStopwatch_divide64(uint64_t, uint64_t);

void hkStopwatch_getElapsedSeconds(int64_t *argument1)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;

  value3 = argument1[1];
  if ((char)argument1[4] != '\0') {
    value1 = hkStopwatch_getTickCounter();
    value3 = value3 + (value1 - *argument1);
  }
  value2 = hkStopwatch_getTicksPerSecond();
  hkStopwatch_divide64((uint64_t)(value3), (uint64_t)(value2));
  return;
}
}   // namespace f4m_1419c7c00

// @f4 0x1419c7c30
// hkStopwatch::getElapsedTicks   hkstopwatch.inl:84
namespace f4m_1419c7c40 {
struct TimeSource_1419c7c40 {
    uint64_t base;      
    uint64_t offset;    
    uint8_t unk10[0x10];
    uint8_t useExternal; 
};

uint64_t hkStopwatch_getTickCounter();

uint64_t hkStopwatch_getElapsedTicks(TimeSource_1419c7c40* source)
{
    uint64_t result = source->offset;
    if (source->useExternal)
    {
        uint64_t now = hkStopwatch_getTickCounter();
        result = now - source->base + result;
    }
    return result;
}
}   // namespace f4m_1419c7c40

// @f4 0x1419c7d80
// hkArrayBase<hkStringPtr>::indexOf   hkarray.inl:236
namespace f4m_1419c7d90 {
// src: Havok (hkString)
namespace hkString
{
    int strCmp(const char* s1, const char* s2);
}

// src: PC_PDB_2019 (hkStringPtr)
class hkStringPtr
{
public:
    enum
    {
        OWNED_FLAG = 0x1
    };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<unsigned __int64>(m_stringAndFlag) & ~static_cast<unsigned __int64>(OWNED_FLAG));
    }

    static int compare(const char* a, const char* b)
    {
        if (a)
        {
            if (b)
                return hkString::strCmp(a, b);
            return 1;
        }
        return b ? -1 : 0;
    }

    bool operator==(const hkStringPtr& other) const { return compare(cString(), other.cString()) == 0; }

    const char* m_stringAndFlag;   // 00
};

// src: PC_PDB_2019 (hkArrayBase<T>)
template <typename T>
class hkArrayBase
{
public:
    int indexOf(const T& t, int startIdx, int endIdx) const;

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 0x1419c7d90
template <typename T>
int hkArrayBase<T>::indexOf(const T& t, int startIdx, int endIdx) const
{
    if (endIdx < 0)
        endIdx = m_size;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (m_data[i] == t)
            return i;
    }
    return -1;
}

template int hkArrayBase<hkStringPtr>::indexOf(const hkStringPtr& t, int startIdx, int endIdx) const;
}   // namespace f4m_1419c7d90

// @f4 0x1419c7e20
// hkArray<hkProcess *,hkContainerHeapAllocator>::insertAt   hkarray.h:355
namespace f4m_1419c7e30 {
// src: PC_PDB_2019 0x1419c7e30
// hkArray<hkProcess*, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

class hkProcess;

// The engine's allocator instances.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(hkContainerHeapAllocator_s_alloc, i, t, count);
}

template void hkArray<hkProcess*, hkContainerHeapAllocator>::insertAt(int i, hkProcess* const* t, int count);
}   // namespace f4m_1419c7e30

// @f4 0x1419c8060
// hkArrayBase<hkStringPtr>::removeAtAndCopy   hkarray.inl:215
namespace f4m_1419c8070 {
class hkStringPtr
{
    char* m_string;

public:
    ~hkStringPtr();
};

namespace hkMemUtil
{
    // Copies numBytes bytes, one 8-byte word at a time, from the lowest address up.
    inline void memCpy8(void* dst, const void* src, int numBytes)
    {
        unsigned __int64* d = static_cast<unsigned __int64*>(dst);
        const unsigned __int64* s = static_cast<const unsigned __int64*>(src);
        int word = 0;
        for (int i = 0; i < numBytes; i += 8)
        {
            d[word] = s[word];
            ++word;
        }
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void removeAtAndCopy(int index);
};

// src: PC_PDB_2019 0x1419c8070
template <>
void hkArrayBase<hkStringPtr>::removeAtAndCopy(int index)
{
    m_data[index].~hkStringPtr();
    m_size--;
    // Shift the following elements down by one, keeping their order.
    hkMemUtil::memCpy8(m_data + index, m_data + index + 1, (m_size - index) * (int)sizeof(hkStringPtr));
}
}   // namespace f4m_1419c8070

// @f4 0x1419c8100
// hkStopwatch::start   hkstopwatch.inl:26
namespace f4m_1419c8110 {
extern uint64_t hkStopwatch_getTickCounter(void);

void hkStopwatch_start(uint64_t *argument1)
{
  uint64_t value1;

  *(uint8_t *)(argument1 + 4) = 1;
  value1 = hkStopwatch_getTickCounter();
  *argument1 = value1;
  argument1[2] = value1;
  return;
}
}   // namespace f4m_1419c8110

// @f4 0x1419c8120
// hkStopwatch::stop   hkstopwatch.inl:34
namespace f4m_1419c8130 {
// src: PC_PDB_2019 0x1419c8130

__int64 hkStopwatch_getTickCounter();

class hkStopwatch
{
public:
    void stop();

private:
    unsigned __int64 m_ticks_at_start;
    unsigned __int64 m_ticks_total;
    unsigned __int64 m_ticks_at_split;
    unsigned __int64 m_split_total;
    bool m_running_flag;
    int m_num_timings;
    const char* m_name;
};

void hkStopwatch::stop()
{
    __int64 ticks = hkStopwatch_getTickCounter();
    m_running_flag = false;
    m_ticks_total += ticks - m_ticks_at_start;
    m_split_total += ticks - m_ticks_at_split;
    ++m_num_timings;
}
}   // namespace f4m_1419c8130
