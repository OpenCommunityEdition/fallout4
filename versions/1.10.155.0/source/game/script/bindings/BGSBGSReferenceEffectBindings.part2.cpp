#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x1413b4b60
// GameScript::`anonymous namespace'::mem_VisualEffect_Stop   bgsbgsreferenceeffectbindings.cpp:75
namespace f4m_1413b4b70 {
class BSFixedString {
public:
    __forceinline BSFixedString() {
        BSFixedString_ctor();
    }
    ~BSFixedString();
    void BSFixedString_ctor();

    void* data;
};

namespace BSScript {

class ICachedErrorMessage;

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
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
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
    virtual void v3a();
    virtual void v3b();
    virtual void LogError(const ICachedErrorMessage& message, uint32_t stackID, uint32_t severity);
};

class __declspec(novtable) ICachedErrorMessage {
public:
    __forceinline ICachedErrorMessage() {
        BSScript_ICachedErrorMessage_ctor();
    }
    __forceinline ~ICachedErrorMessage() {
        BSScript_ICachedErrorMessage_dtor();
    }
    virtual void GetErrorMsg(BSFixedString& out) const = 0;

    void BSScript_ICachedErrorMessage_ctor();
    void BSScript_ICachedErrorMessage_dtor();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    __forceinline explicit CachedErrorMessageImpl(T message) : message(message) {}
    virtual void GetErrorMsg(BSFixedString& out) const;

    T message;
    BSFixedString cached;
};

}
}


class TESObjectREFR;
struct VisualEffectManager;
extern VisualEffectManager* DAT_1458cee98;
void ProcessLists_FinishModelEffect(VisualEffectManager* manager, TESObjectREFR* target, void* art);
void ProcessLists_FinishShaderEffect(VisualEffectManager* manager, TESObjectREFR* target, void* shader);

struct BGSReferenceEffect {
    uint8_t unk00[0x20];
    void* artObject;
    void* effectShader;
};

// Papyrus VisualEffect.Stop.
void GameScript_mem_VisualEffect_Stop(BSScript::IVirtualMachine* vm, uint32_t stackID, BGSReferenceEffect* effect, TESObjectREFR* target) {
    if (target) {
        void* art = effect->artObject;
        void* shader = effect->effectShader;
        if (art) {
            ProcessLists_FinishModelEffect(DAT_1458cee98, target, art);
        }
        if (shader) {
            ProcessLists_FinishShaderEffect(DAT_1458cee98, target, shader);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Cannot stop a visual effect on a None object");
        vm->LogError(error, stackID, 2);
    }
}
}   // namespace f4m_1413b4b70
