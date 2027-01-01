#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"

// @f4 0x14004ee30
// BGSMod::Filter::Test   bgsmod_filter.cpp:1220
namespace f4m_14004ee30 {
extern "C" void Filter_Tester_Run(void* a);

struct EE_S { uint64_t a; uint32_t b; uint32_t c; void* d; };

void BGSMod_Filter_Test(void* p)
{
    EE_S s;
    s.a = 0;
    s.b = 0;
    s.d = p;
    Filter_Tester_Run(&s);
}
}   // namespace f4m_14004ee30

// @f4 0x14004f210
// BGSMod::Filter::Stack<BGSMod::Filter::Value,4>::Pop   bgsmod_filter.cpp:78
namespace f4m_14004f210 {
struct StackItem {
    __forceinline StackItem() : id(0xff), value(0) {}

    uint32_t id;
    uint32_t pad04;
    uint64_t value;
};

struct ItemStack {
    StackItem Filter_Stack_Pop();

    uint32_t count;
    uint32_t pad04;
    StackItem items[1];
};

// Pops the top item (or an empty one).
StackItem ItemStack::Filter_Stack_Pop() {
    return count ? items[--count] : StackItem();
}
}   // namespace f4m_14004f210

// @f4 0x14004f340
// BGSMod::Filter::Tester::PopProperty   bgsmod_filter.cpp:1199
namespace f4m_14004f340 {
// addr: 0x14004f340
// src: reasoned

struct Handler_14004f340 {
    virtual void Slot0() = 0;
    virtual uint32_t GetPropertyIndex(const char* pName) = 0;
};

struct Context_14004f340 {
    uint8_t m_pad000[8];
    Handler_14004f340* m_pBridge;
};

struct SizedBuffer_14004f340 {
    uint32_t m_uSize;
    char m_data[1];
};

struct Reader_14004f340 {
    SizedBuffer_14004f340* m_pBuffer;
    uint32_t m_uPos;
    uint8_t m_pad00c[4];
    Context_14004f340* m_pContext;
};

uint32_t Filter_Tester_PopProperty(Reader_14004f340* self)
{
    int16_t len = 0;
    if (self->m_uPos < self->m_pBuffer->m_uSize) {
        const char* pLen = self->m_pBuffer->m_data + self->m_uPos;
        self->m_uPos += 2;
        len = *(const int16_t*)pLen;
    }
    const char* pName = self->m_pBuffer->m_data + self->m_uPos;
    self->m_uPos += len;
    return self->m_pContext->m_pBridge->GetPropertyIndex(pName);
}
}   // namespace f4m_14004f340

// @f4 0x14004fc60
// BGSMod::Filter::Tester::Run   bgsmod_filter.cpp:1050
namespace f4m_14004fc60 {
class TBO_InstanceData;
template <class T> class BSTStaticPrimitiveArray {
public:
  unsigned uiLen;
  T BufferA[1];
};
namespace BGSMod {
namespace Filter {
enum OP {
  FloatLiteral = 0,
  IntLiteral,
  StringLiteral,
  PropertyName = 4,
  PropertyIndex,
  And = 64,
  Or,
  Not,
  Equal = 128,
  NotEqual,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  Range,
  End = 255
};
union TypeUnion {
  const char *c;
  float f;
  int i;
};
class Value {
public:
  OP eOP;
  TypeUnion uValue;
  Value() : eOP(End) { uValue.c = 0; }
};
} // namespace Filter
namespace Property {
class BridgeI {
public:
  virtual ~BridgeI();
  virtual unsigned FindProperty(const char *) const;
  bool Compare(unsigned, const TBO_InstanceData *, const Filter::Value *) const;
};
} // namespace Property
namespace Filter {
class Data : public BSTStaticPrimitiveArray<char> {};
struct TestInput {
  const Data *pFilter;
  const Property::BridgeI *pBridge;
  const TBO_InstanceData *pInstanceMin;
  void *pItem;
};
class Reader {
public:
  const Data *pData;
  unsigned uiDataPos;
  bool HasData() const;

protected:
  short PopShort() {
    short result = 0;
    if (uiDataPos < pData->uiLen) {
      const char *p = &pData->BufferA[uiDataPos];
      uiDataPos += 2;
      memcpy(&result, p, sizeof(result));
    }
    return result;
  }
  const char *PopString();
  unsigned PopPropertyI();
};
template <class T, unsigned N> class Stack {
public:
  unsigned uiCount;
  T StackA[N];
  Stack() : uiCount(0) {}
  void Push(const T &v) {
    StackA[uiCount] = v;
    ++uiCount;
  }
  T Pop() { return uiCount ? StackA[--uiCount] : T(); }
};
class Tester : public Reader {
public:
  const TestInput &rInput;
  bool Run();

private:
  unsigned PopProperty();
};
// src: PC_PDB_2019 0x14004fc60
bool Tester::Run() {
  if (!rInput.pFilter || !rInput.pBridge || !rInput.pInstanceMin ||
      !rInput.pItem)
    return false;
  Value items[3];
  Stack<Value, 4> valueStack;
  Stack<bool, 64> resultStack;
  pData = rInput.pFilter;
  uiDataPos = 0;
  bool done = false;
  while (!done && HasData()) {
    Value v;
    v.eOP = static_cast<OP>(PopShort());
    switch (v.eOP) {
    case FloatLiteral:
      v.uValue.f = PopShort() * 0.01f;
      valueStack.Push(v);
      break;
    case IntLiteral:
      v.uValue.i = PopShort();
      valueStack.Push(v);
      break;
    case StringLiteral:
      v.uValue.c = PopString();
      valueStack.Push(v);
      break;
    case PropertyName:
      v.uValue.i = PopProperty();
      v.eOP = PropertyIndex;
      valueStack.Push(v);
    case PropertyIndex:
      v.uValue.i = PopPropertyI();
      valueStack.Push(v);
      break;
    case And: {
      bool rhs = resultStack.Pop();
      resultStack.Push(resultStack.Pop() & rhs);
      break;
    }
    case Or: {
      bool rhs = resultStack.Pop();
      resultStack.Push(resultStack.Pop() | rhs);
      break;
    }
    case Not: {
      bool popped = resultStack.Pop();
      resultStack.StackA[resultStack.uiCount] = !popped;
    }
    advance:
      ++resultStack.uiCount;
      break;
    case Range:
      items[2] = valueStack.Pop();
    case Equal:
    case NotEqual:
    case Less:
    case LessEqual:
    case Greater:
    case GreaterEqual: {
      items[1] = v;
      items[0] = valueStack.Pop();
      Value property = valueStack.Pop();
      unsigned index;
      if (property.eOP == PropertyIndex)
        index = property.uValue.i;
      else {
        const unsigned found = rInput.pBridge->FindProperty(property.uValue.c);
        if (!(found < ~0u))
          // A failed property lookup joins the invalid-opcode exit.
          goto invalid;
        index = found;
      }
      resultStack.StackA[resultStack.uiCount] =
          rInput.pBridge->Compare(index, rInput.pInstanceMin, items);
      // The comparison rejoins the loop after the same count update as NOT.
      goto advance;
    }
    default:
    invalid:
      resultStack.Push(false);
    case End:
      done = true;
      break;
    }
  }
  bool result = resultStack.Pop();
  return result;
}
} // namespace Filter
} // namespace BGSMod
}   // namespace f4m_14004fc60
