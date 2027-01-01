#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <intrin.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x142701ab0
// BSScript::IStackCallbackFunctor::~IStackCallbackFunctor   bsscriptstack.cpp:239
namespace f4m_142701ac0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92328[];
}

void BSScript_IStackCallbackFunctor_dtor(void* self)
{
    *(void**)self = DAT_142d92328;
}
}   // namespace f4m_142701ac0

// @f4 0x142701ad0
// BSScript::IStackCallbackFunctor::CanSave   bsscriptstack.cpp:245
namespace f4m_142701ae0 {
namespace BSScript {
class IStackCallbackFunctor;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanSave(const IStackCallbackFunctor*)
{
    return false;
}
}
}   // namespace f4m_142701ae0

// @f4 0x142701ae0
// BSScript::IProfilePolicy::~IProfilePolicy   bsscriptstack.cpp:251
namespace f4m_142701af0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92368[];
}

void BSScript_IProfilePolicy_dtor(void* self)
{
    *(void**)self = DAT_142d92368;
}
}   // namespace f4m_142701af0

// @f4 0x142701b00
// BSScript::StackFrame::StackFrame   bsscriptstack.cpp:259
namespace f4m_142701b10 {
void QNoneValue_2_destroy_noneVar();

namespace BSScript
{
class Variable;
extern Variable DAT_145a69250;
extern unsigned int DAT_145a69260;

class IFunction;
class ObjectTypeInfo;
struct IMemoryPagePolicy;
class IProfilePolicy;
class Stack;

// src: reasoned names for the tagged script type
class TypeInfo
{
public:
    TypeInfo() : complexType(nullptr) { SetNone(); }

    void ClearComplexType() { complexType = nullptr; }
    void SetNone() { rawType = None; }

private:
    enum RawType { None };

    union {
        void* complexType;
        RawType rawType;
    };
};

// src: PC_PDB_2019 0x140c04000
class Variable
{
public:
    Variable() : type(), data(0) {}
    ~Variable();

    static const Variable& QNoneValue()
    {
        unsigned int initialized = DAT_145a69260;
        if ((initialized & 1) == 0) {
            initialized |= 1;
            DAT_145a69250.type.ClearComplexType();
            void (*destroyNone)() = QNoneValue_2_destroy_noneVar;
            DAT_145a69250.type.SetNone();
            DAT_145a69250.data = 0;
            DAT_145a69260 = initialized;
            atexit(destroyNone);
        }
        return DAT_145a69250;
    }

    Variable& operator=(const Variable& other)
    {
        Assign(other);
        return *this;
    }

private:
    void Assign(const Variable& other) throw();

    TypeInfo type;
    uint64_t data;
};

// src: PC_PDB_2019 0x142701b10
class StackFrame
{
    friend class Stack;

    StackFrame(Stack& arkParent, unsigned int auiSize);

    Stack& rkParent;
    StackFrame* pPreviousFrame;
    IFunction* pOwningFunction;
    ObjectTypeInfo* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

// src: PC_PDB_2019 0x14271d880
class MemoryPage
{
public:
    bool Contains(const StackFrame* frame) const
    {
        const char* address = reinterpret_cast<const char*>(frame);
        return address >= data && address < data + size;
    }

    unsigned int size;
    char data[1];
};

// src: PC_PDB_2019 0x142704000
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* frame) const
    {
        const unsigned int pageCount = kPages.size;
        bool found = false;
        unsigned int pageIndex = 0;
        while (pageIndex < pageCount && !found) {
            if (kPages[pageIndex].page->Contains(frame)) {
                found = true;
            } else {
                found = false;
                ++pageIndex;
            }
        }
        return pageIndex;
    }

private:
    friend class StackFrame;

    // src: reasoned names for the page and unused bytes at its end
    struct MemoryPageData
    {
        MemoryPage* page;
        unsigned int unusedBytes;
    };

    // src: reasoned names for small-array storage
    struct PageAllocator
    {
        unsigned int capacity : 31;
        unsigned int usesInlineStorage : 1;
        union {
            MemoryPageData* heap;
            MemoryPageData local[3];
        };

        const MemoryPageData& operator[](unsigned int index) const
        {
            return GetData()[index];
        }

        const MemoryPageData* GetData() const
        {
            if (usesInlineStorage) {
                return local;
            }
            return heap;
        }
    };

    struct PageArray : PageAllocator, BSTArrayBase
    {};

    unsigned int refCount;
    IMemoryPagePolicy& rkPolicy;
    IProfilePolicy* pProfilePolicy;
    PageArray kPages;
};

// src: PC_PDB_2019 0x142701b10
StackFrame::StackFrame(Stack& arkParent, unsigned int auiSize)
    : rkParent(arkParent),
      pPreviousFrame(nullptr),
      pOwningFunction(nullptr),
      pOwningObjectType(nullptr),
      uiIP(0),
      kSelf(),
      uiSize(auiSize),
      bInstructionsValid(true)
{
    unsigned int pageIndex = arkParent.GetPageForFrame(this);
    unsigned int index = 0;
    if (auiSize != 0) {
        do {
            const Variable& none = Variable::QNoneValue();
            Stack& parent = rkParent;
            unsigned int variablePage = pageIndex;
            if (variablePage >= parent.kPages.size ||
                !parent.kPages[variablePage].page->Contains(this)) {
                variablePage = parent.GetPageForFrame(this);
            }

            const char* pageMemory = parent.kPages[variablePage].page->data;
            const char* variables = reinterpret_cast<const char*>(this + 1);
            unsigned int variableOffset = index * static_cast<unsigned int>(sizeof(Variable));
            unsigned int offset = variableOffset + static_cast<unsigned int>(variables - pageMemory);
            while (offset + sizeof(Variable) > parent.kPages[variablePage].page->size) {
                const unsigned int pageSize = parent.kPages[variablePage].page->size;
                offset += parent.kPages[variablePage].unusedBytes - pageSize;
                ++variablePage;
            }
            *reinterpret_cast<Variable*>(parent.kPages[variablePage].page->data + offset) = none;
            ++index;
        } while (index < uiSize);
    }
}
}
}   // namespace f4m_142701b10

// @f4 0x142701d50
// BSScript::StackFrame::InitFrame   bsscriptstack.cpp:286
namespace f4m_142701d60 {
struct ScriptFrame;
struct ScriptBinding {
  virtual ~ScriptBinding();
  long references;
};

struct ScriptName;
struct ScriptTypeInfo;
struct FrameFunction : ScriptBinding {
  virtual const ScriptName &GetName() const = 0;
  virtual const ScriptName &GetObjectTypeName() const = 0;
  virtual const ScriptName &GetStateName() const = 0;
  virtual ScriptTypeInfo GetReturnType() const = 0;
  virtual unsigned GetParamCount() const = 0;
  virtual void GetParam(unsigned index, ScriptName &name,
                        ScriptTypeInfo &type) const = 0;
  virtual unsigned GetStackFrameSize() const = 0;
  virtual bool GetIsNative() const = 0;
  virtual bool GetIsStatic() const = 0;
  virtual bool GetIsEmpty() const = 0;
  virtual unsigned GetFunctionType() const = 0;
  virtual unsigned GetUserFlags() const = 0;
  virtual const ScriptName &GetDocString() const = 0;
  virtual void InsertLocals(ScriptFrame &frame) const = 0;
};

template <class T> struct ScriptPtr {
  T *object;
  void assign(T *next) {
    T *old = object;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        delete old;
    }
  }
};

struct ScriptValue {
  unsigned long long type, data;
};
extern void BSScript_Variable_Assign(ScriptValue &dst, const ScriptValue &src);

struct StackPage {
  unsigned size;
  char *begin() { return reinterpret_cast<char *>(this + 1); }
  bool contains(char *address) {
    return address >= begin() && address < begin() + size;
  }
};
struct PageEntry {
  StackPage *page;
  unsigned availableBytes;
};
struct ScriptStack {
  long references;
  void *memoryPagePolicy;
  void *profilePolicy;
  struct PageList {
    unsigned capacity;
    union {
      PageEntry *heap;
      PageEntry local[3];
    } pages;
    unsigned count;
    PageEntry &page(unsigned i) {
      return (capacity >> 31 ? pages.local : pages.heap)[i];
    }
  } list;
  PageEntry &page(unsigned i) { return list.page(i); }
  unsigned find(char *address) {
    unsigned i = 0;
    bool found = false;
    while (i < list.count && !found) {
      found = page(i).page->contains(address);
      if (!found)
        ++i;
    }
    return i;
  }
};
struct ScriptFrame {
  ScriptStack *stack;
  ScriptFrame *previous;
  ScriptPtr<FrameFunction> function;
  ScriptPtr<ScriptBinding> owner;
  unsigned instructionPointer;
  ScriptValue self;
  unsigned variableCount;
  bool instructionsValid;
};
struct FrameArgs {
  void *allocator;
  ScriptValue *values;
  unsigned long long capacity;
  unsigned count;
};

bool BSScript_StackFrame_InitFrame(ScriptFrame &frame, const ScriptPtr<FrameFunction> &fn,
                   const ScriptPtr<ScriptBinding> &owner,
                   const ScriptValue &self, const FrameArgs &args) {
  frame.function.assign(fn.object);
  frame.owner.assign(owner.object);
  BSScript_Variable_Assign(frame.self, self);
  bool success = true;
  unsigned hint = frame.stack->find(reinterpret_cast<char *>(&frame));
  for (unsigned i = 0; success && i < args.count; ++i) {
    success = i < frame.variableCount;
    if (success) {
      ScriptStack *stack = frame.stack;
      char *address = reinterpret_cast<char *>(&frame);
      unsigned page = hint;
      if (!(page < stack->list.count &&
            stack->page(page).page->contains(address)))
        page = stack->find(address);
      unsigned offset =
          static_cast<unsigned>(
              address - reinterpret_cast<char *>(stack->page(page).page)) +
          (sizeof(ScriptFrame) - sizeof(StackPage)) +
          i * static_cast<unsigned>(sizeof(ScriptValue));
      while (offset + sizeof(ScriptValue) > stack->page(page).page->size) {
        unsigned size = stack->page(page).page->size;
        unsigned available = stack->page(page).availableBytes;
        offset += available - size;
        ++page;
      }
      ScriptValue &dst = *reinterpret_cast<ScriptValue *>(
          stack->page(page).page->begin() + offset);
      BSScript_Variable_Assign(dst, args.values[i]);
    }
  }
  if (success)
    fn.object->InsertLocals(frame);
  return success;
}
}   // namespace f4m_142701d60

// @f4 0x142703950
// BSScript::Stack::Stack   bsscriptstack.cpp:687
namespace f4m_142703960 {
// src: PC_PDB_2019 0x142703960 (BSScript/BSScriptStack.cpp)
// BSScript::Stack::Stack: an empty script stack with its page policy, profiler, id, type, completion callback and the
// object to unbind when it finishes.

// BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet)
void BSTArrayBase_ctor(BSTArrayBase* apArray);

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;   // 00
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRHS) : pPtr(aRHS.pPtr)
    {
        if (aRHS.pPtr)
            RefManager<T>::Acquire(aRHS.pPtr);
    }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: inline storage flagged in the top bit of the capacity)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    unsigned int uiCapacity;   // 00
    union
    {
        void* pHeap;
        char cLocal[N];
    } Data;                    // 08
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>
{
public:
    BSTSmallArray() { BSTArrayBase_ctor(&kBase); }

    BSTArrayBase kBase;   // after the allocator
};

namespace BSScript
{
    struct IMemoryPagePolicy;
    class IProfilePolicy;
    class StackFrame;

    namespace Internal
    {
        class CodeTasklet;
    }

    // src: PC_PDB_2019 (reduced)
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        void IncRef() { kRefCount.IncRef(); }

        BSIntrusiveRefCounted kRefCount;   // 08
    };

    // src: PC_PDB_2019 (reduced)
    class Object
    {
    public:
        void IncRef();
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoneType = 0
        };

        TypeInfo() : uiRawType(0) {}

        union
        {
            unsigned __int64 uiRawType;   // 00
            RawType eRawType;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable)
    class Variable
    {
    public:
        Variable()
        {
            varType.eRawType = TypeInfo::kNoneType;
            value.p = 0;
        }

        TypeInfo varType;   // 00
        union
        {
            void* p;
            int i;
        } value;            // 08
    };

    // src: PC_PDB_2019
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum StackType
        {
        };

        enum State
        {
        };

        enum FreezeState
        {
        };

        // src: PC_PDB_2019 (16-byte page record)
        struct MemoryPageData
        {
            void* pPage;                  // 00
            unsigned int uiAvailable;     // 08
        };

        Stack(IMemoryPagePolicy& arkPagePolicy, IProfilePolicy* apProfilePolicy, unsigned int auiStackID,
              StackType aeStackType, const BSTSmartPointer<IStackCallbackFunctor>& akCallback,
              const BSTSmartPointer<Object>& akObjToUnbind);

        IMemoryPagePolicy& rkPolicy;                               // 08
        IProfilePolicy* pProfilePolicy;                            // 10
        BSTSmallArray<MemoryPageData, 3> kPages;                   // 18
        unsigned int uiFrames;                                     // 58
        StackFrame* pTop;                                          // 60
        State eState;                                              // 68
        FreezeState eFreezeState;                                  // 6c
        Variable kReturnValue;                                     // 70
        unsigned int uiStackID;                                    // 80
        StackType eStackType;                                      // 84
        BSTSmartPointer<Internal::CodeTasklet> pOwningTasklet;     // 88
        BSTSmartPointer<IStackCallbackFunctor> kCallback;          // 90
        BSTSmartPointer<Object> kObjToUnbind;                      // 98
        BSTSmartPointer<Stack> kNextStack;                         // a0
    };

    Stack::Stack(IMemoryPagePolicy& arkPagePolicy, IProfilePolicy* apProfilePolicy, unsigned int auiStackID,
                 StackType aeStackType, const BSTSmartPointer<IStackCallbackFunctor>& akCallback,
                 const BSTSmartPointer<Object>& akObjToUnbind) :
        rkPolicy(arkPagePolicy),
        pProfilePolicy(apProfilePolicy),
        uiFrames(0),
        pTop(0),
        eState(State(0)),
        eFreezeState(FreezeState(0)),
        uiStackID(auiStackID),
        eStackType(aeStackType),
        kCallback(akCallback),
        kObjToUnbind(akObjToUnbind)
    {
    }
}
}   // namespace f4m_142703960

// @f4 0x142703a10
// BSScript::Stack::~Stack   bsscriptstack.cpp:695
namespace f4m_142703a20 {
extern __declspec(thread) uint32_t etMemContextS;

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* initState);

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
};

class Counted {
public:
    virtual ~Counted();
    long refCount;
};

struct Storage;
struct Block;
struct Owner {
    uint8_t pad00[0x18];
    uint8_t part18[0x38];
    uint8_t part50[0x20];
    uint8_t part70[0x18];
    Counted* shared88;
    Counted* shared90;
    Block* block98;
    Storage* storageA0;
};

bool BSScript_Stack_PopFrame(Owner* o);
void BSTSmartPointerIntrusiveRefCount_Release(Storage* s);
uint32_t BSScript_Object_DecRef(Block* b);
void BSScript_Object_dtor(Block* b);
void BSScript_Variable_Cleanup(void* p);
void BSTArray_Clear(void* p, bool flag);
void BSTArrayBase_dtor(void* p);

void BSScript_Stack_dtor(Owner* self)
{
    ContextSlot context(0x12);
    while (BSScript_Stack_PopFrame(self)) {
    }
    context.Restore();
    BSTSmartPointerIntrusiveRefCount_Release(self->storageA0);
    Block* block = self->block98;
    if (block) {
        if (BSScript_Object_DecRef(block) == 0) {
            BSScript_Object_dtor(block);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
        }
    }
    Counted* shared = self->shared90;
    if (shared) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    shared = self->shared88;
    if (shared) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    BSScript_Variable_Cleanup(self->part70);
    BSTArray_Clear(self->part18, true);
    BSTArrayBase_dtor(self->part50);
}
}   // namespace f4m_142703a20

// @f4 0x142703b20
// BSScript::Stack::PopFrame   bsscriptstack.cpp:708
namespace f4m_142703b30 {
extern __declspec(thread) unsigned etMemContextS;
struct ScriptMemoryContext {
  unsigned previous;
  ScriptMemoryContext() : previous(etMemContextS) { etMemContextS = 18; }
  void Restore() { etMemContextS = previous; }
};

namespace BSScript {
class Variable {
public:
  uint64_t type, value;
};
class IFunction {
public:
  virtual ~IFunction();
  virtual const BSFixedString &GetName() const = 0;
  virtual const BSFixedString &GetObjectTypeName() const = 0;
  virtual const BSFixedString &GetStateName() const = 0;
  volatile long refCount;
};
class IProfilePolicy {
public:
  virtual ~IProfilePolicy();
  virtual void StackFramePushQueued(unsigned, unsigned,
                                    const class FunctionCallQueryPointer &) = 0;
  virtual void StackFramePushed(unsigned, unsigned, const Variable &,
                                const BSFixedString &, const BSFixedString &,
                                const BSFixedString &) = 0;
  virtual void StackFramePopQueued(unsigned, unsigned, const Variable &,
                                   const BSFixedString &, const BSFixedString &,
                                   const BSFixedString &) = 0;
  virtual void StackFramePopped(unsigned, unsigned, const Variable &,
                                const BSFixedString &, const BSFixedString &,
                                const BSFixedString &) = 0;
};
class Stack;
class StackFrame {
public:
  Stack &rkParent;
  StackFrame *pPreviousFrame;
  IFunction *pOwningFunction;
  void *pOwningObjectType;
  unsigned uiIP;
  Variable kSelf;
  unsigned uiSize;
  bool bInstructionsValid;
  void Clear();
};
struct MemoryPage {
  unsigned size;
  char data[1];
};
class IMemoryPagePolicy {
public:
  virtual ~IMemoryPagePolicy();
  virtual unsigned MaximumStackDepth() const = 0;
  virtual unsigned StackLimitSlot2() const = 0;
  virtual unsigned AllocatePage(unsigned, unsigned, MemoryPage *&) = 0;
  virtual unsigned GetLargestAvailablePage(MemoryPage *&) = 0;
  virtual void DisposePage(MemoryPage *&) = 0;
};
class Stack {
public:
  struct MemoryPageData {
    MemoryPage *page;
    unsigned availableMemoryInBytes;
  };
  struct PageArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
      MemoryPageData *heap;
      MemoryPageData pages[3];
    };
    unsigned size;
    MemoryPageData &operator[](unsigned i) { return (local ? pages : heap)[i]; }
    void BSTArray_RemoveLast();
  };
  unsigned refCount;
  IMemoryPagePolicy &rkPolicy;
  IProfilePolicy *pProfilePolicy;
  PageArray kPages;
  unsigned uiFrames;
  StackFrame *pTop;
  unsigned eState, eFreezeState;
  Variable kReturnValue;
  unsigned uiStackID;
  unsigned GetPageForFrame(const StackFrame *) const;
  bool PopFrame();
};

// src: PC_PDB_2019 0x142703b30
bool Stack::PopFrame() {
  ScriptMemoryContext context;
  bool popped = false;
  if (uiFrames > 0 && kPages.size > 0 && pTop) {
    if (pProfilePolicy) {
      IFunction *function = pTop->pOwningFunction;
      if (function) {
        _InterlockedIncrement(&function->refCount);
        StackFrame *profiled = pTop;
        pProfilePolicy->StackFramePopped(
            uiStackID, uiFrames - 1, profiled->kSelf,
            function->GetObjectTypeName(), function->GetStateName(),
            function->GetName());
        if (_InterlockedDecrement(&function->refCount) == 0)
          delete function;
      }
    }
    StackFrame *frame = pTop;
    pTop = frame->pPreviousFrame;
    unsigned bytes = sizeof(StackFrame) + frame->uiSize * sizeof(Variable);
    frame->Clear();
    unsigned first = GetPageForFrame(frame);
    if (reinterpret_cast<char *>(frame) != kPages[first].page->data)
      ++first;
    for (unsigned i = kPages.size - 1; i >= first && kPages.size > 0; --i) {
      unsigned pageSize = kPages[i].page->size;
      unsigned available = kPages[i].availableMemoryInBytes;
      bytes += available - pageSize;
      rkPolicy.DisposePage(kPages[i].page);
      kPages.BSTArray_RemoveLast();
    }
    if (bytes && first) {
      memset(frame, 0, bytes);
      kPages[first - 1].availableMemoryInBytes += bytes;
    }
    --uiFrames;
    popped = true;
  }
  context.Restore();
  return popped;
}
} // namespace BSScript
}   // namespace f4m_142703b30

// @f4 0x142703d60
// BSScript::Stack::PushFrame   bsscriptstack.cpp:782
namespace f4m_142703d70 {
class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSScrapArrayAllocator {
public:
    void* pAllocator;
    void* pBuffer;
    uint32_t uiBufferSize;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {

class TypeInfo {
public:
    uint64_t uiRawType;
};

class Variable {
public:
    TypeInfo VarType;
    uint64_t uiValue;
};

class ObjectTypeInfo;

class IFunction {
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const = 0;
    virtual const BSFixedString& GetObjectTypeName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual TypeInfo GetReturnType() const = 0;
    virtual uint32_t GetParamCount() const = 0;
    virtual void GetParam(uint32_t auiIndex, BSFixedString& aName, TypeInfo& aType) const = 0;
    virtual uint32_t GetStackFrameSize() const = 0;
};

class IProfilePolicy {
public:
    virtual ~IProfilePolicy();
    virtual void StackFramePushQueued(uint32_t auiStackID, uint32_t auiFrameNumber, const void* apCallQuery) = 0;
    virtual void StackFramePushed(uint32_t auiStackID, uint32_t auiFrameNumber, const Variable& akSelf, const BSFixedString& asScriptName, const BSFixedString& asStateName, const BSFixedString& asFunctionName) = 0;
};

class IMemoryPagePolicy;

// Stand-in for BSTSmallArray<Stack::MemoryPageData,3> (0x40 bytes).
struct MemoryPageData {
    void* pPage;
    uint32_t uiPageSize;
};
struct MemoryPages {
    uint32_t uiBufferSize;
    union {
        void* pHeapBuffer;
        MemoryPageData kLocal[3];
    };
    uint32_t uiSize;
};

class StackFrame {
    bool InitFrame(const BSTSmartPointer<IFunction>& apFunc, const BSTSmartPointer<ObjectTypeInfo>& apObjType, const Variable& akSelf, const BSScrapArray<Variable>& akArguments);
    friend class Stack;
};

class Stack {
public:
    enum PushResult { PR_OK, PR_FAILED };

    PushResult PushFrame(const BSTSmartPointer<IFunction>& apFunc, const BSTSmartPointer<ObjectTypeInfo>& apObjType, const Variable& akSelf, const BSScrapArray<Variable>& akArguments);
    bool PopFrame();

private:
    PushResult PushBlankFrame(uint32_t auiFrameSize, bool abIsNative);

    uint32_t uiRefCount;               // +0x0
    IMemoryPagePolicy* pPolicy;        // +0x8 (reference in the engine)
    IProfilePolicy* pProfilePolicy;    // +0x10
    MemoryPages kPages;                // +0x18 BSTSmallArray<MemoryPageData,3>
    uint32_t uiFrames;                 // +0x58
    StackFrame* pTop;                  // +0x60
    uint32_t eState;                   // +0x68
    uint32_t eFreezeState;             // +0x6c
    Variable kReturnValue;             // +0x70
    uint32_t uiStackID;                // +0x80
};

// src: PC_PDB_2019 0x142703d70
Stack::PushResult Stack::PushFrame(const BSTSmartPointer<IFunction>& apFunc, const BSTSmartPointer<ObjectTypeInfo>& apObjType, const Variable& akSelf, const BSScrapArray<Variable>& akArguments)
{
    PushResult eResult = PR_FAILED;
    if (apFunc.pPtr && apObjType.pPtr) {
        uint32_t uiNumArgs = akArguments.size;
        if (uiNumArgs <= apFunc.pPtr->GetStackFrameSize()) {
            eResult = PushBlankFrame(apFunc.pPtr->GetStackFrameSize(), false);
            if (eResult == PR_OK && pTop) {
                if (pProfilePolicy) {
                    IFunction* pFunc = apFunc.pPtr;
                    pProfilePolicy->StackFramePushed(uiStackID, uiFrames - 1, akSelf, pFunc->GetObjectTypeName(), pFunc->GetStateName(), pFunc->GetName());
                }
                if (!pTop->InitFrame(apFunc, apObjType, akSelf, akArguments)) {
                    PopFrame();
                    eResult = PR_FAILED;
                }
            }
        }
    }
    return eResult;
}

}
}   // namespace f4m_142703d70

// @f4 0x142703ef0
// BSScript::Stack::SetState   bsscriptstack.cpp:824
namespace f4m_142703f00 {
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// The small array keeps N elements in place before it moves to the heap.
template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace BSScript
{
    class IMemoryPagePolicy;
    class IProfilePolicy;
    class StackFrame;

    namespace Internal
    {
        class CodeTasklet;
    }

    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo() { uiRawType = 0; eRawType = kNone; }

        union
        {
            RawType eRawType;
            uint64_t uiRawType;
        };
    };

    class Variable
    {
    public:
        Variable(const Variable& aOther) : uiValue(0) { Assign(aOther); }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Assign(const Variable& aOther);
    };

    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28(Variable akValue);
    };

    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        virtual void UnknownVirtual30();
        virtual void UnknownVirtual38();
        virtual void UnknownVirtual40(const BSTSmartPointer<Object>& akObject);
    };

    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum State
        {
        };

        void SetState(State aeState, IVMObjectBindInterface& akVMBindInterface);


        enum FreezeState
        {
        };

        enum StackType
        {
        };

        struct MemoryPageData
        {
            uint64_t uiUnknown00;   // meaning unknown
            uint64_t uiUnknown08;   // meaning unknown
        };

        IMemoryPagePolicy& rkPolicy;
        IProfilePolicy* pProfilePolicy;
        BSTSmallArray<MemoryPageData, 3> kPages;
        unsigned int uiFrames;
        StackFrame* pTop;
        State eState;
        FreezeState eFreezeState;
        Variable kReturnValue;
        unsigned int uiStackID;
        StackType eStackType;
        BSTSmartPointer<Internal::CodeTasklet> pOwningTasklet;
        BSTSmartPointer<IStackCallbackFunctor> kCallback;
        BSTSmartPointer<Object> kObjToUnbind;
        BSTSmartPointer<Stack> kNextStack;
    };
}

// src: PC_PDB_2019 0x142703f00
void BSScript::Stack::SetState(State aeState, IVMObjectBindInterface& akVMBindInterface)
{
    eState = aeState;
    if (aeState == 1)
    {
        if (kCallback)
        {
            kCallback->UnknownVirtual28(kReturnValue);
            kCallback = 0;
        }
        if (kObjToUnbind)
        {
            akVMBindInterface.UnknownVirtual40(kObjToUnbind);
            kObjToUnbind = 0;
        }
    }
}
}   // namespace f4m_142703f00

// @f4 0x142703ff0
// BSScript::Stack::GetPageForFrame   bsscriptstack.cpp:845
namespace f4m_142704000 {
namespace BSScript {
class StackFrame;
class IMemoryPagePolicy;
class IProfilePolicy;

struct MemoryPage {
    uint32_t size;
    uint8_t data[1];

    bool Contains(const StackFrame* frame) const {
        const uint8_t* address = reinterpret_cast<const uint8_t*>(frame);
        return address >= data && address < data + size;
    }
};

class Stack {
public:
    unsigned int GetPageForFrame(const StackFrame* frame) const;

private:
    struct MemoryPageData {
        MemoryPage* page;
        size_t used;
    };
    struct PageArray {
        uint32_t capacityAndFlags;
        union {
            MemoryPageData local[3];
            MemoryPageData* heap;
        };
        uint32_t size;
        const MemoryPageData& operator[](uint32_t index) const {
            return ((capacityAndFlags & 0x80000000u) ? local : heap)[index];
        }
    };
    uint64_t referenceState;
    IMemoryPagePolicy* policy;
    IProfilePolicy* profilePolicy;
    PageArray pages;
};

// src: PC_PDB_2019 0x142704000
unsigned int Stack::GetPageForFrame(const StackFrame* frame) const {
    uint32_t index = 0;
    bool found = false;
    while (index < pages.size && !found) {
        found = pages[index].page->Contains(frame);
        if (!found)
            ++index;
    }
    return index;
}
}
}   // namespace f4m_142704000

// @f4 0x142704050
// BSScript::Stack::GetStackFrameVariable   bsscriptstack.cpp:861
namespace f4m_142704060 {
// One block of bytes.
struct Segment {
    uint8_t* base;
    uint64_t size;
};

// A list of segments that is kept in place while it is small.
struct SegmentList {
    Segment* GetData() throw() { return local ? reinterpret_cast<Segment*>(&heap) : heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    Segment* heap;
};

struct SegmentedData;
void BSScript_Stack_CalculateVariablePosition(SegmentedData* data, void* first, void* second, uint32_t* segment, uint32_t* offset) throw();

struct SegmentedData {
    uint8_t* BSScript_Stack_GetStackFrameVariable(void* first, void* second, uint32_t segment) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    SegmentList segments;
};

// Finds where the item is stored and returns the address just past its 4-byte header.
uint8_t* SegmentedData::BSScript_Stack_GetStackFrameVariable(void* first, void* second, uint32_t segment) throw()
{
    uint32_t index = segment;
    uint32_t offset = 0;
    BSScript_Stack_CalculateVariablePosition(this, first, second, &index, &offset);
    return segments.GetData()[index].base + (offset + sizeof(uint32_t));
}
}   // namespace f4m_142704060

// @f4 0x1427040b0
// BSScript::Stack::GetStackFrameVariable   bsscriptstack.cpp:873
namespace f4m_1427040c0 {
// src: PC_PDB_2019 0x1427040c0

namespace BSScript {

class TypeInfo {
    unsigned char opaque[8];
};

class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

class StackFrame;

struct MemoryPageData {
    Variable* pVariables;
    unsigned char reserved[8];
};

class MemoryPages {
public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    union {
        MemoryPageData* pHeapData;
        MemoryPageData sInlineData[3];
    };
};

class Stack {
    void* refCount;
    void* rkPolicy;
    void* pProfilePolicy;
    MemoryPages kPages;
    uint32_t uiFrames;
    void* pTop;
    uint32_t eState;
    uint32_t eFreezeState;
    Variable kReturnValue;
    uint32_t uiStackID;
    uint32_t eStackType;
    void* pOwningTasklet;
    void* kCallback;
    void* kObjToUnbind;
    void* kNextStack;

    void CalculateVariablePosition(StackFrame const* apFrame, unsigned int auiIndex,
                                   unsigned int& auiPage, unsigned int& auiOffset) const;

public:
    Variable const& GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex,
                                          unsigned int auiPageHint) const;
};

Variable const& Stack::GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex,
                                             unsigned int auiPageHint) const
{
    unsigned int uipage = auiPageHint;
    unsigned int uioffset = 0;
    CalculateVariablePosition(apFrame, auiIndex, uipage, uioffset);

    MemoryPageData const* pages = (kPages.uiSize & 0x80000000u)
        ? kPages.sInlineData
        : kPages.pHeapData;
    Variable const* variables = pages[uipage].pVariables;
    return *reinterpret_cast<Variable const*>(
        reinterpret_cast<char const*>(variables) + uioffset + 4);
}

} // namespace BSScript
}   // namespace f4m_1427040c0

// @f4 0x142704340
// BSScript::Stack::GetStackTraceFrame   bsscriptstack.cpp:908
namespace f4m_142704350 {
struct BSFixedString {
    void* data;

    BSFixedString* BSFixedString_ctor(const char* text);
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);
};

struct ListEntry {
    void* unk00;
    ListEntry* next;  // 08
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void QEmptyString_2_destroy_empty();
int atexit_f(void (*func)());
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext {
    uint32_t value;
};

struct EntryOwner {
    uint8_t unk00[0x58];
    uint32_t count;     // 58
    ListEntry* head;    // 60

    void BSScript_Stack_TranslateStackFrame(ListEntry* entry, BSFixedString* name, bool flag);
    void BSScript_Stack_GetStackTraceFrame(uint32_t index, bool flag, BSFixedString* name);
};

// Clears the name, then fills it from the entry at the given position in the list.
void EntryOwner::BSScript_Stack_GetStackTraceFrame(uint32_t index, bool flag, BSFixedString* name)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x12;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString_ctor("");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    name->BSFixedString_op_assign(DAT_1458d4170);
    if (index < count) {
        uint32_t i = 0;
        for (ListEntry* entry = head; entry; entry = entry->next, ++i) {
            if (i == index) {
                BSScript_Stack_TranslateStackFrame(entry, name, flag);
                break;
            }
        }
    }
    etMemContextS = saved.value;
}
}   // namespace f4m_142704350

// @f4 0x142705360
// BSScript::Stack::DumpDebugInfo   bsscriptstack.cpp:1164
namespace f4m_142705370 {
uint64_t BSScript_Stack_DumpBaseDebugInfo();
uint64_t BSScript_Stack_DumpFrameDebugInfo(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_142ca034c[];

uint64_t BSScript_Stack_DumpDebugInfo(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult211 = BSScript_Stack_DumpBaseDebugInfo();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (value261 == 0) {
        return callResult211;
    } else {
        uint64_t loopValue1 = value261;
        for (;;) {
            const uint64_t callResult691 = BSScript_Stack_DumpFrameDebugInfo(arg1, loopValue1, reinterpret_cast<uintptr_t>(DAT_142ca034c), arg2, 1);
            const uint64_t value741 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x8);
            loopValue1 = value741;
            if (loopValue1 != 0) {
                continue;
            } else {
                return callResult691;
            }
        }
    }
}
}   // namespace f4m_142705370

// @f4 0x142705bf0
// BSScript::Stack::CalculateVariablePosition   bsscriptstack.cpp:1518
namespace f4m_142705c00 {
namespace BSScript
{
    struct Variable
    {
        uint64_t uiType;
        uint64_t uiValue;
    };

    struct MemoryPage
    {
        bool IsInRange(const void* apPtr) const
        {
            const uint8_t* pPtr = static_cast<const uint8_t*>(apPtr);
            return pPtr >= cData && pPtr < cData + uiPageSize;
        }

        unsigned int uiPageSize;
        uint8_t cData[4];
    };

    template <class T, uint32_t N>
    struct BSTSmallArrayAllocator
    {
        const T* QBuffer() const
        {
            return bLocal ? aLocal : pHeap;
        }

        uint32_t uiCapacity : 31;
        uint32_t bLocal : 1;
        uint32_t uiPad04;
        union
        {
            T aLocal[N];
            T* pHeap;
        };
    };

    template <class T, uint32_t N>
    class SmallPageArray : public BSTSmallArrayAllocator<T, N>, public BSTArrayBase
    {
    public:
        const T& operator[](unsigned int auiIndex) const
        {
            return this->QBuffer()[auiIndex];
        }
    };

    class StackFrame
    {
    public:
        uint64_t pParent;
        StackFrame* pPreviousFrame;
        uint64_t pOwningFunction;
        uint64_t pOwningObjectType;
        unsigned int uiIP;
        unsigned int uiPad24;
        Variable kSelf;
        unsigned int uiSize;
        bool bInstructionsValid;
        uint8_t cPad3D;
        uint16_t usPad3E;
    };

    class Stack
    {
    public:
        struct MemoryPageData
        {
            MemoryPage* pPage;
            unsigned int uiAvailableMemoryInBytes;
            unsigned int uiPad0C;
        };

    private:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const
        {
            unsigned int uiPage = 0;
            bool bFound = false;
            while (uiPage < kPages.size && !bFound)
            {
                bFound = kPages[uiPage].pPage->IsInRange(apFrame);
                if (!bFound)
                {
                    ++uiPage;
                }
            }
            return uiPage;
        }

        void CalculateVariablePosition(const StackFrame* apFrame, unsigned int auiIndex, unsigned int& aruiPageIndex, unsigned int& aruiByteOffset) const;

        uint64_t uiRefCount;
        uint64_t pPolicy;
        uint64_t pProfilePolicy;
        SmallPageArray<MemoryPageData, 3> kPages;
    };
}

// src: PC_PDB_2019 0x142705c00
void BSScript::Stack::CalculateVariablePosition(
    const BSScript::StackFrame* apFrame,
    unsigned int auiIndex,
    unsigned int& aruiPageIndex,
    unsigned int& aruiByteOffset) const
{
    if (aruiPageIndex >= kPages.size || !kPages[aruiPageIndex].pPage->IsInRange(apFrame))
    {
        aruiPageIndex = GetPageForFrame(apFrame);
    }

    aruiByteOffset = static_cast<unsigned int>(
        reinterpret_cast<const uint8_t*>(apFrame + 1) - kPages[aruiPageIndex].pPage->cData) +
        auiIndex * static_cast<unsigned int>(sizeof(Variable));

    while (static_cast<uint64_t>(aruiByteOffset) + sizeof(Variable) > kPages[aruiPageIndex].pPage->uiPageSize)
    {
        unsigned int uiPageSize = kPages[aruiPageIndex].pPage->uiPageSize;
        aruiByteOffset += kPages[aruiPageIndex].uiAvailableMemoryInBytes - uiPageSize;
        ++aruiPageIndex;
    }
}
}   // namespace f4m_142705c00

// @f4 0x142706c30
// BSScript::Stack::TranslateStackFrame   bsscriptstack.cpp:1436
namespace f4m_142706c40 {
extern const char DAT_142c4bb84[];  // "."
extern const char DAT_142c4bde0[];  // "%u"
extern const char DAT_142c9e97c[];  // "?"
extern const char DAT_142db94f8[];  // "\""
extern const char DAT_142ee7e88[];  // "\" "
extern const char DAT_14307b370[];  // "<unknown object>."
extern const char DAT_14307b52c[];  // "[%s]."
extern const char DAT_14307b538[];  // "<unknown self>."
extern const char DAT_14307b548[];  // "() - "
extern const char DAT_14307b550[];  // "Line "
extern const char DAT_14307b558[];  // "<unknown function>() - \"unknown source\" Line ?"
extern const char DAT_14307b588[];  // "<unknown function>() - Line ?"

extern BSFixedString sEmptyStateNameC_f;  // sEmptyStateNameC

namespace BSScript {

struct Object;
struct ObjectTypeInfo;
struct IFunction;

// A reference to a script object: one pointer wide.  src: PDB 1.10.155
struct ObjectPtr {
    Object* pPtr;
};

// The value part of a variable: a raw type, or the complex type it points at.
union TypeInfoData {
    unsigned int eRawType;
    void* pComplexTypeInfo;
};

// src: PDB 1.10.155
struct TypeInfo {
    TypeInfoData uData;
};

// src: PDB 1.10.155
struct Variable {
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// One call frame of a paused script.  src: PDB 1.10.155
struct StackFrame {
    void* rkParent;
    void* pPreviousFrame;
    ObjectPtr pOwningFunction;
    ObjectPtr pOwningObjectType;
    unsigned int uiIP;
    unsigned int uiUnused;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

// The script function of a frame; only its reference count and the slots read here.  src: PDB 1.10.155
struct IFunction {
    volatile long refCount;
    virtual void dtr(unsigned int flags) = 0;
    virtual const BSFixedString* GetName() = 0;
    virtual void* GetObjectTypeName() = 0;
    virtual const BSFixedString* GetStateName() = 0;
    virtual void* GetReturnType() = 0;
    virtual unsigned int GetParamCount() = 0;
    virtual void* GetParam() = 0;
    virtual unsigned int GetStackFrameSize() = 0;
    virtual bool GetIsNative() = 0;
    virtual bool GetIsStatic() = 0;
    virtual bool GetIsEmpty() = 0;
    virtual void* GetFunctionType() = 0;
    virtual unsigned int GetUserFlags() = 0;
    virtual const BSFixedString* GetDocString() = 0;
    virtual void* InsertLocals() = 0;
    virtual void* Call() = 0;
    virtual const BSFixedString* GetSourceFilename() = 0;
    virtual bool TranslateIPToLineNumber(unsigned int uiIP, unsigned int* puiLineNumber) = 0;
};

// The type of a script object; sName is the type's name.  src: PDB 1.10.155
struct ObjectTypeInfo {
    volatile long refCount;
    BSFixedString sName;
    virtual void dtr(unsigned int flags) = 0;
};

// The handle policy's vtable; only the slot that spells a handle out is used.
struct HandlePolicyVtbl {
    void* unusedSlots[15];
    void (*ConvertHandleToString)(void* self, unsigned __int64 handle, BSFixedString* name);
};

struct HandlePolicy {
    HandlePolicyVtbl* __vftable;
};

class Stack {
    void TranslateStackFrame(const StackFrame& akFrame, BSFixedString& arsTrace, bool abIncludeFilename) const;
};

}  // namespace BSScript

extern BSScript::HandlePolicy* BSScript_Object_pHandlePolicy;  // Object::pHandlePolicy

extern "C" {
int BSsprintf_f(char* dst, size_t dstSize, const char* format, ...);        // BSsprintf
int BSScript_TypeInfo_GetRawType(const BSScript::TypeInfo* type);                           // TypeInfo::GetRawType
void BSFixedString_ctor_2(BSFixedString* str);                                      // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString* str);                                      // BSFixedString::~BSFixedString
void BSFixedString_op_shift_left(BSFixedString* str, const char* text);                    // BSFixedString::operator<<
const char* BSFixedString_QString(const BSFixedString* str);                         // BSFixedString::QString
void BSScript_Object_dtor(BSScript::Object* object);                                // Object::~Object
unsigned __int64 BSScript_Object_GetHandle(const BSScript::Object* object);              // Object::GetHandle
void BSScript_Object_IncRef(BSScript::Object* object);                                // Object::IncRef
unsigned int BSScript_Object_DecRef(BSScript::Object* object);                        // Object::DecRef
BSScript::ObjectPtr* BSScript_Variable_AsObjectReference(const BSScript::Variable* variable);      // Variable::AsObjectReference
void BSScript_Variable_Cleanup(BSScript::Variable* variable);                            // Variable::Cleanup
void BSScript_Variable_Assign(BSScript::Variable* dst, const BSScript::Variable* src);  // Variable::Assign
}

// Builds one line of a script stack trace.  src: PC_PDB_2019 0x142706c40
void BSScript::Stack::TranslateStackFrame(const BSScript::StackFrame& akFrame,
                                          BSFixedString& arsTrace,
                                          bool abIncludeFilename) const
{
    BSFixedString sselfObj;
    BSScript::Variable kself;
    char slineNumber[24];
    char scurrentLine[0x400];

    kself.VarType.uData.pComplexTypeInfo = nullptr;
    kself.uiValue = 0;
    kself.VarType.uData.eRawType = 0;
    BSScript_Variable_Assign(&kself, &akFrame.kSelf);

    if (BSScript_TypeInfo_GetRawType(&kself.VarType) == 1) {
        BSScript::Object* pSelf = BSScript_Variable_AsObjectReference(&kself)->pPtr;
        if (pSelf != nullptr)
            BSScript_Object_IncRef(pSelf);
        BSFixedString_ctor_2(&sselfObj);
        BSScript::HandlePolicyVtbl* pPolicyVtbl = BSScript_Object_pHandlePolicy->__vftable;
        unsigned __int64 handle = BSScript_Object_GetHandle(pSelf);
        pPolicyVtbl->ConvertHandleToString(BSScript_Object_pHandlePolicy, handle, &sselfObj);
        BSsprintf_f(scurrentLine, 0x400, DAT_14307b52c, BSFixedString_QString(&sselfObj));
        BSFixedString_dtor(&sselfObj);
        if (pSelf != nullptr && BSScript_Object_DecRef(pSelf) == 0) {
            BSScript_Object_dtor(pSelf);
            MemoryManager::Instance().Deallocate(pSelf, false);
        }
    } else {
        strcpy_s(scurrentLine, 0x400, DAT_14307b538);
    }

    BSScript::ObjectTypeInfo* pOwningType = nullptr;
    const char* pTypeSeparator;
    if (akFrame.pOwningObjectType.pPtr != nullptr) {
        pOwningType = (BSScript::ObjectTypeInfo*)akFrame.pOwningObjectType.pPtr;
        _InterlockedIncrement(&pOwningType->refCount);
        strcat_s(scurrentLine, 0x400, BSFixedString_QString(&pOwningType->sName));
        pTypeSeparator = DAT_142c4bb84;
    } else {
        pTypeSeparator = DAT_14307b370;
    }
    strcat_s(scurrentLine, 0x400, pTypeSeparator);

    BSScript::IFunction* pFunction = nullptr;
    if (akFrame.pOwningFunction.pPtr != nullptr) {
        pFunction = (BSScript::IFunction*)akFrame.pOwningFunction.pPtr;
        _InterlockedIncrement(&pFunction->refCount);
        if (pFunction->GetStateName()->pData != sEmptyStateNameC_f.pData) {
            strcat_s(scurrentLine, 0x400, BSFixedString_QString(pFunction->GetStateName()));
            strcat_s(scurrentLine, 0x400, DAT_142c4bb84);
        }
        strcat_s(scurrentLine, 0x400, BSFixedString_QString(pFunction->GetName()));
        strcat_s(scurrentLine, 0x400, DAT_14307b548);
        if (abIncludeFilename) {
            strcat_s(scurrentLine, 0x400, DAT_142db94f8);
            strcat_s(scurrentLine, 0x400, BSFixedString_QString(pFunction->GetSourceFilename()));
            strcat_s(scurrentLine, 0x400, DAT_142ee7e88);
        }
        strcat_s(scurrentLine, 0x400, DAT_14307b550);
        {
            // Q14: the scope keeps the zero of uiLineNumber next to the call that fills it in.
            unsigned int uiLineNumber = 0;
            if (pFunction->TranslateIPToLineNumber(akFrame.uiIP, &uiLineNumber)) {
                BSsprintf_f(slineNumber, 0x10, DAT_142c4bde0, uiLineNumber);
                strcat_s(scurrentLine, 0x400, slineNumber);
            } else {
                strcat_s(scurrentLine, 0x400, DAT_142c9e97c);
            }
        }
    } else if (abIncludeFilename) {
        strcat_s(scurrentLine, 0x400, DAT_14307b558);
    } else {
        strcat_s(scurrentLine, 0x400, DAT_14307b588);
    }

    BSFixedString_op_shift_left(&arsTrace, scurrentLine);
    if (pFunction != nullptr && _InterlockedDecrement(&pFunction->refCount) == 0)
        pFunction->dtr(1);
    if (pOwningType != nullptr && _InterlockedDecrement(&pOwningType->refCount) == 0)
        pOwningType->dtr(1);
    BSScript_Variable_Cleanup(&kself);
}
}   // namespace f4m_142706c40

// @f4 0x142706fe0
// BSScript::Stack::MemoryPageData::~MemoryPageData   bsscriptstack.cpp:1692
namespace f4m_142706ff0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// Frees the held block on the engine heap.
void Stack_MemoryPageData_dtor(void** holder)
{
    void* block = *holder;
    if (block) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_142706ff0

// @f4 0x142707030
// BSScript::`anonymous namespace'::StackStateToString   bsscriptstack.cpp:57
namespace f4m_142707040 {

// src: REASONED 0x142707040
//
// Names the VM stack states of the scripting engine.

const char* BSScript_StackStateToString(int iState)
{
	const char* pcName = "<invalid stack state>";
	switch (iState)
	{
	case 0:
		pcName = "Running";
		break;
	case 1:
		pcName = "Finished";
		break;
	case 2:
		pcName = "Waiting on memory";
		break;
	case 3:
		pcName = "Waiting on latent function";
		break;
	case 4:
		pcName = "Waiting on other stack for call";
		break;
	case 5:
		pcName = "Waiting on other stack for return";
		break;
	case 6:
		pcName = "Waiting on other stack for return - no pop";
		break;
	case 7:
		pcName = "Retry return - no pop";
		break;
	case 8:
		pcName = "Retry call";
		break;
	}
	return pcName;
}

}   // namespace f4m_142707040

// @f4 0x1427070f0
// BSScript::`anonymous namespace'::StackFreezeStateToString   bsscriptstack.cpp:106
namespace f4m_142707100 {
// Returns the display name of a freeze state.
const char* BSScript_StackFreezeStateToString(int state)
{
	const char* result = "<invalid freeze state>";
	switch (state) {
	case 0: result = "Unfrozen"; break;
	case 1: result = "Freezing"; break;
	case 2: result = "Frozen"; break;
	}
	return result;
}
}   // namespace f4m_142707100

// @f4 0x142707130
// BSScript::`anonymous namespace'::StackTypeToString   bsscriptstack.cpp:137
namespace f4m_142707140 {
extern unsigned __int64 sInitEventC;
extern unsigned __int64 sInvalidC;
extern unsigned __int64 sPropInitC;
extern unsigned __int64 sNormalC;

unsigned __int64 BSScript_StackTypeToString(unsigned int auiArg0)
{
	unsigned __int64 uResult = sInvalidC;
	switch (auiArg0)
	{
	case 0:
		uResult = sNormalC;
		break;
	case 1:
		uResult = sPropInitC;
		break;
	case 2:
		uResult = sInitEventC;
		break;
	}
	return uResult;
}
}   // namespace f4m_142707140

// @f4 0x142707850
// <lambda_95c1f664d5de6418541cd3f8f73d60d6>::operator()   bsscriptstack.cpp:1302
namespace f4m_142707860 {
extern "C" {
    uint64_t BSScript_Object_GetHandle(void* param);
}

bool lambda_95c1f664_op_call(void* self, void* param) {
    uint64_t result = BSScript_Object_GetHandle(param);
    return result == *(uint64_t*)self;
}
}   // namespace f4m_142707860

// @f4 0x142707960
// BSTThreadScrapFunction<void __cdecl(BSFixedString &)>::BSTThreadScrapFunction<void __cdecl(BSFixedString &)><<lambda_299489c7fc39f925edd3aa5540d66d13> &>   bstscrapfunction.h:74
namespace f4m_142707970 {
void BSCore_CreateThreadScrapFunction(void* apThis);

void* BSTThreadScrapFunction_ctor(void* apThis)
{
	BSCore_CreateThreadScrapFunction(apThis);
	return apThis;
}
}   // namespace f4m_142707970

// @f4 0x142707b80
// std::function<void __cdecl(BSFixedString &)>::function<void __cdecl(BSFixedString &)><<lambda_299489c7fc39f925edd3aa5540d66d13>,BSTThreadScrapSTLAllocator<void> >   functional:618
namespace f4m_142707b90 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc(this, d, &scratch);
    return this;
}
}   // namespace f4m_142707b90

// @f4 0x142707d20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_142707d30 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_142707d30

// @f4 0x142707dc0
// BSScript::ErrorLogger::PostError<char const [14]>   bsscripterrorlogger.h:236
namespace f4m_142707dd0 {
extern char DAT_142d8dce0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142707dd0

// @f4 0x142707e60
// std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>::_ApplyX<bool,BSScript::Object const &>   xrefwrap:431
namespace f4m_142707e70 {
extern "C" {
    uint64_t BSScript_Object_GetHandle(void* param);
}

bool std_Callable_obj_ApplyX(void* self, void* param) {
    uint64_t result = BSScript_Object_GetHandle(param);
    return result == *(uint64_t*)self;
}
}   // namespace f4m_142707e70

// @f4 0x142708130
// BSScrapArray<BSScript::StackFrame const *>::BSScrapArray<BSScript::StackFrame const *>   bsscraparray.inl:48
namespace f4m_142708140 {
struct ScriptObjectData;

void BSTArray_ctor(ScriptObjectData* data);

// Initializes the data in place and returns it.
ScriptObjectData* BSScrapArray_ctor(ScriptObjectData* data)
{
    BSTArray_ctor(data);
    return data;
}
}   // namespace f4m_142708140

// @f4 0x142708150
// BSTArray<BSScript::StackFrame const *,BSScrapArrayAllocator>::BSTArray<BSScript::StackFrame const *,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_142708160 {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_ctor(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_ctor(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_142708160

// @f4 0x1427081e0
// BSTArray<BSScript::Stack::MemoryPageData,BSTSmallArrayHeapAllocator<48> >::BSTArray<BSScript::Stack::MemoryPageData,BSTSmallArrayHeapAllocator<48> >   bstarray.inl:43
namespace f4m_1427081f0 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_2(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_1427081f0

// @f4 0x142708210
// BSTDefaultScrapScatterTable<BSFixedString,unsigned int>::BSTDefaultScrapScatterTable<BSFixedString,unsigned int>   bstscraphashmap.h:61
namespace f4m_142708220 {
extern const char DAT_1438bd5b8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_1438bd5b8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142708220

// @f4 0x142708270
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,unsigned int,BSTDefaultScrapScatterTable<BSFixedString,unsigned int> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,unsigned int,BSTDefaultScrapScatte   bsthashmap.h:151
namespace f4m_142708280 {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry DAT_1438bd5b8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    explicit ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    const void* dispatch;
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTHashMapBase_ctor();
};

ScratchScatterTable* ScratchScatterTable::BSTHashMapBase_ctor()
{
    chainEnd = &DAT_1438bd5b8;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_142708280

// @f4 0x1427082d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1004
namespace f4m_1427082e0 {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry DAT_1438bd5b8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    explicit ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTScatterTableBase_ctor();
};

ScratchScatterTable* ScratchScatterTable::BSTScatterTableBase_ctor()
{
    chainEnd = &DAT_1438bd5b8;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_1427082e0

// @f4 0x142708350
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,unsigned int,BSTScatt   bstscraphashmap.h:32
namespace f4m_142708360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142708360

// @f4 0x142708390
// BSTScrapHashMap<BSFixedString,unsigned int>::BSTScrapHashMap<BSFixedString,unsigned int>   bstscraphashmap.h:81
namespace f4m_1427083a0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bd5b8;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor(InitObject* self)
{
    self->vtable = &DAT_1438bd5b8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427083a0

// @f4 0x1427083f0
// BSTSmallArray<BSScript::Stack::MemoryPageData,3>::BSTSmallArray<BSScript::Stack::MemoryPageData,3>   bstsmallarray.inl:129
namespace f4m_142708400 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_142708400

// @f4 0x1427084e0
// BSTTuple<BSFixedString,BSScript::TypeInfo>::BSTTuple<BSFixedString,BSScript::TypeInfo>   bsttuple.h:29
namespace f4m_1427084f0 {
uint64_t BSFixedString_ctor_2();

uint64_t BSTTuple_ctor(uint64_t arg1)
{
    BSFixedString_ctor_2();
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return arg1;
}
}   // namespace f4m_1427084f0

// @f4 0x1427085b0
// BSScript::UnlinkedTypes::Function::Function   bsscriptunlinkedtypes.h:164
namespace f4m_1427085c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    uint8_t m10;
    uint8_t m10_hi; // +0x10
    uint8_t pad12[0x2];
    int m14; // +0x14
    uint8_t pad18[0x8];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    uint8_t pad54[0x4];
    unsigned char m58; // +0x58
    uint8_t pad59[0x7];
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    uint8_t pad74[0x4];
    unsigned char m78; // +0x78
    uint8_t pad79[0x7];
    void* m80; // +0x80
    void* m88; // +0x88
    int m90; // +0x90
    uint8_t pad94[0x4];
    unsigned char m98; // +0x98
    uint8_t pad99[0x7];
    unsigned char ma0; // +0xa0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSTArrayBase_ctor(void*);
void* BSFixedString_ctor_2(void*);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_ctor_3(void*, void*);
void* UnlinkedTypes_InstructionStream_ctor(void*, int);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* UnlinkedTypes_Function_ctor(Object* apArg1)
{
    BSFixedString_ctor_2(apArg1);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_ctor_3(&apArg1->m8, DAT_1458d4170);
    apArg1->m10 = 0x0; apArg1->m10_hi = 0x0;
    (&apArg1->m14)[0] = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    BSTArrayBase_ctor(&apArg1->m38);
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    BSTArrayBase_ctor(&apArg1->m58);
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    BSTArrayBase_ctor(&apArg1->m78);
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    BSTArrayBase_ctor(&apArg1->m98);
    UnlinkedTypes_InstructionStream_ctor(&apArg1->ma0, 0);
    return apArg1;
}
}   // namespace f4m_1427085c0

// @f4 0x142708690
// BSScrapArray<BSScript::StackFrame const *>::~BSScrapArray<BSScript::StackFrame const *>
namespace f4m_1427086a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1427086a0

// @f4 0x1427086c0
// BSTArray<BSScript::StackFrame const *,BSScrapArrayAllocator>::~BSTArray<BSScript::StackFrame const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1427086d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1427086d0

// @f4 0x1427086f0
// BSTArray<BSScript::Stack::MemoryPageData,BSTSmallArrayHeapAllocator<48> >::~BSTArray<BSScript::Stack::MemoryPageData,BSTSmallArrayHeapAllocator<48> >   bstarray.inl:155
namespace f4m_142708700 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_2(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_142708700

// @f4 0x142708730
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1024
namespace f4m_142708740 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_142708740

// @f4 0x142708800
// BSTSmallArray<BSScript::Stack::MemoryPageData,3>::~BSTSmallArray<BSScript::Stack::MemoryPageData,3>
namespace f4m_142708810 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_142708810

// @f4 0x142708840
// BSTSmartPointer<BSScript::MemoryPage,BSTSmartPointerAutoPtr>::~BSTSmartPointer<BSScript::MemoryPage,BSTSmartPointerAutoPtr>   bstsmartpointer.h:165
namespace f4m_142708850 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// Frees the held block on the engine heap.
void BSTSmartPointer_dtor(void** holder)
{
    void* block = *holder;
    if (block) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_142708850

// @f4 0x142708890
// BSTThreadScrapFunction<bool __cdecl(BSFixedString const &,BSScript::TypeInfo &)>::~BSTThreadScrapFunction<bool __cdecl(BSFixedString const &,BSScript::TypeInfo &)>   bstscrapfunction.h:95
namespace f4m_1427088a0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor();
};

void ObjectStub::BSTThreadScrapFunction_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1427088a0

// @f4 0x142708930
// std::_Func_class<bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,st   functional:516
namespace f4m_142708940 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142708940

// @f4 0x142708990
// std::function<bool __cdecl(BSFixedString const &,BSScript::TypeInfo &)>::~function<bool __cdecl(BSFixedString const &,BSScript::TypeInfo &)>   functional:637
namespace f4m_1427089a0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1427089a0

// @f4 0x1427089e0
// BSScript::UnlinkedTypes::Function::~Function
namespace f4m_1427089f0 {
struct Array
{
    void* pad;
    void* data;
    uint64_t capacity;
    uint32_t size;
};

struct Function
{
    void* m0;
    unsigned char m8[0x18];
    Array arr20;
    Array arr40;
    Array arr60;
    Array arr80;
    unsigned char ma0;
};

void BSFixedString_dtor(void* object);
void BSScrapArrayAllocator_Deallocate(void* object);
void BSTArrayBase_dtor(void* object);
void UnlinkedTypes_InstructionStream_dtor(void* object);

static inline void ClearArray(Array* arr)
{
    void** p = (void**)arr->data;
    if (p != 0)
    {
        if (arr->size != 0)
        {
            uint64_t count = arr->size;
            do
            {
                BSFixedString_dtor(p);
                p = p + 1;
            } while (--count != 0);
        }
        BSScrapArrayAllocator_Deallocate(arr);
        (&arr->size)[0] = 0;
    }
    BSTArrayBase_dtor(&arr->size);
}

void UnlinkedTypes_Function_dtor(Function* a)
{
    UnlinkedTypes_InstructionStream_dtor((uint8_t*)a + 0xa0);
    ClearArray(&a->arr80);
    ClearArray(&a->arr60);
    ClearArray(&a->arr40);
    ClearArray(&a->arr20);
    BSFixedString_dtor((uint8_t*)a + 8);
    BSFixedString_dtor(a);
}
}   // namespace f4m_1427089f0

// @f4 0x142708b50
// BSScript::MemoryPage::operator delete   bsscriptmemorypagepolicy.h:56
namespace f4m_142708b60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSScript_MemoryPage_op_delete(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_142708b60

// @f4 0x142708c80
// BSScript::Internal::VDescTable::operator[]   bsscriptinternalvdesctable.h:65
namespace f4m_142708c90 {
struct Scratch;

struct Element_142708c90
{
    uint64_t unk00;    
    uint64_t unk08;    
};

struct ArrayLike_142708c90
{
    Element_142708c90* items;    
    uint16_t unk08;              
    uint16_t count;              
};

extern Element_142708c90 DAT_14671e6e8;
extern uint64_t DAT_14671e6f0;
extern uint32_t DAT_14671e6f8;
extern uint8_t QEmpty_2_destroy_instance;
void BSFixedString_ctor_2(Scratch*);
void atexit_f(void* arg);

Element_142708c90* Internal_VDescTable_op_at(ArrayLike_142708c90* array, uint32_t index)
{
    if (index < array->count)
        return &array->items[index];

    if ((DAT_14671e6f8 & 1) == 0)
    {
        DAT_14671e6f8 |= 1;
        BSFixedString_ctor_2((Scratch*)&DAT_14671e6e8);
        DAT_14671e6f0 = 0;
        *(uint32_t*)&DAT_14671e6f0 = 0;
        atexit_f(&QEmpty_2_destroy_instance);
    }
    return &DAT_14671e6e8;
}
}   // namespace f4m_142708c90

// @f4 0x142708d30
// std::_Func_base<bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_142708d40 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_14307b5b8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink142708d40 {
    const void* const* vftable;

    EventSink142708d40* std_Func_base_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink142708d40* EventSink142708d40::std_Func_base_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_14307b5b8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142708d40

// @f4 0x142708d80
// std::_Func_impl<std::_Callable_obj<<lambda_07eb95b259b64dbe637196df0095a500>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil
namespace f4m_142708d90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307b5b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14307b5b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142708d90

// @f4 0x142708dd0
// std::_Func_impl<std::_Callable_obj<<lambda_299489c7fc39f925edd3aa5540d66d13>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_142708de0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142708de0

// @f4 0x142708e20
// std::_Func_impl<std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_142708e30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143079ac8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_143079ac8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142708e30

// @f4 0x142708e70
// BSScript::MemoryPage::`scalar deleting destructor'
namespace f4m_142708e80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScript_MemoryPage_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_142708e80

// @f4 0x142708ec0
// BSScript::Stack::MemoryPageData::`scalar deleting destructor'
namespace f4m_142708ed0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* Stack_MemoryPageData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value3 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg1->m0;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value2 = value;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
        value3 = value2;
    }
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
}   // namespace f4m_142708ed0

// @f4 0x142708f80
// BSTArray<BSScript::Stack::MemoryPageData,BSTSmallArrayHeapAllocator<48> >::Add   bstarray.inl:602
namespace f4m_142708f90 {
// One page of script stack memory: a smart pointer to the page and the number of
// bytes still available in it.  src: PC_PDB_2019 0x142708f90
struct MemoryPageData {
    void* pPage;
    uint32_t uiAvailableMemoryInBytes;
};

// The array's small-block allocator.  The top bit of the capacity word marks that
// the storage is the inline buffer rather than a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    uint32_t pad0C;
    union {
        void* heapData;
        uint8_t inlineData[N];
    };
};

// A script stack's array of memory pages: the allocator, then the element count.
struct PageArray : BSTSmallArrayHeapAllocator<48>, BSTArrayBase {
    uint32_t BSTArray_Add(MemoryPageData&& amValue);
};

uint32_t PageArray::BSTArray_Add(MemoryPageData&& amValue) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48> > functor(this);
    uint32_t index = AddUninitialized(functor, capacityAndFlags & 0x7FFFFFFFu, sizeof(MemoryPageData));

    MemoryPageData* data = (capacityAndFlags & 0x80000000u)
        ? reinterpret_cast<MemoryPageData*>(inlineData)
        : static_cast<MemoryPageData*>(heapData);
    MemoryPageData* slot = data + index;
    if (slot) {
        void*& rPage = amValue.pPage;
        uint32_t& rAvail = amValue.uiAvailableMemoryInBytes;
        slot->pPage = rPage;
        rPage = nullptr;
        slot->uiAvailableMemoryInBytes = rAvail;
        rAvail = 0;
    }
    return index;
}
}   // namespace f4m_142708f90

// @f4 0x142709000
// BSTArray<BSScript::Stack::MemoryPageData,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_142709010 {
// The heap block of a BSTSmallArray with N bytes of local storage.  src: RTTI (the functor's class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;  // bit 31: the items are in the local storage
    char pad04[4];
    union {
        void* heap;
        char local[N];
    } data;
};

struct Array_142709010 : public BSTSmallArrayHeapAllocator<48>, public BSTArrayBase {
};

// Grows the array by one uninitialized 16-byte item (BSTArrayBase::AddUninitialized).
uint32_t BSTArray_AddUninitialized(Array_142709010* array)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48> > functor(array);
    return array->AddUninitialized(functor, array->capacity & 0x7FFFFFFF, 0x10);
}
}   // namespace f4m_142709010

// @f4 0x142709040
// BSTArray<BSScript::StackFrame const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142709050 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142709050

// @f4 0x142709070
// BSTArray<BSScript::Stack::MemoryPageData,BSTSmallArrayHeapAllocator<48> >::Clear   bstarray.inl:1188
namespace f4m_142709080 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct OwnedBuffer
{
    void* data;
    size_t size;
};

struct BufferArray
{
    uint32_t capacityAndStorage;
    union
    {
        OwnedBuffer* heapEntries;
        OwnedBuffer inlineEntries[3];
    };
    uint32_t size;

    OwnedBuffer* Entries()
    {
        return (capacityAndStorage >> 31) ? inlineEntries : heapEntries;
    }

    void BSTArray_Clear(bool releaseStorage);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(BufferArray* array);

void BufferArray::BSTArray_Clear(bool releaseStorage)
{
    if (Entries())
    {
        const uint32_t count = size;
        OwnedBuffer* entry = Entries();
        if (count)
        {
            size_t remaining = count;
            do
            {
                void* buffer = entry->data;
                if (buffer)
                {
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, buffer, false);
                }
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace f4m_142709080

// @f4 0x142709430
// BSTArray<BSScript::Stack::MemoryPageData,BSTSmallArrayHeapAllocator<48> >::DestructItems   bstarray.inl:1452
namespace f4m_142709440 {
// 16-byte element owning a block from the default memory pool.
struct PooledBlockEntry {
    void* block;
    uint64_t extra;
};

// Array with small-buffer storage: the high bit of the header says the elements live inline.
struct SmallPooledBlockArray {
    uint32_t header;
    uint32_t pad04;
    union {
        PooledBlockEntry* heapData;
        PooledBlockEntry localData[1];
    };

    PooledBlockEntry* GetData() { return (header & 0x80000000) ? localData : heapData; }
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// src: reasoned name; frees the pooled blocks of `count` elements starting at `index`.
void SmallPooledBlockArray_FreeRange(SmallPooledBlockArray* array, uint32_t index, uint32_t count)
{
    PooledBlockEntry* entry = &array->GetData()[index];
    if (count) {
        uint64_t remaining = count;
        do {
            void* block = entry->block;
            if (block) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, block, 0);
            }
            ++entry;
        } while (--remaining);
    }
}
}   // namespace f4m_142709440

// @f4 0x1427094d0
// BSScript::Internal::VDescTable::GetLocal   bsscriptinternalvdesctable.h:89
namespace f4m_1427094e0 {
class BSFixedString {
    void* pData;
public:
    BSFixedString();
    BSFixedString(BSFixedString const&);
    BSFixedString& operator=(BSFixedString const&);
    ~BSFixedString();
};

// src: PC_PDB_2019 0x1427094e0
namespace BSScript {
class TypeInfo {
public:
    union { void* ptr; unsigned int dword; } uData;
    TypeInfo() { uData.ptr = 0; uData.dword = 0; }
};
namespace Internal {
struct EmptyEntry {
    BSFixedString name;
    BSScript::TypeInfo type;
};
typedef struct {
    EmptyEntry* pEntries;
    unsigned short usParamCount;
    unsigned short usTotalEntries;
    void GetLocal(unsigned int auiLocal, BSFixedString& arsLocalName, BSScript::TypeInfo& arkLocalType) const throw();
} VDescTable;
}}
// src: PC_PDB_2019 0x1427094e0
extern "C" BSScript::Internal::EmptyEntry DAT_14671e6e8;
extern "C" unsigned int DAT_14671e6f8;
extern "C" void QEmpty_2_destroy_instance();

void BSScript::Internal::VDescTable::GetLocal(unsigned int auiLocal,
    BSFixedString& arsLocalName, BSScript::TypeInfo& arkLocalType) const throw()
{
    unsigned int index = usParamCount + auiLocal;
    EmptyEntry const* ent;
    if (index < usTotalEntries) {
        ent = &pEntries[index];
    } else {
        if (!(DAT_14671e6f8 & 1)) {
            DAT_14671e6f8 |= 1;
            new (&DAT_14671e6e8.name) BSFixedString();
            DAT_14671e6e8.type.uData.ptr = 0;
            DAT_14671e6e8.type.uData.dword = 0;
            atexit((void (*)())QEmpty_2_destroy_instance);
        }
        ent = &DAT_14671e6e8;
    }
    arsLocalName = *(BSFixedString const*)ent;
    arkLocalType.uData = ent->type.uData;
}
}   // namespace f4m_1427094e0

// @f4 0x142709570
// BSScript::StackFrame::GetVariable   bsscriptstack.h:484
namespace f4m_142709580 {
extern "C" void BSScript_Stack_CalculateVariablePosition(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

struct Tail_142709580 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint32_t flags;  
    uint32_t unk2c;  
    uint64_t data;   
};

int64_t BSScript_StackFrame_GetVariable(Tail_142709580** arg1, uint32_t arg2, uint32_t arg3)
{
    Tail_142709580* value1 = *arg1;
    Tail_142709580* tail = (Tail_142709580*)((char*)value1 - 0x10);
    uint32_t value3 = 0;
    uint32_t value4 = arg3;
    BSScript_Stack_CalculateVariablePosition((uint64_t)value1, (uint64_t)arg1, (uint32_t)arg2, (uint64_t)&value4, (uint64_t)&value3);
    int64_t value2 = (int64_t)value1 + 0x20;
    if ((tail->flags & 0x80000000) == 0)
        value2 = (int64_t)tail->data;
    return *(int64_t*)(value2 + (uint64_t)value4 * 0x10) + value3 + 4;
}
}   // namespace f4m_142709580

// @f4 0x1427095d0
// BSTArray<BSScript::StackFrame const *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1427095e0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1427095e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1427095e0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1427095e0

// @f4 0x142709610
// BSTArray<BSScript::StackFrame const *,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_142709620 {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

void BSTArray_InitialSetup(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve(arg1 + 0x18, reinterpret_cast<uintptr_t>(&localState1), (arg2 > arg3) ? arg2 : arg3, 8);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(arg3 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x18) = arg3;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_142709620

// @f4 0x142709670
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:148
namespace f4m_142709680 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_142709680

// @f4 0x142709680
// BSScript::Internal::VDescTable::QEmpty   bsscriptinternalvdesctable.h:38
namespace f4m_142709690 {
namespace BSScript
{
    class TypeInfo
    {
    public:
        union
        {
            unsigned __int64 raw;
            unsigned int low;
        };
    };

    class BSFixedString
    {
    public:
        const void* data;
    };

    template<class A, class B>
    class BSTTuple
    {
    public:
        A First;
        B Second;
    };

    namespace Internal
    {
        class VDescTable
        {
            static BSTTuple<BSFixedString, TypeInfo> const& QEmpty();
        };
    }
}

// src: PC_PDB_2019 0x142709690
// Original source file: BSScript/BSScriptStack.cpp
extern BSScript::BSTTuple<BSScript::BSFixedString, BSScript::TypeInfo> DAT_14671e6e8;
extern unsigned int DAT_14671e6f8;

extern "C" void BSFixedString_ctor_2(void* self);
extern "C" void QEmpty_2_destroy_instance_2();
extern "C" void __cdecl atexit_f(void (__cdecl*)());

BSScript::BSTTuple<BSScript::BSFixedString, BSScript::TypeInfo> const&
BSScript::Internal::VDescTable::QEmpty()
{
    if ((DAT_14671e6f8 & 1) == 0)
    {
        DAT_14671e6f8 |= 1;
        BSFixedString_ctor_2(&DAT_14671e6e8.First);
        DAT_14671e6e8.Second.raw = 0;
        DAT_14671e6e8.Second.low = 0;
        atexit_f(QEmpty_2_destroy_instance_2);
    }
    return DAT_14671e6e8;
}
}   // namespace f4m_142709690

// @f4 0x142709870
// BSTSmartPointerAutoPtr<BSScript::MemoryPage>::Release   bstsmartpointer.h:547
namespace f4m_142709880 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTSmartPointerAutoPtr_Release(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_142709880

// @f4 0x1427098e0
// BSTArray<BSScript::Stack::MemoryPageData,BSTSmallArrayHeapAllocator<48> >::RemoveLast   bstarray.inl:1173
namespace f4m_1427098f0 {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

static MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct Entry_FUN_1427098f0 {
    void* memory;
    uint64_t unk08;
};

// Small-buffer stack: the top bit of flags says the entries live inside the object.
struct Stack_FUN_1427098f0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        Entry_FUN_1427098f0* heapEntries;  // +0x08
        Entry_FUN_1427098f0 localEntries[3];
    };
    uint32_t count;  // +0x38

    Entry_FUN_1427098f0* Entries() { return (flags & 0x80000000) ? localEntries : heapEntries; }
};

void BSTArray_RemoveLast(Stack_FUN_1427098f0* stack)
{
    uint32_t last = stack->count - 1;
    void* memory = stack->Entries()[last].memory;
    if (memory) {
        GetMemoryManager()->Deallocate(memory, false);
    }
    --stack->count;
}
}   // namespace f4m_1427098f0

// @f4 0x142709950
// std::_Func_impl<std::_Callable_obj<<lambda_07eb95b259b64dbe637196df0095a500>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_142709960 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b5f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_07eb95b259b64dbe637196df0095a500>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_07eb95b2_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b5f8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_142709960

// @f4 0x1427099d0
// std::_Func_impl<std::_Callable_obj<<lambda_299489c7fc39f925edd3aa5540d66d13>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Cop   functional:239
namespace f4m_1427099e0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b678;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_299489c7fc39f925edd3aa5540d66d13>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_299489c7_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b678;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_1427099e0

// @f4 0x142709a70
// std::_Func_impl<std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142709a80 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b638;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c1f664d5de6418541cd3f8f73d60d6>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_95c1f664_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b638;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_142709a80

// @f4 0x142709af0
// std::_Func_impl<std::_Callable_obj<<lambda_07eb95b259b64dbe637196df0095a500>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_142709b00 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_07eb95b2...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda07eb95b2FuncImpl
{
    virtual Lambda07eb95b2FuncImpl* _Copy(void* where) = 0;
    virtual Lambda07eb95b2FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda07eb95b2FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda07eb95b2FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142709b00

// @f4 0x142709b50
// std::_Func_impl<std::_Callable_obj<<lambda_299489c7fc39f925edd3aa5540d66d13>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Del   functional:239
namespace f4m_142709b60 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_299489c7...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda299489c7FuncImpl
{
    virtual Lambda299489c7FuncImpl* _Copy(void* where) = 0;
    virtual Lambda299489c7FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda299489c7FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda299489c7FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142709b60

// @f4 0x142709bb0
// std::_Func_impl<std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142709bc0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_95c1f664...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda95c1f664FuncImpl
{
    virtual Lambda95c1f664FuncImpl* _Copy(void* where) = 0;
    virtual Lambda95c1f664FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda95c1f664FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda95c1f664FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142709bc0

// @f4 0x142709c10
// std::_Func_impl<std::_Callable_obj<<lambda_07eb95b259b64dbe637196df0095a500>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_142709c20 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void BSScript_StringAsType(unsigned __int64, void*);
void std_Func_impl_Do_call(Obj* self, unsigned __int64 a) { BSScript_StringAsType(a, self->m_v); }
}   // namespace f4m_142709c20

// @f4 0x142709c20
// std::_Func_impl<std::_Callable_obj<<lambda_299489c7fc39f925edd3aa5540d66d13>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_   functional:239
namespace f4m_142709c30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_299489c7_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_299489c7_op_call(&apArg1->m8);
}
}   // namespace f4m_142709c30

// @f4 0x142709c30
// std::_Func_impl<std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142709c40 {
extern "C" {
    uint64_t BSScript_Object_GetHandle(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

bool std_Func_impl_Do_call_3(TargetObject* self, void* param) {
    uint64_t result = BSScript_Object_GetHandle(param);
    return result == self->unk_field_2;
}
}   // namespace f4m_142709c40

// @f4 0x142709cb0
// std::_Func_impl<std::_Callable_obj<<lambda_07eb95b259b64dbe637196df0095a500>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_142709cc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142709cc0

// @f4 0x142709cc0
// std::_Func_impl<std::_Callable_obj<<lambda_299489c7fc39f925edd3aa5540d66d13>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get   functional:239
namespace f4m_142709cd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142709cd0

// @f4 0x142709cd0
// std::_Func_impl<std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142709ce0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142709ce0

// @f4 0x142709ce0
// std::_Func_class<bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_142709cf0 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_142709cf0

// @f4 0x142709cf0
// std::_Func_impl<std::_Callable_obj<<lambda_07eb95b259b64dbe637196df0095a500>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_142709d00 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b5f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_07eb95b259b64dbe637196df0095a500>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_07eb95b2_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b5f8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_142709d00

// @f4 0x142709d70
// std::_Func_impl<std::_Callable_obj<<lambda_299489c7fc39f925edd3aa5540d66d13>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Mov   functional:239
namespace f4m_142709d80 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b678;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_299489c7fc39f925edd3aa5540d66d13>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_299489c7_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b678;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_142709d80

// @f4 0x142709e10
// std::_Func_impl<std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142709e20 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b638;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c1f664d5de6418541cd3f8f73d60d6>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_95c1f664_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b638;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_142709e20

// @f4 0x142709ea0
// std::_Func_impl<std::_Callable_obj<<lambda_07eb95b259b64dbe637196df0095a500>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_142709eb0 {
// src: reasoned name

extern unsigned char DAT_1438bd5c0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438bd5c0;
}
}   // namespace f4m_142709eb0

// @f4 0x142709eb0
// std::_Func_impl<std::_Callable_obj<<lambda_299489c7fc39f925edd3aa5540d66d13>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tar   functional:239
namespace f4m_142709ec0 {
// src: reasoned name

extern unsigned char DAT_1438bd640[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438bd640;
}
}   // namespace f4m_142709ec0

// @f4 0x142709ec0
// std::_Func_impl<std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142709ed0 {
// src: reasoned name

extern unsigned char DAT_1438bd600[];

void* std_Func_impl_Target_type_3()
{
    return DAT_1438bd600;
}
}   // namespace f4m_142709ed0

// @f4 0x142709ed0
// std::_Func_class<bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_142709ee0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142709ee0

// @f4 0x142709f00
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_07eb95b259b64dbe637196df0095a500>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,st   bstscrapstlallocator.h:105
namespace f4m_142709f10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_142709f10

// @f4 0x142709f50
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_299489c7fc39f925edd3aa5540d66d13>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_142709f60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_142709f60

// @f4 0x142709fa0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_142709fb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_142709fb0

// @f4 0x142709ff0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_07eb95b259b64dbe637196df0095a500>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,st   bstscrapstlallocator.h:114
namespace f4m_14270a000 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14270a000

// @f4 0x14270a040
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_299489c7fc39f925edd3aa5540d66d13>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_14270a050 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14270a050

// @f4 0x14270a090
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_95c1f664d5de6418541cd3f8f73d60d6>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14270a0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_3(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14270a0a0

// @f4 0x142b47bc0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b47bd0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b47bd0

// @f4 0x142b47bf0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sEmptyStackTraceC''   bsscriptstack.cpp:36
namespace f4m_142b47c00 {
class BSFixedString;

extern BSFixedString sEmptyStackTraceC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sEmptyStackTraceC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sEmptyStackTraceC()
{
    BSFixedString_ctor(&sEmptyStackTraceC_f, "<empty stack>");
    atexit_f(BSScript_destroy_sEmptyStackTraceC);
}
}   // namespace f4m_142b47c00

// @f4 0x142b47c20
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b47c30 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b47c30

// @f4 0x142b47c50
// BSScript::`anonymous namespace'::`dynamic initializer for 'sSaveFilenameC''   bsscriptstack.cpp:37
namespace f4m_142b47c60 {
class BSFixedString;

extern BSFixedString sSaveFilenameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sSaveFilenameC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sSaveFilenameC()
{
    BSFixedString_ctor(&sSaveFilenameC_f, "<savegame>");
    atexit_f(BSScript_destroy_sSaveFilenameC);
}
}   // namespace f4m_142b47c60

// @f4 0x142b47c80
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b47c90 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b47c90

// @f4 0x142b47cb0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b47cc0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b47cc0

// @f4 0x142b47ce0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b47cf0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b47cf0

// @f4 0x142c074d0
// `BSScript::Internal::VDescTable::QEmpty'::`2'::`dynamic atexit destructor for 'instance''
namespace f4m_142c074e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6e8;
void BSFixedString_dtor(void *object);

void QEmpty_2_destroy_instance_2() { BSFixedString_dtor(&DAT_14671e6e8); }
}   // namespace f4m_142c074e0

// @f4 0x142c074e0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c074f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c074f0

// @f4 0x142c074f0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sEmptyStackTraceC''
namespace f4m_142c07500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStackTraceC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sEmptyStackTraceC() { BSFixedString_dtor(&sEmptyStackTraceC_f); }
}   // namespace f4m_142c07500

// @f4 0x142c07500
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07510

// @f4 0x142c07510
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sSaveFilenameC''
namespace f4m_142c07520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSaveFilenameC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sSaveFilenameC() { BSFixedString_dtor(&sSaveFilenameC_f); }
}   // namespace f4m_142c07520

// @f4 0x142c07520
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07530

// @f4 0x142c07530
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07540

// @f4 0x142c07540
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07550
