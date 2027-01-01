#include "f4_common.h"
#include <functional>
#include <intrin.h>
#include <memory>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <utility>
#include "Setting.h"

// @f4 0x141307f40
// GameScript::FragmentEventHandler::ProcessEvent   bgsgamescriptfragmenteventhandler.cpp:262
namespace f4m_141307f50 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  ~BSFixedString();
};
struct TESPerkEntryRunEvent {
  void *target, *actor;
  unsigned uiPerkFormID;
  unsigned short usEntryID;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };
class TESQuest;
extern unsigned short TESQuestStage_usInvalidStageIndexC;
extern BSFixedString OnEntryRunEventC;
extern __declspec(thread) unsigned etMemContextS;
enum MEM_CONTEXT { kScript = 18 };
class AutoMemContext {
  MEM_CONTEXT iOldMemContext;

public:
  AutoMemContext(MEM_CONTEXT ctx, bool, const char *, int)
      : iOldMemContext(static_cast<MEM_CONTEXT>(etMemContextS)) {
    etMemContextS = ctx;
  }
  ~AutoMemContext() { etMemContextS = iOldMemContext; }
};
class ScrapHeap;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142d8f258, DAT_142d8f218;
class GameVM;
namespace GameScript {
class FragmentEventHandler;
}
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> EventArray;
struct Captures {

  const TESPerkEntryRunEvent *evt;
  GameScript::FragmentEventHandler *handler;
};
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(
        ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};
struct EventArguments;
struct QuestSetter;
static inline FunctionMethods *tableOf(const EventArguments &) {
  return &DAT_142d8f258;
}
static inline FunctionMethods *tableOf(const Captures &) {
  return &DAT_142d8f218;
}
template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A>
  BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) {
    reset(fn, alloc);
  }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn)
      : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
typedef BSTThreadScrapFunction<bool(EventArray &)> EventFunction;
typedef BSTThreadScrapFunction<void(BSFixedString &)> SetterFunction;
struct EventArguments {
  const Captures *info, *fragment;
  EventArguments(const Captures &i, const Captures &f)
      : info(&i), fragment(&f) {}
};
struct Callback {
  struct EventCallback {
    virtual ~EventCallback();
    long refs;
  } *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    EventCallback *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void GameVM_DispatchFragment(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const EventFunction &,
                          const BSFixedString &, const EventFunction &,
                          const TESQuest *, unsigned short, const Callback &,
                          const SetterFunction &);
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESSceneActionEvent;
struct TESQuestStageEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
namespace GameScript {
class HandlePolicy;
class FragmentSystem {
public:
  bool GetPerkEntryFragment(unsigned, unsigned, BSFixedString &,
                            BSFixedString &) const;
};
class FragmentEventHandler : public BSTEventSink<TerminalMenuItemRunEvent>,
                             public BSTEventSink<TESPackageEvent>,
                             public BSTEventSink<TESPerkEntryRunEvent>,
                             public BSTEventSink<TESQuestStageEvent>,
                             public BSTEventSink<TESSceneActionEvent>,
                             public BSTEventSink<TESSceneEvent>,
                             public BSTEventSink<TESScenePhaseEvent>,
                             public BSTEventSink<TESTopicInfoEvent> {
  char singleton;
  GameVM &rGameVM;
  FragmentSystem &rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *spVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const TESPerkEntryRunEvent &,
               BSTEventSource<TESPerkEntryRunEvent> *);
};
// src: PC_PDB_2019 0x141307f50
BSEventNotifyControl
FragmentEventHandler::ProcessEvent(const TESPerkEntryRunEvent &aEvt,
                                   BSTEventSource<TESPerkEntryRunEvent> *) {
  AutoMemContext current(kScript, true, 0, 0);
  BSFixedString objName, funcName;
  rFragmentSystem.GetPerkEntryFragment(aEvt.uiPerkFormID, aEvt.usEntryID,
                                       objName, funcName);
  {
    Captures fragmentArgs = {&aEvt, this}, infoArgs = {&aEvt, this};
    SetterFunction setter;
    EventFunction eventArgs((EventArguments(infoArgs, fragmentArgs)));
    EventFunction args(fragmentArgs);
    GameVM_DispatchFragment(&rGameVM, aEvt.uiPerkFormID, objName, funcName, args,
                  OnEntryRunEventC, eventArgs, 0, TESQuestStage_usInvalidStageIndexC, Callback(),
                  setter);
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_141307f50

// @f4 0x1413081a0
// GameScript::FragmentEventHandler::ProcessEvent   bgsgamescriptfragmenteventhandler.cpp:308
namespace f4m_1413081b0 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
};
struct TESQuestStageEvent {
  void *spCallback;
  unsigned uiFormID;
  unsigned short usStageID;
  unsigned char ucItemID;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };
class TESQuest;
extern unsigned short TESQuestStage_usInvalidStageIndexC;
extern BSFixedString OnStageSetEventC;
extern __declspec(thread) unsigned etMemContextS;
enum MEM_CONTEXT { kScript = 18 };
class AutoMemContext {
  MEM_CONTEXT iOldMemContext;

public:
  AutoMemContext(MEM_CONTEXT ctx, bool, const char *, int)
      : iOldMemContext(static_cast<MEM_CONTEXT>(etMemContextS)) {
    etMemContextS = ctx;
  }
  ~AutoMemContext() { etMemContextS = iOldMemContext; }
};
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142ca2408, DAT_142d8f298;
class GameVM;
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> EventArray;
namespace BSScript {
bool ZeroFunctionArguments(EventArray &);
}
typedef bool (*ArgumentFiller)(EventArray &);
namespace GameScript {
class FragmentEventHandler;
}
struct QuestStageArguments {
  const TESQuestStageEvent *evt;
  GameScript::FragmentEventHandler *handler;
  bool operator()(EventArray &) const;
};
static inline FunctionMethods *tableOf(const ArgumentFiller &) {
  return &DAT_142ca2408;
}
static inline FunctionMethods *tableOf(const QuestStageArguments &) {
  return &DAT_142d8f298;
}
class ScrapHeap;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(
        ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};
template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A>
  BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) {
    reset(fn, alloc);
  }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn)
      : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
typedef BSTThreadScrapFunction<bool(EventArray &)> EventFunction;
typedef BSTThreadScrapFunction<void(BSFixedString &)> SetterFunction;
extern void GameVM_DispatchFragment(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const EventFunction &,
                          const BSFixedString &, const EventFunction &,
                          const TESQuest *, unsigned short, void *const &,
                          const SetterFunction &);
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESSceneActionEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
namespace GameScript {
class HandlePolicy;
class FragmentSystem {
public:
  bool GetQuestFragment(unsigned auiQuestFormID, unsigned auiStageID,
                        unsigned auiItemID, BSFixedString &arsObjectName,
                        BSFixedString &arsFunctionName) const;
};
class FragmentEventHandler : public BSTEventSink<TerminalMenuItemRunEvent>,
                             public BSTEventSink<TESPackageEvent>,
                             public BSTEventSink<TESPerkEntryRunEvent>,
                             public BSTEventSink<TESQuestStageEvent>,
                             public BSTEventSink<TESSceneActionEvent>,
                             public BSTEventSink<TESSceneEvent>,
                             public BSTEventSink<TESScenePhaseEvent>,
                             public BSTEventSink<TESTopicInfoEvent> {
  char singleton;
  GameVM &rGameVM;
  FragmentSystem &rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *spVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const TESQuestStageEvent &,
                                            BSTEventSource<TESQuestStageEvent> *);
};
// src: PC_PDB_2019 0x1413081b0
BSEventNotifyControl
FragmentEventHandler::ProcessEvent(const TESQuestStageEvent &aEvt,
                                   BSTEventSource<TESQuestStageEvent> *) {
  AutoMemContext current(kScript, true, 0, 0);
  BSFixedString objName, funcName;
  rFragmentSystem.GetQuestFragment(aEvt.uiFormID, aEvt.usStageID, aEvt.ucItemID,
                                   objName, funcName);
  ArgumentFiller zero = BSScript::ZeroFunctionArguments;
  QuestStageArguments arguments = {&aEvt, this};
  GameVM_DispatchFragment(&rGameVM, aEvt.uiFormID, objName, funcName,
                EventFunction(zero), OnStageSetEventC, EventFunction(arguments),
                0, TESQuestStage_usInvalidStageIndexC, aEvt.spCallback, SetterFunction());
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_1413081b0

// @f4 0x141308390
// GameScript::FragmentEventHandler::ProcessEvent   bgsgamescriptfragmenteventhandler.cpp:336
namespace f4m_1413083a0 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  ~BSFixedString();
};
struct TESSceneActionEvent {
  unsigned uiSceneFormID, uiActionID, uiQuestFormID, uiRefAliasID;
  unsigned short usQuestStageID;
  void *pCallback;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };
class TESQuest;
class TESForm {
  char identity[26];

public:
  unsigned char formType;
  static TESForm *GetFormByNumericID(unsigned);
};
class BGSScene : public TESForm {
  char sceneData[141];

public:
  TESQuest *pParentQuest;
};
extern unsigned short TESQuestStage_usInvalidStageIndexC;
extern BSFixedString OnActionEventC;
extern __declspec(thread) unsigned etMemContextS;
enum MEM_CONTEXT { kScript = 18 };
class AutoMemContext {
  MEM_CONTEXT iOldMemContext;

public:
  AutoMemContext(MEM_CONTEXT ctx, bool, const char *, int)
      : iOldMemContext(static_cast<MEM_CONTEXT>(etMemContextS)) {
    etMemContextS = ctx;
  }
  ~AutoMemContext() { etMemContextS = iOldMemContext; }
};
class ScrapHeap;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142d8f358, DAT_142d8f318, DAT_142d8f2d8;
class GameVM;
namespace GameScript {
class FragmentEventHandler;
}
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> EventArray;
struct Captures {

  const TESSceneActionEvent *evt;
  GameScript::FragmentEventHandler *handler;
};
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(
        ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};
struct EventArguments;
struct QuestSetter;
static inline FunctionMethods *tableOf(const EventArguments &) {
  return &DAT_142d8f318;
}
static inline FunctionMethods *tableOf(const Captures &) {
  return &DAT_142d8f2d8;
}
static inline FunctionMethods *tableOf(const QuestSetter &) {
  return &DAT_142d8f358;
}
template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A>
  BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) {
    reset(fn, alloc);
  }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn)
      : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
typedef BSTThreadScrapFunction<bool(EventArray &)> EventFunction;
typedef BSTThreadScrapFunction<void(BSFixedString &)> SetterFunction;
struct EventArguments {
  const Captures *info, *fragment;
  EventArguments(const Captures &i, const Captures &f)
      : info(&i), fragment(&f) {}
};
struct QuestSetter {
  const TESSceneActionEvent *evt;
  void operator()(BSFixedString &) const;
};
extern void GameVM_DispatchFragment(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const EventFunction &,
                          const BSFixedString &, const EventFunction &,
                          const TESQuest *, unsigned short, void *const &,
                          const SetterFunction &);
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
namespace GameScript {
class FragmentSystem {
public:
  bool GetSceneActionFragment(unsigned, unsigned, BSFixedString &,
                              BSFixedString &) const;
};
class FragmentEventHandler : public BSTEventSink<TerminalMenuItemRunEvent>,
                             public BSTEventSink<TESPackageEvent>,
                             public BSTEventSink<TESPerkEntryRunEvent>,
                             public BSTEventSink<TESQuestStageEvent>,
                             public BSTEventSink<TESSceneActionEvent>,
                             public BSTEventSink<TESSceneEvent>,
                             public BSTEventSink<TESScenePhaseEvent>,
                             public BSTEventSink<TESTopicInfoEvent> {
  char singleton;
  GameVM &rGameVM;
  FragmentSystem &rFragmentSystem;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const TESSceneActionEvent &,
               BSTEventSource<TESSceneActionEvent> *);
};
// src: PC_PDB_2019 0x1413083a0
BSEventNotifyControl
FragmentEventHandler::ProcessEvent(const TESSceneActionEvent &aEvt,
                                   BSTEventSource<TESSceneActionEvent> *) {
  AutoMemContext current(kScript, true, 0, 0);
  TESQuest *quest = 0;
  if (aEvt.usQuestStageID != TESQuestStage_usInvalidStageIndexC) {
    TESForm *form = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
    if (form && form->formType == 126)
      quest = static_cast<BGSScene *>(form)->pParentQuest;
  }
  BSFixedString objName, funcName;
  rFragmentSystem.GetSceneActionFragment(aEvt.uiSceneFormID, aEvt.uiActionID,
                                         objName, funcName);
  Captures fragmentArgs = {&aEvt, this}, infoArgs = {&aEvt, this};
  QuestSetter setter = {&aEvt};
  GameVM_DispatchFragment(&rGameVM, aEvt.uiSceneFormID, objName, funcName,
                EventFunction(fragmentArgs), OnActionEventC,
                EventFunction(EventArguments(infoArgs, fragmentArgs)), quest,
                aEvt.usQuestStageID, aEvt.pCallback, SetterFunction(setter));
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_1413083a0

// @f4 0x141308600
// GameScript::FragmentEventHandler::ProcessEvent   bgsgamescriptfragmenteventhandler.cpp:402
namespace f4m_141308610 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
};
struct TESSceneEvent {
  unsigned uiSceneFormID;
  unsigned eType;
  unsigned short usQuestStageID;
  void *spCallback;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };
class TESQuest;
class TESForm {
  char identity[26];

public:
  unsigned char formType;
  static TESForm *GetFormByNumericID(unsigned);
};
class BGSScene : public TESForm {
  char sceneData[141];

public:
  TESQuest *pParentQuest;
};
extern unsigned short TESQuestStage_usInvalidStageIndexC;
extern BSFixedString OnBeginEventC, OnEndEventC;
extern __declspec(thread) unsigned etMemContextS;
enum MEM_CONTEXT { kScript = 18 };
class AutoMemContext {
  MEM_CONTEXT iOldMemContext;

public:
  AutoMemContext(MEM_CONTEXT ctx, bool, const char *, int)
      : iOldMemContext(static_cast<MEM_CONTEXT>(etMemContextS)) {
    etMemContextS = ctx;
  }
  ~AutoMemContext() { etMemContextS = iOldMemContext; }
};
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142ca2408, DAT_142d8f398;
class GameVM;
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> EventArray;
namespace BSScript {
bool ZeroFunctionArguments(EventArray &);
}
typedef bool (*ArgumentFiller)(EventArray &);
struct QuestSetter {
  const TESSceneEvent *evt;
  void operator()(BSFixedString &) const;
};
static inline FunctionMethods *tableOf(const ArgumentFiller &) {
  return &DAT_142ca2408;
}
static inline FunctionMethods *tableOf(const QuestSetter &) {
  return &DAT_142d8f398;
}
class ScrapHeap;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(
        ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};
template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A>
  BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) {
    reset(fn, alloc);
  }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn)
      : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
typedef BSTThreadScrapFunction<bool(EventArray &)> EventFunction;
typedef BSTThreadScrapFunction<void(BSFixedString &)> SetterFunction;
extern void GameVM_DispatchFragment(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const EventFunction &,
                          const BSFixedString &, const EventFunction &,
                          const TESQuest *, unsigned short, void *const &,
                          const SetterFunction &);
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneActionEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
namespace GameScript {
class HandlePolicy;
class FragmentSystem {
public:
  bool GetSceneBeginFragment(unsigned, BSFixedString &, BSFixedString &) const;
  bool GetSceneEndFragment(unsigned, BSFixedString &, BSFixedString &) const;
};
class FragmentEventHandler : public BSTEventSink<TerminalMenuItemRunEvent>,
                             public BSTEventSink<TESPackageEvent>,
                             public BSTEventSink<TESPerkEntryRunEvent>,
                             public BSTEventSink<TESQuestStageEvent>,
                             public BSTEventSink<TESSceneActionEvent>,
                             public BSTEventSink<TESSceneEvent>,
                             public BSTEventSink<TESScenePhaseEvent>,
                             public BSTEventSink<TESTopicInfoEvent> {
  char singleton;
  GameVM &rGameVM;
  FragmentSystem &rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *spVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const TESSceneEvent &,
                                            BSTEventSource<TESSceneEvent> *);
};
// src: PC_PDB_2019 0x141308610
BSEventNotifyControl
FragmentEventHandler::ProcessEvent(const TESSceneEvent &aEvt,
                                   BSTEventSource<TESSceneEvent> *) {
  AutoMemContext current(kScript, true, 0, 0);
  TESQuest *quest = 0;
  if (aEvt.usQuestStageID != TESQuestStage_usInvalidStageIndexC) {
    TESForm *form = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
    if (form && form->formType == 126)
      quest = static_cast<BGSScene *>(form)->pParentQuest;
  }
  BSFixedString objName, funcName, eventName;
  if (aEvt.eType == 0) {
    eventName = OnBeginEventC;
    rFragmentSystem.GetSceneBeginFragment(aEvt.uiSceneFormID, objName,
                                          funcName);
  } else {
    eventName = OnEndEventC;
    rFragmentSystem.GetSceneEndFragment(aEvt.uiSceneFormID, objName, funcName);
  }
  ArgumentFiller zero = BSScript::ZeroFunctionArguments;
  QuestSetter setter = {&aEvt};
  GameVM_DispatchFragment(&rGameVM, aEvt.uiSceneFormID, objName, funcName,
                EventFunction(zero), eventName, EventFunction(zero), quest,
                aEvt.usQuestStageID, aEvt.spCallback, SetterFunction(setter));
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_141308610

// @f4 0x141308810
// GameScript::FragmentEventHandler::ProcessEvent   bgsgamescriptfragmenteventhandler.cpp:451
namespace f4m_141308820 {
class MemoryManager;
class ScrapHeap {
public:
  void Deallocate(void *);
};
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *buffer, uint32_t *initFence);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *manager);
extern void *ScrapHeap_Allocate(ScrapHeap *heap, uint64_t size, uint64_t alignment);
class MemoryManager {
public:
  static MemoryManager &Instance() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
  }
  ScrapHeap *GetThreadScrapHeap() { return MemoryManager_GetThreadScrapHeap(this); }
};

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(),
                      count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *p, size_t) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(p);
  }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};

template <class T> class BSScrapArray;
namespace BSScript {
class Variable;
}
class VirtualMachine;

namespace GameScript {
template <class T> class SingleSimpleArgument {
public:
  SingleSimpleArgument(T v, VirtualMachine *machine) : value(v), vm(machine) {}
  SingleSimpleArgument(const SingleSimpleArgument &other)
      : value(other.value), vm(other.vm) {}
  bool operator()(BSScrapArray<BSScript::Variable> &arguments) const;
  T value;
  VirtualMachine *vm;
};
} // namespace GameScript

typedef std::function<bool(BSScrapArray<BSScript::Variable> &)>
    ArgumentFunction;

class BSFixedString {
public:
  const char *data;
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
};
struct TESForm {
  char state[26];
  unsigned char formType;
};
class TESQuest;
struct BGSScene : TESForm {
  char sceneState[141];
  TESQuest *parentQuest;
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
struct TESScenePhaseEvent {
  unsigned sceneID, phaseIndex, type;
  unsigned short stage;
  void *callback;
};
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct EventSinks {
  virtual ~EventSinks();
  char otherSinks[40];
};
extern __declspec(thread) unsigned etMemContextS;
extern const unsigned short TESQuestStage_usInvalidStageIndexC;
extern const BSFixedString OnPhaseBeginEventC, OnPhaseEndEventC;
namespace BSScript {
bool ZeroFunctionArguments(BSScrapArray<Variable> &);
}
struct SceneNameFunction {
  struct Methods {
    void *beforeDelete[4];
    void (*Delete)(void *, bool);
  };
  struct Storage {
    Methods *ops;
    const TESScenePhaseEvent *event;
    void *reserved;
  } local;
  Storage *impl;
  SceneNameFunction(const TESScenePhaseEvent &);
  ~SceneNameFunction() {
    if (impl) {
      impl->ops->Delete(impl, impl != &local);
      impl = 0;
    }
  }
};
extern SceneNameFunction::Methods DAT_142d8f418;
inline SceneNameFunction::SceneNameFunction(const TESScenePhaseEvent &e) {
  local.ops = &DAT_142d8f418;
  local.event = &e;
  impl = &local;
}

class GameVM;
extern void GameVM_DispatchFragment(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const ArgumentFunction &,
                          const BSFixedString &, const ArgumentFunction &,
                          const TESQuest *, unsigned short, void *const &,
                          const SceneNameFunction &);
namespace GameScript {
class FragmentSystem;
extern bool GameScript_FragmentSystem_GetScenePhaseBeginFragment(FragmentSystem *, unsigned, unsigned, BSFixedString &,
                          BSFixedString &);
extern bool GameScript_FragmentSystem_GetScenePhaseEndFragment(FragmentSystem *, unsigned, unsigned, BSFixedString &,
                          BSFixedString &);
class FragmentEventHandler : public EventSinks,
                             public BSTEventSink<TESScenePhaseEvent> {
  char otherState[16];
  GameVM &rGameVM;
  FragmentSystem &rFragmentSystem;
  void *rHandlePolicy;
  VirtualMachine *spVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const TESScenePhaseEvent &,
               BSTEventSource<TESScenePhaseEvent> *);
};
// src: PC_PDB_2019 0x141308820
BSEventNotifyControl
FragmentEventHandler::ProcessEvent(const TESScenePhaseEvent &aEvt,
                                   BSTEventSource<TESScenePhaseEvent> *) {
  struct ScopedMemoryContext {
    unsigned saved;
    ScopedMemoryContext() : saved(etMemContextS) { etMemContextS = 0x12; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
  } context;
  {
    TESQuest *quest = 0;
    if (aEvt.stage != TESQuestStage_usInvalidStageIndexC) {
      TESForm *form = TESForm_GetFormByNumericID(aEvt.sceneID);
      if (form && form->formType == 126)
        quest = static_cast<BGSScene *>(form)->parentQuest;
    }
    BSFixedString objName, funcName, eventName;
    if (aEvt.type == 0) {
      eventName = OnPhaseBeginEventC;
      GameScript_FragmentSystem_GetScenePhaseBeginFragment(&rFragmentSystem, aEvt.sceneID, aEvt.phaseIndex, objName,
                    funcName);
    } else {
      eventName = OnPhaseEndEventC;
      GameScript_FragmentSystem_GetScenePhaseEndFragment(&rFragmentSystem, aEvt.sceneID, aEvt.phaseIndex, objName,
                    funcName);
    }
    typedef BSTThreadScrapSTLAllocator<void> Allocator;

    GameVM_DispatchFragment(&rGameVM, aEvt.sceneID, objName, funcName,
                  ArgumentFunction(std::allocator_arg, Allocator(),
                                   &BSScript::ZeroFunctionArguments),
                  eventName,
                  ArgumentFunction(std::allocator_arg, Allocator(),
                                   SingleSimpleArgument<unsigned>(
                                       aEvt.phaseIndex + 1, spVM)),
                  quest, aEvt.stage, aEvt.callback, SceneNameFunction(aEvt));
  }
  return Continue;
}
} // namespace GameScript
}   // namespace f4m_141308820

// @f4 0x1413090e0
// <lambda_79fdf6b8350d099fe950940aa51b4afc>::operator()   bgsgamescriptfragmenteventhandler.cpp:245
namespace f4m_1413090f0 {
struct ScriptTypeInfo {
    union { uint64_t raw; unsigned int type; };
    ScriptTypeInfo& operator=(const ScriptTypeInfo& other) { raw = other.raw; return *this; }
};
struct _141309ec0_Variable {
    ScriptTypeInfo typeInfo;
    uint64_t value;
};
struct _141309ec0_VM;
_141309ec0_Variable* BindScriptObject_141309ec0(_141309ec0_Variable*, void*, _141309ec0_VM*);
extern __declspec(thread) unsigned int etMemContextS;
extern unsigned int DAT_145a69260;
extern _141309ec0_Variable DAT_145a69250;
extern void QNoneValue_2_destroy_noneVar();
void BSScript_Variable_Cleanup(_141309ec0_Variable*);
void BSScript_Variable_Assign(_141309ec0_Variable*, const _141309ec0_Variable*);
struct ScriptResultArray {
    void* heap;
    _141309ec0_Variable* values;
};
bool BSTArray_SetSize(ScriptResultArray*, unsigned int);
struct ScriptBindingProvider {
    _141309ec0_VM* GetVM() const { return *reinterpret_cast<_141309ec0_VM* const*>(reinterpret_cast<const char*>(this) + 0x60); }
};
class ScriptContextGuard {
    unsigned int previous;
public:
    ScriptContextGuard(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~ScriptContextGuard() { etMemContextS = previous; }
};
template<class T> inline void SwapBindingValue(T& first, T& second) {
    T saved = first;
    first = second;
    second = saved;
}
struct PackageScriptBinding {
    void** package;
    ScriptBindingProvider* provider;
};
// src: PC_PDB_2019 0x1413090f0
bool lambda_79fdf6b8_op_call(const PackageScriptBinding* binding, ScriptResultArray* results) {
    ScriptContextGuard context(0x12);
    BSTArray_SetSize(results, 1);
    if (*binding->package) {
        _141309ec0_Variable value;
        BindScriptObject_141309ec0(&value, *binding->package, binding->provider->GetVM());
        _141309ec0_Variable* result = results->values;
        SwapBindingValue(value.typeInfo, result->typeInfo);
        SwapBindingValue(value.value, result->value);
        BSScript_Variable_Cleanup(&value);
    } else {
        if (!(DAT_145a69260 & 1)) {
            DAT_145a69260 |= 1;
            DAT_145a69250.typeInfo.raw = 0;
            DAT_145a69250.typeInfo.type = 0;
            DAT_145a69250.value = 0;
            atexit(QNoneValue_2_destroy_noneVar);
        }
        BSScript_Variable_Assign(results->values, &DAT_145a69250);
    }

    return true;
}
}   // namespace f4m_1413090f0

// @f4 0x141309200
// <lambda_74a5677d8445429941d293114f04ff81>::operator()   bgsgamescriptfragmenteventhandler.cpp:270
namespace f4m_141309210 {
extern __declspec(thread) int etMemContextS;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        // move assignment swaps type and value with the temporary, whose destructor (Cleanup) then releases the old value
        Variable& operator=(Variable&& arOther)
        {
            std::swap(arOther.kType, kType);
            std::swap(arOther.kValue.p, kValue.p);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);
        void Cleanup();

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

// TESForm::As<Actor>() as the image inlines it (form type 0x41 = ACHR)
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> / <Actor> (no decorated names in the shared symbol map)
BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void QNoneValue_2_destroy_noneVar();

inline const BSScript::Variable& GetNoneVar()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

// stand-in for the event the handler forwards (two references)
struct FragmentEvent_141309210
{
    TESObjectREFR* pRef;     // 00
    TESObjectREFR* pActor;   // 08
};

// stand-in for BGSGameScriptFragmentEventHandler (only the VM it keeps)
struct Handler_141309210
{
    uint8_t pad00[0x60];
    BSScript::IVirtualMachine* pVM;   // 60
};

// closure of <lambda_74a5677d8445429941d293114f04ff81> (captures &aEvent, this)
struct Closure_141309210
{
    const FragmentEvent_141309210* pEvent;
    Handler_141309210* pThis;
};

// src: PC_PDB_2019 0x141309210
// <lambda_74a5677d8445429941d293114f04ff81>::operator()(BSScrapArray<BSScript::Variable>& arArgs)
bool lambda_74a5677d_op_call(const Closure_141309210* apClosure, BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs)
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue(apClosure->pEvent->pRef, *apClosure->pThis->pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    TESObjectREFR* pRef = apClosure->pEvent->pActor;
    if (pRef && AsActor(pRef))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_2(static_cast<Actor*>(pRef), *apClosure->pThis->pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        arArgs[1] = GetNoneVar();
    }
    return true;
}
}   // namespace f4m_141309210

// @f4 0x141309610
// <lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>::operator()   bgsgamescriptfragmenteventhandler.cpp:353
namespace f4m_141309620 {
// A pooled string: two strings are equal when they share the same pool entry.
class BSFixedString {
public:
    bool operator==(const BSFixedString& aRhs) const { return pEntry == aRhs.pEntry; }

    const void* pEntry;
};

// The reference counted base of script objects (count after the vtable pointer).
class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    T& operator*() const { return *pObject; }

    T* pObject;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {
    // The type of a script value; the low word holds the raw type for the simple types.
    class TypeInfo {
    public:
        enum RawType {
            kNone
        };

        TypeInfo() {}
        TypeInfo(RawType eType) : uiRawType(0) { *reinterpret_cast<RawType*>(&uiRawType) = eType; }

        uint64_t uiRawType;
    };

    // A script value.
    class Variable {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& aRhs)
        {
            Assign(aRhs);
            return *this;
        }

        // Takes the value of aRhs and gives it this one's old value, which aRhs then releases.
        Variable& operator=(Variable&& aRhs)
        {
            TypeInfo kOldType = aRhs.kType;
            aRhs.kType = kType;
            kType = kOldType;
            int64_t iOldValue = aRhs.kValue.i;
            aRhs.kValue.i = kValue.i;
            kValue.i = iOldValue;
            return *this;
        }

        TypeInfo kType;
        union {
            int64_t i;
        } kValue;

    private:
        void Assign(const Variable& aRhs);
        void Cleanup();
    };

    class IVirtualMachine : public BSIntrusiveRefCounted {
    };
}

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pVtable;                  // 0x00 (no virtuals used here)
    void* pSourceFiles;             // 0x08
    uint32_t uiFormFlags;           // 0x10
    uint32_t uiFormID;              // 0x14
    uint16_t usInGameFormFlags;     // 0x18
    uint8_t ucFormType;             // 0x1A
};

enum {
    FORM_TYPE_QUEST = 0x50   // name guessed: GetAlias below is a TESQuest member
};

class BGSBaseAlias {
public:
    // Slots 0 to 2 are not used here.
    virtual ~BGSBaseAlias();
    virtual void Unused01();
    virtual void Unused02();
    // src: modding community (slot 3)
    virtual const BSFixedString& QType() const;
};

class BGSRefAlias : public BGSBaseAlias {
};

class TESQuest : public TESForm {
public:
    BGSBaseAlias* GetAlias(uint32_t auiAliasID) const;
};

// The alias type names a reference alias can have (which global is which is not known).
extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

// src: PC_PDB_2019 (BSScript::Internal::CreateVarFromValue<BGSRefAlias>)
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(const BGSRefAlias* apValue, BSScript::IVirtualMachine& arVM);

// The event sent when a scene action runs. Field names are guessed from their use.
struct TESSceneActionEvent {
    uint32_t uiSceneFormID;
    uint32_t uiActionID;
    uint32_t uiQuestFormID;
    uint32_t uiAliasID;
};

namespace GameScript {
    // The handler that runs script fragments. Only the VM pointer is used here; the other fields are not named.
    class FragmentEventHandler {
    public:
        void* pSinkVtable00;   // the eight event-sink base vtables
        void* pSinkVtable08;
        void* pSinkVtable10;
        void* pSinkVtable18;
        void* pSinkVtable20;
        void* pSinkVtable28;
        void* pSinkVtable30;
        void* pSinkVtable38;
        void* pUnknown40;      // meaning unknown
        void* pGameVM;         // guessed name
        void* pUnknown50;      // meaning unknown
        void* pUnknown58;      // meaning unknown
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;
    };
}


// Function-local static with its compiler-generated guard word and atexit destructor.
union NoneVarStorage_141309620 {
    uint64_t words[2];
    uint32_t dwords[4];
};
extern uint32_t DAT_145a69260;
extern NoneVarStorage_141309620 DAT_145a69250;
extern char QNoneValue_2_destroy_noneVar;
extern "C" void atexit_f(void*);
extern "C" void BSScript_Variable_Assign(void*, const void*);

struct TlsData_141309620 {
    uint8_t unk00[0x9c0];
    uint32_t state;
};

// Files the allocations of a scope under one memory context and restores the previous one at its end.
// Name guessed.
class ScopedMemoryContext {
public:
    ScopedMemoryContext(uint32_t auiContext) : uiPrevContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevContext; }

private:
    uint32_t uiPrevContext;
};

// Stand-in for the lambda in FragmentEventHandler::ProcessEvent(const TESSceneActionEvent&, ...), which captures
// the event by reference and the handler (a <lambda_...> type cannot be named in source; this name is guessed).
// It fills the one fragment argument with the event's reference alias, or with None.
struct SceneActionAliasArgument {
    const TESSceneActionEvent& aEvent;
    GameScript::FragmentEventHandler* pHandler;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x141309620
bool SceneActionAliasArgument::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    ScopedMemoryContext kContext(18);
    arArgs.SetSize(1);

    TESForm* pForm = TESForm::GetFormByNumericID(aEvent.uiQuestFormID);
    if (pForm && pForm->ucFormType == FORM_TYPE_QUEST) {
        BGSBaseAlias* pBaseAlias = static_cast<TESQuest*>(pForm)->GetAlias(aEvent.uiAliasID);
        const BGSRefAlias* pAlias = 0;
        if (pBaseAlias && (pBaseAlias->QType() == BGSRefAlias_Type || pBaseAlias->QType() == BGSRefAlias_CollType)) {
            pAlias = static_cast<BGSRefAlias*>(pBaseAlias);
        }
        BSScript::Variable kAliasVar = BSScript_Internal_CreateVarFromValue_3(pAlias, *pHandler->spVM);
        arArgs[0] = std::move(kAliasVar);
    } else {
        if ((DAT_145a69260 & 1) == 0) {
            DAT_145a69250.words[0] = 0;
            DAT_145a69250.dwords[0] = 0;
            DAT_145a69260 |= 1;
            DAT_145a69250.words[1] = 0;
            atexit_f(&QNoneValue_2_destroy_noneVar);
        }
        BSScript_Variable_Assign(&arArgs[0], &DAT_145a69250);
    }
    return true;
}
}   // namespace f4m_141309620

// @f4 0x141309eb0
// BSScript::Internal::CreateVarFromValue<TESPackage>   bsscripttypetraitsobject.inl:44
namespace f4m_141309ec0 {
struct _141309ec0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141309ec0_TypePtr {
    _141309ec0_TypeInfo* ptr;
    _141309ec0_TypePtr() : ptr(0) {}
    ~_141309ec0_TypePtr() {
        _141309ec0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141309ec0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141309ec0_Variable {
    _141309ec0_VarType type;
    uint64_t value;
};

struct _141309ec0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141309ec0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141309ec0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141309ec0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141309ec0_VarType* BSScript_TypeInfo_ctor(_141309ec0_VarType* out, _141309ec0_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141309ec0_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject(void** objPtr, void* obj, _141309ec0_Policy* pol, _141309ec0_VM* vm);
_141309ec0_VarType* BSScript_TypeInfo_ctor_2(_141309ec0_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141309ec0_Variable* v);
void BSScript_Variable_FromObject(_141309ec0_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141309ec0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141309ec0_ObjPtr {
    void* ptr;
    _141309ec0_ObjPtr() : ptr(0) {}
    ~_141309ec0_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141309ec0(), p, false);
        }
    }
};

static inline void InitType_141309ec0(_141309ec0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141309ec0(_141309ec0_Variable* v, const _141309ec0_VarType& t) {
    _141309ec0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x52 and stores it in the output variable.
// src: reasoned name
_141309ec0_Variable* BindScriptObject_141309ec0(_141309ec0_Variable* out, void* obj, _141309ec0_VM* vm) {
    InitType_141309ec0(&out->type);
    out->value = 0;
    if (obj) {
        _141309ec0_VarType vt;
        {
            _141309ec0_TypePtr tp;
            _141309ec0_VarType tmp;
            _141309ec0_VarType def;
            _141309ec0_VarType* p;
            if (vm->ResolveType(0x52, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141309ec0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x52, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141309ec0_VarType tmp2;
            ResetVar_141309ec0(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141309ec0

// @f4 0x14130a0e0
// BSScript::Internal::CreateVarFromValue<Actor>   bsscripttypetraitsobject.inl:44
namespace f4m_14130a0f0 {
struct TypeInfo_14130a0f0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct TypePtr_14130a0f0 {
    TypeInfo_14130a0f0* ptr;
    TypePtr_14130a0f0() : ptr(0) {}
    ~TypePtr_14130a0f0() {
        TypeInfo_14130a0f0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct VarType_14130a0f0 {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct Variable_14130a0f0 {
    VarType_14130a0f0 type;
    uint64_t value;
};

struct Policy_14130a0f0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct VM_14130a0f0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, TypeInfo_14130a0f0** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual Policy_14130a0f0* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
VarType_14130a0f0* BSScript_TypeInfo_ctor(VarType_14130a0f0* out, TypePtr_14130a0f0* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType_14130a0f0* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_2(void** objPtr, void* obj, Policy_14130a0f0* pol, VM_14130a0f0* vm);
VarType_14130a0f0* BSScript_TypeInfo_ctor_2(VarType_14130a0f0* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable_14130a0f0* v);
void BSScript_Variable_FromObject(Variable_14130a0f0* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_14130a0f0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ObjPtr_14130a0f0 {
    void* ptr;
    ObjPtr_14130a0f0() : ptr(0) {}
    ~ObjPtr_14130a0f0() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_14130a0f0(), p, false);
        }
    }
};

static inline void InitType_14130a0f0(VarType_14130a0f0* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_14130a0f0(Variable_14130a0f0* v, const VarType_14130a0f0& t) {
    Variable_14130a0f0 old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x41 and stores it in the output variable.
// src: PC_PDB_2019 0x14130a0f0
Variable_14130a0f0* BindScriptObject_14130a0f0(Variable_14130a0f0* out, void* obj, VM_14130a0f0* vm) {
    InitType_14130a0f0(&out->type);
    out->value = 0;
    if (obj) {
        VarType_14130a0f0 vt;
        {
            TypePtr_14130a0f0 tp;
            VarType_14130a0f0 tmp;
            VarType_14130a0f0 def;
            VarType_14130a0f0* p;
            if (vm->ResolveType(0x41, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr_14130a0f0 objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x41, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_2(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            VarType_14130a0f0 tmp2;
            ResetVar_14130a0f0(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_14130a0f0
