#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include <utility>
#include <new>
#include "TESForm.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x14144d410
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14144d420 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14144d420

// @f4 0x14144d430
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14144d440 {
// An intrusive handle whose first word holds the controlled object, or null when empty.
struct RefHandle {
    void* object;
};

struct HandleOwner {
    RefHandle* pending;   // offset 0
    RefHandle* current;   // offset 8
};

// BSTSmartPointerPrivate::IfHelperDummy — the error callback installed in handles.  src: string in executable
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*NotifyFn)();

bool lambda_3763db3e_op_call(HandleOwner* owner, RefHandle* other)
{
    NotifyFn otherFn = &BSTSmartPointerPrivate_IfHelperDummy;
    NotifyFn pendingFn = otherFn;
    if (!owner->pending->object)
        pendingFn = nullptr;
    if (!other->object)
        otherFn = nullptr;
    if (otherFn == pendingFn)
        owner->current->object = other;
    return owner->current->object == nullptr;
}
}   // namespace f4m_14144d440

// @f4 0x14144d610
// GameScript::`anonymous namespace'::latentMem_Sound_PlayAndWait   bgsbgssounddescriptorformbindings.cpp:67
namespace f4m_14144d620 {
// src: PC_PDB_2019 0x14144d620

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    void* data;
};

class NiAVObject;
class BGSSoundDescriptorForm;
class TESForm;

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;

    virtual void d00();
    uint8_t unk_0008[0x18];
};

class TESObjectREFR {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D() const;

    uint8_t unk_0008[0xc8];
    NiPoint3 location;
};

class BSSoundHandle {
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    void SetObjectToFollow(NiAVObject* object) throw();
    bool Play() throw();

    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

class TESFormBase {
public:
    virtual void f00();
    uint8_t unk_0008[0x18];
};

class BGSSoundDescriptorForm : public TESFormBase, public BSISoundDescriptor {
public:
    uint8_t unk_0050[8];
};

class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3& position) const throw();
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance, unsigned int flags, BSISoundDescriptor::ExtraResolutionData* extra) throw();
};

namespace TESAudio {
bool SoundDistanceTest(const BGSSoundDescriptorForm& descriptor, const TESObjectREFR& source, const NiPoint3* position) throw();
}

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

}  // namespace Internal

namespace ErrorLogger {
enum Severity {
    kInfo,
    kWarning,
    kError,
    kFatal
};
}  // namespace ErrorLogger

enum Type {
    kType_None,
    kType_Object,
    kType_String,
    kType_Int,
    kType_Float,
    kType_Bool
};

class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    explicit TypeInfo(Type code) { raw = 0; value.type = code; }

    RawType GetRawType() const throw();

    union {
        uint64_t raw;
        struct {
            uint32_t type;
            uint32_t reserved;
        } value;
    };
};

class Variable {
public:
    Variable() : type(kType_None) { data = 0; }
    ~Variable() throw() { Cleanup(); }

    TypeInfo type;
    uint64_t data;

private:
    void Cleanup() throw();
};

class IVirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void SetReturn(unsigned int stackId, const Variable& value);
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void ReportError(const ICachedErrorMessage& message, unsigned int stackId, ErrorLogger::Severity severity);

    template <class T>
    void PostErrorToLogger(T& message, unsigned int stackId, ErrorLogger::Severity severity) const throw();
};

}  // namespace BSScript

namespace GameScript {
class SoundCallbackMgr {
public:
    bool WaitForSoundFinished(BSSoundHandle& handle, unsigned int stackId, BSScript::IVirtualMachine* vm) throw();
};
}

extern uint8_t DAT_143822a70;
extern GameScript::SoundCallbackMgr* DAT_145add0c8;
BSAudioManager* BSAudioManager_QInstance() throw();

namespace GameScript {
namespace {
bool latentMem_Sound_PlayAndWait(BSScript::IVirtualMachine* vm, unsigned int stackId, BGSSoundDescriptorForm* self, TESObjectREFR* source) throw()
{
    if (source) {
        NiAVObject* object3D = source->Get3D();
        if (object3D) {
            if (DAT_143822a70 && TESAudio::SoundDistanceTest(*self, *source, 0)) {
                BSSoundHandle handle;
                float distance = BSAudioManager_QInstance()->GetListenerDistance(source->location);
                BSAudioManager_QInstance()->GetSoundHandle(handle, *self, distance, 0x11, 0);
                handle.SetObjectToFollow(object3D);
                if (DAT_145add0c8->WaitForSoundFinished(handle, stackId, vm)) {
                    handle.Play();
                    return true;
                }
                vm->PostErrorToLogger("Failed to set up sound callback", stackId, BSScript::ErrorLogger::kError);
            }
        } else {
            vm->PostErrorToLogger("Object reference has no 3D", stackId, BSScript::ErrorLogger::kError);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Cannot play a sound from a None object");
        vm->ReportError(error, stackId, BSScript::ErrorLogger::kError);
    }
    {
        BSScript::Variable result;
        result.type = BSScript::TypeInfo(BSScript::kType_Bool);
        if (result.type.GetRawType() == BSScript::TypeInfo::kBool) {
            result.data = 0;
        }
        vm->SetReturn(stackId, result);
    }
    return true;
}
}
}
}   // namespace f4m_14144d620

// @f4 0x14144d800
// GameScript::`anonymous namespace'::st_Sound_StopInstance   bgsbgssounddescriptorformbindings.cpp:109
namespace f4m_14144d810 {
namespace BSScript {
class IVirtualMachine;
}

struct BSSoundHandle {
    uint32_t id;
    uint8_t field04;
    uint8_t field04_hi;
};

struct CachedErrorMessage {
    const void* const* vtable;
    const char* text;
};

extern const void* const DAT_142d8dce0[];
extern const char DAT_142db2298[];

void BSSoundHandle_Stop(BSSoundHandle* handle);
void BSFixedString_ctor(void* string);
void BSFixedString_dtor(void* string);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x14144d810
void st_Sound_StopInstance(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, unsigned int arg1)
{
    BSSoundHandle hsoundHandle;
    CachedErrorMessage error;
    void* message;

    if (arg1 != 0) {
        hsoundHandle.id = arg1;
        hsoundHandle.field04 = 0x0; hsoundHandle.field04_hi = 0x0;
        BSSoundHandle_Stop(&hsoundHandle);
        return;
    }

    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = DAT_142d8dce0;
    error.text = DAT_142db2298;
    message = reinterpret_cast<uint8_t*>(&error) + 0x10;
    BSFixedString_ctor(message);
    reinterpret_cast<void(__fastcall**)(void*, CachedErrorMessage*, unsigned int, unsigned int)>(
        *reinterpret_cast<void***>(apVM))[0x1e0 / 8](apVM, &error, auiStackID, 2);
    BSFixedString_dtor(message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}
}
}   // namespace f4m_14144d810

// @f4 0x14144d8a0
// GameScript::`anonymous namespace'::st_Sound_SetInstanceVolume   bgsbgssounddescriptorformbindings.cpp:126
namespace f4m_14144d8b0 {
namespace BSScript {
class IVirtualMachine {
public:
    void** vtable;
    unsigned char pad08[8];
};
}

extern "C" {

bool BSSoundHandle_SetVolume(void* handle, float volume);
void BSScript_ICachedErrorMessage_ctor(void* error);
void BSScript_ICachedErrorMessage_dtor(void* error);
void BSFixedString_ctor(void** str);
void BSFixedString_dtor(void** str);

}

extern const void* const DAT_142d8dce0[];
extern const char DAT_142db22c8[];

namespace GameScript {
namespace {

struct SoundHandle14144d8b0 {
    uint32_t handle;
    uint8_t pad04;
    uint8_t pad04_hi;
};

struct ErrorMessage14144d8b0 {
    const void* const* vtable;
    const char* text;
    void* message;
};

// src: PC_PDB_2019 0x14144d8b0
void st_Sound_SetInstanceVolume(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, unsigned int arg1, float arg2)
{
    unsigned int stackId = auiStackID;
    if (arg1 != 0) {
        SoundHandle14144d8b0 hsoundHandle;
        hsoundHandle.handle = arg1;
        hsoundHandle.pad04 = 0x0; hsoundHandle.pad04_hi = 0x0;
        BSSoundHandle_SetVolume(&hsoundHandle, arg2);
        return;
    }

    ErrorMessage14144d8b0 error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = DAT_142d8dce0;
    error.text = DAT_142db22c8;
    BSFixedString_ctor(&error.message);
    reinterpret_cast<void (*)(BSScript::IVirtualMachine*, ErrorMessage14144d8b0*, uint32_t, uint32_t)>(apVM->vtable[60])(apVM, &error, stackId, 2);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}

}
}
}   // namespace f4m_14144d8b0

// @f4 0x14144d950
// GameScript::BindBGSSoundDescriptorFormTypeToScript   bgsbgssounddescriptorformbindings.cpp:141
namespace f4m_14144d960 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 132 as "Sound".  src: STRING "Sound"
void GameScript_BindBGSSoundDescriptorFormTypeToScript(Holder* holder)
{
    holder->sink->Report(132, "Sound");
}
}   // namespace f4m_14144d960

// @f4 0x14144d970
// GameScript::BindBGSSoundDescriptorFormToScript   bgsbgssounddescriptorformbindings.cpp:148
namespace f4m_14144d980 {
class BGSSoundDescriptorForm;
class TESObjectREFR;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142db2498, DAT_142d9e608, DAT_142db2578;
extern void NF_util_NativeFunctionBase_ctor(NativeFunctionBase *, const char *, const char *,
                          bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
  void (*precedingMethods[27])();
  void (*bindNativeMethod)(PapyrusVM *, NativeFunctionBase *);
};
struct PapyrusVM {
  const VMDispatch *methods;
};

struct ParameterType {
  union TypeData {
    uintptr_t value;
    unsigned rawType;
  } data;

  ParameterType &operator=(const ParameterType &other) {
    data = other.data;
    return *this;
  }
  ParameterType() {}
  ParameterType(unsigned type) {
    data.value = 0;
    data.rawType = type;
  }
};
struct NativeParameter {
  const char *name;
  ParameterType type;
};

struct ParameterList {
  NativeParameter *entries;
  unsigned short parameterCount;
  unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool) throw();

namespace BSScript {
struct StaticFunctionTag;
}
enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
  int previous;

public:
  MemoryContext(int category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};

struct NativeFunctionBase {
  const NativeDispatch *dispatch;
  unsigned references;
  const char *functionName;
  const char *objectName;
  const char *stateName;
  ParameterType result;
  ParameterList parameters;
  bool isStatic;
  bool callableFromTasklets, isLatent;
  unsigned userFlags;
  const char *documentation;
  NativeFunctionBase() {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
  }
  static void operator delete(void *);
  NativeFunctionBase(const char *name, const char *object, bool isStatic,
                     unsigned arity) throw() {
    NF_util_NativeFunctionBase_ctor(this, name, object, isStatic, arity);
  }
};

namespace GameScript { class SoundCallbackMgr; }
extern GameScript::SoundCallbackMgr DAT_145adf140;
extern GameScript::SoundCallbackMgr* DAT_145add0c8;
extern GameScript::SoundCallbackMgr* GameScript_SoundCallbackMgr_ctor(GameScript::SoundCallbackMgr*);
typedef unsigned (*PlayCallback)(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
typedef bool (*WaitCallback)(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
extern unsigned GameScript_mem_Sound_Play(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
extern bool GameScript_latentMem_Sound_PlayAndWait(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
extern void GameScript_st_Sound_StopInstance(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*, unsigned);
extern void GameScript_st_Sound_SetInstanceVolume(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*, unsigned, float);
extern NativeFunctionBase* BSScript_NativeFunction1_ctor(void*, const char*, const char*, PlayCallback, PapyrusVM**) throw();
extern void BSScript_NativeFunction1_ctor_2(NativeFunctionBase*, const char*, const char*, WaitCallback, PapyrusVM**) throw();

struct PlayNative : NativeFunctionBase { PlayCallback callback; };
struct WaitNative : NativeFunctionBase {
    WaitCallback callback;
    WaitNative(PapyrusVM** machine) throw() {
        BSScript_NativeFunction1_ctor_2(this, "PlayAndWait", "Sound", GameScript_latentMem_Sound_PlayAndWait, machine);
        dispatch = &DAT_142db2498;
        result = ParameterType(5);
        isLatent = true;
    }
};

template<class Callback> struct StaticSoundNative : NativeFunctionBase {
    Callback callback;
    StaticSoundNative(const char* name, Callback cb, const NativeDispatch& table, unsigned arity) throw()
        : NativeFunctionBase(name, "Sound", true, arity) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(0);
        parameters.entries[0].type = ParameterType(3);
        if (arity == 2) parameters.entries[1].type = ParameterType(4);
        context.restore();
    }
};

void GameScript_BindBGSSoundDescriptorFormToScript(PapyrusVM** machine) {
    MemoryContext registration(NativeRegistration);
    if (!DAT_145add0c8)
        DAT_145add0c8 = GameScript_SoundCallbackMgr_ctor(&DAT_145adf140);
    void* storage = NativeFunctionBase::operator new(sizeof(PlayNative));
    NativeFunctionBase* play = storage ? BSScript_NativeFunction1_ctor(storage, "Play", "Sound", GameScript_mem_Sound_Play, machine) : 0;
    (*machine)->methods->bindNativeMethod(*machine, play);
    (*machine)->methods->bindNativeMethod(*machine, new WaitNative(machine));
    (*machine)->methods->bindNativeMethod(*machine,
        new StaticSoundNative<decltype(&GameScript_st_Sound_StopInstance)>("StopInstance", GameScript_st_Sound_StopInstance, DAT_142d9e608, 1));
    (*machine)->methods->bindNativeMethod(*machine,
        new StaticSoundNative<decltype(&GameScript_st_Sound_SetInstanceVolume)>("SetInstanceVolume", GameScript_st_Sound_SetInstanceVolume, DAT_142db2578, 2));
    registration.restore();
}
}   // namespace f4m_14144d980

// @f4 0x14144dc80
// GameScript::CleanupBGSSoundDescriptorFormBindings   bgsbgssounddescriptorformbindings.cpp:160
namespace f4m_14144dc90 {
// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context until Restore.  src: reasoned name
struct AllocationContext {
    uint32_t saved;

    AllocationContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
};

// A singleton destroyed at shutdown.  src: reasoned name
struct Singleton {
    virtual ~Singleton();
};

extern Singleton* DAT_145add0c8;

// Destroys the singleton (without freeing it) in allocation context 0x17 and clears the pointer.
void GameScript_CleanupBGSSoundDescriptorFormBindings()
{
    AllocationContext context(0x17);
    if (DAT_145add0c8) {
        DAT_145add0c8->~Singleton();
        DAT_145add0c8 = 0;
    }
    context.Restore();
}
}   // namespace f4m_14144dc90

// @f4 0x14144dcf0
// <lambda_07344c476799b5d2f18fb3086b7e5777>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14144dd00 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_07344c47_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14144dd00

// @f4 0x14144dd70
// <lambda_3a6ba85f026f07df1f8a05d310f77838>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14144dd80 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3a6ba85f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14144dd80

// @f4 0x14144de00
// <lambda_2a0b12d488bb62dfedb7a087f43640ea>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14144de10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a0b12d4_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14144de10

// @f4 0x14144de50
// <lambda_2a0b12d488bb62dfedb7a087f43640ea>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14144de60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a0b12d4(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14144de60

// @f4 0x14144ded0
// <lambda_1265a8ba60cd04d6e2f07159f9242ace>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14144dee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1265a8ba_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14144dee0

// @f4 0x14144def0
// <lambda_1265a8ba60cd04d6e2f07159f9242ace>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14144df00 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_1265a8ba(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14144df00

// @f4 0x14144e120
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,float>::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144e130 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db2578[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db2578;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_14144e130

// @f4 0x14144e1d0
// BSScript::NativeLatentFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::NativeLatentFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_14144e1e0 {
extern const void* const DAT_142db2498; // BSScript::NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR*> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR*>: a latent native member function of BGSSoundDescriptorForm.
class BGSSoundDescriptorFormLatentNativeFunction1
{
public: // members
    typedef void* Callback;

    BGSSoundDescriptorFormLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_ctor_2(BSScript::BGSSoundDescriptorFormLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::BGSSoundDescriptorFormLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR*> vtable); bool is script type 5
BGSSoundDescriptorFormLatentNativeFunction1::BGSSoundDescriptorFormLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction1_ctor_2(this, name, className, callback, extra);
    vtable = &DAT_142db2498;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14144e1e0

// @f4 0x14144e270
// BSScript::NativeFunction1<BGSSoundDescriptorForm,unsigned int,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_14144e280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144e280

// @f4 0x14144e2d0
// BSScript::NativeFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_14144e2e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144e2e0

// @f4 0x14144e330
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,float>::`scalar deleting destructor'
namespace f4m_14144e340 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction2_scalar_deleting_destructor(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction2_scalar_deleting_destructor(uint32_t deletionFlags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14144e340

// @f4 0x14144e390
// BSScript::NativeLatentFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_14144e3a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144e3a0

// @f4 0x14144e4b0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,float>::StubHandler<void,unsigned int,float,1,BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,float>::Du   bsscriptnativefunctionimpl.inl:130
namespace f4m_14144e4c0 {
union NodeHead {
    uint64_t whole;
    uint32_t low;
};

struct SwapNode {
    NodeHead head;
    uint64_t tail;
};

extern SwapNode DAT_145a69250;
extern uint32_t DAT_145a69260;
extern void BSScript_Variable_Assign(SwapNode* destination, SwapNode* source);
extern void BSScript_Variable_Cleanup(SwapNode* node);
extern void atexit_f(void* cleanup);
extern void QNoneValue_2_destroy_noneVar();

bool NativeFunction2_StubHandler_CallStub(void* arg1, void (*callback)(void*, int, int, int, float),
                   int arg3, float arg4, void* arg5, int arg6, SwapNode* arg7)
{
    callback(arg5, arg6, 0, arg3, arg4);

    if (!(DAT_145a69260 & 1)) {
        DAT_145a69250.head.whole = 0;
        DAT_145a69250.head.low = 0;
        DAT_145a69250.tail = 0;
        DAT_145a69260 |= 1;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }

    SwapNode local;
    local.head.whole = 0;
    local.head.low = 0;
    local.tail = 0;
    BSScript_Variable_Assign(&local, &DAT_145a69250);

    uint64_t oldFirst = arg7->head.whole;
    arg7->head.whole = local.head.whole;
    local.head.whole = oldFirst;

    uint64_t incoming = arg7->tail;
    uint64_t outgoing = local.tail;
    local.tail = incoming;
    arg7->tail = outgoing;

    BSScript_Variable_Cleanup(&local);
    return true;
}
}   // namespace f4m_14144e4c0

// @f4 0x14144e560
// BSScript::NativeFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::StubHandler<bool,TESObjectREFR *,0,BSScript::NativeFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::DummyStruct>::CallStu   bsscriptnativefunctionimpl.inl:83
namespace f4m_14144e570 {
// The object the native function is bound to.
struct Self_14144e570;
// The native function's one argument; only passed on by reference here.
struct Param_14144e570;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14144e570;
struct VirtualMachine_14144e570;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14144e570
{
	TypeInfo_14144e570() {}
	explicit TypeInfo_14144e570(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14144e570
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14144e570(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14144e570(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14144e570() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14144e570& operator=(Variable_14144e570&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14144e570 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_ExtractFromVariable(const void* apVariable, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction1_StubHandler_CallStub(Variable_14144e570& arSelf,
	bool (*apStub)(IVirtualMachine_14144e570*, unsigned int, Self_14144e570*, const Param_14144e570&), const Param_14144e570& p1,
	VirtualMachine_14144e570* apVM, unsigned int auiStackID, Variable_14144e570& arRetValue)
{
	Self_14144e570* pSelf = static_cast<Self_14144e570*>(BSScript_TypeTraits_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14144e570 kResult(apStub(reinterpret_cast<IVirtualMachine_14144e570*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14144e570

// @f4 0x14144e650
// BSScript::NativeFunction1<BGSSoundDescriptorForm,unsigned int,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144e660 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144e660

// @f4 0x14144e660
// BSScript::NativeFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144e670 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144e670

// @f4 0x14144e670
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144e680 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144e680

// @f4 0x14144e680
// BSTSingletonSDM<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14144e690 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add0c8;
extern SingletonSource DAT_145adf140;
Singleton* GameScript_SoundCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145add0c8)
        DAT_145add0c8 = GameScript_SoundCallbackMgr_ctor(&DAT_145adf140);
}
}   // namespace f4m_14144e690

// @f4 0x14144e6b0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr> > >::InitSDM   bstsingleton.h:101
namespace f4m_14144e6c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add0c8;
extern SingletonSource DAT_145adf140;
Singleton* GameScript_SoundCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145add0c8)
        DAT_145add0c8 = GameScript_SoundCallbackMgr_ctor(&DAT_145adf140);
}
}   // namespace f4m_14144e6c0

// @f4 0x14144e6f0
// BSTSingletonSDM<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14144e700 {
// GameScript::SoundCallbackMgr: the singleton object (destroyed through its virtual destructor).
class GameScript_SoundCallbackMgr {
public:
    virtual ~GameScript_SoundCallbackMgr();
};

extern GameScript_SoundCallbackMgr* g_145add0c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer>
struct GameScript_SoundCallbackMgrSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SoundCallbackMgrSDM::KillSDM()
{
    if (g_145add0c8) {
        g_145add0c8->~GameScript_SoundCallbackMgr();
        g_145add0c8 = nullptr;
    }
}
}   // namespace f4m_14144e700

// @f4 0x14144e720
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr> > >::KillSDM   bstsingleton.h:128
namespace f4m_14144e730 {
// GameScript::SoundCallbackMgr: the singleton object (destroyed through its virtual destructor).
class GameScript_SoundCallbackMgr {
public:
    virtual ~GameScript_SoundCallbackMgr();
};

extern GameScript_SoundCallbackMgr* g_145add0c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>
struct GameScript_SoundCallbackMgrSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SoundCallbackMgrSDMBase::KillSDM()
{
    if (g_145add0c8) {
        g_145add0c8->~GameScript_SoundCallbackMgr();
        g_145add0c8 = nullptr;
    }
}
}   // namespace f4m_14144e730

// @f4 0x14144e750
// BSScript::NativeFunction1<BGSSoundDescriptorForm,unsigned int,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144e760 {
class BGSSoundDescriptorForm;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_2(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144e760

// @f4 0x14144e7f0
// BSScript::NativeFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144e800 {
// BSScript::TypeTraits<TESObjectREFR *>::ExtractFromVariable  // src: PDB 1.10.155
__int64 BSScript_TypeTraits_ExtractFromVariable_2(__int64 aVariable, __int64 aVM);

// BSScript::NativeFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::CallStub  // src: PDB 1.10.155
bool NativeFunction1_StubHandler_CallStub(__int64 aSelf, __int64 pStub, __int64 aArg, __int64 aVM, unsigned int aStackID, __int64 aRetVal);

// BSScript::Stack::GetPageForFrame  // src: PDB 1.10.155
int BSScript_Stack_GetPageForFrame(__int64 aStack, const struct StackFrame *aFrame);

// BSScript::Stack::GetStackFrameVariable  // src: PDB 1.10.155
__int64 BSScript_Stack_GetStackFrameVariable(__int64 aStack, const struct StackFrame *aFrame, int aIndex, int aPage);

struct StackFrame
{
    __int64 rkParent;      // src: PDB 1.10.155
    __int64 pPreviousFrame;
    __int64 pOwningFunction;
    __int64 pOwningObjectType;
    unsigned int uiIP;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int uiSize;
};

struct NativeFunction
{
    __int64 vftable;
    unsigned int uiRefCount;
    unsigned int unk0c;
    __int64 sName;
    __int64 sObjName;
    __int64 sStateName;
    unsigned int kRetType0;
    unsigned int kRetType1;
    unsigned int kRetType2;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    __int64 pStub;         // src: PDB 1.10.155
};

// MarshallAndDispatch  // src: PDB 1.10.155
bool BSScript_NativeFunction1_MarshallAndDispatch(NativeFunction *self, __int64 arSelf, __int64 arVM,
                   unsigned int auiStackID, __int64 arRetVal, const StackFrame *frame)
{
    int page = BSScript_Stack_GetPageForFrame(frame->rkParent, frame);
    __int64 refr;
    if (frame->uiSize > 0)
    {
        __int64 variable = BSScript_Stack_GetStackFrameVariable(frame->rkParent, frame, 0, page);
        refr = BSScript_TypeTraits_ExtractFromVariable_2(variable, arVM);
    }
    else
    {
        refr = 0;
    }
    return NativeFunction1_StubHandler_CallStub(arSelf, self->pStub, refr, arVM, auiStackID, arRetVal);
}
}   // namespace f4m_14144e800

// @f4 0x14144e890
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144e8a0 {
namespace BSScript {

struct StaticFunctionTag;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction2_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, unsigned int arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, float>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    float arg2 = 1 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : 0.0f;
    return NativeFunction2_StubHandler_CallStub(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_14144e8a0

// @f4 0x142adcfa0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142adcfb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142adcfb0

// @f4 0x142adcfb0
// GameScript::`anonymous namespace'::`dynamic initializer for 'bScriptSoundsEnabled''   bgsbgssounddescriptorformbindings.cpp:24
namespace f4m_142adcfc0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143822a68;   // INISetting "bScriptSoundsEnabled:Audio"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void GameScript_destroy_bScriptSoundsEnabled();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bScriptSoundsEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bScriptSoundsEnabled:Audio" (the key of the setting at DAT_143822a68)
void InitINISetting_bScriptSoundsEnabled_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143822a68);
    etMemContextS = uiSaved;
    atexit_f(GameScript_destroy_bScriptSoundsEnabled);
}
}   // namespace f4m_142adcfc0

// @f4 0x142add010
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142add020 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142add020

// @f4 0x142add040
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142add050 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142add050

// @f4 0x142add070
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142add080 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142add080

// @f4 0x142add0a0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142add0b0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142add0b0

// @f4 0x142add0d0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142add0e0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142add0e0

// @f4 0x142bfb0b0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'bScriptSoundsEnabled''
namespace f4m_142bfb0c0 {
// Vftable of SettingT<INISettingCollection>.  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a930[];

struct Setting
{
    const unsigned char* vftable; // 0x00
};

// GameScript::anonymous namespace::bScriptSoundsEnabled  // src: PDB 1.10.155
extern Setting DAT_143822a68;

// SettingT<INISettingCollection>::InitCollection  // src: PDB 1.10.155
extern void SettingT_InitCollection(void);
// Setting::~Setting  // src: PDB 1.10.155
extern void Setting_dtor(Setting* setting);

struct Collection
{
    virtual void unk0() = 0;                   // 0x00
    virtual void unk1() = 0;                   // 0x08
    virtual void Remove(Setting* setting) = 0; // 0x10
};

// SettingT<INISettingCollection>::pCollection  // src: PDB 1.10.155
extern Collection* SettingT_pCollection;

// GameScript::anonymous namespace::dynamic atexit destructor for
// 'bScriptSoundsEnabled'  // src: PDB 1.10.155
void GameScript_destroy_bScriptSoundsEnabled(void)
{
    DAT_143822a68.vftable = DAT_142c4a930;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143822a68);
    Setting_dtor(&DAT_143822a68);
}
}   // namespace f4m_142bfb0c0

// @f4 0x142bfb0f0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfb100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfb100

// @f4 0x142bfb100
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfb110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfb110

// @f4 0x142bfb110
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfb120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfb120

// @f4 0x142bfb120
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfb130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfb130

// @f4 0x142bfb130
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfb140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfb140
