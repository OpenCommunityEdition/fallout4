#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401d4fd0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1401d4fe0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401d4fe0

// @f4 0x1401d5030
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1401d5040 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401d5040;

class Checker_1401d5040 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401d5040* a_item);  // 20
};

struct Callback_1401d5040 {
    bool*              result;   // 00
    Checker_1401d5040* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1401d5040* a_item);
};

uint32_t Callback_1401d5040::lambda_8070c6ed_op_call(void* a_key, Item_1401d5040* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401d5040

// @f4 0x1401d5070
// JetpackUtils::GetJetpackThrustSound   jetpackutils.cpp:30
namespace f4m_1401d5080 {
extern void* DAT_1458d55b8;

void* JetpackUtils_GetJetpackThrustSound()
{
    return DAT_1458d55b8;
}
}   // namespace f4m_1401d5080

// @f4 0x1401d5080
// JetpackUtils::GetActionJetpack   jetpackutils.cpp:34
namespace f4m_1401d5090 {
struct UnknownData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

extern UnknownData* DAT_1458d55f0;

UnknownData* JetpackUtils_GetActionJetpack()
{
    UnknownData* object = DAT_1458d55f0;
    if (object != NULL && object->unknown01a == 6)
        return object;
    return NULL;
}
}   // namespace f4m_1401d5090

// @f4 0x1401d50a0
// JetpackUtils::GetActionPostJetpack   jetpackutils.cpp:38
namespace f4m_1401d50b0 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 6)
class BGSAction;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458d5628;

namespace JetpackUtils {

// The default object's form when it is a BGSAction, else null.  src: modding community (Buffout 4 PDB)
BGSAction* GetActionPostJetpack()
{
    TESForm* form = DAT_1458d5628;
    if (form && form->formType == 6) {
        return reinterpret_cast<BGSAction*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401d50b0

// @f4 0x1429b23f0
// `dynamic initializer for 'ActionJetpackDO_SC''   jetpackutils.cpp:25
namespace f4m_1429b2400 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t count, void* data);
int atexit_f(void* destructor);

extern unsigned char ActionJetpackDO_SC_f[];
extern unsigned char DAT_142c5f2e8[];
extern unsigned char destroy_ActionJetpackDO_SC[];

void init_ActionJetpackDO_SC()
{
    BGSDefaultObject_ctor(ActionJetpackDO_SC_f, "ActionJetpack_DO", 6, DAT_142c5f2e8);
    atexit_f(destroy_ActionJetpackDO_SC);
}
}   // namespace f4m_1429b2400

// @f4 0x1429b2430
// `dynamic initializer for 'ActionPostJetpackDO_SC''   jetpackutils.cpp:26
namespace f4m_1429b2440 {
extern unsigned char ActionPostJetpackDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionPostJetpackDO_SC();

void init_ActionPostJetpackDO_SC()
{
    BGSDefaultObject_ctor(ActionPostJetpackDO_SC_f, "ActionPostJetpack_DO", 6, "The action to get called after the actor's jumpjets cut out but they are still rising upwards");
    atexit_f(destroy_ActionPostJetpackDO_SC);
}
}   // namespace f4m_1429b2440

// @f4 0x1429b2470
// `dynamic initializer for 'JetpackThrustSoundDO_SC''   jetpackutils.cpp:24
namespace f4m_1429b2480 {
extern unsigned char JetpackThrustSoundDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_JetpackThrustSoundDO_SC();

void init_JetpackThrustSoundDO_SC()
{
    BGSDefaultObject_ctor(JetpackThrustSoundDO_SC_f, "JetpackThrustSound_DO", 0x84, "Sound played when the power armor jetpack is being fired");
    atexit_f(destroy_JetpackThrustSoundDO_SC);
}
}   // namespace f4m_1429b2480

// @f4 0x142b5aaa0
// `dynamic atexit destructor for 'ActionJetpackDO_SC''
namespace f4m_142b5aab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionJetpackDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionJetpackDO_SC_2() { BGSDefaultObject_dtor(&ActionJetpackDO_SC_f); }
}   // namespace f4m_142b5aab0

// @f4 0x142b5aab0
// `dynamic atexit destructor for 'ActionPostJetpackDO_SC''
namespace f4m_142b5aac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionPostJetpackDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionPostJetpackDO_SC() { BGSDefaultObject_dtor(&ActionPostJetpackDO_SC_f); }
}   // namespace f4m_142b5aac0

// @f4 0x142b5aac0
// `dynamic atexit destructor for 'JetpackThrustSoundDO_SC''
namespace f4m_142b5aad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JetpackThrustSoundDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_JetpackThrustSoundDO_SC() { BGSDefaultObject_dtor(&JetpackThrustSoundDO_SC_f); }
}   // namespace f4m_142b5aad0
