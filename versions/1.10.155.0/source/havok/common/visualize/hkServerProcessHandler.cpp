#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141a775d0
// hkServerProcessHandler::~hkServerProcessHandler   hkserverprocesshandler.cpp:32
namespace f4m_141a775e0 {
class hkStreamReader
{
public:
    virtual ~hkStreamReader() throw() {}
};
class hkDisplayHandler
{
public:
    virtual ~hkDisplayHandler() throw() {}
};
class hkProcessContext;

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler() throw() {}
};

class hkProcess
{
public:
    virtual ~hkProcess() throw() {}
    int m_id;                         // 20
    bool m_selected;                  // 24
    hkStreamReader* m_inStream;       // 28
    hkStreamWriter* m_outStream;      // 30
    hkDisplayHandler* m_displayHandler;   // 38
    void* m_processHandler;           // 40
};

void hkMultiMap_dtor(hkMultiMap<hkUlong, hkUlong>* map);

class hkCommandRouter : public hkBaseObject
{
public:
    struct HandlerMap : public hkMultiMap<hkUlong, hkUlong>
    {
        ~HandlerMap() throw() { hkMultiMap_dtor(this); }
    };
    void* m_owner;   // 50
    HandlerMap m_handlers;   // 58
    void* m_reserved;   // 68
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    virtual ~hkServerProcessHandler() throw();
    hkCommandRouter m_commandRouter;
    hkArray<hkProcess*, hkContainerHeapAllocator> m_processList;
    hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
};

// src: PC_PDB_2019 0x141a775e0
hkServerProcessHandler::~hkServerProcessHandler() throw()
{
    for (int i = m_processList.getSize() - 1; i >= 0; i--) {
        hkProcess* p = m_processList[i];
        m_processList.removeAt(i);
        delete p;
    }
    delete m_inStream;
    delete m_outStream;
    delete m_displayHandler;
}
}   // namespace f4m_141a775e0

// @f4 0x141a77740
// hkServerProcessHandler::getConsumableCommands   hkserverprocesshandler.cpp:48
namespace f4m_141a77750 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char cmds[];

void* hkServerProcessHandler_getConsumableCommands(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = cmds;
    apArg3->m0 = 2;
    return cmds;
}
}   // namespace f4m_141a77750

// @f4 0x141a77760
// hkServerProcessHandler::consumeCommand   hkserverprocesshandler.cpp:54
namespace f4m_141a77770 {
class hkBool
{
public:
    char m_bool;
    operator bool() const { return m_bool != 0; }
};

struct hkResult
{
    int m_enum;
};

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elementSize, int count);
    hkBool isOk() const;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    char pad08[8];
};

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual hkResult selectProcess(int id);       // 0x38
    virtual hkResult deselectProcess(int id);     // 0x40
};

class hkProcess
{
public:
    virtual ~hkProcess();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void consumeCommand(unsigned char command);     // slot 4

    char pad08[8];
    hkIArchive* m_inStream;     // 0x10
    char pad18[0x18];
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    virtual void consumeCommand(unsigned char command);

    char pad48[0x48 - 0x30];
};

// src: PC_PDB_2019 0x141a77770
void hkServerProcessHandler::consumeCommand(unsigned char command)
{
    switch (command)
    {
    case 0xc2:
    {
        int id;
        m_inStream->readArrayGeneric(&id, 4, 1);
        if (m_inStream->isOk())
            selectProcess(id);
        break;
    }
    case 0xc3:
    {
        int id;
        m_inStream->readArrayGeneric(&id, 4, 1);
        if (m_inStream->isOk())
            deselectProcess(id);
        break;
    }
    }
}
}   // namespace f4m_141a77770

// @f4 0x141a77810
// hkServerProcessHandler::registerProcess   hkserverprocesshandler.cpp:164
namespace f4m_141a77820 {
struct hkResult
{
    int m_enum;
};

namespace hkString
{
    int strLen(const char* s);
}

class hkOArchive
{
public:
    int writeRaw(const void* buf, int nbytes);
};
void hkOArchive_write8u(hkOArchive* a, unsigned char v);
void hkOArchive_write16u(hkOArchive* a, unsigned short v);
void hkOArchive_write32(hkOArchive* a, unsigned int v);

class hkServerProcessHandler
{
public:
    virtual void slot0();
    virtual hkResult registerProcess(const char* name, int id);

    char pad08[0x18];
    hkOArchive* m_outStream;    // 0x20
};

// src: PC_PDB_2019 0x141a77820
hkResult hkServerProcessHandler::registerProcess(const char* name, int id)
{
    int len = hkString::strLen(name);
    if (len > 0xffff)
        len = 0xffff;
    hkOArchive_write32(m_outStream, len + 7);
    hkOArchive_write8u(m_outStream, 0xc0);
    hkOArchive_write32(m_outStream, id);
    hkOArchive_write16u(m_outStream, (unsigned short)len);
    m_outStream->writeRaw(name, len);
    hkResult r;
    r.m_enum = 0;
    return r;
}
}   // namespace f4m_141a77820

// @f4 0x141a778c0
// hkServerProcessHandler::selectProcess   hkserverprocesshandler.cpp:198
namespace f4m_141a778d0 {
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint64_t);

uint32_t * hkServerProcessHandler_selectProcess(int64_t argument1,uint32_t *argument2,uint32_t argument3)
{
  hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(5));
  hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint8_t)(0xc1));
  hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(argument3));
  *argument2 = 0;
  return argument2;
}
}   // namespace f4m_141a778d0

// @f4 0x141a77920
// hkServerProcessHandler::createProcess   hkserverprocesshandler.cpp:80
namespace f4m_141a77930 {
struct hkResult_141a77930 {
    int m_enum;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, uint32_t itemSize);
extern "C" uint8_t hkContainerHeapAllocator_s_alloc;
struct hkArrayPtr_141a77930 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(void* const& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(void*));
        m_data[m_size++] = e;
    }
};

struct hkObjectBase_141a77930 {
    virtual void unk00_141a77930();
    uint64_t unk08;
};

struct hkHandlerBase_141a77930 {
    virtual void unk00_141a77930();
    virtual void unk08_141a77930();
    virtual void unk10_141a77930();
    virtual void unk18_141a77930();
    virtual void unk20_141a77930();
    virtual void unk28_141a77930();
    virtual void dispatch_141a77930(uint32_t* info, uint32_t tag);
    virtual hkResult_141a77930 createProcess(int id);
};

struct hkProcessBase_141a77930 {
    virtual void unk00_141a77930();
    void* unk08;
    void* value18;
    void* value20;
    void* value28;
    uint64_t unk28;
};

struct hkCommandRouter_141a77930 {
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

struct hkServerProcessHandler_141a77930 : public hkObjectBase_141a77930, public hkHandlerBase_141a77930, public hkProcessBase_141a77930 {
    virtual hkResult_141a77930 createProcess(int id);

    hkCommandRouter_141a77930 m_commandRouter;
    hkArrayPtr_141a77930 m_processList;
    uint64_t m_contexts;
};

struct NewObject_141a77930 {
    virtual void unk00_141a77930();
    virtual void unk08_141a77930();
    virtual void unk10_141a77930();
    virtual void unk18_141a77930();
    virtual void unk20_141a77930();
    virtual void unk28_141a77930();
    virtual void finalize_141a77930();

    void* unk08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
};

extern "C" {
extern void* hkSingleton_s_instance;
int hkServerProcessHandler_findProcessByTag(hkServerProcessHandler_141a77930* handler, uint32_t tag);
void* hkProcessFactory_createProcess(void* global, uint32_t tag, void* field);
void hkCommandRouter_registerProcess(void* state, void* object);
}

// src: PC_PDB_2019 0x141a77930
hkResult_141a77930 hkServerProcessHandler_141a77930::createProcess(int id)
{
    hkResult_141a77930 status;

    if (hkServerProcessHandler_findProcessByTag(this, id) >= 0) {
        status.m_enum = 0;
        return status;
    }

    void* storage = hkProcessFactory_createProcess(hkSingleton_s_instance, id, &m_contexts);

    if (storage != 0) {
        NewObject_141a77930* created = (NewObject_141a77930*)storage;
        created->field10 = value18;
        created->field18 = value20;
        void* owner = 0;
        if (this) owner = static_cast<hkHandlerBase_141a77930*>(this);
        created->field28 = owner;
        created->field20 = value28;

        m_processList.pushBack(created);

        hkCommandRouter_registerProcess(&m_commandRouter, created);
        created->finalize_141a77930();

        uint32_t info;
        dispatch_141a77930(&info, id);

        status.m_enum = 0;
    } else {
        status.m_enum = 1;
    }
    return status;
}
}   // namespace f4m_141a77930

// @f4 0x141a77a30
// hkServerProcessHandler::deleteProcess   hkserverprocesshandler.cpp:119
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141a77a40 {
// src: PC_PDB_2019 0x141a77a40

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

#define HK_FORCE_INLINE __forceinline

typedef unsigned long long hkUint64;

namespace hkMemUtil {
    // Copies one SIZE-byte element.
    template <unsigned int SIZE, unsigned int ALIGN>
    HK_FORCE_INLINE void memCpyOneAligned(void* dst, const void* src) {
        for (unsigned int i = 0; i < SIZE / sizeof(hkUint64); ++i) {
            static_cast<hkUint64*>(dst)[i] = static_cast<const hkUint64*>(src)[i];
        }
    }
}

struct hkContainerHeapAllocator {};

template <class T>
class hkArrayBase {
public:
    // Removes the element at index by moving the last element into its place (order not kept).
    HK_FORCE_INLINE void removeAt(int index) {
        m_size--;
        if (m_size != index) {
            hkMemUtil::memCpyOneAligned<sizeof(T), sizeof(T)>(m_data + index, m_data + m_size);
        }
    }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

class hkProcessContext;

class hkProcess {
public:
    virtual ~hkProcess();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
};

class hkProcessHandler {
public:
    virtual ~hkProcessHandler();
    virtual hkResult createProcess(int tag) = 0;
    virtual hkResult deleteProcess(int tag) = 0;
};

class hkCommandRouter {
public:
    void unregisterProcess(hkProcess* p);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess {
public:
    virtual hkResult createProcess(int tag);
    virtual hkResult deleteProcess(int id);

protected:
    int findProcessByTag(int tag);

public:
    hkCommandRouter m_commandRouter;
    hkArray<hkProcess*, hkContainerHeapAllocator> m_processList;
    hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
};

// Removes the process with the given tag from the process list and the command router, then deletes it.
hkResult hkServerProcessHandler::deleteProcess(int id) {
    int index = findProcessByTag(id);
    if (index >= 0) {
        hkProcess* p = m_processList[index];
        m_processList.removeAt(index);
        m_commandRouter.unregisterProcess(p);
        if (p) {
            delete p;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141a77a40
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a77ae0
// hkServerProcessHandler::getProcessByName   hkserverprocesshandler.cpp:136
namespace f4m_141a77af0 {
typedef uint64_t (*Callback0R)(void);
extern uint64_t hkServerProcessHandler_findProcessByTag(uint64_t, uint32_t);

uint64_t hkServerProcessHandler_getProcessByName(int64_t *argument1)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 0x10)))());
  if (value1 != -1) {
    value1 = (int)hkServerProcessHandler_findProcessByTag((uint64_t)(argument1 + -2), (uint32_t)(value1));
    if (value1 != -1) {
      return *(uint64_t *)(argument1[0xc] + (int64_t)value1 * 8);
    }
  }
  return 0;
}
}   // namespace f4m_141a77af0

// @f4 0x141a77b30
// hkServerProcessHandler::getProcessesByType   hkserverprocesshandler.cpp:151
namespace f4m_141a77b40 {
class hkProcess;
class hkProcessContext;

// Havok 2014.1 hkCommandRouter.h
class hkCommandRouter : public hkReferencedObject
{
	protected:
		hkPointerMultiMap< hkUint8, hkProcess* > m_commandMap;
		bool m_haveClientVersion;
};

// Havok 2014.1 hkProcessHandler.h
class hkProcessHandler
{
	public:
		virtual ~hkProcessHandler() {}
		virtual hkResult registerProcess(const char* name, int id) = 0;
		virtual int getProcessId(const char* name) = 0;
		virtual const char* getProcessName( int id ) = 0;
		virtual hkProcess* getProcessByName( const char* name ) = 0;
		virtual void getProcessesByType( int type, hkArray<hkProcess*>& processes ) = 0;
		virtual hkResult selectProcess(int id) = 0;
		virtual hkResult createProcess(int id) = 0;
		virtual hkResult deleteProcess(int id) = 0;
};

class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;

// Havok 2014.1 hkProcess.h
class hkProcess
{
	public:
		enum ProcessType
		{
			HK_PROCESS_TYPE_UNKNOWN = -1,
		};
		virtual ~hkProcess() {}
		virtual int getProcessTag() = 0;
		virtual ProcessType getType() const { return HK_PROCESS_TYPE_UNKNOWN; }

		hkBool m_selectable;
		hkDisplaySerializeIStream* m_inStream;
		hkDisplaySerializeOStream* m_outStream;
		hkDebugDisplayHandler* m_displayHandler;
		hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkServerProcessHandler.h
class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
	public:
		virtual hkResult registerProcess(const char* name, int tag);
		virtual hkResult selectProcess(int tag);
		virtual hkResult createProcess(int tag);
		virtual hkResult deleteProcess(int tag);
		virtual int getProcessId(const char* name);
		virtual const char* getProcessName( int tag );
		virtual hkProcess* getProcessByName( const char* name );
		virtual void getProcessesByType( int type, hkArray<hkProcess*>& processes );
		virtual int getProcessTag();

	protected:
		hkCommandRouter m_commandRouter;
		hkArray<hkProcess*> m_processList;
		hkArray<hkProcessContext*> m_contexts;
};

// src: PC_PDB_2019 0x141a77b40
void hkServerProcessHandler::getProcessesByType( int type, hkArray<hkProcess*>& processes )
{
	processes.clear();
	for (int i = 0; i < m_processList.getSize(); ++i)
	{
		if ( m_processList[i]->getType() == type )
		{
			processes.pushBack( m_processList[i] );
		}
	}
}
}   // namespace f4m_141a77b40

// @f4 0x141a77be0
// hkServerProcessHandler::step   hkserverprocesshandler.cpp:210
namespace f4m_141a77bf0 {
class hkDisplaySerializeIStream;

class hkBool {
public:
    hkBool();
    hkBool(const hkBool& other);
    unsigned char m_value;
};

class hkCommandRouter {
public:
    hkBool consumeCommands(hkDisplaySerializeIStream* stream);
};

class hkProcessBase {
public:
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual void f4() = 0;
    virtual void f5() = 0;
    virtual void f6() = 0;
    virtual void step(float frameTimeInMs) = 0;
};

struct ProcessList {
    hkProcessBase** m_data;
    int m_size;
    int m_capacity;
};

class DelegateBase {
public:
    virtual void g0() {}
    virtual void g1() {}
    virtual void g2() {}
    virtual void g3() {}
    virtual void g4() {}
    virtual void g5() {}
    virtual void g6() {}
    virtual void step(float frameTimeInMs) {}
};

struct DelegateHolder {
    char m_pad[0x10];
    DelegateBase m_base;
    char m_rest[0x30];
};

struct Handler {
    char m_pad0[0x10];
    hkDisplaySerializeIStream* m_stream;
    char m_pad18[8];
    char* m_delegateField;
    char m_pad28[8];
    hkCommandRouter m_router;
    char m_pad31[0x27];
    ProcessList m_processes;
    char m_pad68[0x10];
};

void hkServerProcessHandler_step(Handler* self, float frameTimeInMs)
{
    int count = self->m_processes.m_size - 1;
    for (int i = count; i >= 0; --i)
        self->m_processes.m_data[i]->step(frameTimeInMs);

    if (self->m_stream)
        self->m_router.consumeCommands(self->m_stream);

    DelegateHolder* holder = self->m_delegateField
        ? reinterpret_cast<DelegateHolder*>(self->m_delegateField - 0x40)
        : 0;
    holder->m_base.step(frameTimeInMs);
}
}   // namespace f4m_141a77bf0

// @f4 0x141a77c70
// hkServerProcessHandler::registerAllAvailableProcesss   hkserverprocesshandler.cpp:184
namespace f4m_141a77c80 {
struct hkResult
{
    int m_enum;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    char pad08[8];
};

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler();
    virtual hkResult registerProcess(const char* name, int id);
};

class hkProcess
{
public:
    virtual ~hkProcess();
    char pad08[0x10];
};

struct hkProcessFactoryEntry
{
    const char* m_name;
    char pad[0x10];
};

struct hkProcessFactory
{
    char pad[0x18];
    hkProcessFactoryEntry* m_entries;
    int m_size;
};

extern hkProcessFactory* hkSingleton_s_instance;

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    char pad30[0x70 - 0x30];
    hkResult registerAllAvailableProcesss();
};

// src: PC_PDB_2019 0x141a77c80
hkResult hkServerProcessHandler::registerAllAvailableProcesss()
{
    hkProcessFactory* factory = hkSingleton_s_instance;
    for (int i = 0; i < factory->m_size; i++)
    {
        registerProcess((const char*)((uintptr_t)factory->m_entries[i].m_name & ~(uintptr_t)1), i);
    }
    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace f4m_141a77c80

// @f4 0x141a77d00
// hkServerProcessHandler::findProcessByTag   hkserverprocesshandler.cpp:108
namespace f4m_141a77d10 {
struct Item_141a77d10 {
    virtual int unk00();
    virtual int unk08();
};

struct ItemList_141a77d10 {
    uint8_t unk00[0x70];
    Item_141a77d10** items;
    int32_t count;
};

int hkServerProcessHandler_findProcessByTag(ItemList_141a77d10* list, int id)
{
    int64_t count = list->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        do {
            Item_141a77d10* item = list->items[i];
            if (item->unk08() == id)
                return index;
            ++i;
            ++index;
        } while (i < count);
    }
    return -1;
}
}   // namespace f4m_141a77d10

// @f4 0x141a77d70
// hkMemoryAllocator::_bufAlloc<hkProcessContext *>   hkmemoryallocator.h:187
namespace f4m_141a77d80 {
struct Allocator_141a77d80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc(Allocator_141a77d80* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141a77d80

// @f4 0x141a77df0
// hkPointerMultiMap<unsigned char,hkProcess *>::hkPointerMultiMap<unsigned char,hkProcess *>   hkpointermultimap.h:78
namespace f4m_141a77e00 {
void hkMultiMap_ctor(void*);

void* hkPointerMultiMap_ctor(void* apArg1)
{
    hkMultiMap_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141a77e00

// @f4 0x141a77e10
// hkCommandRouter::hkCommandRouter
namespace f4m_141a77e20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e00358[];
void hkMultiMap_ctor(void*);

void* hkCommandRouter_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e00358;
    hkMultiMap_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141a77e20

// @f4 0x141a77e60
// hkCommandRouter::~hkCommandRouter
namespace f4m_141a77e70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void hkMultiMap_dtor(void*);

void* hkCommandRouter_dtor(Object* apArg1)
{
    hkMultiMap_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a77e70

// @f4 0x141a77ea0
// hkDisplaySerializeIStream::operator new   hkdisplayserializeistream.h:26
namespace f4m_141a77eb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 1 allocates a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

// src: PC_PDB_2019 (class)
class hkDisplaySerializeOStream {
public:
    static void* operator new(size_t nbytes);
};

// The class allocator: blocks come from the heap of the calling thread's router.
// src: PC_PDB_2019 0x141a77eb0
void* hkDisplaySerializeOStream::operator new(size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141a77eb0

// @f4 0x141a77ed0
// hkDisplaySerializeOStream::operator new   hkdisplayserializeostream.h:27
namespace f4m_141a77ee0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplaySerializeOStream_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a77ee0

// @f4 0x141a77f00
// hkServerDebugDisplayHandler::operator new   hkserverdebugdisplayhandler.h:20
namespace f4m_141a77f10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkServerDebugDisplayHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a77f10

// @f4 0x141a77f30
// hkCommandRouter::operator delete   hkcommandrouter.h:21
namespace f4m_141a77f40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkCommandRouter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a77f40

// @f4 0x141a77f80
// hkServerProcessHandler::operator delete   hkserverprocesshandler.h:31
namespace f4m_141a77f90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkServerProcessHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a77f90

// @f4 0x141a77fd0
// hkArray<hkProcessContext *,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141a77fe0 {
struct hkMemoryAllocator_141a77fe0 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141a77fe0 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141a77fe0& operator=(const hkArray_141a77fe0& a);
};

// src: PC_PDB_2019 0x141a77fe0
hkArray_141a77fe0& hkArray_141a77fe0::operator=(const hkArray_141a77fe0& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141a77fe0*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141a77fe0*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141a77fe0

// @f4 0x141a780b0
// hkCommandRouter::`scalar deleting destructor'
namespace f4m_141a780c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

class hkMemoryAllocator_141a780c0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_141a780c0
{
    char pad00[0x58];
    hkMemoryAllocator_141a780c0* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject_141a780c0 : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject_141a780c0* object = static_cast<hkReferencedObject_141a780c0*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_141a780c0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

class hkMultiMap_FUN_1419ea400
{
public:
    ~hkMultiMap_FUN_1419ea400() throw();
    void* storage[2];
};

// src: PC_PDB_2019 0x141a780c0
class hkCommandRouter : public hkReferencedObject_141a780c0
{
public:
    void* hkCommandRouter_scalar_deleting_destructor(uint32_t flags);
    hkMultiMap_FUN_1419ea400 m_commandMap;   // 0x10
    bool m_haveClientVersion;                // 0x20
};

void* hkCommandRouter::hkCommandRouter_scalar_deleting_destructor(uint32_t flags)
{
    m_commandMap.~hkMultiMap_FUN_1419ea400();
    this->hkReferencedObject_141a780c0::~hkReferencedObject_141a780c0();
    if (flags & 1)
        operator delete(this, sizeof(hkCommandRouter));
    return this;
}
}   // namespace f4m_141a780c0

// @f4 0x141a78120
// hkProcessHandler::`scalar deleting destructor'
namespace f4m_141a78130 {
void op_delete(void *object);

extern void *DAT_142e00388;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkProcessHandler_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142e00388;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_141a78130

// @f4 0x141a78150
// hkServerProcessHandler::`scalar deleting destructor'
namespace f4m_141a78160 {
// src: PC_PDB_2019 0x141a78160
// Tears the server process handler down, then gives its block back to the heap allocator
// owned by the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);              // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);   // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkServerProcessHandler;

void* hkServerProcessHandler_scalar_deleting_destructor(hkServerProcessHandler* self, unsigned int flags);

class hkServerProcessHandler
{
    friend void* hkServerProcessHandler_scalar_deleting_destructor(hkServerProcessHandler* self, unsigned int flags);

public:
    // The reference count and, above it, the size the object was allocated with.
    unsigned short m_refCount;   // +0x08
    unsigned short m_memSize;    // +0x0a

    virtual ~hkServerProcessHandler();

protected:
    char m_baseTail[0x84];
};

void* hkServerProcessHandler_scalar_deleting_destructor(hkServerProcessHandler* self, unsigned int flags)
{
    self->hkServerProcessHandler::~hkServerProcessHandler();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkServerProcessHandler);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace f4m_141a78160

// @f4 0x141a781b0
// hkArrayBase<hkProcess *>::_pushBack   hkarray.inl:274
namespace f4m_141a781c0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkProcess;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a781c0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkProcess*>::_pushBack(hkMemoryAllocator& alloc, hkProcess* const& t);
}   // namespace f4m_141a781c0

// @f4 0x141a78230
// hkArrayBase<hkProcessContext *>::copyFromArray   hkarray.inl:119
namespace f4m_141a78240 {
// src: PC_PDB_2019 0x141a78240

struct hkMemoryAllocator_141a78240 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a78240 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141a78240* target_141a78240(hkArrayBase_141a78240* self, hkMemoryAllocator_141a78240& alloc, const hkArrayBase_141a78240& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141a78240

// @f4 0x141a782f0
// hkServerProcessHandler::getProcessId   hkserverprocesshandler.h:50
namespace f4m_141a78300 {
extern void* hkSingleton_s_instance;
void hkProcessFactory_getProcessId(void*);

void hkServerProcessHandler_getProcessId()
{
    hkProcessFactory_getProcessId(hkSingleton_s_instance);
}
}   // namespace f4m_141a78300

// @f4 0x141a78300
// hkServerProcessHandler::getProcessName   hkserverprocesshandler.h:51
namespace f4m_141a78310 {
extern void* hkSingleton_s_instance;
void hkProcessFactory_getProcessName(void*);

void hkServerProcessHandler_getProcessName()
{
    hkProcessFactory_getProcessName(hkSingleton_s_instance);
}
}   // namespace f4m_141a78310

// @f4 0x141a78310
// hkServerProcessHandler::getProcessTag   hkserverprocesshandler.h:59
namespace f4m_141a78320 {
extern int hkServerProcessHandler_m_tag;

class hkServerProcessHandler {
public:
    virtual int getProcessTag();
};

// src: PC_PDB_2019 0x141a78320
int hkServerProcessHandler::getProcessTag() {
    return hkServerProcessHandler_m_tag;
}
}   // namespace f4m_141a78320

// @f4 0x141a78320
// hkArray<hkProcess *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a78330 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141a78330
