#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include <atomic>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x1412e9330
// <lambda_b98602201d38392d9a69c8e6fd471ec2>::operator()   bgsgamescriptbroadcasteventmgr.cpp:97
namespace f4m_1412e9340 {
int BSStringT_SPrintF(uint8_t *, char *, uint64_t, uint64_t, ...);
uint8_t * BSFixedString_op_shift_left(uint8_t *, char *);

void lambda_b9860220_op_call(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } m_s418;

    m_s418.f1 = (char *)0x0;
    m_s418.f2 = 0;
    BSStringT_SPrintF(m_s418.f0,"Object with save ID 0x%016I64X is missing, discarding %s event registration", *(uint64_t *)*a1,*(uint64_t *)a1[1]);
    v1 = "";
    if (m_s418.f1 != (char *)0x0) {
        v1 = m_s418.f1;
    }
    BSFixedString_op_shift_left(a2,v1);
    return;
}
}   // namespace f4m_1412e9340

// @f4 0x1412e9a10
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_b98602201d38392d9a69c8e6fd471ec2> >   bsscriptivirtualmachine.h:537
namespace f4m_1412e9a20 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8e6f0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8e6f0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412e9a20

// @f4 0x1412e9ae0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b98602201d38392d9a69c8e6fd471ec2> >::CachedErrorMessageImpl<<lambda_b98602201d38392d9a69c8e6fd471ec2> >   bsscripterrorlogger.h:159
namespace f4m_1412e9af0 {
extern char DAT_142d8e6f0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8e6f0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412e9af0

// @f4 0x1412e9c00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >::~CachedErrorMessageImpl<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >
namespace f4m_1412e9c10 {
extern "C" void BSFixedString_dtor(void* p);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* p);

// BSScript::ICachedErrorMessage // src: PDB 1.10.155
struct CachedErrorMessageBase {
    void* vftable;
    __int64 refCount;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda_c45d90f3f35e188aaed57e7a51a3a7da> // src: PDB 1.10.155
struct CachedErrorMessageImpl {
    CachedErrorMessageBase base;
    char sCachedValue[8];
};

// BSScript::Internal::CachedErrorMessageImpl<lambda_c45d90f3f35e188aaed57e7a51a3a7da>::~CachedErrorMessageImpl() // src: PDB 1.10.155
void Internal_CachedErrorMessageImpl_dtor_2(CachedErrorMessageImpl* self)
{
    BSFixedString_dtor(&self->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(self);
}
}   // namespace f4m_1412e9c10

// @f4 0x1412e9e10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >::`scalar deleting destructor'
namespace f4m_1412e9e20 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412e9e20 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412e9e20* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412e9e20* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412e9e20* CachedErrorMessageImpl1412e9e20::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412e9e20

// @f4 0x1412ea090
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b98602201d38392d9a69c8e6fd471ec2> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1412ea0a0 {
struct BSFixedString_1412ea0a0 {
    const char* data;
    bool operator==(const BSFixedString_1412ea0a0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1412ea0a0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d8e670[];
    void QEmptyString_2_destroy_empty();
    int atexit(void (*fn)());
    BSFixedString_1412ea0a0* BSFixedString_ctor_2(BSFixedString_1412ea0a0* self, const char* s);
    void BSStringT_SPrintF(void* buf, const char* fmt, const char* a, const char* b);
    BSFixedString_1412ea0a0* BSFixedString_op_shift_left(BSFixedString_1412ea0a0* self, const char* s);
    BSFixedString_1412ea0a0* BSFixedString_op_assign(BSFixedString_1412ea0a0* self, const BSFixedString_1412ea0a0& rhs);
}

struct BSStringT_1412ea0a0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_1412ea0a0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct Pair_1412ea0a0 {
    const char** a;
    const char** b;
};

struct CachedErrorMessageImpl_1412ea0a0 {
    void* vtbl;
    Pair_1412ea0a0* pPair;
    BSFixedString_1412ea0a0 cachedMsg;
    void GetErrorMsg(BSFixedString_1412ea0a0* arMessage) const;
};

// Formats and caches the two-part error message string on first query.
// src: PC_PDB_2019 0x1412ea0a0
void CachedErrorMessageImpl_1412ea0a0::GetErrorMsg(BSFixedString_1412ea0a0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    if (cachedMsg == DAT_1458d4170) {
        Pair_1412ea0a0* s = pPair;
        {
            BSStringT_1412ea0a0 b;
            BSStringT_SPrintF(&b, DAT_142d8e670, *s->a, *s->b);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_1412ea0a0*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_1412ea0a0
