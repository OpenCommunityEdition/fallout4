#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1418e9e90
// hkDebugDisplayProcess::hkDebugDisplayProcess   hkdebugdisplayprocess.cpp:33
namespace f4m_1418e9ea0 {
extern int hkDebugDisplayProcess_m_tag;
extern void* hkSingleton_s_instance;

extern void* DAT_142dd4090;
extern void* DAT_142dd40b8;
extern void* DAT_142dd4108;

void hkDebugDisplayProcess_registerProcess();
void hkDebugDisplay_addDebugDisplayHandler(void* list, void* item);

struct Object_1418e9ea0
{
    void* vtable0;              
    uint32_t unk08;             
    uint32_t unk0c;
    void* vtable10;             
    uint8_t unk18;              
    uint8_t unk19[0x27];
    void* vtable40;             
};

Object_1418e9ea0* hkDebugDisplayProcess_ctor(Object_1418e9ea0* object)
{
    object->unk08 = 0xffff0001;
    object->unk18 = 1;
    object->vtable0 = &DAT_142dd4090;
    object->vtable10 = &DAT_142dd40b8;
    object->vtable40 = &DAT_142dd4108;

    if (hkDebugDisplayProcess_m_tag == 0)
        hkDebugDisplayProcess_registerProcess();

    hkDebugDisplay_addDebugDisplayHandler(hkSingleton_s_instance, &object->vtable40);
    return object;
}
}   // namespace f4m_1418e9ea0

// @f4 0x1418e9f70
// hkDebugDisplayProcess::create   hkdebugdisplayprocess.cpp:27
namespace f4m_1418e9f80 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkDebugDisplayProcess_ctor(uint64_t);

int64_t hkDebugDisplayProcess_create(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value1 != 0) {
    value1 = hkDebugDisplayProcess_ctor((uint64_t)(value1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_1418e9f80

// @f4 0x1418e9ff0
// hkDebugDisplayProcess::addGeometry   hkdebugdisplayprocess.cpp:52
namespace f4m_1418ea000 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*, void*, void*, void*, int, void*, int);
};


void* hkDebugDisplayProcess_addGeometry(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, void* apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf1(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, 0);
    return apArg2;
}
}   // namespace f4m_1418ea000

// @f4 0x1418ea210
// hkDebugDisplayProcess::removeGeometry   hkdebugdisplayprocess.cpp:108
namespace f4m_1418ea220 {
// src: PC_PDB_2019 0x1418ea220

extern int hkDebugDisplayProcess_m_tag;

struct hkDebugDisplayTarget
{
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, int context, unsigned __int64 shapeIdHint);
};

// The part of hkDebugDisplayProcess that holds the display pointer, just before the handler base.
struct hkDebugDisplayProcessCore
{
	hkDebugDisplayTarget* m_display;
	int m_unk08;
	int m_unk0c;
};

struct hkDebugDisplayHandler
{
	virtual void handler00();
	virtual void handler01();
	virtual void handler02();
	virtual void handler03();
	virtual void handler04();
	virtual void handler05();
	virtual void handler06();
	virtual void handler07();
	virtual void handler08();
	virtual void handler09();
	virtual void handler10();
	virtual void handler11();
	virtual void handler12();
	virtual void handler13();
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData);
};

class hkDebugDisplayProcess : public hkDebugDisplayHandler
{
public:
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData);
};

unsigned __int64 hkDebugDisplayProcess::removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData)
{
	hkDebugDisplayProcessCore* owner = (hkDebugDisplayProcessCore*)((char*)this - 0x10);
	owner->m_display->removeGeometry(id, tag, hkDebugDisplayProcess_m_tag, shapeData);
	return id;
}
}   // namespace f4m_1418ea220

// @f4 0x1418ea774
// ??_EhkDebugDisplayProcess@@WBA@EAAPEAXI@Z
namespace f4m_1418ea784 {
struct hkDebugDisplayProcessPrimaryBase_1418ea784 {
    virtual ~hkDebugDisplayProcessPrimaryBase_1418ea784();
    char pad[0x8];
};

struct hkDebugDisplayProcessSecondaryBase_1418ea784 {
    virtual ~hkDebugDisplayProcessSecondaryBase_1418ea784();
};

class hkDebugDisplayProcess : public hkDebugDisplayProcessPrimaryBase_1418ea784, public hkDebugDisplayProcessSecondaryBase_1418ea784 {
public:
    // src: RTTI 0x1418ea784
    virtual ~hkDebugDisplayProcess();
};


template <class T>
void InstantiateVtable_1418ea784() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1418ea784<hkDebugDisplayProcess>();
}   // namespace f4m_1418ea784

// @f4 0x1418ea780
// ??_EhkDebugDisplayProcess@@WEA@EAAPEAXI@Z
namespace f4m_1418ea790 {
// src: PC_PDB_2019 0x1418ea790
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
    virtual void getConsumableCommands(unsigned char*& commands, int& numCommands);

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

// src: RTTI hkDebugDisplayProcess
class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayProcess();
    void operator delete(void* object, size_t size);
};

// src: RTTI hkDebugDisplayProcess, deleting destructor for the display handler base
hkDebugDisplayProcess::~hkDebugDisplayProcess()
{
}
}   // namespace f4m_1418ea790

// @f4 0x1418ea930
// hkProcess::isOk   hkprocess.h:74
namespace f4m_1418ea940 {
class hkBool {
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class hkOArchive {
public:
    hkBool isOk() const;
};

class hkDisplaySerializeIStream;

class hkDisplaySerializeOStream : public hkOArchive {
};

class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess {
public:
    virtual ~hkProcess();
    virtual bool isOk();

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

// The process is usable while it has an output stream that is still good.
// src: PC_PDB_2019 0x1418ea940
bool hkProcess::isOk()
{
    return m_outStream && m_outStream->isOk();
}
}   // namespace f4m_1418ea940
