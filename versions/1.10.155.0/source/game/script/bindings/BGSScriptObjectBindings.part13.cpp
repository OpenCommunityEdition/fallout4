#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <stdint.h>
#include <functional>
#include <cstdlib>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413e4f80
// BSScript::NativeFunction9<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,TESForm *,int,int,int,int,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e4f90 {
class TESForm;
namespace BSScript {
class Object;
}
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    int integer;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned BSScript_Stack_GetPageForFrame(Stack *, const StackFrame *);
extern Variable *BSScript_Stack_GetStackFrameVariable(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7, class A8>
struct NativeFunction9 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7, A8);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
} // namespace BSScript
using BSScript::Object;
typedef BSScript::NativeFunction9<Object, void, Object *, Object *, TESForm *,
                                  TESForm *, int, int, int, int, bool>
    DispatchFunction;
extern Object *const &BSScript_Variable_AsObjectReference(const Variable *);
extern TESForm *BSScript_TypeTraits_ExtractFromVariable_3(const Variable *, IVirtualMachine &);
extern bool NativeFunction9_StubHandler_CallStub(Variable &, DispatchFunction::Callback, Object *,
                          Object *, TESForm *, TESForm *, int, int, int, int,
                          bool, IVirtualMachine &, unsigned, Variable &);

static inline Object *extractObject(Variable *arg) {
  return BSScript_Variable_AsObjectReference(arg);
}
static inline Object *readObject(const StackFrame &frame, unsigned index,
                                 unsigned page) {
  if (index < frame.size)
    return extractObject(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
  return 0;
}
static inline TESForm *extractForm(Variable *arg, IVirtualMachine &vm) {
  return BSScript_TypeTraits_ExtractFromVariable_3(arg, vm);
}
static inline TESForm *readForm(const StackFrame &frame, unsigned index,
                                unsigned page, IVirtualMachine &vm) {
  if (index < frame.size)
    return extractForm(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page), vm);
  return 0;
}
static inline int extractInteger(Variable *arg) {
  if (BSScript_TypeInfo_GetRawType(arg) == 3)
    return arg->value.integer;
  return 0;
}
static inline int readInteger(const StackFrame &frame, unsigned index,
                              unsigned page) {
  if (index < frame.size)
    return extractInteger(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
  return 0;
}
static inline bool extractBoolean(Variable *arg) {
  if (BSScript_TypeInfo_GetRawType(arg) == 5)
    return arg->value.raw != 0;
  return false;
}
static inline bool readBoolean(const StackFrame &frame, unsigned index,
                               unsigned page) {
  if (index < frame.size)
    return extractBoolean(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
  return false;
}
// src: RTTI, native dispatch slot 22 of the Object specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm,
                                           unsigned stackID, Variable &result,
                                           const StackFrame &frame) const {
  unsigned page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
  Object *first = readObject(frame, 0, page);
  Object *second = readObject(frame, 1, page);
  TESForm *third = readForm(frame, 2, page, vm);
  TESForm *fourth = readForm(frame, 3, page, vm);
  int fifth = readInteger(frame, 4, page);
  int sixth = readInteger(frame, 5, page);
  int seventh = readInteger(frame, 6, page);
  int eighth = readInteger(frame, 7, page);
  bool ninth = readBoolean(frame, 8, page);
  return NativeFunction9_StubHandler_CallStub(base, callback, first, second, third, fourth, fifth,
                       sixth, seventh, eighth, ninth, vm, stackID, result);
}
}   // namespace f4m_1413e4f90
