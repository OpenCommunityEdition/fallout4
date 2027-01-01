#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"

// @f4 0x1405186a0
// Script::TriggerPipboyEffect   tesscriptfunctions_console.cpp:4097
namespace f4m_1405186b0 {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;
    const char* pString;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class PipboyManager {
public:
    void TriggerLargeBurst();
    void TriggerSmallBurst();
    void TriggerShudder();
    void TriggerVHold();
};

class NiPoint3 {
public:
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float x, y, z;
};

class NiColor {
public:
    NiColor(float ar, float ag, float ab) : r(ar), g(ag), b(ab) {}
    float r, g, b;
};

class RenderTargetManager;

namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& astrName);
    static void DisableAll(bool abDisable);
    static void Offscreen_SetDebugMode(bool abOn, bool abSmall, unsigned int auiTarget);
    static bool Offscreen_QDebugMode();
    void Disable();
    void Enable(bool aUnhideGeometries);
    void Debug_HighlightFirstObjectInOffscreen3D();
    void MainScreen_ClearLights();
    void MainScreen_AddPointLight(NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal);

    char pad0[0x53];
    bool postAA;
    char pad1[0x208 - 0x54];
    BSFixedString name;
};
}

namespace InterfaceStrings {
const BSFixedString& QExamineMenuItem3D();
const BSFixedString& QBookMenu();
}

extern void BSGraphics_RenderTargetManager_SaveRenderTargetToFile(RenderTargetManager* self, int aTarget, const char* apFilename, int eFormat, bool aSaveAlphaChannel);
extern bool Interface3D_Renderer_Debug_QEnablePreAA();
extern void Interface3D_Renderer_Debug_EnablePreAA(bool abValue);
extern bool Interface3D_Renderer_Debug_QEnablePostAA();
extern void Interface3D_Renderer_Debug_EnablePostAA(bool abValue);

struct Callback {
    const void* vtable;
    void* space[2];
    void* implementation;
};

extern char DAT_142ca22c8;
extern unsigned int Interface3D_EnumerateRenderers(void* apFn, bool abEnabledOnly);

class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;

namespace SettingHandlerMap {
void SettingUpdated(const Setting& arSetting);
}

extern void PipboyManager_TriggerVScan(PipboyManager* self);
extern void PipboyManager_TriggerFlicker(PipboyManager* self);
extern PipboyManager* DAT_1459d9dd0;
extern ConsoleLog* DAT_1458e0ae0;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern SettingT<INISettingCollection> bPipboyDisableFX;

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool TriggerPipboyEffect(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                    ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1405186b0
bool Script::TriggerPipboyEffect(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                 ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset)
{
    char strparam0[512], param0[512], param1[512], param2[512];
    strparam0[0] = param0[0] = param1[0] = param2[0] = 0;
    if (apParameters &&
        !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                         strparam0, param0, param1, param2))
        return false;

    BSFixedString input(param0);
    if (!strcmp(strparam0, "burst")) {
        DAT_1459d9dd0->TriggerLargeBurst();
    } else if (!strcmp(strparam0, "smallburst")) {
        DAT_1459d9dd0->TriggerSmallBurst();
    } else if (!strcmp(strparam0, "vscan")) {
        PipboyManager_TriggerVScan(DAT_1459d9dd0);
    } else if (!strcmp(strparam0, "shudder")) {
        DAT_1459d9dd0->TriggerShudder();
    } else if (!strcmp(strparam0, "vhold")) {
        DAT_1459d9dd0->TriggerVHold();
    } else if (!strcmp(strparam0, "flicker")) {
        PipboyManager_TriggerFlicker(DAT_1459d9dd0);
    } else if (!strcmp(strparam0, "fx")) {
        bPipboyDisableFX.uValue.b = !bPipboyDisableFX.uValue.b;
        SettingHandlerMap::SettingUpdated(bPipboyDisableFX);
    } else if (!strcmp(strparam0, "preaa")) {
        Interface3D_Renderer_Debug_EnablePreAA(!Interface3D_Renderer_Debug_QEnablePreAA());
    } else if (!strcmp(strparam0, "postaa")) {
        Interface3D_Renderer_Debug_EnablePostAA(!Interface3D_Renderer_Debug_QEnablePostAA());
    } else if (!strcmp(strparam0, "debug")) {
        if (!strcmp(param0, "small")) {
            int target = atoi(param1) ? atoi(param1) : 61;
            Interface3D::Renderer::Offscreen_SetDebugMode(true, true, target);
        } else {
            int target = atoi(param0) ? atoi(param0) : 61;
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, target);
        }
    } else if (!strcmp(strparam0, "list")) {
        DAT_1458e0ae0->PrintLine("Interface3D Renderers:");
        Callback callback;
        callback.vtable = &DAT_142ca22c8;
        callback.implementation = &callback;
        Interface3D_EnumerateRenderers(&callback, false);
    } else if (!strcmp(strparam0, "enableall")) {
        Interface3D::Renderer::DisableAll(false);
    } else if (!strcmp(strparam0, "disableall")) {
        Interface3D::Renderer::DisableAll(true);
    } else if (!strcmp(strparam0, "dumphud")) {
        BSGraphics_RenderTargetManager_SaveRenderTargetToFile(&BSGraphics_gRenderTargetManager, 62, "hud_target.tga", 2, true);
    } else if (!strcmp(strparam0, "disable")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(input);
        if (renderer)
            renderer->Disable();
    } else if (!strcmp(strparam0, "switch")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(input);
        if (renderer) {
            bool postAA = !renderer->postAA;
            renderer->postAA = postAA;
            const char* name = renderer->name.QString();
            DAT_1458e0ae0->PrintLine("%s is now rendering %s.", name, postAA ? "after AA" : "before AA");
        } else {
            DAT_1458e0ae0->PrintLine("usage: pip switch <renderername>");
        }
    } else if (!strcmp(strparam0, "enable")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(input);
        if (renderer)
            renderer->Enable(false);
    } else if (!strcmp(strparam0, "hl")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(InterfaceStrings::QExamineMenuItem3D());
        if (renderer)
            renderer->Debug_HighlightFirstObjectInOffscreen3D();
        else
            DAT_1458e0ae0->PrintLine("couldn't find renderer");
    } else if (!strcmp(strparam0, "testlight")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(InterfaceStrings::QBookMenu());
        float x = static_cast<float>(atof(param2));
        float y = static_cast<float>(atof(param1));
        float z = static_cast<float>(atof(param0));
        renderer->MainScreen_ClearLights();
        renderer->MainScreen_AddPointLight(NiPoint3(z, y, x), NiColor(1.0f, 1.0f, 1.0f), 650.0f, 4.0f);
    } else {
        DAT_1458e0ae0->PrintLine("Unknown pipboy command.");
    }
    return true;
}
}   // namespace f4m_1405186b0

// @f4 0x140519390
// Script::ShowLightBounds   tesscriptfunctions_console.cpp:3914
namespace f4m_1405193a0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject() throw() {}
    uint8_t pad08[0x20];
    NiNode* m_parent; // 0x28
};

class NiNode : public NiAVObject {
public:
    virtual void vfunc01() {}
    virtual void vfunc02() {}
    virtual void vfunc03() {}
    virtual void vfunc04() {}
    virtual void vfunc05() {}
    virtual void vfunc06() {}
    virtual void vfunc07() {}
    virtual void vfunc08() {}
    virtual void vfunc09() {}
    virtual void vfunc10() {}
    virtual void vfunc11() {}
    virtual void vfunc12() {}
    virtual void vfunc13() {}
    virtual void vfunc14() {}
    virtual void vfunc15() {}
    virtual void vfunc16() {}
    virtual void vfunc17() {}
    virtual void vfunc18() {}
    virtual void vfunc19() {}
    virtual void vfunc20() {}
    virtual void vfunc21() {}
    virtual void vfunc22() {}
    virtual void vfunc23() {}
    virtual void vfunc24() {}
    virtual void vfunc25() {}
    virtual void vfunc26() {}
    virtual void vfunc27() {}
    virtual void vfunc28() {}
    virtual void vfunc29() {}
    virtual void vfunc30() {}
    virtual void vfunc31() {}
    virtual void vfunc32() {}
    virtual void vfunc33() {}
    virtual void vfunc34() {}
    virtual void vfunc35() {}
    virtual void vfunc36() {}
    virtual void vfunc37() {}
    virtual void vfunc38() {}
    virtual void vfunc39() {}
    virtual void vfunc40() {}
    virtual void vfunc41() {}
    virtual void vfunc42() {}
    virtual void vfunc43() {}
    virtual void vfunc44() {}
    virtual void vfunc45() {}
    virtual void vfunc46() {}
    virtual void vfunc47() {}
    virtual void vfunc48() {}
    virtual void vfunc49() {}
    virtual void vfunc50() {}
    virtual void vfunc51() {}
    virtual void vfunc52() {}
    virtual void vfunc53() {}
    virtual void vfunc54() {}
    virtual void vfunc55() {}
    virtual void vfunc56() {}
    virtual void vfunc57() {}
    virtual void vfunc58() {}
    virtual void vfunc59() {}
    virtual void vfunc60() {}
    virtual void DetachChild(NiAVObject* apChild) throw(); // 0x1e8 (slot 61)
};

class BSFadeNode {
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObj) throw();
    bool UpdateGeomArray(unsigned int auiFlags) throw();
};

class BSFixedString {
public:
    BSFixedString(const char* apData) throw();
    void* data;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() throw() : allocator(0), data(0), capacity(0) {}
    void Deallocate() throw();

    void* allocator;
    void* data;
    uint32_t capacity;
};

class Script {
public:
    static bool ParseParameters(
        SCRIPT_PARAMETER const* apParameters,
        char const* apCompiledParams,
        unsigned int& auiOffset,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        ...) throw();

    static bool ShowLightBounds(
        SCRIPT_PARAMETER const* apParameters,
        char const* apCompiledParams,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        float& afReturnValue,
        unsigned int& auiOffset);
};

extern "C" int atexit(void (*)()) throw();
extern "C" void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern "C" void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern "C" void BSVisit_TraverseScenegraphAVObjects(NiAVObject*, void*) throw();
extern "C" void BSVisit_TraverseScenegraphAVObjects_2(NiAVObject*, void*) throw();

extern "C" NiAVObject* BSShaderManager_St;
extern "C" BSFixedString objname;
extern "C" unsigned int DAT_1459da1e0;
extern "C" void ShowLightBounds_4_destroy_objname();

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        iterator(T* p) : p(p) {}
        bool operator!=(iterator const& o) const { return p != o.p; }
        iterator& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
    };

    BSTArray() throw() {
        BSTArrayBase_ctor(this);
    }

    ~BSTArray() throw() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool empty() const throw() { return this->size == 0; }
    iterator begin() const throw() { return iterator(empty() ? 0 : (T*)this->data); }
    iterator end() const throw() { return iterator(empty() ? 0 : (T*)this->data + this->size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct CollectNodesVisitor {
    BSScrapArray<NiAVObject*>* nodes;
};

struct AddBoundsVisitor {
    uint8_t dummy;
};

// src: PC_PDB_2019 0x1405193a0
bool Script::ShowLightBounds(
    SCRIPT_PARAMETER const* apParameters,
    char const* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float& afReturnValue,
    unsigned int& auiOffset)
{
    char param1[512];
    char param2[512];
    char param0[512];
    char input[512];

    param2[0] = '\0';
    param1[0] = '\0';
    param0[0] = '\0';
    input[0] = '\0';

    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, input, param0, param1, param2)) {
        return false;
    }

    if (!(DAT_1459da1e0 & 1)) {
        DAT_1459da1e0 |= 1;
        new (&objname) BSFixedString("Debug Light Radius Geometry");
        atexit(&ShowLightBounds_4_destroy_objname);
    }

    BSScrapArray<NiAVObject*> old;
    {
        CollectNodesVisitor visitor = { &old };
        BSVisit_TraverseScenegraphAVObjects(BSShaderManager_St, &visitor);
    }

    for (BSScrapArray<NiAVObject*>::iterator it = old.begin(), itEnd = old.end(); it != itEnd; ++it) {
        NiAVObject* obj = *it;
        NiNode* parent = obj->m_parent;
        if (parent) {
            parent->DetachChild(obj);
            BSFadeNode* fadeNode = BSFadeNode::FindParentFadeNode(parent);
            if (fadeNode) {
                fadeNode->UpdateGeomArray((unsigned int)-1);
            }
        }
    }

    if (strcmp(input, "clear") != 0) {
        AddBoundsVisitor addVisitor = {};
        BSVisit_TraverseScenegraphAVObjects_2(BSShaderManager_St, &addVisitor);
    }

    return true;
}
}   // namespace f4m_1405193a0

// @f4 0x14051cad0
// Script::PickNextRefFunction   tesscriptfunctions_console.cpp:6755
namespace f4m_14051cae0 {
class TESObjectREFR;

// Whether console commands on this thread print their results.
extern __declspec(thread) bool Script_m_bSystemOutput;
// The reference last picked in the console on this thread.
extern __declspec(thread) TESObjectREFR* Script_pScopeRef;

// A form.
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID() const;

    unsigned int GetFormID() const { return iFormID; }

    uint64_t unk08;
    uint32_t unk10;
    uint32_t iFormID;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A counted pointer.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    // Takes over a count that was already taken on the object.
    struct Adopt {
        Adopt(T* apObject) : m_pObject(apObject) {}
        T* m_pObject;
    };
    NiPointer(const Adopt& aAdopted) : m_pObject(aAdopted.m_pObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}

    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// The object a handle stands for, with one count held on it; null when it is gone.  The manager fills a smart
// pointer, which is one plain pointer in memory; the count it took is handed over to the returned smart pointer.
template <class T>
inline NiPointer<T> GetSmartPointer(BSPointerHandle<T>& arHandle)
{
    T* pObject = 0;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, reinterpret_cast<NiPointer<T>&>(pObject));
    return typename NiPointer<T>::Adopt(pObject);
}

class Console {
public:
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abBackwards);
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;

class ConsoleLog {
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }

    void PrintLine(const char* apFormat, ...);
};

struct SCRIPT_PARAMETER;
class ScriptLocals;

void Script_PutNumericIDInFloat(int* apNumericID, float* apValue);

class Script {
public:
    static bool PickNextRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                                    unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14051cae0
bool Script::PickNextRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                 TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                                 unsigned int& auiOffset)
{
    BSPointerHandle<TESObjectREFR> href = Console::PickNextRef(false);
    NiPointer<TESObjectREFR> spref(GetSmartPointer(href));
    if (Script_m_bSystemOutput && spref) {
        ConsoleLog::GetSingleton()->PrintLine("Selected Ref: %s (%08X)", spref->GetFormEditorID(), spref->GetFormID());
    }
    Script_pScopeRef = spref;
    int irefID = spref ? spref->GetFormID() : 0;
    Script_PutNumericIDInFloat(&irefID, &afReturnValue);
    return true;
}
}   // namespace f4m_14051cae0

// @f4 0x14051cbd0
// Script::PickNextActorFunction   tesscriptfunctions_console.cpp:6790
namespace f4m_14051cbe0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: uiFormID at 0x14, its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual const char* GetFormEditorID() const;   // slot 58 (+0x1d0)

    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x14 - 8];
    unsigned int uiFormID;                // 0x14
    char cFormData18[0x20 - 0x18];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Console::PickNextRef)
class Console
{
public:
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abActorsOnly) throw();
};

// src: PC_PDB_2019 (ConsoleLog::PrintLine)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...) throw();
};

extern ConsoleLog* DAT_1458e0ae0;                              // the console log
extern __declspec(thread) bool Script_m_bSystemOutput;                  // the thread's script runs from the console
extern __declspec(thread) TESObjectREFR* Script_pScopeRef;        // the thread's selected console reference
__declspec(noalias) void Script_PutNumericIDInFloat(const int& aiFormID, float& afResult) throw();   // returns a form as a script result

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool PickNextActorFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Selects the next actor in the console, reports it when run from the console and returns it as the result.
// src: PC_PDB_2019 0x14051cbe0
bool Script::PickNextActorFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BSPointerHandle<TESObjectREFR> hRef = Console::PickNextRef(true);
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    if (Script_m_bSystemOutput && spRef)
    {
        ConsoleLog* pLog = DAT_1458e0ae0;
        const unsigned int uiFormID = spRef->uiFormID;
        pLog->PrintLine("Selected Actor: %s (%08X)", spRef->GetFormEditorID(), uiFormID);
    }
    Script_pScopeRef = spRef;
    unsigned int uiFormID = 0;
    if (spRef)
        uiFormID = spRef->uiFormID;
    Script_PutNumericIDInFloat(uiFormID, afReturnValue);
    return true;
}
}   // namespace f4m_14051cbe0

// @f4 0x1405211e0
// Script::FindForm   tesscriptfunctions_console.cpp:16984
namespace f4m_1405211f0 {
class BSFixedString
{
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* QString() const;
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0xc];
    uint32_t formID;
    uint8_t pad18[2];
    uint8_t formType;
};

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    // src: PC_PDB_2019 0x1405211f0
    static bool FindForm(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFmt, ...);
};
extern "C" ConsoleLog* DAT_1458e0ae0;

struct FormTypeInfo
{
    uint32_t formType;
    uint32_t pad;
    const char* name;
    uint8_t pad10[8];
};
extern "C" FormTypeInfo formEnumString[];

struct TableEntry
{
    BSFixedString name;
    TESForm* form;
    TableEntry* next;
};

class FormMap
{
public:
    uint8_t pad0[0xc];
    uint32_t m_size;
    uint8_t pad10[0x18];
    TableEntry* m_entries;

    struct Iterator
    {
        TableEntry* cur;
        TableEntry* end;
        __forceinline Iterator() : cur(0), end(0) {}
        __forceinline Iterator& operator++()
        {
            do
            {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }
        __forceinline bool operator!=(const TableEntry* p) const { return cur != p; }
    };

    __forceinline Iterator begin() const
    {
        Iterator it;
        if (m_entries)
        {
            it.cur = m_entries;
            it.end = m_entries + m_size;
        }
        while (m_entries && it.cur < it.end && !it.cur->next)
            ++it.cur;
        return it;
    }
    __forceinline TableEntry* end() const
    {
        return m_entries ? (m_entries + m_size) : 0;
    }
};
extern "C" FormMap* TESForm_pAllFormsByEditorID;

const char* BSstristr(const char* apHaystack, const char* apNeedle);

bool Script::FindForm(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char pstring1[512];
    memset(pstring1, 0, sizeof(pstring1));
    char pstring2[512];
    memset(pstring2, 0, sizeof(pstring2));

    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pstring1, pstring2))
        return false;

    FormMap* pMap = TESForm_pAllFormsByEditorID;
    if (pMap)
    {
        FormMap::Iterator it = pMap->begin();
        while (it != pMap->end())
        {
            BSFixedString editorID;
            TESForm* form = 0;
            if (it.cur)
            {
                editorID = it.cur->name;
                form = it.cur->form;
            }
            if ((pstring2[0] == 0 && BSstristr(editorID.QString(), pstring1)) ||
                (pstring2[0] != 0 && _stricmp(pstring1, formEnumString[form->formType].name) == 0 && BSstristr(editorID.QString(), pstring2)))
            {
                uint32_t id = form->formID;
                const char* s = editorID.QString();
                DAT_1458e0ae0->PrintLine("%s %s(%08X)", formEnumString[form->formType].name, s, id);
            }
            ++it;
        }
    }
    return true;
}
}   // namespace f4m_1405211f0

// @f4 0x140521b40
// Script::ShowQuestVarsFunction   tesscriptfunctions_console.cpp:2082
namespace f4m_140521b50 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR : public TESForm {};

class ConsoleLog { public: void PrintLine(const char* apFormat, ...); };
extern ConsoleLog* DAT_1458e0ae0;   // ConsoleLog::pinstanceS

extern const char DAT_142c9c520[];  // "Stopped"
extern const char DAT_142c9c528[];  // "Waiting For Stage"
extern const char DAT_142c9c540[];  // "Waiting For Promotion"
extern const char DAT_142c9c558[];  // "Running"
extern const char DAT_142c9c560[];  // "Enabled (but not running or waiting)"
extern const char DAT_142c9c588[];  // "--- Quest state ----..."
extern const char DAT_142c9c5b8[];  // " (Dormant)"
extern const char DAT_142c9c5c4[];  // "Yes"
extern const char DAT_142c9c5c8[];  // "No"
extern const char DAT_142c9c5d0[];  // "Enabled?\t\t\t%s%s"
extern const char DAT_142c9c5e0[];  // "State:\t\t\t%s"
extern const char DAT_142c9c5f0[];  // "Current stage:\t%u"
extern const char DAT_142c9c608[];  // "Priority:\t\t%u"
extern const char DAT_142c4bb83[];  // ""

class QueuedPromoteQuestTask;
class TESQuest : public TESForm
{
public:
    void OutputAliases();
    unsigned int GetCurrentStage();
    bool QStopping() const { return kFlags.bStopping; }
    bool QDormant() const { return kFlags.bDormant; }
    bool QEnabled() const { return kFlags.bEnabled; }
    bool QRunning() const { return QEnabled() && !QStopping() && !pPromoteTask; }
    char pad020[0xf4 - 0x20];
    struct QuestFlags { unsigned short bEnabled : 1; unsigned short bFlags1 : 6; unsigned short bStopping : 1; unsigned short bFlags8 : 6; unsigned short bDormant : 1; unsigned short bFlags15 : 1; } kFlags;   // +0xf4
    unsigned char ucPriority;           // +0xf6
    char pad0F7[0x2d0 - 0xf7];
    QueuedPromoteQuestTask* pPromoteTask;   // +0x2d0
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06();
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject);   // +0x38
    };
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void V001();
        virtual void V002();
        virtual void V003();
        virtual void V004();
        virtual void V005();
        virtual void V006();
        virtual void V007();
        virtual void V008();
        virtual void V009();
        virtual void V010();
        virtual void V011();
        virtual void V012();
        virtual void V013();
        virtual void V014();
        virtual void V015();
        virtual void V016();
        virtual void V017();
        virtual void V018();
        virtual void V019();
        virtual void V020();
        virtual void V021();
        virtual void V022();
        virtual void V023();
        virtual void V024();
        virtual void V025();
        virtual void V026();
        virtual void V027();
        virtual void V028();
        virtual void V029();
        virtual void V030();
        virtual void V031();
        virtual void V032();
        virtual void V033();
        virtual void V034();
        virtual void V035();
        virtual void V036();
        virtual void V037();
        virtual void V038();
        virtual void V039();
        virtual void V040();
        virtual void V041();
        virtual void V042();
        virtual void V043();
        virtual void V044();
        virtual void V045();
        virtual void V046();
        virtual void V047();
        virtual void V048();
        virtual void V049();
        virtual void V050();
        virtual IObjectHandlePolicy* GetObjectHandlePolicy();   // +0x198
        void IncRef() { _InterlockedIncrement(&uiRefCount); }
        long DecRef() { return _InterlockedDecrement(&uiRefCount); }

        volatile long uiRefCount;   // +0x08
    };
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(0) { *this = arRhs; }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pObject;
        if (pOld != arRhs.pObject)
        {
            T* pNew = arRhs.pObject;
            if (pNew)
                pNew->IncRef();
            pObject = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

class GameVM
{
public:
    char pad000[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // +0xb0
};
extern GameVM* DAT_1458d3308;   // GameVM::pinstanceS

void PrintPapyrusValues(unsigned __int64 auiHandle, BSTSmartPointer<BSScript::IVirtualMachine>& arVM, const char* apScriptName, bool* apbResult);

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool ShowQuestVarsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console command: dumps a quest's script variables and, unless a script name is given, its aliases and state.
// src: PC_PDB_2019 0x140521b50
bool Script::ShowQuestVarsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pQuest = 0;
    char spapyrusVarAndScriptName[512] = { 0 };
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest, spapyrusVarAndScriptName))
        return false;
    if (pQuest)
    {
        bool printHeader = spapyrusVarAndScriptName[0] != 0;
        BSTSmartPointer<BSScript::IVirtualMachine> pvm(DAT_1458d3308->spVM);
        bool bOut;
        PrintPapyrusValues(pvm->GetObjectHandlePolicy()->GetHandleForObject(pQuest->cFormType, pQuest), pvm, spapyrusVarAndScriptName, &bOut);
        if (!printHeader)
        {
            pQuest->OutputAliases();
            const char* pState = DAT_142c9c520;
            if (pQuest->QStopping())
                pState = DAT_142c9c528;
            else if (pQuest->pPromoteTask)
                pState = DAT_142c9c540;
            else if (pQuest->QRunning())
                pState = DAT_142c9c558;
            else if (pQuest->QEnabled())
                pState = DAT_142c9c560;
            DAT_1458e0ae0->PrintLine(DAT_142c9c588);
            DAT_1458e0ae0->PrintLine(DAT_142c9c5d0, pQuest->QEnabled() ? DAT_142c9c5c4 : DAT_142c9c5c8, pQuest->QDormant() ? DAT_142c9c5b8 : DAT_142c4bb83);
            DAT_1458e0ae0->PrintLine(DAT_142c9c5e0, pState);
            ConsoleLog* pLog = DAT_1458e0ae0;
            pLog->PrintLine(DAT_142c9c5f0, pQuest->GetCurrentStage());
            DAT_1458e0ae0->PrintLine(DAT_142c9c608, pQuest->ucPriority);
        }
    }
    return true;
}
}   // namespace f4m_140521b50

// @f4 0x140521ea0
// Script::SetPapyrusVariable   tesscriptfunctions_console.cpp:1990
namespace f4m_140521eb0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class BSFixedString
{
public:
    const char* data;
    BSFixedString();
    BSFixedString(const char* apStr);
    BSFixedString& operator=(BSFixedString&& arRhs);
    ~BSFixedString();
};

class IObjectHandlePolicy
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apSrcData) const;
};

struct ThreadScrapFunctionImpl
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void DeleteThis(bool abDealloc);
};

struct ThreadScrapFunction
{
    uint64_t storage[3];
    ThreadScrapFunctionImpl* pImpl;
    uint64_t pad20;

    ~ThreadScrapFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ThreadScrapFunctionImpl*>(this));
    }
};

class IVirtualMachine
{
public:
    volatile long uiRefCount;

    virtual ~IVirtualMachine();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void ForEachObject(uint64_t auiHandle, const ThreadScrapFunction& arFunc);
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
    virtual void v49();
    virtual void v50();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

struct GameVM
{
    uint8_t pad0[0xb0];
    IVirtualMachine* spVM;
};

extern "C" GameVM* DAT_1458d3308;

struct SmartVM
{
    IVirtualMachine* ptr;
    SmartVM(IVirtualMachine* apVM) : ptr(0)
    {
        if (apVM)
        {
            ptr = apVM;
            _InterlockedIncrement(&apVM->uiRefCount);
        }
    }
    SmartVM(const SmartVM& arOther) : ptr(arOther.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~SmartVM()
    {
        IVirtualMachine* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

struct SetPapyrusVarFunctor
{
    SmartVM spVM;
    BSFixedString kVarName;
    const char* pVarValue;
};

extern "C" void BSCore_CreateThreadScrapFunction(ThreadScrapFunction* apOut, const SetPapyrusVarFunctor* apFunctor);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);

    // src: PC_PDB_2019 0x140521eb0
    static bool SetPapyrusVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                   Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140521eb0
bool Script::SetPapyrusVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = true;
    if (apRefObject)
    {
        char pvarnameA[512] = { 0 };
        char pvarvalueA[512] = { 0 };

        bResult = ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pvarnameA, pvarvalueA);
        if (bResult && pvarnameA[0] && pvarvalueA[0])
        {
            SmartVM spVM(DAT_1458d3308->spVM);
            IObjectHandlePolicy* pPolicy = spVM.ptr->GetObjectHandlePolicy();
            uint32_t uiFormType = apRefObject->cFormType;
            uint64_t uiHandle = pPolicy->GetHandleForObject(uiFormType, apRefObject);

            SetPapyrusVarFunctor kfunctor = { spVM, BSFixedString(), pvarvalueA };
            char* pSuffix = strstr(pvarnameA, "_var");
            if (pSuffix)
                *pSuffix = '\0';
            kfunctor.kVarName = BSFixedString(pvarnameA);

            ThreadScrapFunction kFunc;
            BSCore_CreateThreadScrapFunction(&kFunc, &kfunctor);
            spVM.ptr->ForEachObject(uiHandle, kFunc);
        }
    }

    return bResult;
}
}   // namespace f4m_140521eb0

// @f4 0x140522790
// Script::PlaceFurnTestFunction   tesscriptfunctions_console.cpp:17998
#pragma push_macro("VF1")
namespace f4m_1405227a0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
class Script;
class BGSKeyword;

#define VF1(n) virtual void vf##n();

class TESForm {
public:
  virtual ~TESForm();
  VF1(1) VF1(2) VF1(3) VF1(4) VF1(5) VF1(6) VF1(7) VF1(8)
  VF1(9) VF1(10) VF1(11) VF1(12) VF1(13) VF1(14) VF1(15) VF1(16)
  VF1(17) VF1(18) VF1(19) VF1(20) VF1(21) VF1(22) VF1(23) VF1(24)
  VF1(25) VF1(26) VF1(27) VF1(28) VF1(29) VF1(30) VF1(31) VF1(32)
  VF1(33) VF1(34) VF1(35) VF1(36) VF1(37) VF1(38) VF1(39) VF1(40)
  VF1(41) VF1(42) VF1(43) VF1(44) VF1(45) VF1(46) VF1(47) VF1(48)
  VF1(49) VF1(50) VF1(51) VF1(52) VF1(53) VF1(54) VF1(55) VF1(56)
  VF1(57)
  virtual const char *GetName();
  __forceinline const char *Name() throw() { return GetName(); }
  char pad08[0xc];
  unsigned formID;
  __forceinline unsigned GetFormID() const { return formID; }
  char pad18[2];
  unsigned char formType;
  char pad1b[5];
};

class TESObject : public TESForm {};

class TESFaction : public TESForm {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  __forceinline void Release() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
    if ((count & 0x3ff) == 0)
      Release();
  }
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&refCount));
  }
  unsigned refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool IsFurniture() const throw();
  void SetLinkedRef(TESObjectREFR *apRef, BGSKeyword *apKeyword) throw();
};

class Actor : public TESObjectREFR {
public:
  void AddFaction(TESFaction *apFaction, int aiRank) throw();
};

class BSExtraData {
public:
  char pad[0x18];
  TESForm *data;
};

class BGSDefaultObjectManager {
public:
  char pad[0xb98];
  TESObject *object;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &o) { handle = o.handle; }
  bool operator==(const BSPointerHandle &o) const { return handle == o.handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  NiPointer(const NiPointer &o) throw() : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T Object;
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

class ReferencePointer : public NiPointer<TESObjectREFR> {
public:
  explicit ReferencePointer(const ObjectHandle &handle) {
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(handle,
                                                                    *this);
  }
};
extern ConsoleLog *DAT_1458e0ae0;
__forceinline ConsoleLog *GetLog() { return DAT_1458e0ae0; }

extern TESObjectREFR *pPlayer;
extern ObjectHandle Console_hPickRef;
extern const char DAT_142c9fe50[];
extern const char DAT_142c9fc60[];
extern const char DAT_142c9fcd0[];
extern const char DAT_142c9fd80[];
extern const char DAT_142c9fdd0[];
extern float DAT_142c48d60;

extern bool Script_ParseParameters(const SCRIPT_PARAMETER *arg0, const char *arg1,
                          unsigned &arg2, TESObjectREFR *arg3,
                          TESObjectREFR *arg4, Script *arg5, ScriptLocals *arg6,
                          ...) throw();
extern BGSDefaultObjectManager &BSTSingletonImplicit_QInstance() throw();
extern ObjectHandle ScriptUtil_PlaceAtMeFunctionBase(TESObjectREFR *apPlaceAtRef,
                                  TESObject *apObject, int aiCount,
                                  int aiDistance, int aiDirection,
                                  float afHealthPerc,
                                  bool abForcePersist) throw();
extern BSExtraData *TESObjectREFR_GetExtraData(const TESObjectREFR *self,
                                  unsigned char aType) throw();

class Script {
public:
  static bool PlaceFurnTestFunction(const SCRIPT_PARAMETER *, const char *,
                                    TESObjectREFR *, TESObjectREFR *, Script *,
                                    ScriptLocals *, float &, unsigned &);
};

// src: PC_PDB_2019 0x1405227a0
bool Script::PlaceFurnTestFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue, unsigned &auiOffset) {
  afReturnValue = 0;
  TESObject *pitem = 0;
  if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &pitem))
    return false;
  if (!pitem) {
    pitem = BSTSingletonImplicit_QInstance().object;
    if (!pitem) {
      GetLog()->PrintLine(DAT_142c9fe50);
      return true;
    }
  }
  if (pitem->formType == 0x2d) {
    ObjectHandle handle = Console_hPickRef;
    ReferencePointer sptarget(handle);
    if (sptarget.ptr) {
      if (sptarget.ptr->IsFurniture()) {
        ReferencePointer spplacedref(
            ScriptUtil_PlaceAtMeFunctionBase(pPlayer, pitem, 1, 0, 0, DAT_142c48d60, false));
        if (spplacedref.ptr) {
          Actor *actor = spplacedref.ptr->formType == 0x41
                             ? static_cast<Actor *>(spplacedref.ptr)
                             : 0;
          if (actor) {
            actor->SetLinkedRef(sptarget.ptr, 0);
            BSExtraData *extra = TESObjectREFR_GetExtraData(sptarget.ptr, 0x21);
            if (extra) {
              TESForm *faction = extra->data;
              if (faction && faction->formType == 0xe)
                actor->AddFaction(static_cast<TESFaction *>(faction), 10);
              else {
                unsigned formID = sptarget.ptr->GetFormID();
                ConsoleLog *log = GetLog();
                log->PrintLine(DAT_142c9fc60, sptarget.ptr->Name(), formID);
              }
            }
            afReturnValue = 1.0f;
          } else {
            {
              unsigned itemID = pitem->GetFormID();
              unsigned placedID = spplacedref.ptr->GetFormID();
              ConsoleLog *log = GetLog();
              log->PrintLine(DAT_142c9fcd0, pitem->Name(), itemID,
                             spplacedref.ptr->Name(), placedID);
            }
          }
        } else {
          {
            unsigned formID = pitem->GetFormID();
            ConsoleLog *log = GetLog();
            log->PrintLine("The NPC %s (%08x) failed to instantiate.",
                           pitem->Name(), formID);
          }
        }
      } else {
        {
          unsigned formID = sptarget.ptr->GetFormID();
          ConsoleLog *log = GetLog();
          log->PrintLine("The target ref %s (%08x) is not furniture.",
                         sptarget.ptr->Name(), formID);
        }
      }
    } else {
      GetLog()->PrintLine(DAT_142c9fd80);
    }
    return true;
  }
  {
    unsigned formID = pitem->GetFormID();
    ConsoleLog *log = GetLog();
    log->PrintLine(DAT_142c9fdd0, pitem->Name(), formID);
  }
  return true;
}
}   // namespace f4m_1405227a0
#pragma pop_macro("VF1")

// @f4 0x140523c30
// Script::DumpTexturePalette   tesscriptfunctions_console.cpp:8855
namespace f4m_140523c40 {
class BSFixedString {
public:
  const char *data;
};
extern const char *BSFixedString_QString(const BSFixedString *);

struct NiRTTI {
  const char *name;
  const NiRTTI *base;
};
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *value = other.ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
struct GraphicsTexture {
  char pad[0x3d];
  unsigned char levels;
};
class NiTexture : public NiObject {
public:
  BSFixedString name;
  char pad[0x10];
  NiTexture *next;
  char pad2[0x8];
  GraphicsTexture *rendererData;
};
extern const char *NiTexture_GetFormatString(const NiTexture *);
extern NiTexture *NiTexture_ms_pkHead;
extern NiRTTI NiTexture_ms_RTTI;
extern char BSGraphics_gRenderer;
extern void BSGraphics_Renderer_GetTextureDimensions(void *, void *, unsigned &, unsigned &);

class TESObjectCELL;
class TESForm;
struct FormMethods {
  void *formOperations[58];
  const char *(*GetFormEditorID)(const TESForm *);
};
class TESForm {
public:
  FormMethods *methods;
};
class TESWorldSpace : public TESForm {};
class TES {
public:
  char pad[0x48];
  int gridX;
  int gridY;
  char pad2[0x8];
  TESForm *interiorCell;
};
extern TES *tes_f;
extern TESWorldSpace *TES_GetWorldSpace(const TES *);

struct ScrapHeap;
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
struct ScrapHeap {
  void *ScrapHeap_Allocate(unsigned __int64, unsigned __int64);
  void ScrapHeap_Deallocate(void *);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
static ScrapHeap *currentHeap() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  return DAT_1438cc980.MemoryManager_GetThreadScrapHeap();
}
struct ScrapString {
  char *data;
  ScrapString() {
    data = static_cast<char *>(currentHeap()->ScrapHeap_Allocate(512, 8));
    data[0] = 0;
  }
  void release() { currentHeap()->ScrapHeap_Deallocate(data); }
};

struct BSSystemFile {
  unsigned state;
  void *file;
  ~BSSystemFile();
  void setStatus(unsigned code) { state = (state & 0x80000000u) | code; }
};
extern void BSSystemFile_ctor(BSSystemFile *, const char *, int, int, bool,
                          unsigned __int64, bool);
extern void BSSystemFile_dtor(BSSystemFile *);
extern int BSSystemFile_DoWrite(BSSystemFile *, const void *, unsigned __int64,
                         unsigned __int64 &);
inline BSSystemFile::~BSSystemFile() { BSSystemFile_dtor(this); }

extern int FormatTextBuffer(char *, size_t, const char *, ...);

class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
extern bool Script_ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned &,
                          TESObjectREFR *, TESObjectREFR *, Script *,
                          ScriptLocals *, ...);

class Script {
public:
  static bool DumpTexturePalette(const SCRIPT_PARAMETER *apParameters,
                                 const char *apCompiledParams,
                                 TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript,
                                 ScriptLocals *apScriptLocals,
                                 double &afReturnValue,
                                 unsigned &auiOffset);
};

// src: PC_PDB_2019 0x140523c40
bool Script::DumpTexturePalette(const SCRIPT_PARAMETER *apParameters,
                                const char *apCompiledParams,
                                TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals,
                                double &afReturnValue, unsigned &auiOffset) {
  ScrapString input;
  if (apParameters &&
      !Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &input)) {
    input.release();
    return false;
  }
  if (!input.data[0]) {
    if (tes_f->interiorCell) {
      FormatTextBuffer(input.data, 512, "%s-INT-%s.txt", "TexDump",
                       tes_f->interiorCell->methods->GetFormEditorID(
                           tes_f->interiorCell));
    } else {
      TESWorldSpace *world = TES_GetWorldSpace(tes_f);
      if (world) {
        int y = tes_f->gridY;
        int x = tes_f->gridX;
        FormatTextBuffer(input.data, 512, "%s-%s.%i.%i.txt", "TexDump",
                         world->methods->GetFormEditorID(world), x, y);
      } else {
        FormatTextBuffer(input.data, 512, "%s-UNKNOWN.txt", "TexDump");
      }
    }
    if (!input.data[0]) {
      const char *src = "TexDump.txt";
      char *dst = input.data;
      while ((*dst++ = *src++))
        ;
    }
  }
  BSSystemFile outfile;
  BSSystemFile_ctor(&outfile, input.data, 2, 2, false, 0, false);
  input.release();
  if (!(outfile.state & 0x3fffffff)) {
    NiPointer<NiTexture> textures[3000];
    memset(textures, 0, sizeof(textures));
    for (NiTexture *tex = NiTexture_ms_pkHead; tex; tex = tex->next) {
      if (tex->rendererData) {
        __int64 slot = -1;
        int n = 0;
        size_t idx = 0;
        do {
          if (slot != -1)
            break;
          if (!textures[idx].ptr)
            slot = idx;
          idx++;
        } while (++n < 3000);
        if (slot != -1) {
          for (__int64 j = 2999; j > slot; j--)
            textures[j] = textures[j - 1];
          textures[slot] = tex;
        }
      }
    }
    int i = 0;
    NiPointer<NiTexture> *entry = textures;
    for (; i < 3000; i++, entry++) {
      NiTexture *tex = entry->ptr;
      if (!tex)
        continue;
      char name[260];
      bool rendered = false;
      bool source = false;
      for (const NiRTTI *rtti = tex->GetRTTI(); rtti; rtti = rtti->base) {
        if (rtti == &NiTexture_ms_RTTI) {
          source = true;
          break;
        }
      }
      if (source) {
        const char *path = BSFixedString_QString(&tex->name);
        if (!path || !*path)
          path = BSFixedString_QString(&tex->name);
        if (path && *path)
          strcpy_s(name, 260, path);
        else
          strcpy_s(name, 260, "UNNAMED SOURCE TEXTURE");
      } else {
        rendered = true;
        const char *path = BSFixedString_QString(&tex->name);
        if (path && *path)
          FormatTextBuffer(name, 260, "RENDERED_TEXTURE (%s)", path);
        else
          FormatTextBuffer(name, 260, "RENDERED_TEXTURE (none)");
      }
      _strlwr_s(name, 260);
      const char *category = "SYSTEM";
      if (!rendered) {
        if (strstr(name, "\\armor\\") || strstr(name, "\\actors\\") ||
            strstr(name, "\\pipboy3000\\") || strstr(name, "\\weapons\\") ||
            strstr(name, "\\decals\\") || strstr(name, "\\projectiles\\"))
          category = "ACTOR";
        else if (strstr(name, "\\fonts\\") || strstr(name, "\\interface\\"))
          category = "MENUS";
        else if (strstr(name, "\\effects\\") || strstr(name, "\\gore\\"))
          category = "EFFECTS";
        else if (strstr(name, "\\sky\\"))
          category = "SKY";
        else if (strstr(name, "textures\\terrain\\"))
          category = "LOD";
        else
          category = !strstr(name, "\\water\\") ? "MISCREF" : "WATER";
      }
      const char *format = NiTexture_GetFormatString(tex);
      unsigned levels = tex->rendererData->levels;
      unsigned ulscratch = 0;
      unsigned uiw, uih;
      BSGraphics_Renderer_GetTextureDimensions(&BSGraphics_gRenderer, tex->rendererData, uiw, uih);
      char buf[512];
      FormatTextBuffer(buf, 512,
                       "%d:\t%s\t%s\t%ux%u\t%u\t%s\trefcount %u\t%u\t%s\r\n",
                       i + 1, category, name, uiw, uih, ulscratch, format,
                       tex->m_uiRefCount - 1, levels,
                       tex->GetRTTI()->name);
      unsigned __int64 written;
      outfile.setStatus(
          BSSystemFile_DoWrite(&outfile, buf, strlen(buf) + 1, written));
    }
  }
  return true;
}
}   // namespace f4m_140523c40

// @f4 0x140524360
// Script::DumpModelMap   tesscriptfunctions_console.cpp:9095
namespace f4m_140524370 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);

    static bool DumpModelMap(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                             TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                             unsigned int& auiOffset);
};

int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class NiBinaryStream
{
public:
    NiBinaryStream();
    virtual ~NiBinaryStream();

    size_t PutS(const char* apString);

protected:
    uint64_t m_uiAbsoluteCurrentPos;
};

class BSSystemFile
{
public:
    enum ErrorCode
    {
        EC_NONE = 0
    };

    enum AccessMode
    {
        AM_READ = 0,
        AM_WRITE = 1
    };

    enum OpenMode
    {
        OM_OPEN_EXISTING = 0,
        OM_OPEN_ALWAYS = 1,
        OM_CREATE_ALWAYS = 2
    };

    BSSystemFile(const char* apPath, AccessMode aeAccessMode, OpenMode aeOpenMode, bool abSynchronous, size_t auiBufferSize,
                 bool abNoCache);
    ~BSSystemFile();

    ErrorCode Write(const void* apBuffer, size_t auiSize, size_t& auiWritten)
    {
        ErrorCode eErrorCode = DoWrite(apBuffer, auiSize, auiWritten);
        m_uiState = (m_uiState & 0x80000000) | eErrorCode;
        return eErrorCode;
    }

private:
    ErrorCode DoWrite(const void* apBuffer, size_t auiSize, size_t& auiWritten) const;

    unsigned int m_uiState; // the last error code below the top bit, which is a flag
    void* m_hFile;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int m_uiWriterThread;
    volatile unsigned int m_uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

class ModelLoader
{
public:
    void OutputModelMapContents(NiBinaryStream* apStream, unsigned int auiFlags);
};

class BSFaceGenManager;

namespace BSFaceGenDB
{
    void OutputCaches(NiBinaryStream* apStream);
}

namespace BGSBtrDB
{
    void OutputCache(NiBinaryStream* apStream, unsigned int auiFlags);
}

namespace BGSBtoDB
{
    void OutputCache(NiBinaryStream* apStream, unsigned int auiFlags);
}

extern ModelLoader* DAT_1458cee90;      // the model loader singleton
extern BSFaceGenManager* DAT_1458d0880; // the face generation manager singleton

namespace
{
    // A stream that buffers what is written to it and writes it to a file.
    class OutputInfoStream : public NiBinaryStream
    {
    public:
        OutputInfoStream(const char* apFileName)
            : kFile(apFileName, BSSystemFile::AM_WRITE, BSSystemFile::OM_CREATE_ALWAYS, false, 0, false), uiBufferedBytes(0)
        {
        }

        virtual ~OutputInfoStream() { Flush(); }

        void Flush()
        {
            if (uiBufferedBytes)
            {
                size_t uiWritten = 0;
                kFile.Write(cBuffer, uiBufferedBytes, uiWritten);
                uiBufferedBytes = 0;
            }
        }

        char cBuffer[512];
        BSSystemFile kFile;
        unsigned int uiBufferedBytes;
    };

    // Writes one line per face generation model to a stream.
    class OutputFaceGenModelsToFile
    {
    public:
        OutputFaceGenModelsToFile(NiBinaryStream* apStream) : pStream(apStream) {}

        char cLine[520];
        NiBinaryStream* pStream;
    };
}

void BSTScatterTableBase_ForEachImpl(void* apModelMap, OutputFaceGenModelsToFile& arFunctor);

// src: PC_PDB_2019 0x140524370
bool Script::DumpModelMap(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                          TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                          unsigned int& auiOffset)
{
    char input[512];
    input[0] = '\0';
    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                         apScriptLocals, input))
        return false;

    char pfileName[260];
    BSsprintf(pfileName, sizeof(pfileName), "ModelDump%s.txt", input);
    OutputInfoStream outfile(pfileName);

    if (DAT_1458cee90)
        DAT_1458cee90->OutputModelMapContents(&outfile, 0);

    OutputFaceGenModelsToFile fileFunctor(&outfile);
    outfile.PutS("BSFaceGenModelMap contents\n");
    {
        // The model map (offset 0x34b8) and the lock that guards it (offset 0x34e0) are not in the shared headers yet.
        BSFaceGenManager* pManager = DAT_1458d0880;
        BSAutoReadLock kLock(*reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(pManager) + 0x34e0));
        BSTScatterTableBase_ForEachImpl(reinterpret_cast<char*>(pManager) + 0x34b8, fileFunctor);
    }

    outfile.PutS("BSFaceGenDB cache contents:\r\n");
    BSFaceGenDB::OutputCaches(&outfile);
    outfile.PutS("Terrain chunk cache contents:\r\n");
    BGSBtrDB::OutputCache(&outfile, 0);
    outfile.PutS("LOD object block cache contents:\r\n");
    BGSBtoDB::OutputCache(&outfile, 0);
    return true;
}
}   // namespace f4m_140524370

// @f4 0x1405245c0
// Script::PerformActionFunction   tesscriptfunctions_console.cpp:17572
namespace f4m_1405245d0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  unsigned int QLength() const throw();
};

class TESForm {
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
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual const char *GetFormEditorID() const;
  char formData[0x1a - 8];
  unsigned char formType;
};
static inline const char *EditorIDOf(const TESForm *apForm) throw() {
  return apForm->GetFormEditorID();
}
class Actor;
static inline Actor *AsActor(TESForm *p) { return p->formType == 0x41 ? (Actor *)p : 0; }
class TESIdleForm;
class BGSAction : public TESForm {};
class TESObjectREFR : public TESForm {};
class Actor : public TESObjectREFR {};
class ScriptLocals;
struct SCRIPT_PARAMETER;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 0 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(unsigned value) : u(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *DAT_1458e0ae0;
static inline ConsoleLog *GetConsole() { return DAT_1458e0ae0; }

namespace BGSAnimationSystemUtils {
bool RunActionOnActor(Actor &arActor, TESActionData &arActionData,
                      bool abAllowActiveButReleasedRoots) throw();
}

class Script : public TESForm {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *,
                              unsigned int &, TESObjectREFR *, TESObjectREFR *,
                              Script *, ScriptLocals *, ...) throw();
  static bool PerformActionFunction(const SCRIPT_PARAMETER *apParameters,
                                    const char *apCompiledParams,
                                    TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer,
                                    Script *apScript,
                                    ScriptLocals *apScriptLocals,
                                    float &afReturnValue,
                                    unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1405245d0
bool Script::PerformActionFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer,
                                   Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue,
                                   unsigned int &auiOffset) {
  BGSAction *paction = 0;
  unsigned uidata = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                       apContainer, apScript, apScriptLocals, &paction,
                       &uidata))
    return false;
  afReturnValue = 0;
  if (paction) {
    TESActionData actionData(ActionInput::Normal, apRefObject, paction, 0,
                             ActionInput::Data(uidata));
    Actor *pActor = apRefObject ? AsActor(apRefObject) : 0;
    if (pActor &&
        BGSAnimationSystemUtils::RunActionOnActor(*pActor, actionData, false)) {
      const char *pEvent = actionData.AnimEvent.QString();
      GetConsole()->PrintLine("Action '%s' succeeded with event '%s'",
                              paction->GetFormEditorID(), pEvent);
      afReturnValue = 1.0f;
    } else if (actionData.AnimEvent.QLength()) {
      const char *pEvent = actionData.AnimEvent.QString();
      GetConsole()->PrintLine("Action '%s' failed with event '%s'",
                              paction->GetFormEditorID(), pEvent);
    } else {
      GetConsole()->PrintLine("Action '%s' failed to find an event",
                               paction->GetFormEditorID());
    }
  }
  return true;
}
}   // namespace f4m_1405245d0

// @f4 0x140526070
// Script::ShowInventoryVarsFunction   tesscriptfunctions_console.cpp:1859
namespace f4m_140526080 {
class BSReadWriteLock {
public:
    unsigned state[2];
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);

struct BSAutoReadLock {
    BSReadWriteLock *pLock;
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
};

class VirtualMachine {
public:
    virtual ~VirtualMachine();
    long uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T *pOld = pObject;
        if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
            delete pOld;
    }
    BSTSmartPointer &operator=(T *apObject) {
        T *pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    operator T *() const { return pObject; }
    T *pObject;
};

struct HandlePolicy {
    char data;
};

class GameVM {
public:
    char pad00[0xb0];
    VirtualMachine *pVM;
    char padb8[0x1e0 - 0xb8];
    HandlePolicy handlePolicy;
    static GameVM *GetSingleton();
};
extern GameVM *DAT_1458d3308;
inline GameVM *GameVM::GetSingleton() { return DAT_1458d3308; }

class BGSInventoryItem;
class TESBoundObject;
class TESContainer;

struct InventoryVarsFunctor {
    HandlePolicy &rPolicy;
    BSTSmartPointer<VirtualMachine> &rspVM;
    char (&rBuffer)[0x200];
};
struct StackVarsFunctor {
    TESBoundObject *&rpObject;
    HandlePolicy &rPolicy;
    BSTSmartPointer<VirtualMachine> &rspVM;
    char (&rBuffer)[0x200];
};

class BGSInventoryItem {
public:
    TESBoundObject *pObject;
    void *pStackData;
    static BGSInventoryItem &GetScratchItem();
};
extern BGSInventoryItem &BGSInventoryItem_GetScratchItem();

struct BGSInventoryList {
    char events[0x58];
    struct Items : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        BGSInventoryItem *begin() const { return empty() ? 0 : static_cast<BGSInventoryItem *>(data); }
        BGSInventoryItem *end() const { return empty() ? 0 : static_cast<BGSInventoryItem *>(data) + size; }
        struct Iterator {
            BGSInventoryItem *ptr;
            explicit Iterator(BGSInventoryItem *p) : ptr(p) {}
            BGSInventoryItem &operator*() const { return *ptr; }
            void operator++() { ++ptr; }
            bool operator!=(const Iterator &other) const { return ptr != other.ptr; }
        };
    } DataA;
    float fCachedWeight;
    unsigned hOwner;
    BSReadWriteLock RWLock;
};

class TESObjectREFR {
public:
    char pad00[0xf8];
    BGSInventoryList *pInventoryList;
};

struct ContainerVisitor {
    BGSInventoryItem &rScratch;
    const InventoryVarsFunctor &rVisit;
};

extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *self);
extern void TESContainer_ForEachContainerObject(TESContainer *apContainer, const ContainerVisitor &arVisitor);
extern void BGSInventoryItem_ForEachStack(BGSInventoryItem *apItem, const StackVarsFunctor &arVisit);

class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
extern bool Script_ParseParameters(const SCRIPT_PARAMETER *arg0, const char *arg1, unsigned int &arg2, TESObjectREFR *arg3,
                          TESObjectREFR *arg4, Script *arg5, ScriptLocals *arg6, ...);

class Script {
public:
    static bool ShowInventoryVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                          TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                          ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset);
};

// src: PC_PDB_2019 0x140526080
bool Script::ShowInventoryVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                       ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset) {
    char papyrusVarAndScriptName[0x200] = "";
    if (apRefObject &&
        Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                      papyrusVarAndScriptName)) {
        BSTSmartPointer<VirtualMachine> spvm;
        spvm = GameVM::GetSingleton()->pVM;
        InventoryVarsFunctor visit = {GameVM::GetSingleton()->handlePolicy, spvm, papyrusVarAndScriptName};
        BGSInventoryList *list = apRefObject->pInventoryList;
        if (list) {
            BSAutoReadLock lock(list->RWLock);
            for (BGSInventoryList::Items::Iterator it(list->DataA.begin()), end(list->DataA.end()); it != end; ++it) {
                BGSInventoryItem &item = *it;
                TESBoundObject *pObject = item.pObject;
                if (pObject) {
                    StackVarsFunctor stackVisit = {pObject, visit.rPolicy, visit.rspVM, visit.rBuffer};
                    BGSInventoryItem_ForEachStack(&item, stackVisit);
                }
            }
        } else if (TESContainer *container = TESObjectREFR_HasContainer(apRefObject)) {
            ContainerVisitor v = {BGSInventoryItem_GetScratchItem(), visit};
            TESContainer_ForEachContainerObject(container, v);
        }
    }
    return true;
}
}   // namespace f4m_140526080

// @f4 0x140526bf0
// Script::ShowMenu   tesscriptfunctions_console.cpp:12918
namespace f4m_140526c00 {
// src: F03 script command ABI; target BSFixedString constructor/destructor symbols.
struct BSFixedString{const char* value;BSFixedString(const char*);~BSFixedString();};struct Manager{void UIMessageQueue_AddMessage(const BSFixedString&,unsigned);};extern Manager* DAT_1458d0ac8;extern bool Script_ParseParameters(void*,void*,unsigned*,void*,void*,void*,void*,...);
bool Script_ShowMenu(void* params,void* data,void* object,void* containing,void* script,void* events,double* result,unsigned* offset){char text[0x104];if(!Script_ParseParameters(params,data,offset,object,containing,script,events,text))return false;Manager* manager=DAT_1458d0ac8;manager->UIMessageQueue_AddMessage(BSFixedString(text),1);return true;}
}   // namespace f4m_140526c00

// @f4 0x140528510
// Script::CallPapyrusFunction   tesscriptfunctions_console.cpp:15326
namespace f4m_140528520 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140528520Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140528520Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);

    const char* pData;
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 BSScrapArray
class Unknown140528520StringArray {
public:
    explicit Unknown140528520StringArray(uint32_t auiCount)
    {
        BSTArrayBase_ctor(&base);
        base.size = 0;
        Unknown140528520Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        bool reserved = BSTArrayBase_InitialReserve(&base, functor, auiCount, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (reserved) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            for (uint32_t i = 0; i < auiCount; ++i) {
                if (item) {
                    new (item) BSFixedString();
                }
                ++item;
            }
            base.size = auiCount;
        }
    }
    ~Unknown140528520StringArray()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString& operator[](uint32_t auiIndex) { return static_cast<BSFixedString*>(allocator.pBuffer)[auiIndex]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CallGlobalPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
    static bool CallPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// The handle policy of the script virtual machine.  src: PC_PDB_2019 BSScript::IObjectHandlePolicy
class Unknown140528520HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject);
};

// The script virtual machine, an intrusively ref-counted object.  src: PC_PDB_2019 BSScript::IVirtualMachine
class Unknown140528520VirtualMachine {
public:
    virtual ~Unknown140528520VirtualMachine();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual Unknown140528520HandlePolicy& GetObjectHandlePolicy();

    uint32_t uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>.
class Unknown140528520VMPtr {
public:
    Unknown140528520VMPtr(Unknown140528520VirtualMachine* apObject) : pObject(nullptr)
    {
        if (apObject) {
            pObject = apObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    ~Unknown140528520VMPtr()
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0) {
            delete pObject;
        }
    }

    Unknown140528520VirtualMachine* operator->() const { return pObject; }

    Unknown140528520VirtualMachine* pObject;
};

// The game's script machine holder; its virtual machine at 0xb0.  src: PC_PDB_2019 GameVM
struct Unknown140528520GameVM {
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    Unknown140528520VirtualMachine* spVirtualMachine;
};

extern Unknown140528520GameVM* DAT_1458d3308;

// Calls a global papyrus function by its "script.function" name.  src: PC_PDB_2019 0x140533d20
// (`anonymous namespace'::DispatchPapyrusFunction)
bool DispatchPapyrusFunction_f(uint64_t aHandle, const char* const apCurParamString, const Unknown140528520StringArray& arParams, const Script* const apScript, const ScriptLocals* const apScriptLocals);

// src: PC_PDB_2019 0x140528520
bool Script::CallPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char papyrusFunctionAndScriptName[512] = "";
    char papyrusArgs[10][512] = { "", "", "", "", "", "", "", "", "", "" };
    bool result = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, papyrusFunctionAndScriptName,
            papyrusArgs[0], papyrusArgs[1], papyrusArgs[2], papyrusArgs[3], papyrusArgs[4], papyrusArgs[5], papyrusArgs[6], papyrusArgs[7], papyrusArgs[8], papyrusArgs[9])) {
        if (apRefObject && papyrusFunctionAndScriptName[0] != '\0') {
            Unknown140528520StringArray kparams(10);
            for (uint32_t i = 0; i < 10; ++i) {
                kparams[i] = papyrusArgs[i];
            }
            Unknown140528520VMPtr spvm(DAT_1458d3308->spVirtualMachine);
            result = DispatchPapyrusFunction_f(spvm->GetObjectHandlePolicy().GetHandleForObject(apRefObject->cFormType, apRefObject), papyrusFunctionAndScriptName, kparams, apScript, apScriptLocals);
        } else {
            DAT_1458e0ae0->PrintLine("No reference selected or no function given");
        }
    }
    return result;
}
}   // namespace f4m_140528520

// @f4 0x1405288e0
// Script::CallQuestPapyrusFunction   tesscriptfunctions_console.cpp:15373
namespace f4m_1405288f0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405288f0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown1405288f0Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);

    const char* pData;
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 BSScrapArray
class Unknown1405288f0StringArray {
public:
    explicit Unknown1405288f0StringArray(uint32_t auiCount)
    {
        BSTArrayBase_ctor(&base);
        base.size = 0;
        Unknown1405288f0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        bool reserved = BSTArrayBase_InitialReserve(&base, functor, auiCount, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (reserved) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            for (uint32_t i = 0; i < auiCount; ++i) {
                if (item) {
                    new (item) BSFixedString();
                }
                ++item;
            }
            base.size = auiCount;
        }
    }
    ~Unknown1405288f0StringArray()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString& operator[](uint32_t auiIndex) { return static_cast<BSFixedString*>(allocator.pBuffer)[auiIndex]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CallQuestPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// The handle policy of the script virtual machine.  src: PC_PDB_2019 BSScript::IObjectHandlePolicy
class Unknown1405288f0HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject);
};

// The script virtual machine, an intrusively ref-counted object.  src: PC_PDB_2019 BSScript::IVirtualMachine
class Unknown1405288f0VirtualMachine {
public:
    virtual ~Unknown1405288f0VirtualMachine();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual Unknown1405288f0HandlePolicy& GetObjectHandlePolicy();

    uint32_t uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>.
class Unknown1405288f0VMPtr {
public:
    Unknown1405288f0VMPtr(Unknown1405288f0VirtualMachine* apObject) : pObject(nullptr)
    {
        if (apObject) {
            pObject = apObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    ~Unknown1405288f0VMPtr()
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0) {
            delete pObject;
        }
    }

    Unknown1405288f0VirtualMachine* operator->() const { return pObject; }

    Unknown1405288f0VirtualMachine* pObject;
};

// The game's script machine holder; its virtual machine at 0xb0.  src: PC_PDB_2019 GameVM
struct Unknown1405288f0GameVM {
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    Unknown1405288f0VirtualMachine* spVirtualMachine;
};

extern Unknown1405288f0GameVM* DAT_1458d3308;

// Calls a global papyrus function by its "script.function" name.  src: PC_PDB_2019 0x140533d20
// (`anonymous namespace'::DispatchPapyrusFunction)
bool DispatchPapyrusFunction_f(uint64_t aHandle, const char* const apCurParamString, const Unknown1405288f0StringArray& arParams, const Script* const apScript, const ScriptLocals* const apScriptLocals);

// A quest form; its form type byte at 0x1a.  src: PC_PDB_2019 TESForm
class Unknown1405288f0Quest {
public:
    virtual ~Unknown1405288f0Quest();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019 0x1405288f0
bool Script::CallQuestPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Unknown1405288f0Quest* pquest = nullptr;
    char papyrusFunctionAndScriptName[512] = "";
    char papyrusArgs[10][512] = { "", "", "", "", "", "", "", "", "", "" };
    bool result = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, papyrusFunctionAndScriptName,
            papyrusArgs[0], papyrusArgs[1], papyrusArgs[2], papyrusArgs[3], papyrusArgs[4], papyrusArgs[5], papyrusArgs[6], papyrusArgs[7], papyrusArgs[8], papyrusArgs[9])) {
        if (pquest && papyrusFunctionAndScriptName[0] != '\0') {
            Unknown1405288f0StringArray kparams(10);
            for (uint32_t i = 0; i < 10; ++i) {
                kparams[i] = papyrusArgs[i];
            }
            Unknown1405288f0VMPtr spvm(DAT_1458d3308->spVirtualMachine);
            result = DispatchPapyrusFunction_f(spvm->GetObjectHandlePolicy().GetHandleForObject(pquest->formType, pquest), papyrusFunctionAndScriptName, kparams, apScript, apScriptLocals);
        } else {
            DAT_1458e0ae0->PrintLine("No quest or function given");
        }
    }
    return result;
}
}   // namespace f4m_1405288f0

// @f4 0x140528cc0
// Script::CallGlobalPapyrusFunction   tesscriptfunctions_console.cpp:15422
namespace f4m_140528cd0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140528cd0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140528cd0Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);

    const char* pData;
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 BSScrapArray
class Unknown140528cd0StringArray {
public:
    explicit Unknown140528cd0StringArray(uint32_t auiCount)
    {
        BSTArrayBase_ctor(&base);
        base.size = 0;
        Unknown140528cd0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        bool reserved = BSTArrayBase_InitialReserve(&base, functor, auiCount, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (reserved) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            for (uint32_t i = 0; i < auiCount; ++i) {
                if (item) {
                    new (item) BSFixedString();
                }
                ++item;
            }
            base.size = auiCount;
        }
    }
    ~Unknown140528cd0StringArray()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString& operator[](uint32_t auiIndex) { return static_cast<BSFixedString*>(allocator.pBuffer)[auiIndex]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CallGlobalPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// The handle policy of the script virtual machine.  src: PC_PDB_2019 BSScript::IObjectHandlePolicy
class Unknown140528cd0HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
};

// The script virtual machine, an intrusively ref-counted object.  src: PC_PDB_2019 BSScript::IVirtualMachine
class Unknown140528cd0VirtualMachine {
public:
    virtual ~Unknown140528cd0VirtualMachine();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual Unknown140528cd0HandlePolicy& GetObjectHandlePolicy();

    uint32_t uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>.
class Unknown140528cd0VMPtr {
public:
    Unknown140528cd0VMPtr(Unknown140528cd0VirtualMachine* apObject) : pObject(nullptr)
    {
        if (apObject) {
            pObject = apObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    ~Unknown140528cd0VMPtr()
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0) {
            delete pObject;
        }
    }

    Unknown140528cd0VirtualMachine* operator->() const { return pObject; }

    Unknown140528cd0VirtualMachine* pObject;
};

// The game's script machine holder; its virtual machine at 0xb0.  src: PC_PDB_2019 GameVM
struct Unknown140528cd0GameVM {
    uint64_t unk00[22];
    Unknown140528cd0VirtualMachine* spVirtualMachine;
};

extern Unknown140528cd0GameVM* DAT_1458d3308;

// Calls a global papyrus function by its "script.function" name.  src: PC_PDB_2019 0x140533d20
// (`anonymous namespace'::DispatchPapyrusFunction)
bool DispatchPapyrusFunction_f(uint64_t aHandle, const char* const apCurParamString, const Unknown140528cd0StringArray& arParams, const Script* const apScript, const ScriptLocals* const apScriptLocals);

// src: PC_PDB_2019 0x140528cd0
bool Script::CallGlobalPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char papyrusFunctionAndScriptName[512] = "";
    char papyrusArgs[10][512] = { "", "", "", "", "", "", "", "", "", "" };
    bool result = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, papyrusFunctionAndScriptName,
            papyrusArgs[0], papyrusArgs[1], papyrusArgs[2], papyrusArgs[3], papyrusArgs[4], papyrusArgs[5], papyrusArgs[6], papyrusArgs[7], papyrusArgs[8], papyrusArgs[9])) {
        if (papyrusFunctionAndScriptName[0] != '\0') {
            Unknown140528cd0StringArray kparams(10);
            for (uint32_t i = 0; i < 10; ++i) {
                kparams[i] = papyrusArgs[i];
            }
            Unknown140528cd0VMPtr spvm(DAT_1458d3308->spVirtualMachine);
            result = DispatchPapyrusFunction_f(spvm->GetObjectHandlePolicy().EmptyHandle(), papyrusFunctionAndScriptName, kparams, apScript, apScriptLocals);
        } else {
            DAT_1458e0ae0->PrintLine("No function given");
        }
    }
    return result;
}
}   // namespace f4m_140528cd0

// @f4 0x14052a2f0
// Script::DumpInputEnableLayers   tesscriptfunctions_console.cpp:18827
namespace f4m_14052a300 {
extern const char DAT_142ca02e8[], DAT_142c59088[], DAT_142ca0308[];

struct DiagnosticRecord {
    uint32_t id;
    BSFixedString name;
    uint32_t firstKey;
    uint32_t secondKey;
};

struct QueueAllocator_FUN_141b13830 {
    QueueAllocator_FUN_141b13830() throw();
    void* state;
};

template <class T>
struct DiagnosticBlock {
    T entries[32];
    DiagnosticBlock* next;
};

template <class T>
struct DiagnosticQueue {
    typedef DiagnosticBlock<T> Block;

    DiagnosticQueue() throw()
        : firstBlock(0), lastLink(&firstBlock), lastBlock(0),
          spareBlocks(0), back(0), front(0), count(0) {}

    QueueAllocator_FUN_141b13830 allocator;
    Block* firstBlock;
    Block** lastLink;
    Block* lastBlock;
    Block* spareBlocks;
    T* back;
    T* front;
    uint32_t count;
};

typedef DiagnosticQueue<BSFixedString> DiagnosticNames;

class ChunkQueue_14054a010 : public DiagnosticQueue<DiagnosticRecord> {
public:
    ~ChunkQueue_14054a010() throw();
};

void BSInputEnableManager_GetAllActiveDisables(void*, ChunkQueue_14054a010*, uint32_t*, uint32_t*) throw();
void BSInputEnableManager_UserEventFlagsToStrings(uint32_t, bool, DiagnosticNames*) throw();
void BSInputEnableManager_OtherEventFlagsToStrings(uint32_t, bool, DiagnosticNames*) throw();
void BSTObjectArena_ForEach(const ChunkQueue_14054a010*, DiagnosticNames**) throw();
void BSTObjectArena_dtor(DiagnosticNames*) throw();
void ConsoleLog_PrintLine(void*, const char*, ...) throw();
int FormatTextBuffer(char*, size_t, const char*, ...) throw();
const char* BSFixedString_QString(const BSFixedString*) throw();

extern int (*imp_strcat_s)(char*, size_t, const char*);
extern void* DAT_1458e0ae0;
extern void* DAT_1458d0780;
extern const char DAT_142ca0300[], DAT_142ca0304[];

bool Script_DumpInputEnableLayers(const void*, const char*, void*, void*, void*, void*, double*, uint32_t*) {
    uint32_t firstKey;
    uint32_t secondKey;
    ChunkQueue_14054a010 layers;
    BSInputEnableManager_GetAllActiveDisables(DAT_1458d0780, &layers, &firstKey, &secondKey);

    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca02e8);
    DiagnosticNames names;
    BSInputEnableManager_UserEventFlagsToStrings(firstKey, true, &names);
    BSInputEnableManager_OtherEventFlagsToStrings(secondKey, true, &names);

    char output[256];
    output[0] = 0;
    memset(output + 1, 0, sizeof(output) - 1);
    FormatTextBuffer(output, sizeof(output), DAT_142ca0304);

    uint32_t remaining = names.count;
    if (remaining) {
        DiagnosticNames::Block* block = names.firstBlock;
        const BSFixedString* name = names.front;
        const BSFixedString* end = block->entries + 32;
        bool first = true;
        do {
            --remaining;
            if (!first)
                imp_strcat_s(output, sizeof(output), DAT_142ca0300);
            imp_strcat_s(output, sizeof(output), BSFixedString_QString(name));
            ++name;
            first = false;
            if (name >= end) {
                block = block->next;
                if (block) {
                    name = block->entries;
                    end = block->entries + 32;
                }
            }
        } while (remaining);
    } else {
        imp_strcat_s(output, sizeof(output), DAT_142c59088);
    }
    ConsoleLog_PrintLine(DAT_1458e0ae0, output);
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca0308);
    if (layers.count > 0) {
        DiagnosticNames* scratchNames = &names;
        BSTObjectArena_ForEach(&layers, &scratchNames);
    }
    BSTObjectArena_dtor(&names);
    return true;
}
}   // namespace f4m_14052a300

// @f4 0x14052e160
// Script::StartPapyrusScriptProfile   tesscriptfunctions_console.cpp:17031
namespace f4m_14052e170 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void* data;
};

struct ScriptProfiler
{
    void GameScript_Profiler_RegisterScriptForProfile(const BSFixedString& scriptName);
};

struct ProfilerSource
{
    ScriptProfiler* GameVM_GetProfiler();
};

struct ConsoleLog
{
    void ConsoleLog_PrintLine(const char* message);
};

extern ProfilerSource* DAT_1458d3308;
extern ConsoleLog* DAT_1458e0ae0;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t* opcodeOffsetPtr, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);

// src: STRING "StartPapyrusScriptProfile"
bool Cmd_StartPapyrusScriptProfile_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result, uint32_t& opcodeOffsetPtr)
{
    char scriptName[0x200];
    memset(scriptName, 0, sizeof(scriptName));
    if (!Script_ParseParameters(paramInfo, scriptData, &opcodeOffsetPtr, thisObj, containingObj, script, locals, scriptName))
        return false;
    ScriptProfiler* profiler = DAT_1458d3308->GameVM_GetProfiler();
    if (profiler)
        profiler->GameScript_Profiler_RegisterScriptForProfile(BSFixedString(scriptName));
    else
        DAT_1458e0ae0->ConsoleLog_PrintLine("Papyrus profiling is disabled - profile request ignored");
    return true;
}
}   // namespace f4m_14052e170

// @f4 0x140533590
// `anonymous namespace'::CalculateAliasFromString   tesscriptfunctions_console.cpp:1177
namespace f4m_1405335a0 {
// src: PC_PDB_2019 (BSFixedString: the interned string and its out-of-line members)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    BSFixedString& operator=(const char* apString);
    unsigned int QLength() const;
    const char* QString() const;

    void* pData;
};

extern unsigned int DAT_1458d4178;      // guard of the shared empty string
extern BSFixedString DAT_1458d4170;     // the shared empty string
extern const char DAT_142c4bb83[];      // ""
void QEmptyString_2_destroy_empty();                   // destroys the shared empty string at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

class Script;
class ScriptLocals;
class BGSBaseAlias;

// src: PC_PDB_2019 (TESQuest::GetAlias)
class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(const BSFixedString& arName) const;
};

bool CalculateFormFromString(const char* const apString, const Script* const apScript, const ScriptLocals* const apLocals, TESForm*& arpForm);

extern TESQuest* Console_pScopeQuest;   // the quest console commands use when the text names none

namespace
{
// Finds the alias named by "Quest.Alias" (or just "Alias" on the default quest).
// src: PC_PDB_2019 0x1405335a0
bool CalculateAliasFromString(const char* const apString, const Script* const apScript, const ScriptLocals* const apScriptLocals, BGSBaseAlias*& arpOutAlias)
{
    TESQuest* pquestForm = Console_pScopeQuest;
    bool bFound = false;
    BSFixedString questName;
    BSFixedString aliasName;
    questName = QEmptyString();
    aliasName = apString;
    const char* pDot = strchr(apString, '.');
    if (pDot)
    {
        const unsigned int uiSize = (unsigned int)strlen(apString) + 1;
        MemoryManager::AutoScrapBuffer kBuffer(uiSize, 8);
        char* pCopy = static_cast<char*>(kBuffer.pPtr);
        strcpy_s(pCopy, uiSize, apString);
        pCopy[pDot - apString] = '\0';
        questName = pCopy;
        aliasName = pDot + 1;
    }
    if (questName.QLength())
    {
        TESForm* pForm = 0;
        if (CalculateFormFromString(questName.QString(), apScript, apScriptLocals, pForm) && pForm && pForm->cFormType == 0x50)   // a quest
            pquestForm = static_cast<TESQuest*>(pForm);
        else
            pquestForm = 0;
    }
    if (pquestForm)
    {
        arpOutAlias = pquestForm->GetAlias(aliasName);
        bFound = arpOutAlias != 0;
    }
    return bFound;
}
}
}   // namespace f4m_1405335a0

// @f4 0x140533d10
// `anonymous namespace'::DispatchPapyrusFunction   tesscriptfunctions_console.cpp:1593
namespace f4m_140533d20 {
// src: PC_PDB_2019 0x140533d20
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

class Script;
class ScriptLocals;
struct BSTSmartPointerIntrusiveRefCount;

struct ConsoleLog {
    void PrintLine(const char* format, ...);
};
extern ConsoleLog* DAT_1458e0ae0;
extern void* DAT_142ca2408;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    const char* QString() const;

    void* pData;
};

template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* p) : pPtr(0) {
        if (p) {
            pPtr = p;
            _InterlockedIncrement(&pPtr->refCount);
        }
    }
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Release(1);
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {
class TypeInfo {
public:
    TypeInfo() : m_data(0) { m_low = 0; }

    union {
        uint64_t m_data;
        uint32_t m_low;
    };
};

class Variable {
public:
    Variable() : varType(), varData(0) {}
    ~Variable() { Cleanup(); }
    void Cleanup();

    void AssignPublic(const Variable& src) { Assign(src); }

private:
    void Assign(const Variable& src);

public:
    TypeInfo varType;
    uint64_t varData;
};

class Object {
public:
    ~Object();
    uint32_t DecRef();
};

class IFunction {
public:
    virtual void Release(uint32_t flags) = 0;
    virtual BSFixedString* GetName() = 0;
    virtual void* GetObjectTypeName() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint32_t GetParamCount() = 0;
    virtual void GetParam(uint32_t index, BSFixedString* name, TypeInfo* type) = 0;

    long refCount;
};

struct CallableBase {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void DeleteThis(bool dealloc) = 0;
};

struct FuncStorage {
    void* vtbl;
    void* paramArray;
    uint64_t pad;
};

struct StdFunc {
    FuncStorage storage;
    CallableBase* impl;

    StdFunc(void* arg) {
        storage.vtbl = &DAT_142ca2408;
        storage.paramArray = arg;
        impl = reinterpret_cast<CallableBase*>(&storage);
    }
    ~StdFunc() {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<CallableBase*>(&storage));
            impl = 0;
        }
    }
};

class IVirtualMachine {
public:
    virtual void Release(uint32_t flags) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual bool DispatchStaticCall(void* objName, BSFixedString* funcName, const StdFunc& functor, void* result) = 0;
    virtual bool DispatchMethodCall(BSTSmartPointer<Object>* obj, BSFixedString* funcName, const StdFunc& functor, void* result) = 0;

    long refCount;
};
}

template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        BSScript::Object* p = pPtr;
        if (p && p->DecRef() == 0) {
            p->~Object();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }
    BSScript::Object* pPtr;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QData() { return reinterpret_cast<T*>(this->data); }
    ~BSTArray() {
        if (this->data) {
            uint32_t n = this->size;
            if (n) {
                size_t count = n;
                T* p = QData();
                do {
                    p->~T();
                    ++p;
                    --count;
                } while (count);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class GameVM {
public:
    uint8_t unk00[0xb0];
    BSScript::IVirtualMachine* m_virtualMachine;
};
extern GameVM* DAT_1458d3308;

struct LoopContext {
    BSTSmartPointer<BSScript::IFunction>* spfunction;
    uint32_t* curParam;
};

bool PapyrusStringToFunction(uint64_t aTargetCObj, const char* const apScriptAndFunctionName,
                   BSScript::IVirtualMachine* vm,
                   BSTSmartPointer<BSScript::Object>& outObject,
                   BSTSmartPointer<BSScript::IFunction>& outFunction);
bool PapyrusStringToVar(const BSFixedString* paramName, const Script* const apScript,
                   const ScriptLocals* const apScriptLocals, const BSScript::TypeInfo* paramType,
                   BSScript::IVirtualMachine* vm, BSScript::Variable* outVar, LoopContext* ctx);

struct Z0 { ~Z0() {} };
namespace {
bool DispatchPapyrusFunction(uint64_t aTargetCObj, const char* const apScriptAndFunctionName,
                             const BSScrapArray<BSFixedString>& aParameters,
                             const Script* const apScript, const ScriptLocals* const apScriptLocals)
{
    bool result = false;
    BSTSmartPointer<BSScript::IVirtualMachine> vm(DAT_1458d3308->m_virtualMachine);
    BSTSmartPointer<BSScript::Object> spobject;
    BSTSmartPointer<BSScript::IFunction> spfunction;

    if (PapyrusStringToFunction(aTargetCObj, apScriptAndFunctionName, vm, spobject, spfunction)) {
        uint32_t paramCount = spfunction->GetParamCount();
        result = true;

        BSScrapArray<BSScript::Variable> parameters;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&parameters);
            parameters.size = 0;
            if (parameters.InitialReserve(functor, paramCount, sizeof(BSScript::Variable))) {
                if (paramCount != 0) {
                    BSScript::Variable* data = parameters.QData();
                    for (uint32_t j = 0; j < paramCount; ++j)
                        new (&data[j]) BSScript::Variable();
                    parameters.size = paramCount;
                }
            }
        }

        uint32_t curParam = 0;
        if (paramCount != 0) {
            LoopContext loopCtx;
            loopCtx.spfunction = &spfunction;
            loopCtx.curParam = &curParam;

            for (; curParam < paramCount; ++curParam) {
                BSFixedString curParamString;
                if (curParam < aParameters.size)
                    curParamString = reinterpret_cast<const BSFixedString*>(aParameters.data)[curParam];

                BSFixedString paramName;
                BSScript::TypeInfo paramType;
                spfunction->GetParam(curParam, &paramName, &paramType);

                BSScript::Variable curVar;
                result = PapyrusStringToVar(&curParamString, apScript, apScriptLocals, &paramType, vm, &curVar, &loopCtx);
                if (result)
                    parameters.QData()[curParam].AssignPublic(curVar);
            }
        }

        if (result && (Z0(), true)) {
            bool called = false;
            if (spobject.pPtr == 0) {
                BSScript::StdFunc functor(&parameters);
                BSTSmartPointer<BSScript::IVirtualMachine> callResult;
                called = vm->DispatchStaticCall(spfunction->GetObjectTypeName(), spfunction->GetName(), functor, &callResult);
            } else {
                BSScript::StdFunc functor(&parameters);
                BSTSmartPointer<BSScript::IVirtualMachine> callResult;
                called = vm->DispatchMethodCall(&spobject, spfunction->GetName(), functor, &callResult);
            }

            if (!called)
                DAT_1458e0ae0->PrintLine("Failed calling function %s for unknown reasons", spfunction->GetName()->QString());
        }
    }

    return result;
}
}
}   // namespace f4m_140533d20

// @f4 0x140534320
// <lambda_700a308533c4e1edba4b7f9e601ba2ea>::operator()   tesscriptfunctions_console.cpp:1880
namespace f4m_140534330 {
extern char DAT_142c9c188;
extern char DAT_142ca2548;

// BSScript::IVirtualMachine: vptr@0, uiRefCount@8 (PDB size 16, BSIntrusiveRefCounted@8).
class IVirtualMachine140534330
{
public:
    virtual ~IVirtualMachine140534330();
    long uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>: pPtr@0.
struct BSTSmartPointerVM140534330
{
    IVirtualMachine140534330* pPtr;
    BSTSmartPointerVM140534330() : pPtr(0) {}
    BSTSmartPointerVM140534330(const BSTSmartPointerVM140534330& rhs)
    {
        pPtr = rhs.pPtr;
        if (rhs.pPtr)
            _InterlockedIncrement(&rhs.pPtr->uiRefCount);
    }
    ~BSTSmartPointerVM140534330()
    {
        IVirtualMachine140534330* ptr = pPtr;
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0)
            delete ptr;
    }
};

// NiPointer<T> (shape from PC_PDB_2019 NiPointer<TESObjectREFR>, library L0582)
template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template<class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

struct ArStack140534330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* extraDataList;
    uint32_t unk20;
};

struct PrintItemHeader140534330
{
    bool* headerPrinted;
    ArStack140534330* arStack;
    void* capturedForm;
};

template<class T>
struct FuncImpl140534330
{
    void* vtable;
    T functor;
    FuncImpl140534330(void* vt, const T& f) : vtable(vt), functor(f) {}
};

// BSTThreadScrapFunction<void()>: std::function storage@0 (0x18), _Ptr@0x18, size 0x20.
void* ScrapHeap_Allocate(void* scrapHeap, uint64_t size, uint64_t alignment);

struct BSTThreadScrapFunction140534330
{
    void* storage00;
    void* storage08;
    void* storage10;
    void* pPtr;

    template<class T>
    BSTThreadScrapFunction140534330(T functor)
    {
        void* scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        uint32_t allocationSize = 0x28;
        uint32_t allocationAlignment = allocationSize - 0x20;
        FuncImpl140534330<T>* impl = (FuncImpl140534330<T>*)ScrapHeap_Allocate(scrapHeap, allocationSize, allocationAlignment);
        if (impl)
        {
            ::new (impl) FuncImpl140534330<T>(&DAT_142ca2548, functor);
        }
        else
            impl = 0;
        pPtr = impl;
    }
    ~BSTThreadScrapFunction140534330()
    {
        if (pPtr)
            ((void(*)(void*, bool))(*(void***)pPtr)[4])(pPtr, pPtr != (void*)this);
    }
};

struct IAliasFunctor140534330
{
    void* vtable;
    IAliasFunctor140534330() { vtable = &DAT_142c9c188; }
};

struct AliasFunctor140534330 : IAliasFunctor140534330
{
    BSTThreadScrapFunction140534330 CallerHeader;
    BSTSmartPointerVM140534330 spVM;
    const char* PapyrusVarAndScriptName;

    template<class T>
    AliasFunctor140534330(const BSTSmartPointerVM140534330& vm, const char* name, T header)
        : CallerHeader(header), spVM(vm), PapyrusVarAndScriptName(name)
    {
    }
};

struct Lambda140534330
{
    void* capturedForm;
    uint64_t unk08;
    BSTSmartPointerVM140534330* spVM;
    const char* PapyrusVarAndScriptName;
};

void ExtraDataList_GetUniqueID(void* extraDataList, uint16_t* uniqueID, uint32_t* baseID);
uint64_t GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t uniqueID, uint32_t baseID);
void PrintPapyrusValues_2(uint64_t target, const BSTSmartPointerVM140534330* vm, const char* name, void** printHeader);
void* ExtraDataList_GetOriginalReferenceHandle(void* extraDataList, void* handleOut);
bool TESObjectREFR_HasAlias(TESObjectREFR* reference);
void TESObjectREFR_ForEachAlias(TESObjectREFR* reference, IAliasFunctor140534330* functor);

// Stands in for a check the release build compiles out: the game still zeroes the flag word of a conditional
// temporary on entry, which only a temporary inside such a dead condition leaves behind.
static inline bool TraceEnabled() { return false; }

// src: PC_PDB_2019 0x140534330
int lambda_700a3085_op_call(Lambda140534330* lambda, ArStack140534330* arStack)
{
    if (TraceEnabled() && NiPointer<TESObjectREFR>().m_pObject) {
    }
    bool headerPrinted;
    uint32_t uniqueID;
    void* capturedForm = lambda->capturedForm;
    auto printItemHeader = [&headerPrinted, arStack, capturedForm]() {
        headerPrinted = headerPrinted && (arStack != 0) && (capturedForm != 0);
    };
    uint32_t baseID;
    headerPrinted = false;
    *reinterpret_cast<uint16_t*>(&uniqueID) = 0;
    baseID = 0;

    ExtraDataList_GetUniqueID(arStack->extraDataList, reinterpret_cast<uint16_t*>(&uniqueID), &baseID);
    if ((uint16_t)uniqueID != 0)
    {
        uint64_t printTarget = GameScript_HandlePolicy_GetHandleForInventoryID((uint16_t)uniqueID, baseID);
        void* printHeaderPtr = &printItemHeader;
        PrintPapyrusValues_2(printTarget, lambda->spVM, lambda->PapyrusVarAndScriptName, &printHeaderPtr);
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    void* handlePtr = ExtraDataList_GetOriginalReferenceHandle(arStack->extraDataList, &handle);
    NiPointer<TESObjectREFR> sporiginalRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >*)handlePtr, sporiginalRef);

    TESObjectREFR* originalRef = sporiginalRef.m_pObject;
    if (!originalRef)
        return 1;

    if (TESObjectREFR_HasAlias(originalRef))
    {
        AliasFunctor140534330 aliasFunctor(*lambda->spVM, lambda->PapyrusVarAndScriptName, printItemHeader);
        TESObjectREFR_ForEachAlias(originalRef, &aliasFunctor);
    }

    return 1;
}
}   // namespace f4m_140534330

// @f4 0x140534e30
// <lambda_209a4227f55eae7bcb900fb3220bfcc7>::operator()   tesscriptfunctions_console.cpp:6834
namespace f4m_140534e40 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
			DeleteThis();
	}
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();
	char pad08[0x18];
	BSHandleRefObject handleRefObject;
	void DecRefCount() { handleRefObject.DecRefCount(); }
	float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool a, bool b, bool c) const;
};

class Actor : public TESObjectREFR
{
};

template<class T>
class NiPointer
{
public:
	T* m_pObject;
	NiPointer() : m_pObject(0) {}
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }
};

template<int A, int B>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template<class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	H handle;
	BSPointerHandle(const BSPointerHandle& r) : handle(r.handle) {}
};

class HandleManager;

template<class T, class M>
class BSPointerHandleManagerInterface
{
public:
	static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& ptr);
};

template<class A, class B>
struct BSTTuple
{
	A first;
	B second;
};

class BSScrapArrayAllocator;

template<class T, class Alloc>
class BSTArray
{
public:
	void* data;
	template<class A, class B> unsigned int Add(A a, B b);
};

extern TESObjectREFR* pPlayer;

typedef BSTArray<BSTTuple<float, BSPointerHandle<TESObjectREFR> >, BSScrapArrayAllocator> DistArray;

struct Lambda_140534e40
{
	DistArray* pArray;
	int lambda_209a4227_op_call(BSPointerHandle<Actor>& ahActor) const;
};

// src: PC_PDB_2019 0x140534e40
int Lambda_140534e40::lambda_209a4227_op_call(BSPointerHandle<Actor>& ahActor) const
{
	NiPointer<Actor> spactor;
	BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
	if (spactor)
	{
		pArray->Add(spactor->GetDistanceSqFromReference(pPlayer, false, false, true), ahActor);
	}
	return 1;
}
}   // namespace f4m_140534e40

// @f4 0x1405364f0
// <lambda_370534308edc92bbeaeaa17d993f7d04>::operator()   tesscriptfunctions_console.cpp:20902
namespace f4m_140536500 {
// src: PC_PDB_2019 0x140536500
// A console command's per-stack lambda (Shared/TESForms/Gameplay/TESScriptFunctions_Console.cpp): adds each
// inventory stack of the source to the target reference and, when the stack was equipped and there is an actor,
// equips the item on the actor under the next stack id. Its real name is a compiler-generated lambda name.

extern unsigned int DAT_1438cce00;      // MemoryManager::uiinitFence
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton storage (cbuffer)
void MemoryManager_UpdateInitState(MemoryManager* apBuffer, unsigned int* apFence);   // MemoryManager::UpdateInitState

// src: PC_PDB_2019 (ExtraDataList; BSIntrusiveRefCounted count at +00)
class ExtraDataList {
public:
    ~ExtraDataList();

    static void operator delete(void* apMemory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(apMemory, false);
    }

    volatile long uiRefCount;   // 00
};

// src: PC_PDB_2019 (the reference policy of BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOther = arOther.pObject;
        if (pObject != pOther) {
            if (pOther)
                _InterlockedIncrement(&pOther->uiRefCount);
            T* pOld = pObject;
            pObject = pOther;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pObject;
};

class TESForm;
class TESBoundObject;
class Actor;
class BGSEquipSlot;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (TBO_InstanceData; BSIntrusiveRefCounted count at +08)
class TBO_InstanceData {
public:
    // slot 0: the scalar deleting destructor
    virtual void* DeleteThis(unsigned int auiFlags);

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            pData->DeleteThis(1);
    }

    TESForm* pObject;                   // 00
    TBO_InstanceData* pInstanceData;    // 08
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR {
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);
};

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
                     const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds,
                     bool abApplyNow, bool abLocked);
};

extern ActorEquipManager* DAT_1459d75c8;    // ActorEquipManager::pinstanceS

// src: modding community (BGSInventoryItem::Stack)
class BGSInventoryItemStack {
public:
    virtual ~BGSInventoryItemStack();

    volatile long uiRefCount;                   // 08
    BGSInventoryItemStack* pNextStack;          // 10
    BSTSmartPointer<ExtraDataList> spExtra;     // 18
    unsigned int uiCount;                       // 20
    unsigned short usFlags;                     // 24
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda's captures, all by reference.
struct AddStackToRefLambda140536500 {
    TESObjectREFR*& rpTarget;       // 00
    TESBoundObject*& rpObject;      // 08
    Actor*& rpActor;                // 10
    unsigned int& ruiStackID;       // 18

    BSContainer::ForEachResult lambda_37053430_op_call(BGSInventoryItemStack& arStack) const
    {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = arStack.spExtra;
        unsigned int uiCount = arStack.uiCount;
        rpTarget->AddInventoryItem(rpObject, spExtra, uiCount, 0, 0, 0);
        if ((arStack.usFlags & 7) && rpActor) {
            BGSObjectInstance kInstance((TESForm*)rpObject, 0);
            DAT_1459d75c8->EquipObject(rpActor, kInstance, ruiStackID, 1, 0, false, false, true, false, false);
        }
        ++ruiStackID;
        return BSContainer::kContinue;
    }
};

// Takes the call operator's address so the inline body is emitted.
BSContainer::ForEachResult (AddStackToRefLambda140536500::*pAddStackToRefCall)(BGSInventoryItemStack&) const = &AddStackToRefLambda140536500::lambda_37053430_op_call;
}   // namespace f4m_140536500

// @f4 0x1405393f0
// <lambda_821bd9e7c3c139a654c113d87aa50110>::operator()   tesscriptfunctions_console.cpp:725
namespace f4m_140539400 {
struct BSFixedString_140539400;
struct ObjectTypeInfo_140539400;
struct PropertyInfo_140539400;
struct RefObject_140539400;
struct IndexArray_140539400;

extern void BSFixedString_ctor(BSFixedString_140539400* str);
extern void BSFixedString_op_assign(BSFixedString_140539400* dest, const BSFixedString_140539400* src);
extern const char* BSFixedString_QString(const BSFixedString_140539400* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_f(void* data);
extern PropertyInfo_140539400* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo_140539400* obj, PropertyInfo_140539400* out,
                                              const BSFixedString_140539400* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo_140539400* obj, BSFixedString_140539400* out, uint32_t index);
extern uint32_t SortedFind(IndexArray_140539400* array, const BSFixedString_140539400* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_Remove(IndexArray_140539400* array, uint32_t index, int flag);
extern void lambda_21844c15_op_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo_140539400** arg2, uint32_t index,
                          const BSFixedString_140539400* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_140539400 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* QEmptyString_2_destroy_empty_2;

extern void BSFixedString_ctor_2(BSFixedString_140539400* str, const char* text);
extern void BSFixedString_ctor_3(BSFixedString_140539400* dest, const BSFixedString_140539400* src);
extern void BSFixedString_dtor(BSFixedString_140539400* str);

struct BSFixedString_140539400 {
    ~BSFixedString_140539400() { BSFixedString_dtor(this); }
    const char* data;                      
};

struct RefObject_140539400 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_140539400 {
    ~RefPtr_140539400() {
        RefObject_140539400* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_140539400* ptr;              
};

struct PropertyInfo_140539400 {
    BSFixedString_140539400 name;          
    BSFixedString_140539400 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_140539400 unk20;                
    RefPtr_140539400 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_140539400 unk38;         
};

struct ObjectTypeInfo_140539400 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_140539400* parent;      
};

struct IndexArray_140539400 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_140539400 {
    ObjectTypeInfo_140539400* ptr;
    ObjectTypeInfo_140539400* operator->() const { return ptr; }
    ObjectTypeInfo_140539400* get() const { return ptr; }
    operator ObjectTypeInfo_140539400*() const { return ptr; }
};
struct Context_140539400 {
    const char* name;                      
    BSFixedString_140539400* matchName;    
    ObjectTypeInfo_140539400** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_140539400* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_140539400(RefObject_140539400*& slot, RefObject_140539400* incoming)
{
    RefObject_140539400* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_140539400(PropertyInfo_140539400* dest, const PropertyInfo_140539400* src)
{
    BSFixedString_op_assign(&dest->name, &src->name);
    BSFixedString_op_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_140539400(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_140539400(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_op_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult_140539400 { kStop_140539400 = 0, kContinue_140539400 = 1 };
ForEachResult_140539400 lambda_821bd9e7_op_call(Context_140539400* context, BSFixedString_140539400* name)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(name);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue_140539400;
    }

    ObjectTypeInfo_140539400* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_140539400 info;
        BSFixedString_ctor(&info.name);
        BSFixedString_ctor(&info.unk08);
        info.index = 0xFFFFFFFF;
        info.unk10 = 0;
        info.found = 0;
        info.unk34 = 0;
        info.unk20.ptr = 0;
        info.unk28.ptr = 0;
        info.lo = 0;

        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }
        BSFixedString_ctor_3(&info.unk38, &DAT_1458d4170);

        for (;;) {
            {
                PropertyInfo_140539400 temp;
                PropertyInfo_140539400* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, name, true);
                CopyPropertyInfo_140539400(&info, result);
            }

            ObjectTypeInfo_140539400* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_140539400* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || info.found != 0)
                break;
        }

        if (info.index != -1) {
            lambda_21844c15_op_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_140539400 variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr_140539400*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue_140539400;
}
}   // namespace f4m_140539400

// @f4 0x140539830
// <lambda_bb6ebe3618359747f99ed386d1c06348>::operator()   tesscriptfunctions_console.cpp:725
namespace f4m_140539840 {
struct BSFixedString_140539840;
struct ObjectTypeInfo_140539840;
struct PropertyInfo_140539840;
struct RefObject_140539840;
struct IndexArray_140539840;

extern void BSFixedString_ctor(BSFixedString_140539840* str);
extern void BSFixedString_op_assign(BSFixedString_140539840* dest, const BSFixedString_140539840* src);
extern const char* BSFixedString_QString(const BSFixedString_140539840* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_f(void* data);
extern PropertyInfo_140539840* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo_140539840* obj, PropertyInfo_140539840* out,
                                              const BSFixedString_140539840* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo_140539840* obj, BSFixedString_140539840* out, uint32_t index);
extern uint32_t SortedFind(IndexArray_140539840* array, const BSFixedString_140539840* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_Remove(IndexArray_140539840* array, uint32_t index, int flag);
extern void lambda_f1c41846_op_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo_140539840** arg2, uint32_t index,
                          const BSFixedString_140539840* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_140539840 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* QEmptyString_2_destroy_empty_2;

extern void BSFixedString_ctor_2(BSFixedString_140539840* str, const char* text);
extern void BSFixedString_ctor_3(BSFixedString_140539840* dest, const BSFixedString_140539840* src);
extern void BSFixedString_dtor(BSFixedString_140539840* str);

struct BSFixedString_140539840 {
    ~BSFixedString_140539840() { BSFixedString_dtor(this); }
    const char* data;                      
};

struct RefObject_140539840 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_140539840 {
    ~RefPtr_140539840() {
        RefObject_140539840* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_140539840* ptr;              
};

struct PropertyInfo_140539840 {
    BSFixedString_140539840 name;          
    BSFixedString_140539840 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_140539840 unk20;                
    RefPtr_140539840 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_140539840 unk38;         
};

struct ObjectTypeInfo_140539840 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_140539840* parent;      
};

struct IndexArray_140539840 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_140539840 {
    ObjectTypeInfo_140539840* ptr;
    ObjectTypeInfo_140539840* operator->() const { return ptr; }
    ObjectTypeInfo_140539840* get() const { return ptr; }
    operator ObjectTypeInfo_140539840*() const { return ptr; }
};
struct Context_140539840 {
    const char* name;                      
    BSFixedString_140539840* matchName;    
    ObjectTypeInfo_140539840** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_140539840* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_140539840(RefObject_140539840*& slot, RefObject_140539840* incoming)
{
    RefObject_140539840* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_140539840(PropertyInfo_140539840* dest, const PropertyInfo_140539840* src)
{
    BSFixedString_op_assign(&dest->name, &src->name);
    BSFixedString_op_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_140539840(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_140539840(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_op_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult_140539840 { kStop_140539840 = 0, kContinue_140539840 = 1 };
ForEachResult_140539840 lambda_bb6ebe36_op_call(Context_140539840* context, BSFixedString_140539840* name)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(name);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue_140539840;
    }

    ObjectTypeInfo_140539840* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_140539840 info;
        BSFixedString_ctor(&info.name);
        BSFixedString_ctor(&info.unk08);
        info.index = 0xFFFFFFFF;
        info.unk10 = 0;
        info.found = 0;
        info.unk34 = 0;
        info.unk20.ptr = 0;
        info.unk28.ptr = 0;
        info.lo = 0;

        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }
        BSFixedString_ctor_3(&info.unk38, &DAT_1458d4170);

        for (;;) {
            {
                PropertyInfo_140539840 temp;
                PropertyInfo_140539840* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, name, true);
                CopyPropertyInfo_140539840(&info, result);
            }

            ObjectTypeInfo_140539840* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_140539840* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || info.found != 0)
                break;
        }

        if (info.index != -1) {
            lambda_f1c41846_op_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_140539840 variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr_140539840*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue_140539840;
}
}   // namespace f4m_140539840

// @f4 0x140539c70
// <lambda_e531ef8052ebb54f79208a072f0369d5>::operator()   tesscriptfunctions_console.cpp:725
namespace f4m_140539c80 {
struct BSFixedString_140539c80;
struct ObjectTypeInfo_140539c80;
struct PropertyInfo_140539c80;
struct RefObject_140539c80;
struct IndexArray_140539c80;

extern void BSFixedString_ctor(BSFixedString_140539c80* str);
extern void BSFixedString_op_assign(BSFixedString_140539c80* dest, const BSFixedString_140539c80* src);
extern const char* BSFixedString_QString(const BSFixedString_140539c80* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_f(void* data);
extern PropertyInfo_140539c80* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo_140539c80* obj, PropertyInfo_140539c80* out,
                                              const BSFixedString_140539c80* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo_140539c80* obj, BSFixedString_140539c80* out, uint32_t index);
extern uint32_t SortedFind(IndexArray_140539c80* array, const BSFixedString_140539c80* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_Remove(IndexArray_140539c80* array, uint32_t index, int flag);
extern void lambda_92e73cb2_op_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo_140539c80** arg2, uint32_t index,
                          const BSFixedString_140539c80* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_140539c80 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* QEmptyString_2_destroy_empty_2;

extern void BSFixedString_ctor_2(BSFixedString_140539c80* str, const char* text);
extern void BSFixedString_ctor_3(BSFixedString_140539c80* dest, const BSFixedString_140539c80* src);
extern void BSFixedString_dtor(BSFixedString_140539c80* str);

struct BSFixedString_140539c80 {
    ~BSFixedString_140539c80() { BSFixedString_dtor(this); }
    const char* data;                      
};

struct RefObject_140539c80 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_140539c80 {
    ~RefPtr_140539c80() {
        RefObject_140539c80* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_140539c80* ptr;              
};

struct PropertyInfo_140539c80 {
    BSFixedString_140539c80 name;          
    BSFixedString_140539c80 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_140539c80 unk20;                
    RefPtr_140539c80 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_140539c80 unk38;         
};

struct ObjectTypeInfo_140539c80 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_140539c80* parent;      
};

struct IndexArray_140539c80 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_140539c80 {
    ObjectTypeInfo_140539c80* ptr;
    ObjectTypeInfo_140539c80* operator->() const { return ptr; }
    ObjectTypeInfo_140539c80* get() const { return ptr; }
    operator ObjectTypeInfo_140539c80*() const { return ptr; }
};
struct Context_140539c80 {
    const char* name;                      
    BSFixedString_140539c80* matchName;    
    ObjectTypeInfo_140539c80** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_140539c80* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_140539c80(RefObject_140539c80*& slot, RefObject_140539c80* incoming)
{
    RefObject_140539c80* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_140539c80(PropertyInfo_140539c80* dest, const PropertyInfo_140539c80* src)
{
    BSFixedString_op_assign(&dest->name, &src->name);
    BSFixedString_op_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_140539c80(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_140539c80(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_op_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult_140539c80 { kStop_140539c80 = 0, kContinue_140539c80 = 1 };
ForEachResult_140539c80 lambda_e531ef80_op_call(Context_140539c80* context, BSFixedString_140539c80* name)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(name);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue_140539c80;
    }

    ObjectTypeInfo_140539c80* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_140539c80 info;
        BSFixedString_ctor(&info.name);
        BSFixedString_ctor(&info.unk08);
        info.index = 0xFFFFFFFF;
        info.unk10 = 0;
        info.found = 0;
        info.unk34 = 0;
        info.unk20.ptr = 0;
        info.unk28.ptr = 0;
        info.lo = 0;

        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }
        BSFixedString_ctor_3(&info.unk38, &DAT_1458d4170);

        for (;;) {
            {
                PropertyInfo_140539c80 temp;
                PropertyInfo_140539c80* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, name, true);
                CopyPropertyInfo_140539c80(&info, result);
            }

            ObjectTypeInfo_140539c80* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_140539c80* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || info.found != 0)
                break;
        }

        if (info.index != -1) {
            lambda_92e73cb2_op_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_140539c80 variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr_140539c80*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue_140539c80;
}
}   // namespace f4m_140539c80

// @f4 0x14053a0b0
// <lambda_1b052bf31bb6ffc624e4e33403d1307d>::operator()   tesscriptfunctions_console.cpp:725
namespace f4m_14053a0c0 {
struct BSFixedString_14053a0c0;
struct ObjectTypeInfo_14053a0c0;
struct PropertyInfo_14053a0c0;
struct RefObject_14053a0c0;
struct IndexArray_14053a0c0;

extern void BSFixedString_ctor(BSFixedString_14053a0c0* str);
extern void BSFixedString_op_assign(BSFixedString_14053a0c0* dest, const BSFixedString_14053a0c0* src);
extern const char* BSFixedString_QString(const BSFixedString_14053a0c0* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_f(void* data);
extern PropertyInfo_14053a0c0* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo_14053a0c0* obj, PropertyInfo_14053a0c0* out,
                                              const BSFixedString_14053a0c0* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo_14053a0c0* obj, BSFixedString_14053a0c0* out, uint32_t index);
extern uint32_t SortedFind(IndexArray_14053a0c0* array, const BSFixedString_14053a0c0* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_Remove(IndexArray_14053a0c0* array, uint32_t index, int flag);
extern void lambda_74861679_op_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo_14053a0c0** arg2, uint32_t index,
                          const BSFixedString_14053a0c0* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_14053a0c0 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* QEmptyString_2_destroy_empty_2;

extern void BSFixedString_ctor_2(BSFixedString_14053a0c0* str, const char* text);
extern void BSFixedString_ctor_3(BSFixedString_14053a0c0* dest, const BSFixedString_14053a0c0* src);
extern void BSFixedString_dtor(BSFixedString_14053a0c0* str);

struct BSFixedString_14053a0c0 {
    ~BSFixedString_14053a0c0() { BSFixedString_dtor(this); }
    const char* data;                      
};

struct RefObject_14053a0c0 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_14053a0c0 {
    ~RefPtr_14053a0c0() {
        RefObject_14053a0c0* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_14053a0c0* ptr;              
};

struct PropertyInfo_14053a0c0 {
    BSFixedString_14053a0c0 name;          
    BSFixedString_14053a0c0 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_14053a0c0 unk20;                
    RefPtr_14053a0c0 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_14053a0c0 unk38;         
};

struct ObjectTypeInfo_14053a0c0 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_14053a0c0* parent;      
};

struct IndexArray_14053a0c0 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_14053a0c0 {
    ObjectTypeInfo_14053a0c0* ptr;
    ObjectTypeInfo_14053a0c0* operator->() const { return ptr; }
    ObjectTypeInfo_14053a0c0* get() const { return ptr; }
    operator ObjectTypeInfo_14053a0c0*() const { return ptr; }
};
struct Context_14053a0c0 {
    const char* name;                      
    BSFixedString_14053a0c0* matchName;    
    ObjectTypeInfo_14053a0c0** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_14053a0c0* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_14053a0c0(RefObject_14053a0c0*& slot, RefObject_14053a0c0* incoming)
{
    RefObject_14053a0c0* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_14053a0c0(PropertyInfo_14053a0c0* dest, const PropertyInfo_14053a0c0* src)
{
    BSFixedString_op_assign(&dest->name, &src->name);
    BSFixedString_op_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_14053a0c0(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_14053a0c0(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_op_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult_14053a0c0 { kStop_14053a0c0 = 0, kContinue_14053a0c0 = 1 };
ForEachResult_14053a0c0 lambda_1b052bf3_op_call(Context_14053a0c0* context, BSFixedString_14053a0c0* name)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(name);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue_14053a0c0;
    }

    ObjectTypeInfo_14053a0c0* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_14053a0c0 info;
        BSFixedString_ctor(&info.name);
        BSFixedString_ctor(&info.unk08);
        info.index = 0xFFFFFFFF;
        info.unk10 = 0;
        info.found = 0;
        info.unk34 = 0;
        info.unk20.ptr = 0;
        info.unk28.ptr = 0;
        info.lo = 0;

        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }
        BSFixedString_ctor_3(&info.unk38, &DAT_1458d4170);

        for (;;) {
            {
                PropertyInfo_14053a0c0 temp;
                PropertyInfo_14053a0c0* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, name, true);
                CopyPropertyInfo_14053a0c0(&info, result);
            }

            ObjectTypeInfo_14053a0c0* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_14053a0c0* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || info.found != 0)
                break;
        }

        if (info.index != -1) {
            lambda_74861679_op_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_14053a0c0 variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr_14053a0c0*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue_14053a0c0;
}
}   // namespace f4m_14053a0c0

// @f4 0x14053a4f0
// <lambda_796055a1a4925116e9e89436c98bb3b9>::operator()   tesscriptfunctions_console.cpp:725
namespace f4m_14053a500 {
struct BSFixedString_14053a500;
struct ObjectTypeInfo_14053a500;
struct PropertyInfo_14053a500;
struct RefObject_14053a500;
struct IndexArray_14053a500;

extern void BSFixedString_ctor(BSFixedString_14053a500* str);
extern void BSFixedString_op_assign(BSFixedString_14053a500* dest, const BSFixedString_14053a500* src);
extern const char* BSFixedString_QString(const BSFixedString_14053a500* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_f(void* data);
extern PropertyInfo_14053a500* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo_14053a500* obj, PropertyInfo_14053a500* out,
                                              const BSFixedString_14053a500* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo_14053a500* obj, BSFixedString_14053a500* out, uint32_t index);
extern uint32_t SortedFind(IndexArray_14053a500* array, const BSFixedString_14053a500* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_Remove(IndexArray_14053a500* array, uint32_t index, int flag);
extern void lambda_1ff37b2e_op_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo_14053a500** arg2, uint32_t index,
                          const BSFixedString_14053a500* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_14053a500 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* QEmptyString_2_destroy_empty_2;

extern void BSFixedString_ctor_2(BSFixedString_14053a500* str, const char* text);
extern void BSFixedString_ctor_3(BSFixedString_14053a500* dest, const BSFixedString_14053a500* src);
extern void BSFixedString_dtor(BSFixedString_14053a500* str);

struct BSFixedString_14053a500 {
    ~BSFixedString_14053a500() { BSFixedString_dtor(this); }
    const char* data;                      
};

struct RefObject_14053a500 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_14053a500 {
    ~RefPtr_14053a500() {
        RefObject_14053a500* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_14053a500* ptr;              
};

struct PropertyInfo_14053a500 {
    BSFixedString_14053a500 name;          
    BSFixedString_14053a500 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_14053a500 unk20;                
    RefPtr_14053a500 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_14053a500 unk38;         
};

struct ObjectTypeInfo_14053a500 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_14053a500* parent;      
};

struct IndexArray_14053a500 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_14053a500 {
    ObjectTypeInfo_14053a500* ptr;
    ObjectTypeInfo_14053a500* operator->() const { return ptr; }
    ObjectTypeInfo_14053a500* get() const { return ptr; }
    operator ObjectTypeInfo_14053a500*() const { return ptr; }
};
struct Context_14053a500 {
    const char* name;                      
    BSFixedString_14053a500* matchName;    
    ObjectTypeInfo_14053a500** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_14053a500* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_14053a500(RefObject_14053a500*& slot, RefObject_14053a500* incoming)
{
    RefObject_14053a500* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_14053a500(PropertyInfo_14053a500* dest, const PropertyInfo_14053a500* src)
{
    BSFixedString_op_assign(&dest->name, &src->name);
    BSFixedString_op_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_14053a500(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_14053a500(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_op_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult_14053a500 { kStop_14053a500 = 0, kContinue_14053a500 = 1 };
ForEachResult_14053a500 lambda_796055a1_op_call(Context_14053a500* context, BSFixedString_14053a500* name)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(name);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue_14053a500;
    }

    ObjectTypeInfo_14053a500* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_14053a500 info;
        BSFixedString_ctor(&info.name);
        BSFixedString_ctor(&info.unk08);
        info.index = 0xFFFFFFFF;
        info.unk10 = 0;
        info.found = 0;
        info.unk34 = 0;
        info.unk20.ptr = 0;
        info.unk28.ptr = 0;
        info.lo = 0;

        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }
        BSFixedString_ctor_3(&info.unk38, &DAT_1458d4170);

        for (;;) {
            {
                PropertyInfo_14053a500 temp;
                PropertyInfo_14053a500* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, name, true);
                CopyPropertyInfo_14053a500(&info, result);
            }

            ObjectTypeInfo_14053a500* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_14053a500* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || info.found != 0)
                break;
        }

        if (info.index != -1) {
            lambda_1ff37b2e_op_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_14053a500 variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr_14053a500*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue_14053a500;
}
}   // namespace f4m_14053a500

// @f4 0x14053c6b0
// UIMessageQueue::AddMessage<ConsoleData>   uimessagequeue.h:69
namespace f4m_14053c6c0 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void UIMessageQueue_AddMessage_2(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    UIMessage_SetMenuAndType(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_14053c6c0

// @f4 0x14053fc40
// TESObjectREFR::ForEachInventoryItem<<lambda_309542c33c9076d36b9174404dc04b74> >   tesobjectrefr.h:1031
namespace f4m_14053fc50 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject(manager, &pair);
        }
    }
}
}   // namespace f4m_14053fc50

// @f4 0x1405402c0
// TESObjectCELL::ForEachReference<<lambda_573b147980e6b4fe02499c59704fb00a> >   tesobjectcell.h:780
namespace f4m_1405402d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct Item1405402d0 {
    void** vt;
    uint8_t unk8[0x1a - 8];
    uint8_t b1a;
    uint8_t unk1b[0xb8 - 0x1b];
    void* pB8;

    void Call588(uint32_t a) {
        typedef void (__fastcall* Fn)(void*, uint32_t);
        reinterpret_cast<Fn>(vt[0x588 / 8])(this, a);
    }
};

struct Self1405402d0 {
    uint8_t unk0[0x70];
    Item1405402d0** arr;
    uint64_t unk78;
    uint32_t count;
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;
};

extern void* tes_f;
extern void* DAT_1458cee90;
extern bool TES_IsCellLoaded(void* a, void* b, uint32_t c);
extern void ModelLoader_QueueReference(void* a, Item1405402d0* item, uint32_t b, uint32_t c);

int TESObjectCELL_ForEachReference(Self1405402d0* self) {
    LockGuard guard(&self->lock);
    for (int64_t i = static_cast<int32_t>(self->count) - 1; i >= 0; --i) {
        Item1405402d0* item = self->arr[i];
        if (item) {
            item->Call588(0);
            Item1405402d0* checked = (item->b1a == 0x41) ? item : 0;
            if (checked && TES_IsCellLoaded(tes_f, item->pB8, 0)) {
                ModelLoader_QueueReference(DAT_1458cee90, item, 2, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405402d0

// @f4 0x1405403b0
// TESObjectCELL::ForEachReference<<lambda_a5f6bec27ce70096ed4d6e4ff5d588cb> >   tesobjectcell.h:780
namespace f4m_1405403c0 {
// Holds the spin lock for its scope.
struct BSAutoLock_1405403c0
{
    explicit BSAutoLock_1405403c0(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1405403c0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Sub_1405403c0
{
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual void S8();
    virtual void S9();
    virtual void S10();
    virtual void S11();
    virtual void S12();
    virtual void S13();
    virtual void S14();
    virtual void S15();
    virtual void S16();
    virtual void S17();
    virtual void S18();
    virtual void S19();
    virtual void S20();
    virtual void S21();
    virtual void S22();
    virtual void S23();
    virtual void S24();
    virtual void S25();
    virtual void S26();
    virtual void S27();
    virtual void S28();
    virtual void S29();
    virtual void S30();
    virtual void S31();
    virtual void S32();
    virtual void S33();
    virtual void S34();
    virtual void S35();
    virtual void S36();
    virtual void S37();
    virtual void S38();
    virtual void S39();
    virtual void S40();
    virtual void S41();
    virtual void S42();
    virtual void S43();
    virtual void S44();
    virtual void SetFlag(bool value);
};

class Entry_1405403c0
{
public:
    virtual void E0();
    virtual void E1();
    virtual void E2();
    virtual void E3();
    virtual void E4();
    virtual void E5();
    virtual void E6();
    virtual void E7();
    virtual void E8();
    virtual void E9();
    virtual void E10();
    virtual void E11();
    virtual void E12();
    virtual void E13();
    virtual void E14();
    virtual void E15();
    virtual void E16();
    virtual void E17();
    virtual void E18();
    virtual void E19();
    virtual void E20();
    virtual void E21();
    virtual void E22();
    virtual void E23();
    virtual void E24();
    virtual void E25();
    virtual void E26();
    virtual void E27();
    virtual void E28();
    virtual void E29();
    virtual void E30();
    virtual void E31();
    virtual void E32();
    virtual void E33();
    virtual void E34();
    virtual void E35();
    virtual void E36();
    virtual void E37();
    virtual void E38();
    virtual void E39();
    virtual void E40();
    virtual void E41();
    virtual void E42();
    virtual void E43();
    virtual void E44();
    virtual void E45();
    virtual void E46();
    virtual void E47();
    virtual void E48();
    virtual void E49();
    virtual void E50();
    virtual void E51();
    virtual void E52();
    virtual void E53();
    virtual void E54();
    virtual void E55();
    virtual void E56();
    virtual void E57();
    virtual void E58();
    virtual void E59();
    virtual void E60();
    virtual void E61();
    virtual void E62();
    virtual void E63();
    virtual void E64();
    virtual void E65();
    virtual void E66();
    virtual void E67();
    virtual void E68();
    virtual void E69();
    virtual void E70();
    virtual void E71();
    virtual void E72();
    virtual void E73();
    virtual void E74();
    virtual void E75();
    virtual void E76();
    virtual void E77();
    virtual void E78();
    virtual void E79();
    virtual void E80();
    virtual void E81();
    virtual void E82();
    virtual void E83();
    virtual void E84();
    virtual void E85();
    virtual void E86();
    virtual void E87();
    virtual void E88();
    virtual void E89();
    virtual void E90();
    virtual void E91();
    virtual void E92();
    virtual void E93();
    virtual void E94();
    virtual void E95();
    virtual void E96();
    virtual void E97();
    virtual void E98();
    virtual void E99();
    virtual void E100();
    virtual void E101();
    virtual void E102();
    virtual void E103();
    virtual void E104();
    virtual void E105();
    virtual void E106();
    virtual void E107();
    virtual void E108();
    virtual void E109();
    virtual void E110();
    virtual void E111();
    virtual void E112();
    virtual void E113();
    virtual void E114();
    virtual void E115();
    virtual void E116();
    virtual void E117();
    virtual void E118();
    virtual void E119();
    virtual void E120();
    virtual void E121();
    virtual void E122();
    virtual void E123();
    virtual void E124();
    virtual void E125();
    virtual void E126();
    virtual void E127();
    virtual void E128();
    virtual void E129();
    virtual void E130();
    virtual void E131();
    virtual void E132();
    virtual void E133();
    virtual void E134();
    virtual void E135();
    virtual void E136();
    virtual void E137();
    virtual void E138();
    virtual void E139();
    virtual Sub_1405403c0* GetSub();

    Entry_1405403c0* AsType41() { return type == 0x41 ? this : 0; }

    char pad08[0x1a - 8];
    uint8_t type;               // 0x1a
};

struct Owner_1405403c0
{
    char pad00[0x70];
    Entry_1405403c0** data;     // 0x70
    char pad78[8];
    int32_t size;               // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0

    int TESObjectCELL_ForEachReference_2(const uint8_t* flag);
};

int Owner_1405403c0::TESObjectCELL_ForEachReference_2(const uint8_t* flag)
{
    BSAutoLock_1405403c0 guard(&lock);
    for (int i = size - 1; i >= 0; --i)
    {
        Entry_1405403c0* e = data[i];
        if (e)
        {
            if (e->AsType41() && e->GetSub())
                e->GetSub()->SetFlag(*flag == 0);
        }
    }
    return 1;
}
}   // namespace f4m_1405403c0

// @f4 0x140540e50
// ProcessLists::ForHighProcessArray<ClearDetectionStatesFunctor>   processlists.h:413
namespace f4m_140540e60 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray: data at 0x00, size at 0x10)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : data + size); }

    const T& operator[](unsigned int auiIndex) const { return data[auiIndex]; }

    T* data;                  // 0x00
    unsigned int capacity;    // 0x08
    unsigned int pad0C;       // 0x0c
    unsigned int size;        // 0x10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (ActorKnowledge)
class ActorKnowledge
{
public:
    void ClearDetectionState();
};

// An actor's knowledge of another actor, keyed by that actor's handle.
struct KnowledgeEntry
{
    BSPointerHandle<class Actor> hTarget;       // 0x00
    ActorKnowledge* pKnowledge;                 // 0x08
};

struct HighProcessData;

// src: PC_PDB_2019 (AIProcess: the high process data at 0x10)
class AIProcess
{
public:
    BSReadWriteLock* AIProcess_QKnowledgeLock();                  // the high process knowledge lock (the map has no name for it)
    const BSTArray<KnowledgeEntry>& AIProcess_QKnowledgeArray();   // the high process knowledge entries (the map has no name for it)

    void* pMiddleLow;          // 0x00
    void* pMiddleHigh;         // 0x08
    HighProcessData* pHigh;    // 0x10
};

// src: PC_PDB_2019 (Actor: the current process at 0x300)
class Actor : public TESObjectREFR
{
public:
    char cActorData30[0x300 - 0x30];
    AIProcess* pCurrentProcess;   // 0x300
};

// Clears what every high process actor knows about being detected; its work is written out in the
// ProcessLists::ForHighProcessArray specialization below, where the game has it inline.
struct ClearDetectionStatesFunctor
{
};

// src: PC_PDB_2019 (ProcessLists: the high process actor handles at 0x40)
class ProcessLists
{
public:
    template <class Functor>
    void ForHighProcessArray(Functor& arFunctor) const;

    char cData00[0x40];
    BSTArray<BSPointerHandle<Actor> > kHighActorHandles;   // 0x40
};

// Calls the functor on every actor in the high process list: clears every high process actor's detection states.
// src: PC_PDB_2019 0x140540e60
template <>
void ProcessLists::ForHighProcessArray<ClearDetectionStatesFunctor>(ClearDetectionStatesFunctor&) const
{
    for (unsigned int i = 0; i < kHighActorHandles.size; ++i)
    {
        BSPointerHandle<Actor> hActor = kHighActorHandles[i];
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
        if (spActor)
        {
            AIProcess* pProcess = spActor->pCurrentProcess;
            if (pProcess && pProcess->pHigh)
            {
                BSAutoReadLock kLock(pProcess->AIProcess_QKnowledgeLock());
                const BSTArray<KnowledgeEntry>& rEntries = pProcess->AIProcess_QKnowledgeArray();
                BSTArray<KnowledgeEntry>::const_iterator it = rEntries.begin();
                BSTArray<KnowledgeEntry>::const_iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
                for (BSTArray<KnowledgeEntry>::const_iterator itEnd = rEntries.end(); rit != itEnd; ++rit)
                    (*rit).pKnowledge->ClearDetectionState();
            }
        }
    }
}
}   // namespace f4m_140540e60

// @f4 0x140549330
// std::basic_stringstream<char,std::char_traits<char>,std::allocator<char> >::basic_stringstream<char,std::char_traits<char>,std::allocator<char> >   sstream:598
namespace f4m_140549340 {
// The console script code built a string stream from the C++ library's templates. The library's own layout
// is declared here the way the executable uses it.

namespace std
{
    template <class E> struct char_traits;
    template <class E> class allocator;

    // flags and settings that every stream shares
    class ios_base
    {
    public:
        virtual ~ios_base();

        unsigned long long _Stdstr;   // 0x08
        int _Mystate;                 // 0x10
        int _Except;                  // 0x14
        int _Fmtfl;                   // 0x18
        unsigned long long _Prec;     // 0x20
        unsigned long long _Wide;     // 0x28
        void* _Arr;                   // 0x30
        void* _Calls;                 // 0x38
        void* _Ploc;                  // 0x40
    };

    // the buffer that every other stream buffer builds on; its default constructor is the C++ library's own
    namespace FUN_142c175e0
    {
        template <class E>
        class streambuf_base
        {
        public:
            virtual ~streambuf_base();

            __declspec(dllimport) streambuf_base();

        protected:
            E* _Gfirst;      // 0x08
            E* _Pfirst;      // 0x10
            E** _IGfirst;    // 0x18
            E** _IPfirst;    // 0x20
            E* _Gnext;       // 0x28
            E* _Pnext;       // 0x30
            E** _IGnext;     // 0x38
            E** _IPnext;     // 0x40
            int _Gcount;     // 0x48
            int _Pcount;     // 0x4c
            int* _IGcount;   // 0x50
            int* _IPcount;   // 0x58
            void* _Plocale;  // 0x60
        };
    }

    // a stream buffer that keeps its characters in a string of its own
    template <class E, class T, class A>
    class basic_stringbuf : public FUN_142c175e0::streambuf_base<E>
    {
    public:
        basic_stringbuf(int _Mode)
        {
            _Init(_Getstate(_Mode));
        }

        virtual ~basic_stringbuf();

    private:
        // readable, writable, appending, positioned at the end
        static int _Getstate(int _Mode)
        {
            int _State = 0;
            if (!(_Mode & 0x01))
                _State |= 0x04;
            if (!(_Mode & 0x02))
                _State |= 0x02;
            if (_Mode & 0x08)
                _State |= 0x08;
            if (_Mode & 0x04)
                _State |= 0x10;
            return _State;
        }

        void _Init(int _State)
        {
            _Seekhigh = 0;
            _Mystate = _State;
        }

        unsigned long long _Seekhigh;   // 0x68
        int _Mystate;                   // 0x70
    };

    // the state an input stream and an output stream share
    template <class E, class T>
    class basic_ios : public ios_base
    {
    public:
        virtual ~basic_ios();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();

        void* _Mystrbuf;   // 0x48
        void* _Tiestr;     // 0x50
        E _Fillch;         // 0x58

    protected:
        __declspec(dllimport) basic_ios();
    };

    // the stream buffer as the library's stream pair sees it
    namespace FUN_142c17750
    {
        struct streambuf;
    }

    template <class E, class T>
    class basic_istream : public virtual basic_ios<E, T>
    {
    public:
        virtual ~basic_istream();
        virtual void _Add_vtordisp1();

    protected:
        unsigned long long _Chcount;   // 0x08
    };

    template <class E, class T>
    class basic_ostream : public virtual basic_ios<E, T>
    {
    public:
        virtual ~basic_ostream();
        virtual void _Add_vtordisp2();
    };

    // a stream that reads and writes
    template <class E, class T>
    class basic_iostream : public basic_istream<E, T>, public basic_ostream<E, T>
    {
    public:
        __declspec(dllimport) basic_iostream(FUN_142c17750::streambuf* _Strbuf);

        virtual ~basic_iostream();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();
    };

    // a stream over a string of its own
    template <class E, class T, class A>
    class basic_stringstream : public basic_iostream<E, T>
    {
    public:
        basic_stringstream(int _Mode)
            : basic_iostream<E, T>((FUN_142c17750::streambuf*)&_Stringbuffer), _Stringbuffer(_Mode)
        {
        }

        virtual ~basic_stringstream();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();

        basic_stringbuf<E, T, A> _Stringbuffer;   // 0x18
    };
}

// src: PC_PDB_2019 0x140549340
template std::basic_stringstream<char, std::char_traits<char>, std::allocator<char>>::basic_stringstream(int _Mode);
}   // namespace f4m_140549340

// @f4 0x140549960
// `anonymous namespace'::SetPapyrusVarFunctor::SetPapyrusVarFunctor   tesscriptfunctions_console.cpp:1930
namespace f4m_140549970 {
class BSFixedString {
    const char* text;
public:
    BSFixedString();
    BSFixedString(const char*);
    BSFixedString& operator=(BSFixedString&&);
    ~BSFixedString();
};
namespace BSScript { class IVirtualMachine { public: void* methods; volatile long references; }; }
struct VMReference {
    BSScript::IVirtualMachine* ptr;
    VMReference(const VMReference& other) : ptr(other.ptr) {
        if (other.ptr) _InterlockedIncrement(&other.ptr->references);
    }
};
class SetPapyrusVarFunctor {
    VMReference vm;
    BSFixedString name;
    const char* value;
public:
    SetPapyrusVarFunctor(const VMReference&, char*, const char*);
};
// src: PC_PDB_2019 0x140549970
SetPapyrusVarFunctor::SetPapyrusVarFunctor(const VMReference& machine, char* varName, const char* varValue)
    : vm(machine), value(varValue) {
    if (varName) {
        char* suffix = strstr(varName, "_var");
        if (suffix) *suffix = 0;
    }
    name = BSFixedString(varName);
}
}   // namespace f4m_140549970

// @f4 0x14054ae00
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEntry::~HandleEntry   bsqueuedresourcecollection.h:117
namespace f4m_14054ae10 {

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* data;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;
typedef BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<HkxEntry> aQueues[32];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

template <class T, int N> class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        HkxHandle Handle;
        BSFixedString Name;
        uint32_t NextBusy;
        ~HandleEntry();
    };
};

template <>
BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::~RHandleType() {
    HkxEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDB = DAT_1438ccfd0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 31;
            pDB->aQueues[ruiPrev & 31].Push(pEntry);
        }
    }
}

// src: PC_PDB_2019 0x14054ae10
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>::HandleEntry::~HandleEntry() {
}
}   // namespace f4m_14054ae10

// @f4 0x14054bae0
// ClearDetectionStatesFunctor::operator()   tesscriptfunctions_console.cpp:5617
namespace f4m_14054baf0 {
class BSReadWriteLock {
public:
    void LockForRead();   // src: PC_PDB_2019 0x141b10930
    void UnlockRead();    // src: PC_PDB_2019 0x141b10bf0
};

class ReadGuard {
    BSReadWriteLock* lock;
public:
    explicit ReadGuard(BSReadWriteLock* value) : lock(value) { lock->LockForRead(); }
    ~ReadGuard() { if (lock) lock->UnlockRead(); }
};
class ActorKnowledge {
public:
    void ClearDetectionState();   // src: PC_PDB_2019 0x140f5d870
};

struct KnowledgeEntry {
    uint64_t key;                 // 0x0
    ActorKnowledge* knowledge;    // 0x8
};

struct KnowledgeIterator {
    KnowledgeEntry* current;
    KnowledgeIterator() : current(0) {}
    KnowledgeIterator(KnowledgeEntry* entry) : current(entry) {}
    KnowledgeIterator(const KnowledgeIterator& other) : current(other.current) {}
    KnowledgeIterator& operator++() { ++current; return *this; }
};

struct KnowledgeArray : BSTArrayHeapAllocator, BSTArrayBase {

    KnowledgeIterator begin() {
        KnowledgeEntry* first = 0;
        if (size)
            first = static_cast<KnowledgeEntry*>(data);
        return KnowledgeIterator(first);
    }
    KnowledgeIterator end() {
        KnowledgeEntry* last = 0;
        if (size)
            last = static_cast<KnowledgeEntry*>(data) + size;
        return KnowledgeIterator(last);
    }
};

class AIProcess {
public:
    void* middleLowProcessData;
    void* middleHighProcessData;
    void* highProcessData;        // 0x10
    BSReadWriteLock* AIProcess_QKnowledgeLock();   // src: PC_PDB_2019 0x140e4ba40
    KnowledgeArray* AIProcess_QKnowledgeArray();   // src: PC_PDB_2019 0x140e4ba60
};


class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long iRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    char referenceAndActorState[0x2a0];
    unsigned actorFlags;
    float updateTargetTimer;
    float editorLocation[3];
    float editorRotation[3];
    TESForm* editorLocationForm;
    void* editorLocationRecord;
    AIProcess* process;
};


template <typename T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{ public: BSPointerHandle(const BSPointerHandle& other) { this->uiHandle = other.uiHandle; } };

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.pObject->iRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

struct ClearDetectionStatesFunctor {
    bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
};

// src: PC_PDB_2019 0x14054baf0
bool ClearDetectionStatesFunctor::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    Actor* actor = spactor.pObject;
    if (actor) {
        AIProcess* process = actor->process;
        if (process && process->highProcessData) {
            ReadGuard guard(process->AIProcess_QKnowledgeLock());

            KnowledgeArray* arr = process->AIProcess_QKnowledgeArray();
            KnowledgeIterator it = arr->begin();
            KnowledgeIterator end = arr->end();
            for (KnowledgeIterator* cursor = &it; cursor->current != end.current; ++*cursor)
                cursor->current->knowledge->ClearDetectionState();

        }
    }
    return true;
}
}   // namespace f4m_14054baf0

// @f4 0x14054bd10
// `anonymous namespace'::SetPapyrusVarFunctor::operator()   tesscriptfunctions_console.cpp:1945
namespace f4m_14054bd20 {
// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14054bd20 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names of the stand-in types)

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (members and the methods used)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apText);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }

    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (members, the constructors, the destructor and the accessors)
template <class T, class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { TPolicy::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { TPolicy::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { TPolicy::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            TPolicy::Release(pPtr);
            pPtr = arOther.pPtr;
            TPolicy::Acquire(pPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

namespace BSContainer
{
    // src: PDB 1.10.155 (enumerators and values)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;
    class PropertyTypeInfo;
    class TypeInfo;
    class Variable;

    // src: PDB 1.10.155 (the enumeration and its values)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };

        TypeInfo();
        TypeInfo(RawType aeRawType);

        RawType GetRawType() const;
        __forceinline RawType GetRawTypeInline() const;
        IComplexType* QComplexTypePtr() const;
        bool QIsArrayType() const;

        static bool IsArrayType(RawType aeType)
        {
            return aeType >= ARRAY_OBJECT && aeType <= ARRAY_STRUCT;
        }

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (base, the destructor, virtual slots 0 and 1, the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    class Object;

    inline TypeInfo::TypeInfo() { uData.pComplexTypeInfo = 0; }

    inline TypeInfo::TypeInfo(RawType aeRawType) { uData.pComplexTypeInfo = 0; uData.eRawType = aeRawType; }

    __forceinline TypeInfo::RawType TypeInfo::GetRawTypeInline() const
    {
        if (static_cast<unsigned int>(uData.eRawType) < ARRAY_TYPE_MAX)
            return uData.eRawType;
        IComplexType* pComplex = QComplexTypePtr();
        unsigned int bArray = QIsArrayType() ? 1 : 0;
        return static_cast<RawType>(pComplex->GetRawType() + (bArray ? ARRAY_TYPE_START : 0));
    }

    inline IComplexType* TypeInfo::QComplexTypePtr() const
    {
        if (static_cast<unsigned int>(uData.eRawType) < ARRAY_TYPE_MAX)
            return 0;
        if (QIsArrayType())
            return reinterpret_cast<IComplexType*>(reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo) & ~1ULL);
        return uData.pComplexTypeInfo;
    }

    inline bool TypeInfo::QIsArrayType() const
    {
        return IsArrayType(uData.eRawType) || (static_cast<unsigned int>(uData.eRawType) >= ARRAY_TYPE_MAX && (reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo) & 1) != 0);
    }

    // src: PDB 1.10.155 (members at their offsets, the destructor, IncRef and DecRef, the size, 0x30)
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();

        unsigned char unknown000[0x8];
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        unsigned __int64 hHandle;
        unsigned int uiRefCountAndHandleLock;
        unsigned int unknown02C;
    };

    // src: PDB 1.10.155 (base, the methods used, the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        bool HasProperty(const BSFixedString& arName, bool abRecurse) const;
        PropertyTypeInfo GetProperty(const BSFixedString& arName, bool abRecurse) const;

        unsigned char unknown010[0x48];
    };

    // src: PDB 1.10.155 (base, the destructor)
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
    };

    class IStackCallbackFunctor;

    // src: PDB 1.10.155 (base, the destructor, the size, 0x10)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
    };

    // src: PDB 1.10.155 (members at their offsets, the methods used, the size, 0x10)
    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
        ~Variable() { Cleanup(); }

        const TypeInfo& QType() const { return VarType; }
        __forceinline void FromInt(int aiValue)
        {
            if (QType().GetRawType() == TypeInfo::INT)
                uiValue = static_cast<unsigned int>(aiValue);
        }
        __forceinline void FromFloat(float afValue)
        {
            if (QType().GetRawType() == TypeInfo::FLOAT)
                uiValue = *reinterpret_cast<unsigned int*>(&afValue);
        }
        __forceinline void FromBool(bool abValue)
        {
            if (QType().GetRawType() == TypeInfo::BOOL)
                uiValue = abValue ? 1 : 0;
        }
        void FromString(const BSFixedString& arValue);
        void Cleanup();

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (the nested enumeration and its values)
    class PropertyTypeInfo
    {
    public:
        enum Permissions
        {
            NONE = 0,
            READ_ONLY = 1,
            WRITE_ONLY = 2,
            READ_WRITE = 3
        };

        PropertyTypeInfo();

        TypeInfo QType() const { return kType; }

        BSFixedString sParentObjName;
        BSFixedString sPropertyName;
        TypeInfo kType;
        Permissions ePermissions;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
        unsigned int uiAutoVarIndex;
        unsigned int uiUserFlags;
        BSFixedString sDocString;
    };

    class IVirtualMachine;
}

namespace BSScript
{
    class Array;
    class ILoader;
    class ITypeLinkedCallback;
    class BoundScript;
    class ErrorLogger;
    class ICachedErrorMessage;
    struct IObjectHandlePolicy;
    class ISavePatcherInterface;
    class ObjectBindPolicy;
    class Struct;
    class StructTypeInfo;
    struct LogEvent;
    struct StatsEvent;
}

template <class T0> struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
template <class T0> class BSScrapArray;
template <class T0> class BSTEventSink;
template <class T0, class T1, int I2> class BSTObjectArena;
template <class T0, class T1> class BSTScrapHashMap;
template <class T0, template <class> class T1> class BSTSet;
template <class T0> class BSTThreadScrapFunction;

namespace BSJobs
{
    class JobList;
}

// src: PDB 1.10.155 (base, the destructor, virtual slots 0 to 35, the size, 0x10)
namespace BSScript
{
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(ILoader*) = 0;
        virtual void SetLinkedCallback(ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(const BSFixedString&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, Variable>&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const TypeInfo&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl (Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const Variable&, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
    };
}

namespace
{

    template <class T>
    __forceinline void PackAndSet(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        const T& arVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback);

    __forceinline void PackAndSet(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        const BSFixedString& arVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::STRING);
        var.FromString(arVal);
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }

    __forceinline void PackAndSet(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        int aiVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::INT);
        var.FromInt(aiVal);
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }

    __forceinline void PackAndSet(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        float afVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::FLOAT);
        var.FromFloat(afVal);
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }

    __forceinline void PackAndSetDouble(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        double adVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::FLOAT);
        var.FromFloat(static_cast<float>(adVal));
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }
    __forceinline void PackAndSetBool(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        int aiCmp,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::BOOL);
        var.FromBool(aiCmp != 0);
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }

    // src: PDB 1.10.155 (members at their offsets, the size, 0x18)
    class SetPapyrusVarFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BSScript::Object* apObj) const;

        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pvm;
        BSFixedString strVar;
        const char* pValue;
    };

    // src: PC_PDB_2019 0x14054bd20
    BSContainer::ForEachResult SetPapyrusVarFunctor::operator()(BSScript::Object* apObj) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pCurrentObj(apObj);
        BSScript::ObjectTypeInfo* pRawType = apObj->pType.GetPtr();
        if (pRawType)
        {
            BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pTypeInfo(pRawType);
            const BSFixedString& rVar = strVar;
            if (pTypeInfo->HasProperty(rVar, true))
            {
                BSScript::PropertyTypeInfo proptypeinfo = pTypeInfo->GetProperty(rVar, true);
                result = BSContainer::Stop;
                switch (proptypeinfo.kType.GetRawTypeInline())
                {
                case BSScript::TypeInfo::STRING:
                    PackAndSet(pvm.GetPtr(), pCurrentObj, rVar, BSFixedString(pValue), BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
                    break;
                case BSScript::TypeInfo::INT:
                    PackAndSet(pvm.GetPtr(), pCurrentObj, rVar, atoi(pValue), BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
                    break;
                case BSScript::TypeInfo::FLOAT:
                    {
                        BSScript::IVirtualMachine* pVM = pvm.GetPtr();
                        BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> pCb;
                        float fValue = static_cast<float>(atof(pValue));
                        BSScript::Variable var(BSScript::TypeInfo::FLOAT);
                        var.FromFloat(fValue);
                        const char* pName = rVar.QString();
                        pVM->SetPropertyValue(pCurrentObj, pName, var, pCb);
                    }
                    break;
                case BSScript::TypeInfo::BOOL:
                    PackAndSetBool(pvm.GetPtr(), pCurrentObj, rVar, _stricmp("false", pValue), BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
                    break;
                }
            }
        }
        return result;
    }
}
}   // namespace f4m_14054bd20

// @f4 0x14054dfa0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::Clear   bstarray.inl:1188
namespace f4m_14054dfb0 {

class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> HkxDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, HkxDB>::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };
}

extern "C" HkxDB* DAT_1438ccfd0;

template <>
inline BSResource::RHandleType<HkxEntry, HkxDB>::~RHandleType() {
    HkxEntry* pEntry = this->pEntry;
    if (pEntry) {
        HkxDB* pDB = DAT_1438ccfd0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry))
            pDB->ReleaseQueue.Push(pEntry);
    }
}

template <class DB, int N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::RHandleType<HkxEntry, DB> spHandle;
        BSFixedString strName;
        uint64_t uiData;
    };
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    enum { LOCAL_FLAG = 0x80000000 };

    uint32_t uiCapacity;
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool IsLocal() const { return (uiCapacity >> 31) != 0; }
    void* GetBuffer() { return IsLocal() ? static_cast<void*>(Data.cBuffer) : Data.pHeap; }

    union {
        void* pHeap;
        char cBuffer[SIZE];
    } Data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

typedef BSQueuedResourceCollection<HkxDB, 2>::HandleEntry HkxHandleEntry;

// src: PC_PDB_2019 0x14054dfb0
template <>
void BSTArray<HkxHandleEntry, BSTSmallArrayHeapAllocator<48> >::Clear(bool abFreeMemory) {
    if (this->GetBuffer()) {
        const uint32_t uiSize = size;
        HkxHandleEntry* pEntry = static_cast<HkxHandleEntry*>(this->GetBuffer());
        for (uint32_t i = 0; i < uiSize; ++i)
            pEntry[i].~HkxHandleEntry();
        if (abFreeMemory)
            this->Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14054dfb0

// @f4 0x14054e5a0
// BSScript::TypeTraits<int>::CreateVarFromValue   bsscripttypetraitsint.inl:51
namespace f4m_14054e5b0 {
namespace BSScript {

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

// The type of a script value.  src: PC_PDB_2019
class TypeInfo {
public:
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    TypeInfo(RawType aType) : data(0) { rawType = aType; }
    TypeInfo(const TypeInfo& arType) : data(arType.data) {}

    RawType GetRawType() const;

    union {
        RawType rawType;
        uint64_t data;
    };
};

// A value held by a script.  src: PC_PDB_2019
class Variable {
public:
    Variable(const TypeInfo& aType) : VarType(aType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetInt(int aiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = (unsigned int)aiValue;
    }

private:
    void Cleanup();

public:
    TypeInfo VarType;
    uint64_t uiValue;
};

template <class T>
struct TypeTraits {
    static Variable CreateVarFromValue(T akValue, IVirtualMachine& arVM);
};

// src: PC_PDB_2019 0x14054e5b0
template <>
Variable TypeTraits<int>::CreateVarFromValue(int akValue, IVirtualMachine& arVM)
{
    Variable kVar = Variable(TypeInfo(TypeInfo::kInt));
    kVar.SetInt(akValue);
    return kVar;
}

}  // namespace BSScript
}   // namespace f4m_14054e5b0

// @f4 0x14054f530
// BSTArray<BSFixedString,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14054f540 {
// src: PC_PDB_2019 0x14054f540
// bool BSTArray<BSFixedString,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSScrapArrayAllocator is not in the shared header. The layout follows this function's own bytes:
// the item block is read at +8 (mov rbx, [this + 8]) and the BSTArrayBase subobject sits at +0x18
// (lea r14, [this + 0x18]); the field at +0 is not touched here.
class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* scrapPool;
	void* data;
	unsigned int capacity;
};

class BSFixedString
{
public:
	BSFixedString();

	const char* stringData;
};

// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	bool BSTArray_InitialSetup(unsigned int reserveSize, unsigned int initialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = reserveSize > initialSize ? reserveSize : initialSize;
		BSTArrayAllocatorFunctor<A> functor(this);
		bool reserved = BSTArrayBase_InitialReserve(base, functor, requested, sizeof(T));
		if (reserved && initialSize != 0)
		{
			T* items = reinterpret_cast<T*>(data);
			for (unsigned int i = 0; i < initialSize; ++i)
			{
				new (items + i) T();
			}
			base->size = initialSize;
		}
		return reserved;
	}
};

template bool BSTArray<BSFixedString, BSScrapArrayAllocator>::BSTArray_InitialSetup(unsigned int, unsigned int);
}   // namespace f4m_14054f540
