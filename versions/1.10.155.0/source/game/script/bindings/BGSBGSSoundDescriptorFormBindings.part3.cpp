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
