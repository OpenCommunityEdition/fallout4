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

// @f4 0x14004ec50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14004ec50 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14004ec50

// @f4 0x14004eca0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14004eca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14004eca0

// @f4 0x14004ecf0
// BGSMod::Filter::Data::CreateAndLoad   bgsmod_filter.cpp:38
namespace f4m_14004ecf0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// A buffer prefixed with its size.
struct SizedBuffer {
    explicit SizedBuffer(uint32_t size) : size(size) {}

    uint32_t size;
    char data[4];
};

struct BufferSource {
    uint8_t unk00[0x2b8];
    uint32_t dataSize;
};

void TESFile_GetChunkData(BufferSource* source, void* data);

// Allocates a size-prefixed copy buffer for the source and fills it.
SizedBuffer* Filter_Data_CreateAndLoad(BufferSource* source) {
    uint32_t size = source->dataSize;
    void* memory = GetMemoryManager().Allocate(static_cast<size_t>(size) + 4, 0, false);
    SizedBuffer* buffer = memory ? new (memory) SizedBuffer(size) : 0;
    TESFile_GetChunkData(source, buffer->data);
    return buffer;
}
}   // namespace f4m_14004ecf0

// @f4 0x14004edf0
// BGSMod::Filter::Compile   bgsmod_filter.cpp:1208
namespace f4m_14004edf0 {
// Runs the query over the scratch record.  src: reasoned name
extern "C" int Filter_Compiler_Run(void* aRecord, void* aObject);

// The scratch record.  src: reasoned name
struct Scratch
{
    char m_auData[0x800];
    unsigned int m_u800;  // 0x800
};

// Runs the query when the object is present.
// src: reasoned name
int BGSMod_Filter_Compile(void* aObject)
{
    if (aObject != NULL)
    {
        Scratch scratch;
        scratch.m_u800 = 0;
        return Filter_Compiler_Run(&scratch, aObject);
    }
    return 0;
}
}   // namespace f4m_14004edf0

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

// @f4 0x14004f010
// BSTStaticPrimitiveArray<char>::Create   bststaticprimitivearray.h:45
namespace f4m_14004f010 {
extern uint8_t DAT_1438cc980[]; // memory manager
extern int DAT_1438cce00;       // its initialization state
void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// A byte buffer prefixed with its length.
struct SizedBuffer14004f010 {
    SizedBuffer14004f010(uint32_t size) : size(size) {}

    uint32_t size;
    uint8_t data[1];
};

// src: reasoned name (allocates a length-prefixed buffer and copies the source bytes into it)
SizedBuffer14004f010* CreateSizedBuffer(uint32_t size, const void* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(DAT_1438cc980, size + sizeof(uint32_t), 0, false);
    SizedBuffer14004f010* buffer = new (memory) SizedBuffer14004f010(size);
    if (source)
        memcpy_s(buffer->data, buffer->size, source, buffer->size);
    return buffer;
}
}   // namespace f4m_14004f010

// @f4 0x14004f1e0
// BGSMod::Filter::Reader::HasData   bgsmod_filter.cpp:792
namespace f4m_14004f1e0 {
// An optional count together with the bound it is measured against. The count is held by
// reference and may be absent, in which case there is nothing to measure.
struct BoundedCount {
    uint32_t* count;   // +0x00  the counted value, or nothing
    uint32_t bound;    // +0x08  what the value is measured against
};

// Whether the held count exceeds the bound. Counts are unsigned, so a count above the bound is
// "over" and one at or below it is not. Without a count there is nothing to exceed the bound,
// so the answer is no rather than a read of a value that is not there.
bool Filter_Reader_HasData(BoundedCount* self)
{
    return self->count != 0 ? self->bound < *self->count : false;
}
}   // namespace f4m_14004f1e0

// @f4 0x14004f200
// BGSMod::Filter::Reader::Init   bgsmod_filter.cpp:800
namespace f4m_14004f200 {
struct Object
{
	void* pValue;
	unsigned int uiValue;
};

void Filter_Reader_Init(Object* apThis, void* apValue)
{
	apThis->pValue = apValue;
	apThis->uiValue = 0;
}
}   // namespace f4m_14004f200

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

// @f4 0x14004f380
// BGSMod::Filter::Reader::PopPropertyI   bgsmod_filter.cpp:837
namespace f4m_14004f380 {
namespace BGSMod { namespace Filter {
class Data {
public:
    uint32_t size;

    const char* Bytes() const { return reinterpret_cast<const char*>(this + 1); }
};

class Reader {
protected:
    template <class T>
    T Pop()
    {
        const Data* source = data;
        T value = T();
        if (position < source->size) {
            const char* bytes = source->Bytes() + position;
            position += sizeof(T);
            memcpy(&value, bytes, sizeof(T));
        }
        return value;
    }

    const char* PopBytes(int16_t length)
    {
        const char* bytes = data->Bytes() + position;
        position += length;
        return bytes;
    }

    unsigned int PopPropertyI();

    const Data* data;
    uint32_t position;
};

// src: PC_PDB_2019 0x14004f380
unsigned int Reader::PopPropertyI()
{
    const char* bytes = PopBytes(static_cast<int16_t>(Pop<uint16_t>()));
    return bytes ? *reinterpret_cast<const uint16_t*>(bytes) : static_cast<unsigned int>(-1);
}
} }
}   // namespace f4m_14004f380

// @f4 0x14004f3c0
// BGSMod::Filter::Reader::PopString   bgsmod_filter.cpp:826
namespace f4m_14004f3c0 {
namespace BGSMod { namespace Filter {
class Data {
public:
    uint32_t size;

    const char* Bytes() const { return reinterpret_cast<const char*>(this + 1); }
};

class Reader {
protected:
    template <class T>
    T Pop()
    {
        const Data* source = data;
        T value = T();
        if (position < source->size) {
            const char* bytes = source->Bytes() + position;
            position += sizeof(T);
            memcpy(&value, bytes, sizeof(T));
        }
        return value;
    }

    const char* PopBytes(int16_t length)
    {
        const char* bytes = data->Bytes() + position;
        position += length;
        return bytes;
    }

    const char* PopString();

    const Data* data;
    uint32_t position;
};

// src: PC_PDB_2019 0x14004f3c0
const char* Reader::PopString()
{
    return PopBytes(static_cast<int16_t>(Pop<uint16_t>()));
}
} }
}   // namespace f4m_14004f3c0

// @f4 0x14004f400
// BGSMod::Filter::Compiler<2048>::Push   bgsmod_filter.cpp:302
namespace f4m_14004f400 {
struct F4Buffer400 {
    char data[0x800];
    uint32_t pos;
};

void Filter_Compiler_Push(F4Buffer400* self, uint16_t value) {
    if (self->pos < 0x800) {
        *(uint16_t*)(self->data + self->pos) = value;
        self->pos += 2;
    }
}
}   // namespace f4m_14004f400

// @f4 0x14004f420
// BGSMod::Filter::Compiler<2048>::Push   bgsmod_filter.cpp:376
namespace f4m_14004f420 {
struct F4Buffer420 {
    char data[0x800];
    uint32_t pos;
};

bool Filter_Compiler_Push_2(F4Buffer420* self, uint32_t value) {
    bool ok = true;
    if ((uint32_t)(value + 0xffff) > 0x1fffe)
        ok = false;
    if (self->pos < 0x800) {
        *(uint16_t*)(self->data + self->pos) = 1;
        self->pos += 2;
    }
    if (self->pos < 0x800) {
        *(uint16_t*)(self->data + self->pos) = (uint16_t)value;
        self->pos += 2;
    }
    return ok;
}
}   // namespace f4m_14004f420

// @f4 0x14004f480
// BGSMod::Filter::Compiler<2048>::Push   bgsmod_filter.cpp:350
namespace f4m_14004f480 {
// addr: 0x14004f480
// src: reasoned from disassembly
extern float DAT_142c4b7a8;
extern float DAT_142c4c1a0;
extern float DAT_142c4c1a4;
struct Compiler_14004f480 { char buffer[2048]; uint32_t uiLength; };
bool Filter_Compiler_Push_3(Compiler_14004f480* self, float value) {
    value *= DAT_142c4b7a8;
    bool ok = true;
    if (value > DAT_142c4c1a0 || !(value >= DAT_142c4c1a4)) ok = false;
    if (self->uiLength < 0x800) {
        *(int16_t*)(self->buffer + self->uiLength) = 0;
        self->uiLength += 2;
    }
    if (self->uiLength < 0x800) {
        *(int16_t*)(self->buffer + self->uiLength) = (int16_t)value;
        self->uiLength += 2;
    }
    return ok;
}
}   // namespace f4m_14004f480

// @f4 0x14004f4e0
// BGSMod::Filter::Compiler<2048>::Push   bgsmod_filter.cpp:312
namespace f4m_14004f4e0 {
struct MessageBuffer
{
    char bytes[2048];
    uint32_t used;

    void WriteWord(uint16_t value)
    {
        if (used < sizeof(bytes))
        {
            *reinterpret_cast<uint16_t*>(bytes + used) = value;
            used += sizeof(value);
        }
    }

    char* Reserve(uint32_t count)
    {
        char* destination = bytes + used;
        if (used >= sizeof(bytes) || used + count > sizeof(bytes))
            return 0;

        used += count;
        return destination;
    }
};

bool Filter_Compiler_Push_4(MessageBuffer* buffer, const char* text)
{
    bool fitsLength = true;
    buffer->WriteWord(2);
    const uint32_t length = (static_cast<uint32_t>(strlen(text)) + 2) & ~1u;
    if (length > UINT16_MAX)
        fitsLength = false;

    buffer->WriteWord(static_cast<uint16_t>(length));
    char* destination = buffer->Reserve(length);
    if (!destination)
        return false;

    strcpy_s(destination, length, text);
    return fitsLength;
}
}   // namespace f4m_14004f4e0

// @f4 0x14004f590
// BGSMod::Filter::Compiler<2048>::Push   bgsmod_filter.cpp:261
namespace f4m_14004f590 {
extern char DAT_142c4c18c;
extern char DAT_142c4c190;

void Filter_Compiler_Push_4(void* target, const char* str);
void Filter_Compiler_Push_2(void* target, int value);
void Filter_Compiler_Push_3(void* target, float value);

bool Filter_Compiler_Push_5(void* target, int type, const char* str)
{
    bool ok = false;
    switch (type)
    {
    case 2:
        Filter_Compiler_Push_4(target, str);
        ok = true;
        break;
    case 1:
    {
        int value;
        if (sscanf_s(str, &DAT_142c4c18c, &value) == 1)
        {
            Filter_Compiler_Push_2(target, value);
            ok = true;
        }
        break;
    }
    case 0:
    {
        float value;
        if (sscanf_s(str, &DAT_142c4c190, &value) == 1)
        {
            Filter_Compiler_Push_3(target, value);
            ok = true;
        }
        break;
    }
    }
    return ok;
}
}   // namespace f4m_14004f590

// @f4 0x14004f6f0
// BGSMod::Filter::Compiler<2048>::Run   bgsmod_filter.cpp:111
namespace f4m_14004f6f0 {
namespace BGSMod {
namespace Filter {
enum OP {
  FloatLiteral,
  IntLiteral,
  StringLiteral,
  And = 64,
  Or,
  Not,
  Open,
  Close,
  Equal = 128,
  NotEqual,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  Range,
  End = 255
};
enum ScanResult { Found, Empty, Invalid };
class Data {
public:
  unsigned uiLength;
  explicit Data(unsigned n) : uiLength(n) {}
};
template <class T, unsigned N> struct Stack {
  unsigned uiCount;
  T StackA[N];
  Stack() : uiCount(0) {}
  void Push(T op) {
    StackA[uiCount] = op;
    ++uiCount;
  }
  T Pop() { return StackA[--uiCount]; }
};
inline bool IsSpace(char c) { return c == ' ' || c == '\t'; }
inline ScanResult Scan(const char *source, char *dest, const char *&next) {
  ScanResult result = Empty;
  unsigned count = 0;
  if (source) {
    while (*source && IsSpace(*source))
      ++source;
    char c = *source++;
    while (c) {
      if (IsSpace(c))
        break;
      if ((c == '(' || c == ')') && count) {
        --source;
        break;
      }
      dest[count++] = c;
      result = Found;
      if (c == '(' || c == ')')
        break;
      c = *source++;
    }
  }
  dest[count] = 0;
  next = result == Found ? source : 0;
  return result;
}
inline OP LogicOp(const char *s) {
  if (!s[1])
    switch (*s) {
    case '!':
      return Not;
    case '&':
      return And;
    case '|':
      return Or;
    case '(':
      return Open;
    case ')':
      return Close;
    }
  return End;
}
inline OP CompareOp(const char *s) {
  switch (s[1]) {
  case 0:
    switch (s[0]) {
    case '<':
      return Less;
    case '=':
      return Equal;
    case '>':
      return Greater;
    }
    break;
  case '<':
    if (*s == '>')
      return Range;
    break;
  case '=':
    switch (*s) {
    case '<':
      return LessEqual;
    case '>':
      return GreaterEqual;
    }
    break;
  case '>':
    if (*s == '<')
      return NotEqual;
    break;
  }
  return End;
}
template <unsigned N> class Compiler {
  char pBuffer[N];
  unsigned uiLength;
  void Push(OP op) {
    if (uiLength < N) {
      *reinterpret_cast<short *>(pBuffer + uiLength) = static_cast<short>(op);
      uiLength += sizeof(short);
    }
  }
  bool Push(const char *);
  bool Push(OP, const char *);
  const char *ScanAndType(const char *, char *, OP &);
  void Flush(Stack<OP, 64> &logicStack) {
    while (logicStack.uiCount) {
      OP op = logicStack.Pop();
      if (op != Open && op != Close && op != End)
        Push(op);
      if (op != Not && op != Close)
        break;
    }
  }

public:
  const Data *Run(const char *apString);
};
// src: PC_PDB_2019 0x14004f6f0
template <> const Data *Compiler<2048>::Run(const char *apString) {
  Stack<OP, 64> logicStack;
  char opA[128], tmpA[128], operand0A[128], operand1A[128];
  ScanResult result;
  uiLength = 0;
  for (result = Scan(apString, operand0A, apString); result == Found;
       result = Scan(apString, operand0A, apString)) {
    OP logic = LogicOp(operand0A);
    if (logic != End) {
      logicStack.Push(logic);
      continue;
    }
    OP eoperand0Type;
    ScanAndType(operand0A, tmpA, eoperand0Type);
    if (eoperand0Type != StringLiteral)
      continue;
    result = Scan(apString, opA, apString);
    if (result != Found)
      continue;
    result = Scan(apString, operand1A, apString);
    if (result == Found) {
      OP op = CompareOp(opA);
      if (op == End)
        continue;
      Push(operand0A);
      OP scannedType;
      const char *next = ScanAndType(operand1A, tmpA, scannedType);
      OP eoperand1Type = scannedType;
      if (eoperand1Type == End)
        result = Invalid;
      else {
        Push(eoperand1Type, tmpA);
        if (op == Range) {
          if (next) {
            OP eoperand2Type;
            ScanAndType(apString, tmpA, eoperand2Type);
            if (eoperand1Type == eoperand2Type)
              Push(eoperand2Type, tmpA);
            else
              result = Invalid;
          } else
            result = Invalid;
        }
      }
      Push(op);
    }
    if (result != Invalid)
      Flush(logicStack);
  }
  if (result != Invalid)
    Flush(logicStack);
  if (uiLength) {
    unsigned length = uiLength;
    Data *data = new (MemoryManager::Instance().Allocate(
        sizeof(Data) + length, 0, false)) Data(length);
    memcpy_s(data + 1, data->uiLength, pBuffer, data->uiLength);
    return data;
  }
  return 0;
}
} // namespace Filter
} // namespace BGSMod
}   // namespace f4m_14004f6f0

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

// @f4 0x1400501b0
// BGSMod::Filter::Compiler<2048>::ScanAndType   bgsmod_filter.cpp:445
namespace f4m_1400501b0 {
// src: PC_PDB_2019 0x1400501b0

const char* __fastcall BGSMod_Filter_Compiler_ScanAndType(
    void* unused,
    const char* in,
    char* out,
    int32_t* state) {
    bool done = false;
    bool inQuotes = false;
    *state = 0xFF;
    do {
        char ch = *in++;
        switch (*state) {
        case 0:
            if (ch == '\0') {
                in = nullptr;
                done = true;
            } else if (ch == ',') {
                ch = '\0';
                done = true;
            } else if ((uint8_t)(ch - '0') > 9) {
                *state = 0xFF;
                ch = '\0';
                done = true;
            }
            break;
        case 1:
            if (ch == '\0') {
                in = nullptr;
                done = true;
            } else if (ch == ',') {
                ch = '\0';
                done = true;
            } else if (ch == '.') {
                *state = 0;
            } else if ((uint8_t)(ch - '0') > 9) {
                *state = 0xFF;
                ch = '\0';
                done = true;
            }
            break;
        case 2:
            if (inQuotes) {
                if (ch == '\0') {
                    *state = 0xFF;
                    done = true;
                } else if (ch == '"') {
                    inQuotes = false;
                    ch = '\0';
                    done = true;
                }
            } else if (ch == '\0') {
                in = nullptr;
                done = true;
            }
            break;
        case 0xFF:
            if (ch == '\0') {
                in = nullptr;
                done = true;
            } else if (ch == ',') {
                ch = '\0';
                done = true;
            } else if (ch == '-') {
                *state = 1;
            } else if ((uint8_t)(ch - '0') <= 9) {
                *state = 1;
            } else if (ch == '"') {
                *state = 2;
                inQuotes = true;
                continue;
            } else if ((ch == 'T' || ch == 't') && _strnicmp(in, "rue", 3) == 0) {
                ch = '1';
                *state = 1;
                in += 3;
            } else if ((ch == 'F' || ch == 'f') && _strnicmp(in, "alse", 4) == 0) {
                ch = '0';
                *state = 1;
                in += 4;
            } else {
                *state = 2;
            }
            break;
        }
        *out++ = ch;
    } while (!done);
    return (*state == 0xFF) ? nullptr : in;
}
}   // namespace f4m_1400501b0
