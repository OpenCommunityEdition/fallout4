#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <float.h>
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "NiRefObject.h"

// @f4 0x1410c36a0
// CombatBehaviorSequence::Update   combatbehaviorflowcontrol.cpp:28
namespace f4m_1410c36b0 {
// The behavior tree node a thread is currently running.
struct CombatBehaviorNodeInfo_1410c36b0 {
    char unk00[0x20];
    uint32_t childCount;
};

// src: PC_PDB_2019 0x1410c7be0
struct CombatBehaviorThread {
    void Ascend();  // src: PC_PDB_2019 0x1410c7be0

    char unk000[0x138];
    CombatBehaviorNodeInfo_1410c36b0* currentNode;
    char unk140[0x8];
    int32_t status;
};

// src: PC_PDB_2019 class CombatBehaviorNode
class CombatBehaviorNode {
};

// src: PC_PDB_2019 class CombatBehaviorSequence
class CombatBehaviorSequence : public CombatBehaviorNode {
public:
    void Update();

    unsigned int uiCurrentChild;
};

void CombatBehaviorThread_Descend(CombatBehaviorThread*, uint32_t);

// The behavior thread being updated on this thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410c36b0
void CombatBehaviorSequence::Update()
{
    CombatBehaviorNodeInfo_1410c36b0* node = CombatBehaviorController_pCurrentThread->currentNode;
    ++uiCurrentChild;
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->status != 1 && uiCurrentChild < node->childCount) {
        CombatBehaviorThread_Descend(thread, uiCurrentChild);
    } else {
        thread->Ascend();
    }
}
}   // namespace f4m_1410c36b0

// @f4 0x1410c3820
// ChildSelectorBase::ValidateChildren   combatbehaviorflowcontrol.cpp:69
namespace f4m_1410c3830 {
class Entry_1410c3830
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual const uint64_t* GetKey();      // 0x48
};

class Owner_1410c3830
{
public:
    bool ChildSelectorBase_ValidateChildren(const uint64_t* key);

    char pad00[0x18];
    Entry_1410c3830** data;             // 0x18
    uint32_t size;                      // 0x20
};

bool Owner_1410c3830::ChildSelectorBase_ValidateChildren(const uint64_t* key)
{
    bool result = true;
    for (uint32_t i = 0; i < size; ++i)
    {
        const uint64_t* p = data[i]->GetKey();
        if (*p != *key)
            result = false;
    }
    return result;
}
}   // namespace f4m_1410c3830

// @f4 0x1410c38c0
// PriorityChildSelector::SelectChild   combatbehaviorflowcontrol.cpp:102
namespace f4m_1410c38d0 {
// src: RTTI
class Candidate
{
public:
    virtual int Pad0() = 0;
    virtual int Pad1() = 0;
    virtual int Pad2() = 0;
    virtual int Pad3() = 0;
    virtual int Pad4() = 0;
    virtual int Pad5() = 0;
    virtual int Pad6() = 0;
    virtual int Pad7() = 0;
    virtual int Pad8() = 0;
    virtual int Pad9() = 0;
    virtual unsigned int GetScore() = 0;
};

struct CandidateList
{
    char pad[0x18];
    Candidate** items;
    unsigned int count;
};

int PriorityChildSelector_SelectChild(void* unused, CandidateList* list, unsigned int start)
{
    int best = 0;
    int bestIndex = -1;
    for (unsigned int i = start + 1; i < list->count; ++i)
    {
        Candidate* c = list->items[i];
        unsigned int score = c->GetScore();
        if (score > (unsigned int)best)
        {
            best = (int)score;
            bestIndex = (int)i;
            if (score == 100)
                break;
        }
    }
    return bestIndex;
}
}   // namespace f4m_1410c38d0

// @f4 0x1410c3ae0
// RandomChanceChildSelector::SaveGame   combatbehaviorflowcontrol.cpp:172
namespace f4m_1410c3af0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct Buffer_1402abb20 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void RandomChanceChildSelector_SaveGame(uint32_t* value, Buffer_1402abb20* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace f4m_1410c3af0

// @f4 0x1410c3d60
// WeightedRandomChildSelector::SaveGame   combatbehaviorflowcontrol.cpp:242
namespace f4m_1410c3d70 {
class ByteWriter_1410c3d70
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(ByteWriter_1410c3d70* writer, uint32_t newCapacity);

// Appends a 32-bit value, growing the buffer when it is full.
void WeightedRandomChildSelector_SaveGame(const uint32_t* value, ByteWriter_1410c3d70* writer)
{
    uint32_t v = *value;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(uint32_t*)&writer->data[writer->size] = v;
    writer->size = newSize;
}
}   // namespace f4m_1410c3d70

// @f4 0x1410c3e00
// ValueChildSelector::SelectChild   combatbehaviorflowcontrol.cpp:267
namespace f4m_1410c3e10 {
// An indexed entry whose compared value is exposed through its virtual table.
struct SearchEntry {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual uint32_t getValue() = 0;
};

// The searched collection: a virtual table, a pointer to the entry array and a count.
struct SearchList {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual uint32_t getTarget() = 0;

    char reserved[0x10];
    SearchEntry** entries;
    uint32_t count;
};

// Returns the first index after `start` whose entry matches the list's target value.
int ValueChildSelector_SelectChild(void*, SearchList* list, uint32_t start) {
    uint32_t target = list->getTarget();
    for (uint32_t i = start + 1; i < list->count; ++i) {
        if (list->entries[i]->getValue() == target)
            return i;
    }
    return -1;
}
}   // namespace f4m_1410c3e10

// @f4 0x1410c3e80
// ValueChildSelector::Validate   combatbehaviorflowcontrol.cpp:292
namespace f4m_1410c3e90 {
extern "C" BSFixedString* CombatBehaviorTreeValueNode_GetClassType();

struct CombatBehaviorTreeNode
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual BSFixedString* GetType() = 0;

    unsigned char pad0[0x10];
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;
};

// ValueChildSelector::Validate  // src: PDB 1.10.155
bool ValueChildSelector_Validate(CombatBehaviorTreeNode* node)
{
    bool bValid = true;
    bool bNodeTypeValid = bValid;
    const BSFixedString* pValueType = CombatBehaviorTreeValueNode_GetClassType();
    if (node->GetType()->pData != pValueType->pData)
        bNodeTypeValid = false;

    const BSFixedString* pChildType = CombatBehaviorTreeValueNode_GetClassType();
    bool bChildrenValid = bValid;
    unsigned int index = 0;

    if (node->uiChildCount > 0)
    {
        do
        {
            CombatBehaviorTreeNode* child = node->pChildArray[index];
            if (child->GetType()->pData != pChildType->pData)
                bChildrenValid = false;
            ++index;
        } while (index < node->uiChildCount);

        bool result = bNodeTypeValid;
        if (!bChildrenValid)
            result = false;
        return result;
    }
    return bNodeTypeValid;
}
}   // namespace f4m_1410c3e90

// @f4 0x1410c3f40
// ConditionalChildSelector::SelectChild   combatbehaviorflowcontrol.cpp:314
namespace f4m_1410c3f50 {
// src: PC_PDB_2019 0x1410c3f50
class CombatBehaviorTreeNode {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual int Validate() const;

    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;
};
class ChildSelectorBase {};
class ConditionalChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(CombatBehaviorTreeNode const* apNode, unsigned int auiCurrentChild) const;
};

unsigned int ConditionalChildSelector::SelectChild(CombatBehaviorTreeNode const* apNode, unsigned int auiCurrentChild) const
{
    unsigned int uiResult = 0xFFFFFFFF;
    for (unsigned int i = auiCurrentChild + 1; i < apNode->uiChildCount; ++i) {
        if (apNode->pChildArray[i]->Validate()) {
            uiResult = i;
            break;
        }
    }
    return uiResult;
}
}   // namespace f4m_1410c3f50

// @f4 0x1410c3fd0
// IndexChildSelector::SelectChild   combatbehaviorflowcontrol.cpp:345
namespace f4m_1410c3fe0 {
// IndexChildSelector_SelectChild: calls virtual function 10 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_1410c3fe0 {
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
    virtual void Unk0A();  // 50
};

struct Object_1410c3fe0 {
    uint64_t unk00;  // 00

    void IndexChildSelector_SelectChild(Inner_1410c3fe0* a_object);
};

void Object_1410c3fe0::IndexChildSelector_SelectChild(Inner_1410c3fe0* a_object)
{
    a_object->Unk0A();
}
}   // namespace f4m_1410c3fe0

// @f4 0x1410c3fe0
// IndexChildSelector::Validate   combatbehaviorflowcontrol.cpp:355
namespace f4m_1410c3ff0 {
struct Value
{
    uint64_t unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual Value* unknown048();
};

Value* CombatBehaviorTreeValueNode_GetClassType(Object* object);

bool IndexChildSelector_Validate(Object* object)
{
    bool result = true;
    Value* expected = CombatBehaviorTreeValueNode_GetClassType(object);
    Value* actual = object->unknown048();
    if (actual->unknown000 != expected->unknown000)
        result = false;
    return result;
}
}   // namespace f4m_1410c3ff0

// @f4 0x1410c4030
// RandomChoiceChildSelector::SelectChild   combatbehaviorflowcontrol.cpp:373
namespace f4m_1410c4040 {
extern "C" float BSRandom_Float0To1();

// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
typedef float (*VFunc)(void* self);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[8];
};

// src: reasoned name — compares the object's value with the global one.
int RandomChoiceChildSelector_SelectChild(Self* self, Object* object)
{
    float a = ((VFunc*)*(void***)object)[10](object);
    float b = BSRandom_Float0To1();
    return a >= b;
}
}   // namespace f4m_1410c4040

// @f4 0x1410c4070
// RandomChoiceChildSelector::Validate   combatbehaviorflowcontrol.cpp:384
namespace f4m_1410c4080 {
struct Match
{
    uint64_t unknown000;
};

struct ObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual Match* unknown048();
};

struct Object : ObjectBase
{
    uint8_t unknown008[0x18];
    uint32_t unknown020;
};

Match* CombatBehaviorTreeValueNode_GetClassType_2(Object* object);

bool RandomChoiceChildSelector_Validate(Object* object)
{
    bool result = true;
    Match* other = CombatBehaviorTreeValueNode_GetClassType_2(object);
    Match* match = object->unknown048();
    if (match->unknown000 != other->unknown000)
        result = false;
    if (object->unknown020 != 2)
        result = false;
    return result;
}
}   // namespace f4m_1410c4080

// @f4 0x1410c4140
// CombatBehaviorParallel::~CombatBehaviorParallel   combatbehaviorflowcontrol.cpp:421
namespace f4m_1410c4150 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* block, int mode);
void CombatBehaviorThread_dtor(void* item);
void BSTArrayBase_dtor(void* allocator);
void BSTArrayHeapAllocator_dtor(void* array);

struct Array_1410c4150
{
    void** data;       
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t size;     
    uint32_t unk14;
};

void CombatBehaviorParallel_dtor(Array_1410c4150* array)
{
    for (uint32_t i = 0; i < array->size; ++i)
    {
        void* item = array->data[i];
        if (item)
        {
            CombatBehaviorThread_dtor(item);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, item, 0);
        }
    }

    if (array->data)
    {
        ((BSTArrayHeapAllocator*)array)->Deallocate();
        array->size = 0;
    }

    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_1410c4150

// @f4 0x1410c41f0
// CombatBehaviorParallel::Enter   combatbehaviorflowcontrol.cpp:429
namespace f4m_1410c4200 {
class CombatBehavior;
class CombatBehaviorThread;
void CombatBehaviorParallel_Enter(uint8_t *self);
class CombatBehavior {
    friend void CombatBehaviorParallel_Enter(uint8_t *self);
protected:
    CombatBehaviorThread * CreateChildThread(unsigned int, bool) const;
};

extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c4a948;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorController_AddThreads(uint8_t *, uint8_t *);
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);
bool BSTArrayBase_SetAllocSize(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);

inline uint32_t acc_8_1(uint8_t *r) { return *(uint32_t *)(r + 8); }

void CombatBehaviorParallel_Enter(uint8_t *self)
{
    uint32_t *v1;
    uint64_t *v2;
    int64_t v3;
    uint32_t v4;
    uint8_t *v5;
    uint32_t v6;
    struct { uint8_t **f0; uint8_t *f1; } m_s38;

    v3 = *(int64_t *)(CombatBehaviorController_pCurrentThread + 0x138);
    v6 = *(int *)(self + 0x10) + *(int *)(v3 + 0x20);
    if (v6 > *(uint32_t *)(self + 8)) {
        m_s38.f0 = (uint8_t **)(&DAT_142c4a948);
        m_s38.f1 = self;
        BSTArrayBase_SetAllocSize((uint8_t *)(self + 0x10),(uint8_t *)&m_s38.f0,*(uint32_t *)(self + 8), v6,8);
    }
    for (v6 = 0; v6 < *(uint32_t *)(v3 + 0x20); v6 = v6 + 1) {
        v5 = ((uint8_t *)(((CombatBehavior *)((uint8_t *)self))->CreateChildThread(v6, false)));
        m_s38.f0 = (uint8_t **)(&DAT_142c4a948);
        m_s38.f1 = self;
        v4 = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x10),(uint8_t *)&m_s38.f0, acc_8_1((uint8_t *)(self)),8);
        m_s38.f0 = (uint8_t **)(&DAT_142c496c8);
        if ((v4 != 0xffffffff) && (v2 = (uint64_t *)(*(int64_t *)self + (uint64_t)v4 * 8), v2 != (uint64_t *)0x0)) {
            *v2 = (uint64_t)(v5);
        }
    }
    v3 = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_AddThreads(*(uint8_t **)(v3 + 0x158), (uint8_t *)self);
    v1 = (uint32_t *)(v3 + 0x150);
    *v1 = *v1 | 1;
    return;
}
}   // namespace f4m_1410c4200

// @f4 0x1410c4320
// CombatBehaviorParallel::Update   combatbehaviorflowcontrol.cpp:447
namespace f4m_1410c4330 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

class CombatBehaviorThread {
public:
  ~CombatBehaviorThread();
  void SetFailed(bool abFailed);
  void Ascend();
  void Abort();
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
  char pad000[0x138];
  void *pCurrentNode;
  char pad140[0x8];
  int eStatus;
  char pad14c[0x4];
  unsigned uiFlags;
};

extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const { return empty() ? 0 : entries(); }
  T *end() const { return empty() ? 0 : entries() + size; }
  T &operator[](unsigned i) const { return entries()[i]; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

template <class T> struct CombatFlagsT {
  T flags;
  void Set(T f) { flags |= f; }
};

class CombatBehaviorNode {};

class CombatBehaviorParallel : public CombatBehaviorNode {
public:
  void Update();
  BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ChildThreadArray;
  CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1410c4330
void CombatBehaviorParallel::Update() {
  for (CombatBehaviorThread **it = ChildThreadArray.begin();
       it != ChildThreadArray.end();) {
    CombatBehaviorThread *pThread = *it;
    if (!pThread->pCurrentNode) {
      if (pThread->eStatus == 1)
        CombatBehaviorController_pCurrentThread->SetFailed(true);
      delete pThread;
      it = ChildThreadArray.erase(it);
    } else {
      ++it;
    }
  }
  if (ChildThreadArray.empty()) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else {
    if (Flags.flags >= 0 &&
        (CombatBehaviorController_pCurrentThread->eStatus == 1 || !(Flags.flags & 1))) {
      Flags.Set(0x80000000);
      for (int i = ChildThreadArray.size - 1; i >= 0; --i)
        ChildThreadArray[i]->Abort();
    }
    CombatBehaviorController_pCurrentThread->uiFlags |= 1;
  }
}
}   // namespace f4m_1410c4330

// @f4 0x1410c4510
// CombatBehaviorParallel::Abort   combatbehaviorflowcontrol.cpp:490
namespace f4m_1410c4520 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

class CombatBehaviorThread {
public:
  ~CombatBehaviorThread();
  void Ascend();
  void Abort();
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
  char pad000[0x138];
  void *pCurrentNode;
  char pad140[0x8];
  int eStatus;
  char pad14c[0x4];
  unsigned uiFlags;
};

extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const { return empty() ? 0 : entries(); }
  T *end() const { return empty() ? 0 : entries() + size; }
  T &operator[](unsigned i) const { return entries()[i]; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

template <class T> struct CombatFlagsT {
  T flags;
  void Set(T f) { flags |= f; }
};

class CombatBehaviorNode {};

class CombatBehaviorParallel : public CombatBehaviorNode {
public:
  void Abort();
  BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ChildThreadArray;
  CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1410c4520
void CombatBehaviorParallel::Abort() {
  for (CombatBehaviorThread **it = ChildThreadArray.begin();
       it != ChildThreadArray.end();) {
    CombatBehaviorThread *pThread = *it;
    if (!pThread->pCurrentNode) {
      delete pThread;
      it = ChildThreadArray.erase(it);
    } else {
      ++it;
    }
  }
  if (ChildThreadArray.empty()) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else if (Flags.flags >= 0) {
    Flags.Set(0x80000000);
    for (int i = ChildThreadArray.size - 1; i >= 0; --i)
      ChildThreadArray[i]->Abort();
    CombatBehaviorController_pCurrentThread->uiFlags |= 1;
  }
}
}   // namespace f4m_1410c4520

// @f4 0x1410c4740
// CombatBehaviorParallel::LoadGame   combatbehaviorflowcontrol.cpp:546
namespace f4m_1410c4750 {
class CombatBehaviorController;
class CombatBehaviorTreeNode;

// src: PC_PDB_2019 0x140d06dc0
class BGSLoadGameBuffer
{
public:
    unsigned int LoadVariableSizedValue();
};

// src: PC_PDB_2019 0x1410c4750
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 0x1408ab020
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);

private:
    T flags;  // src: reasoned from the flag value type
};

// src: PC_PDB_2019 0x1410c7710
class CombatBehaviorThread
{
public:
    CombatBehaviorThread(CombatBehaviorController* controller, CombatBehaviorThread* parent) throw();  // Q14: The constructor runs without an exception cleanup.

    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    void Descend(const CombatBehaviorTreeNode* node);
    static void Load(BGSLoadFormBuffer* buffer, CombatBehaviorThread* thread);

    // src: reasoned from the accessed members and the allocation size
    std::aligned_storage<0x138, 8>::type executionState;
    const CombatBehaviorTreeNode* currentNode;  // src: the node passed to Descend
    std::aligned_storage<0x18, 8>::type nodeState;
    CombatBehaviorController* controller;  // src: constructor parameter type
    std::aligned_storage<0x38, 8>::type threadState;
};

// src: PC_PDB_2019 0x1410c3480
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int count);

    T& operator[](size_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // src: reasoned from its use as the parent thread

class CombatBehaviorParallel
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ChildThreadArray;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1410c4750
void CombatBehaviorParallel::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Flags.LoadGame(apLoadGameBuffer);
    CombatBehaviorThread* parent = CombatBehaviorController_pCurrentThread;
    unsigned int childCount = apLoadGameBuffer->LoadVariableSizedValue();
    ChildThreadArray.SetSize(childCount);

    for (unsigned int childIndex = 0; childIndex < childCount; ++childIndex)
    {
        CombatBehaviorThread*& child = ChildThreadArray[childIndex];
        child = new CombatBehaviorThread(parent->controller, parent);
        child->Descend(parent->currentNode);
        CombatBehaviorThread::Load(apLoadGameBuffer, child);
    }
}
}   // namespace f4m_1410c4750

// @f4 0x1410c4840
// CombatBehaviorSpawnParallel::Enter   combatbehaviorflowcontrol.cpp:562
namespace f4m_1410c4850 {
class CombatBehavior;
class CombatBehaviorSpawnParallel;
class CombatBehaviorThread;
class CombatBehavior {
    friend class CombatBehaviorSpawnParallel;
protected:
    CombatBehaviorThread * CreateChildThread(unsigned int, bool) const;
};
class CombatBehaviorSpawnParallel {
public:
    void Enter();
};

extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c4a948;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorController_AddThreads(uint8_t *, uint8_t *);
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);

inline uint32_t acc_8_0(uint8_t *r) { return *(uint32_t *)(r + 8); }

// src: PC_PDB_2019 0x1410c4850
void CombatBehaviorSpawnParallel::Enter()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t *v1;
    uint64_t *v2;
    int64_t v3;
    uint32_t v4;
    uint8_t *v5;
    uint32_t v6;
    uint32_t v8;
    struct { uint8_t **f0; uint8_t *f1; } m_s38;

    v3 = *(int64_t *)(CombatBehaviorController_pCurrentThread + 0x138);
    for (v8 = 0; v8 < *(uint32_t *)(self + 0x20); v8 = v8 + 1) {
        for (v6 = 0; v6 < *(uint32_t *)(v3 + 0x20); v6 = v6 + 1) {
            v5 = ((uint8_t *)(((CombatBehavior *)((uint8_t *)self))->CreateChildThread(v6, false)));
            m_s38.f0 = (uint8_t **)(&DAT_142c4a948);
            m_s38.f1 = self;
            v4 = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x10),(uint8_t *)&m_s38.f0, acc_8_0((uint8_t *)(self)),8);
            m_s38.f0 = (uint8_t **)(&DAT_142c496c8);
            if ((v4 != 0xffffffff) && (v2 = (uint64_t *)(*(int64_t *)self + (uint64_t)v4 * 8), v2 != (uint64_t *)0x0)) {
                *v2 = (uint64_t)(v5);
            }
        }
    }
    v3 = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_AddThreads(*(uint8_t **)(v3 + 0x158), (uint8_t *)self);
    v1 = (uint32_t *)(v3 + 0x150);
    *v1 = *v1 | 1;
    return;
}
}   // namespace f4m_1410c4850

// @f4 0x1410c4950
// CombatBehaviorSpawnParallel::SaveGame   combatbehaviorflowcontrol.cpp:583
namespace f4m_1410c4960 {
extern "C" void CombatBehaviorParallel_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Cls_1410c4960 {
    uint8_t unk00[0x20];
    uint32_t field20;
};

struct Buf_1410c4960 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatBehaviorSpawnParallel_SaveGame(Cls_1410c4960* self, Buf_1410c4960* buf)
{
    CombatBehaviorParallel_SaveGame(self);
    uint32_t value = self->field20;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    *reinterpret_cast<uint32_t*>(buf->data + buf->size) = value;
    buf->size = newSize;
}
}   // namespace f4m_1410c4960

// @f4 0x1410c49f0
// CombatBehaviorDynamicConditionalNode::CombatBehaviorDynamicConditionalNode   combatbehaviorflowcontrol.cpp:602
namespace f4m_1410c4a00 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	float f8;
	float fc;
};

extern float AITimer_fTimer;

Object* CombatBehaviorDynamicConditionalNode_ctor(Object* apThis, float afArg1)
{
	apThis->u0 = 0;
	float v0 = AITimer_fTimer;
	apThis->f8 = v0;
	apThis->fc = afArg1;
	return apThis;
}
}   // namespace f4m_1410c4a00

// @f4 0x1410c4a80
// CombatBehaviorDynamicConditionalNode::Enter   combatbehaviorflowcontrol.cpp:613
namespace f4m_1410c4a90 {
// src: PDB 1.10.155
struct CombatBehaviorTreeNode;

// src: PDB 1.10.155
struct CombatBehaviorTreeNodeVTable
{
    char pad0[0x50];
    int (__fastcall* isActive)(const CombatBehaviorTreeNode* node);
};

// src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    CombatBehaviorTreeNodeVTable* vtable;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x138];
    CombatBehaviorTreeNode* pCurrentNode;
};

// src: PDB 1.10.155
struct CombatBehaviorDynamicConditionalNode
{
    CombatBehaviorThread* pChildThread;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern CombatBehaviorThread* __fastcall CombatBehavior_CreateChildThread(CombatBehaviorDynamicConditionalNode* self, int childType, bool immediate);
extern void __fastcall CombatBehaviorThread_SetFailed(CombatBehaviorThread* thread, bool failed);
extern void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

void __fastcall CombatBehaviorDynamicConditionalNode_Enter(CombatBehaviorDynamicConditionalNode* self) // src: PDB 1.10.155 (CombatBehaviorDynamicConditionalNode::Enter)
{
    if (CombatBehaviorController_pCurrentThread->pCurrentNode->vtable->isActive(CombatBehaviorController_pCurrentThread->pCurrentNode))
    {
        self->pChildThread = CombatBehavior_CreateChildThread(self, 0, true);
    }
    else
    {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(thread, true);
        CombatBehaviorThread_Ascend(thread);
    }
}
}   // namespace f4m_1410c4a90

// @f4 0x1410c4b00
// CombatBehaviorDynamicConditionalNode::Update   combatbehaviorflowcontrol.cpp:624
namespace f4m_1410c4b10 {
class CombatBehaviorCondition
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int Evaluate();
};

class CombatBehaviorThread
{
public:
    uint8_t m_kPad[0x138];
    CombatBehaviorCondition* pCondition;
    uint8_t m_kPad140[8];
    unsigned int uiState;
    unsigned int uiPad14C;
    unsigned int uiFlags;

    void Ascend();
    void Abort();
    void SetFailed(bool abFailed);
};

extern float AITimer_fTimer;
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct AITimer
{
    float fStart;
    float fDuration;

    bool HasElapsed() const { return AITimer_fTimer - fStart >= fDuration; }

    void Start(float afDuration)
    {
        fStart = AITimer_fTimer;
        fDuration = afDuration;
    }
};

class CombatBehaviorDynamicConditionalNode
{
public:
    CombatBehaviorThread* pChildThread;
    AITimer UpdateTimer;

    void Update();
};

// src: PC_PDB_2019 0x1410c4b10
void CombatBehaviorDynamicConditionalNode::Update()
{
    if (!pChildThread->pCondition)
    {
        unsigned int uiState = pChildThread->uiState;
        if (uiState - 1 > 1)
        {
            CombatBehaviorController_pCurrentThread->Ascend();
            return;
        }
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }

    if (UpdateTimer.HasElapsed())
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        if (!pThread->pCondition->Evaluate())
        {
            pChildThread->Abort();
            CombatBehaviorController_pCurrentThread->uiFlags |= 1;
        }
        UpdateTimer.Start(UpdateTimer.fDuration);
    }
}
}   // namespace f4m_1410c4b10

// @f4 0x1410c4c00
// CombatBehaviorDynamicConditionalNode::Abort   combatbehaviorflowcontrol.cpp:649
namespace f4m_1410c4c10 {
// src: reasoned (stand-in layouts)
class CombatBehaviorThread {
public:
    char pad[0x138];
    void* pChild;
    char pad2[0x150 - 0x140];
    uint32_t uiFlags;
    void Ascend();
    void Abort();
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorDynamicConditionalNode {
public:
    CombatBehaviorThread* pChildThread;
    void Abort();
};

// src: PC_PDB_2019 0x1410c4c10
void CombatBehaviorDynamicConditionalNode::Abort() {
    if (!pChildThread->pChild) {
        CombatBehaviorController_pCurrentThread->Ascend();
    } else {
        pChildThread->Abort();
        CombatBehaviorController_pCurrentThread->uiFlags |= 1;
    }
}
}   // namespace f4m_1410c4c10

// @f4 0x1410c4cb0
// CombatBehaviorDynamicConditionalNode::LoadGame   combatbehaviorflowcontrol.cpp:683
namespace f4m_1410c4cc0 {
struct Object;
struct Type_146a8c8f0;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

struct Type_146a8c8f0
{
	char pad00[0x138];
	unsigned __int64 u138;
	char pad140[0x18];
	unsigned __int64 u158;
};

extern unsigned int DAT_1438cce00;
extern __declspec(thread) Type_146a8c8f0* CombatBehaviorController_pCurrentThread;
extern MemoryManager DAT_1438cc980;
void AITimer_LoadGame(void*);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 CombatBehaviorThread_ctor(unsigned __int64, unsigned __int64, Type_146a8c8f0*);
void CombatBehaviorThread_Descend_2(unsigned __int64, unsigned __int64);
void CombatBehaviorThread_Load(unsigned __int64, unsigned __int64);

void CombatBehaviorDynamicConditionalNode_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	AITimer_LoadGame(&apThis->k8);
	Type_146a8c8f0* v0 = (Type_146a8c8f0*)CombatBehaviorController_pCurrentThread;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x198, 0, false);
	unsigned __int64 v1;
	v1 = r2;
	if (r2)
	{
	unsigned __int64 r3 = CombatBehaviorThread_ctor(r2, v0->u158, v0);
	v1 = r3;
	}
	apThis->u0 = v1;
	CombatBehaviorThread_Descend_2(v1, v0->u138);
	CombatBehaviorThread_Load(auiArg1, apThis->u0);
}
}   // namespace f4m_1410c4cc0

// @f4 0x1410c4d70
// CombatBehaviorDynamicConditionalNode::Validate   combatbehaviorflowcontrol.cpp:698
namespace f4m_1410c4d80 {
struct BaseV48 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void** v48();
};

extern bool CombatBehaviorBranch_Validate(BaseV48* self);
extern void** CombatBehaviorTreeValueNode_GetClassType();

bool check_v48(BaseV48* self) {
    bool ok = CombatBehaviorBranch_Validate(self);
    if (ok) {
        void** p = CombatBehaviorTreeValueNode_GetClassType();
        if (*self->v48() != *p) {
            ok = false;
        }
    }
    return ok;
}
}   // namespace f4m_1410c4d80

// @f4 0x1410c4f00
// CombatBehaviorRepeat::SaveGame   combatbehaviorflowcontrol.cpp:745
namespace f4m_1410c4f10 {
struct SaveBuffer
{
    void* unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t required);

    template <class T>
    void WriteValue(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }
};

struct SavedState
{
    void AITimer_SaveGame(SaveBuffer* buffer);
};

struct SavedBase
{
    uint32_t unk00;

    void CombatFlagsT_SaveGame(SaveBuffer* buffer);
};

struct SavedValue : SavedBase
{
    float unk04;
    SavedState unk08;

    void CombatBehaviorRepeat_SaveGame(SaveBuffer* buffer);
};

void SavedValue::CombatBehaviorRepeat_SaveGame(SaveBuffer* buffer)
{
    CombatFlagsT_SaveGame(buffer);
    buffer->WriteValue(unk04);
    unk08.AITimer_SaveGame(buffer);
}
}   // namespace f4m_1410c4f10

// @f4 0x1410c4fc0
// CombatBehaviorWaitForCondition::Update   combatbehaviorflowcontrol.cpp:777
namespace f4m_1410c4fd0 {
// The thread-local holder slot at .tls offset 0x8f0.  src: data in the executable
extern "C" { extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[]; }

// The queue advance.  src: traced callee
extern "C" void CombatBehaviorThread_Ascend(void* p);

// The sub-object's virtual table; slot 10 is the predicate.  src: reasoned name
struct SubVTable {
    void* m_pad000[10];
    int (*m_pMethod10)(void* self);   // +0x50
};

// The sub-object.  src: reasoned name
struct SubObject {
    SubVTable* m_pVTable;   // +0x00
};

// The holder.  src: reasoned name
struct Holder {
    uint8_t m_pad000[0x138];
    SubObject* m_pSub;   // +0x138
};

// Advances the holder's queue when its sub-object predicate passes.  src: reasoned name
void CombatBehaviorWaitForCondition_Update()
{
    Holder* h = *(Holder**)CombatBehaviorController_pCurrentThread;

    if (h->m_pSub->m_pVTable->m_pMethod10(h->m_pSub))
        CombatBehaviorThread_Ascend(*(Holder**)CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410c4fd0

// @f4 0x1410c5050
// CombatBehaviorIdle::CombatBehaviorIdle   combatbehaviorflowcontrol.cpp:795
namespace f4m_1410c5060 {
extern float AITimer_fTimer;

struct Range
{
    float minimum;
    float maximum;

    Range() : minimum(-FLT_MAX), maximum(-FLT_MAX)
    {
    }

    Range* CombatBehaviorIdle_ctor(float maximumValue);
};

Range* Range::CombatBehaviorIdle_ctor(float maximumValue)
{
    this->Range::Range();
    const float minimumValue = AITimer_fTimer;
    maximum = maximumValue;
    minimum = minimumValue;
    return this;
}
}   // namespace f4m_1410c5060

// @f4 0x1410c50e0
// CombatBehaviorPause::Enter   combatbehaviorflowcontrol.cpp:837
namespace f4m_1410c50f0 {
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorPause_Enter(void)

{
  uint32_t *destination1;
  destination1 = (uint32_t *)(CombatBehaviorController_pCurrentThread
                   + 0x150);
  *destination1 = *destination1 | 1;
  return;
}
}   // namespace f4m_1410c50f0

// @f4 0x142abbb40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abbb50 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142abbb50

// @f4 0x142abbb70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abbb80 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abbb80

// @f4 0x142beb3c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb3d0 {
// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'  // src: PDB 1.10.155

// One past the end of the 2^21-entry handle table cleared here.  // src: PDB 1.10.155
extern unsigned char DAT_1458cd038[];

// Handle table object with the reference count and the release slot.  // src: PDB 1.10.155
struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: F4SE
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

struct HandleEntry  // src: PDB 1.10.155
{
    BSHandleRefObject* pObject;  // src: PDB 1.10.155
    unsigned __int64 uiUnused;
};

// Drops the table's reference to every live handle, newest entry first.
void destroy_HandleEntries()
{
    int index = 0x1FFFFF;
    HandleEntry* pEntry = reinterpret_cast<HandleEntry*>(DAT_1458cd038);
    do
    {
        --pEntry;
        BSHandleRefObject* pObject = pEntry->pObject;
        if (pObject != nullptr && (_InterlockedDecrement(&pObject->m_uiRefCount) & 0x3FF) == 0)
            pObject->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142beb3d0
