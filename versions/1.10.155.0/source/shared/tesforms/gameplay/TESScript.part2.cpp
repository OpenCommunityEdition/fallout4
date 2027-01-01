#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x1404e29a0
// Script::CompileAndRun   tesscript.cpp:1812
namespace f4m_1404e29b0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern __declspec(thread) uint8_t Script_m_bSystemOutput;

struct ScopedMemoryContext_1404e29b0
{
    explicit ScopedMemoryContext_1404e29b0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1404e29b0() throw() { etMemContextS = saved; }
    uint32_t saved;
};

enum COMPILER_NAME { COMPILER_A = 0, COMPILER_B = 1 };
class ScriptCompiler;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    bool Run(TESObjectREFR* apThisObject, ScriptLocals* apLocals, TESObjectREFR* apEventObject, bool abAdd);
    bool CompilePartialScript(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject);
    bool CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject);
};

// src: PC_PDB_2019 0x1404e29b0
bool Script::CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject)
{
    ScopedMemoryContext_1404e29b0 scope(0x12);
    if (!CompilePartialScript(apCompiler, aeCompilerIndex, apOwnerObject))
        return false;
    if (aeCompilerIndex == COMPILER_B)
        Script_m_bSystemOutput = (uint8_t)aeCompilerIndex;
    Run(apOwnerObject, 0, 0, true);
    Script_m_bSystemOutput = 0;
    return true;
}
}   // namespace f4m_1404e29b0

// @f4 0x1404e2a50
// Script::CompilePartialScript   tesscript.cpp:1825
namespace f4m_1404e2a60 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct SCRIPT_HEADER {
    uint32_t variableCount;
    uint32_t refObjectCount;
    uint32_t dataSize;
    uint32_t lastID;
    bool isQuestScript;
    bool isMagicEffectScript;
    bool isCompiled;
};

class Script;
class TESObjectREFR;
enum COMPILER_NAME : int;
class ScriptCompiler {
public:
    bool CompilePartialScript(Script*, TESObjectREFR*, COMPILER_NAME, bool);
};

class Script : public TESForm {
public:
    bool CompilePartialScript(ScriptCompiler* compiler, COMPILER_NAME name, TESObjectREFR* ref);

private:
    SCRIPT_HEADER header;
};

enum MEM_CONTEXT { kScriptContext = 18 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS) {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x1404e2a60
bool Script::CompilePartialScript(ScriptCompiler* compiler, COMPILER_NAME name, TESObjectREFR* ref) {
    AutoMemContext context(kScriptContext, false, __FILE__, __LINE__);
    return compiler->CompilePartialScript(this, ref, name, false) && header.dataSize != 0;
}
}   // namespace f4m_1404e2a60

// @f4 0x1404e2b50
// Script::ExecConsoleBatch   tesscript.cpp:1702
namespace f4m_1404e2b60 {
// src: PC_PDB_2019 0x140042ee0 (operator new[])
inline void* __cdecl operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140021bd0 (operator delete[])
inline void __cdecl operator delete[](void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class HandleManager;
class IStringForwarder;
class NiBinaryStream;
class Script;
class TESObjectREFR;
class ScriptCompiler;
class ScriptLocals;
class TESFile;
class TESQuest;
struct SCRIPT_REFERENCED_OBJECT;
struct ScriptVariable;

enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12,
    MC_UI_SYSTEM = 0x42
};

// The thread's memory context is set for the scope and the old one put back at its end.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

extern __declspec(thread) bool Script_m_bSystemOutput;  // Script::m_bSystemOutput

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            TObject* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }

    TObject* m_pObject;
};

struct BSHandleEntry
{
    unsigned int uiFlags;
    unsigned int uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        unsigned int handle = aHandle.iBits;
        if (handle != 0)
        {
            unsigned int index = handle & 0x1fffff;
            unsigned int age = handle & 0x3e00000;
            BSHandleEntry* entry = &BSPointerHandleManager_HandleEntries[index];
            spSmartPointerOut = static_cast<T*>(entry->pObject);
            unsigned int flags = entry->uiFlags;
            if ((flags & 0x04000000) == 0 || (flags & 0x3e00000) != age ||
                (spSmartPointerOut->m_uiRefCount >> 11) != index)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

class TESForm : public BaseFormComponent
{
public:
    TESForm();
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();

    void SetTemporary();

    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
};

template <>
class BSSimpleList<ScriptVariable*>
{
public:
    BSSimpleList() : m_item(0), m_pkNext(0) {}
    ~BSSimpleList();

    ScriptVariable* m_item;
    BSSimpleList<ScriptVariable*>* m_pkNext;
};

template <>
class BSSimpleList<SCRIPT_REFERENCED_OBJECT*>
{
public:
    BSSimpleList() : m_item(0), m_pkNext(0) {}
    ~BSSimpleList();

    SCRIPT_REFERENCED_OBJECT* m_item;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* m_pkNext;
};

struct SCRIPT_HEADER
{
    unsigned int variableCount;
    unsigned int refObjectCount;
    unsigned int dataSize;
    unsigned int m_uiLastID;
    bool bIsQuestScript;
    bool bIsMagicEffectScript;
    bool bIsCompiled;
};

enum COMPILER_NAME
{
    SYSTEM_WINDOW_COMPILER = 1
};

class ScriptCompiler
{
public:
    bool CompilePartialScript(Script* apScript, TESObjectREFR* apOwnerObject, COMPILER_NAME index, bool abOnLoad);
};

class Script : public TESForm
{
public:
    Script()
    {
        InitializeData();
    }

    virtual ~Script() { ReleaseReferences(); }

    virtual void InitializeData()
    {
        memset(&m_header, 0, sizeof(m_header));
        m_data = 0;
        m_text = 0;
        Script_m_bSystemOutput = false;
        pParentQuest = 0;
        fProfilerTimer = 0.0f;
        fQuestScriptDelay = 0.0f;
        fQuestScriptGetSecondsBuffer = 0.0f;
        cFormType = 0x16;
    }

    virtual bool Load(TESFile* apFile);

    virtual void ClearData()
    {
        ReleaseReferences();
    }

    void ReleaseReferences()
    {
        delete[] m_data;
        delete[] m_text;
        ClearVariableList();
        ClearAllReferenceObjects();
    }

    void SetText(const char* newText)
    {
        if (m_text)
            delete[] m_text;
        if (newText)
        {
            size_t length = strlen(newText);
            size_t allocSize = length + 1;
            char* pNewText = new char[allocSize];
            memset(pNewText, 0, allocSize);
            m_text = pNewText;
            memcpy(m_text, newText, length);
        }
        else
            m_text = 0;
    }

    bool CompilePartialScript(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject)
    {
        AutoMemContext memContext(MC_VM_SYSTEM, false, 0, 0);
        return apCompiler->CompilePartialScript(this, apOwnerObject, aeCompilerIndex, false) && m_header.dataSize != 0;
    }

    bool RunPartialScript(COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerLocals)
    {
        if (aeCompilerIndex == SYSTEM_WINDOW_COMPILER)
            Script_m_bSystemOutput = true;
        Run(apOwnerObject, apOwnerLocals, 0, true);
        Script_m_bSystemOutput = false;
        return true;
    }

    bool CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject)
    {
        AutoMemContext memContext(MC_VM_SYSTEM, false, 0, 0);
        if (!CompilePartialScript(apCompiler, aeCompilerIndex, apOwnerObject))
            return false;
        return RunPartialScript(aeCompilerIndex, apOwnerObject, 0);
    }

    bool Run(TESObjectREFR* ownerObject, ScriptLocals* ownerVars, TESObjectREFR* ownerContainer, bool abIsPartialScript);

    static void ExecConsoleBatch(NiBinaryStream& arFile, ScriptCompiler& arCompiler,
                                 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
                                 IStringForwarder* apStringForwarder);

    SCRIPT_HEADER m_header;                              // 20
    char* m_text;                                        // 38
    char* m_data;                                        // 40
    float fProfilerTimer;                                // 48
    float fQuestScriptDelay;                             // 4c
    float fQuestScriptGetSecondsBuffer;                  // 50
    TESQuest* pParentQuest;                              // 58
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;  // 60
    BSSimpleList<ScriptVariable*> listVariables;         // 70

protected:
    void ClearVariableList();
    void ClearAllReferenceObjects();
};

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();

    unsigned __int64 GetLine(char* pBuffer, unsigned __int64 uiMaxBytes);
};

class IStringForwarder
{
public:
    virtual ~IStringForwarder();
    virtual void Forward(const char*) const = 0;
};

// src: PC_PDB_2019 0x1404e2b60
void Script::ExecConsoleBatch(NiBinaryStream& arFile, ScriptCompiler& arCompiler,
                              BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
                              IStringForwarder* apStringForwarder)
{
    char pstring[260] = { 0 };
    while (arFile.GetLine(pstring, sizeof(pstring)))
    {
        size_t i;
        int c;
        for (i = 0; (c = pstring[i]) != 0; ++i)
        {
            if (c == '\r')
                pstring[i] = ' ';
        }

        if (i > 1)
        {
            AutoMemContext memContext(MC_UI_SYSTEM, false, 0, 0);
            if (apStringForwarder)
                apStringForwarder->Forward(pstring);

            Script script;
            script.SetTemporary();
            script.SetText(pstring);
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetREF(ahRef);
            script.CompileAndRun(&arCompiler, SYSTEM_WINDOW_COMPILER, sptargetREF);
        }
    }
}
}   // namespace f4m_1404e2b60

// @f4 0x1404e31e0
// Script::CopyVariableList   tesscript.cpp:1418
namespace f4m_1404e31f0 {
// src: PC_PDB_2019 0x1404e31f0
// Shared/TESForms/Gameplay/TESScript.cpp

struct ScriptVariable
{
    ScriptVariable(ScriptVariable* apOther);

    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
};

class Script
{
public:
    static void CopyVariableList(BSSimpleList<ScriptVariable*>* pCopyFromList,
                                 BSSimpleList<ScriptVariable*>* pCopyToList,
                                 Script* apUnused);
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

// Allocates one list node holding the copied variable, or returns null.
inline BSSimpleList<ScriptVariable*>* NewListNode(ScriptVariable* apCopy)
{
    BSSimpleList<ScriptVariable*>* pNew = new BSSimpleList<ScriptVariable*>;
    if (pNew)
    {
        pNew->m_item = apCopy;
        pNew->m_pkNext = 0;
    }
    else
    {
        return 0;
    }
    return pNew;
}

void Script::CopyVariableList(BSSimpleList<ScriptVariable*>* pCopyFromList,
                              BSSimpleList<ScriptVariable*>* pCopyToList,
                              Script* apUnused)
{
    if (!pCopyToList)
        return;
    if (!pCopyFromList)
        return;

    for (BSSimpleList<ScriptVariable*>* pNode = pCopyFromList; pNode;)
    {
        if (!pNode->m_pkNext && !pNode->m_item)
            break;

        ScriptVariable* pCopy = new ScriptVariable(pNode->m_item);
        if (pCopy)
        {
            BSSimpleList<ScriptVariable*>* pTail = pCopyToList;
            while (pTail->m_pkNext)
                pTail = pTail->m_pkNext;

            if (pTail->m_item)
                pTail->m_pkNext = NewListNode(pCopy);
            else
                pTail->m_item = pCopy;
        }

        pNode = pNode->m_pkNext;
    }
}
}   // namespace f4m_1404e31f0

// @f4 0x1404e4410
// Script::AddPendingDisabledReference   tesscript.cpp:799
namespace f4m_1404e4420 {
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class TESObjectREFR;

void BSSimpleList_RemoveAll(BSSimpleList<TESObjectREFR*>* apList, void (*apDeleter)(TESObjectREFR*, void*), void* apData);

template <class T>
__forceinline void DeleteListNode(BSSimpleList<T>* apNode)
{
    BSSimpleList_RemoveAll(apNode, 0, 0);
    MemoryManager::GetSingleton().Deallocate(apNode, false);
}

template <class T>
__forceinline void ListRemove(BSSimpleList<T>& arList, const T& arItem)
{
    BSSimpleList<T>* pnext = arList.m_pkNext;
    if (!pnext && !arList.m_item)
        return;

    BSSimpleList<T>* pcurrent = &arList;
    BSSimpleList<T>* pprev = &arList;
    while (pcurrent && pcurrent->m_item != arItem) {
        pprev = pcurrent;
        pcurrent = pcurrent->m_pkNext;
    }
    if (!pcurrent)
        return;

    if (pcurrent == &arList) {
        if (pnext) {
            arList.m_pkNext = pnext->m_pkNext;
            arList.m_item = pnext->m_item;
            pnext->m_pkNext = 0;
            DeleteListNode(pnext);
        } else {
            arList.m_item = 0;
        }
    } else {
        pprev->m_pkNext = pcurrent->m_pkNext;
        pcurrent->m_pkNext = 0;
        DeleteListNode(pcurrent);
    }
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>& arList, const T& arItem)
{
    if (arList.m_item) {
        BSSimpleList<T>* pnode = (BSSimpleList<T>*)MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<T>), 0, false);
        if (pnode) {
            pnode->m_item = arList.m_item;
            pnode->m_pkNext = 0;
        } else {
            pnode = 0;
        }
        pnode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pnode;
    }
    arList.m_item = arItem;
}

class BSCriticalSectionLock {
public:
    BSCriticalSectionLock(CRITICAL_SECTION* apSection) : pSection(apSection) { EnterCriticalSection(pSection); }
    ~BSCriticalSectionLock() { LeaveCriticalSection(pSection); }

    CRITICAL_SECTION* pSection;
};

extern CRITICAL_SECTION Script_ScriptRefListCrit;
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToDisable;
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToEnable;
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToFadeDisable;

class Script {
public:
    static void AddPendingDisabledReference(TESObjectREFR* apRef, bool abFade);
    static bool IsPendingDisabledReference(TESObjectREFR* apRef);
    static bool IsPendingFadeDisabledReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1404e4420
void Script::AddPendingDisabledReference(TESObjectREFR* apRef, bool abFade)
{
    BSCriticalSectionLock lock(&Script_ScriptRefListCrit);
    if (apRef) {
        ListRemove(Script_ReferencesToEnable, apRef);
        if (!abFade) {
            if (!IsPendingDisabledReference(apRef))
                ListAddHead(Script_ReferencesToDisable, apRef);
        } else {
            if (!IsPendingFadeDisabledReference(apRef))
                ListAddHead(Script_ReferencesToFadeDisable, apRef);
        }
    }
}
}   // namespace f4m_1404e4420

// @f4 0x1404e5ad0
// ConcreteObjectFormFactory<Script,22,66,9>::ConcreteObjectFormFactory<Script,22,66,9>   tesform.h:231
namespace f4m_1404e5ae0 {
// The constructor of ConcreteObjectFormFactory<Script, 22, 66, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 22 (0x16); then it sets its own vtable.  src: RTTI (the vtables it stores)

class Script;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404e5ae0 {
public:
    IFormFactory_1404e5ae0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404e5ae0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404e5ae0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404e5ae0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404e5ae0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<Script, 22, 66, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404e5ae0

// @f4 0x1404e5e50
// ConcreteObjectFormFactory<Script,22,66,9>::~ConcreteObjectFormFactory<Script,22,66,9>
namespace f4m_1404e5e60 {
// The destructor of ConcreteFormFactory<Script, 22>: clears the factory slot of form type 22 (0x16), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404e5e60 {
public:
    virtual ~FormFactoryBase_1404e5e60() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class Script;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404e5e60 {
public:
    void ConcreteObjectFormFactory_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<Script, 22>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1404e5e60

// @f4 0x1429d1690
// `dynamic initializer for 'fQuestScriptDelayTime''   tesscript.cpp:112
namespace f4m_1429d16a0 {
// src: PC_PDB_2019 0x1429d16a0: fQuestScriptDelayTime. One definition, two functions: its dynamic initializer 0x1429d16a0 and its atexit
// destructor 0x142b6c580.
SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);
}   // namespace f4m_1429d16a0

// @f4 0x142b6c570
// `dynamic atexit destructor for 'fQuestScriptDelayTime''
namespace f4m_142b6c580 {
// src: PC_PDB_2019 0x1429d16a0: fQuestScriptDelayTime. One definition, two functions: its dynamic initializer 0x1429d16a0 and its atexit
// destructor 0x142b6c580.
SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);
}   // namespace f4m_142b6c580

// @f4 0x142b6c5b0
// `anonymous namespace'::`dynamic atexit destructor for 'sScriptFactory''
namespace f4m_142b6c5c0 {
// Destroys the global ConcreteFormFactory<Script, 22>: clears the factory slot of form type 22 (0x16), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6c5c0 {
public:
    virtual ~FormFactoryBase_142b6c5c0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class Script;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6c5c0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for Script (form type 22).
extern ConcreteFormFactory<Script, 22> sScriptFactory_f;

// Destroys the global factory at shutdown.
void destroy_sScriptFactory()
{
    sScriptFactory_f.ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6c5c0
