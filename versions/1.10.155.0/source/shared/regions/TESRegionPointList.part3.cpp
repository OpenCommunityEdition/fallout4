#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include <float.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140296f90
// TESRegionPointList::ScaleResult::Matches   tesregionpointlist.cpp:32
namespace f4m_140296fa0 {
extern float DAT_142c4b194;
extern bool TESRegionPoint_op_equals(void* a, void* b);

struct FloatRangeNode {
    int unk00;
    int unk04;
    float value08;
};

bool TESRegionPointList_ScaleResult_Matches(FloatRangeNode* self, void* other, float value)
{
    if (other == 0) {
        return false;
    }
    bool inRange;
    if (value > self->value08) {
        float diff = value - self->value08;
        inRange = !(diff >= DAT_142c4b194);
    } else {
        float diff = self->value08 - value;
        inRange = !(diff >= DAT_142c4b194);
    }
    if (inRange) {
        if (TESRegionPoint_op_equals(other, self)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140296fa0

// @f4 0x140296ff0
// TESRegionPointList::TESRegionPointList   tesregionpointlist.cpp:51
namespace f4m_140297000 {
struct S {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint8_t flag;
    char pad19[3];
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
};

S* TESRegionPointList_ctor(S* self, uint8_t v)
{
    self->flag = v;
    self->f2c = 0x400;
    self->f30 = 0;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    S* result = self;
    self->f20 = 0x7f7fffff;
    self->f1c = 0x7f7fffff;
    self->f28 = 0xff7fffff;
    self->f24 = 0xff7fffff;
    return result;
}
}   // namespace f4m_140297000

// @f4 0x140297030
// TESRegionPointList::~TESRegionPointList   tesregionpointlist.cpp:63
namespace f4m_140297040 {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned);

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	return DAT_1438cc980;
}

// src: reasoned - tears down the owner: clears it, frees the buffer at +0x10, then finishes the base teardown.
struct BufferOwner
{
	void TESRegionPointList_Clear();
	void BSSimpleList_dtor();
	void TESRegionPointList_dtor();

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	void*    buffer;  // 10
};

void BufferOwner::TESRegionPointList_dtor()
{
	TESRegionPointList_Clear();
	void* block = buffer;
	if (block)
		MemoryManager::GetSingleton().Deallocate(block, false);
	BSSimpleList_dtor();
}
}   // namespace f4m_140297040

// @f4 0x1402970a0
// TESRegionPointList::LoadPoints   tesregionpointlist.cpp:121
namespace f4m_1402970b0 {
class MemoryManager;
void *operator new[](unsigned __int64 aSize);
class NiPoint2 {
public:
  float x;
  float y;
};
class TESRegionPoint {
public:
  float x;
  float y;
};
class TESFile {
public:
  char pad0[0x2b8];
  unsigned int uiActualChunkSize;
  int GetTESChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
};
extern int TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData(TESFile *self, void *apData, unsigned int auiMaxSize);
extern TESRegionPoint *TESRegionPoint_ctor(void *self, const NiPoint2 *aPoint);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline int TESFile::GetTESChunk() { return TESFile_GetTESChunk(this); }
inline bool TESFile::GetChunkData(void *apData, unsigned int auiMaxSize) { return TESFile_GetChunkData(this, apData, auiMaxSize); }

typedef BSSimpleList<TESRegionPoint *> PointNode;

class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
  void *pLastScaleResult;
  bool bOwnsPointMemory;
  NiPoint2 Minimums;
  NiPoint2 Maximums;
  unsigned int iDistanceInsideAtMax;
  unsigned int iCount;
  bool LoadPoints(TESFile *apFile);
};

// src: PC_PDB_2019 0x1402970b0
bool TESRegionPointList::LoadPoints(TESFile *apFile) {
  if (!apFile || apFile->GetTESChunk() != 'DLPR')
    return false;
  unsigned int uiSize = apFile->uiActualChunkSize;
  unsigned int uiPoints = uiSize >> 3;
  if ((uiSize & 7) || !uiSize || !uiPoints)
    return false;
  NiPoint2 *pPoints = new NiPoint2[uiPoints];
  apFile->GetChunkData(pPoints, uiSize);
  iCount = 0;
  for (unsigned int i = 0; i < uiPoints; ++i) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState((char *)&DAT_1438cc980, &DAT_1438cce00);
    void *mem = MemoryManager_Allocate(&DAT_1438cc980, 8, 0, false);
    TESRegionPoint *pPoint;
    if (mem)
      pPoint = TESRegionPoint_ctor(mem, &pPoints[i]);
    else
      pPoint = 0;
    if (!(pPoint->x >= Minimums.x)) Minimums.x = pPoint->x;
    if (!(pPoint->y >= Minimums.y)) Minimums.y = pPoint->y;
    if (pPoint->x > Maximums.x) Maximums.x = pPoint->x;
    if (pPoint->y > Maximums.y) Maximums.y = pPoint->y;
    if (m_item) {
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((char *)&DAT_1438cc980, &DAT_1438cce00);
      PointNode *node = (PointNode *)MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
      PointNode *n;
      if (node) {
        TESRegionPoint *item = m_item;
        node->m_pkNext = 0;
        node->m_item = item;
        n = node;
      } else
        n = 0;
      n->m_pkNext = m_pkNext;
      m_pkNext = n;
    }
    ++iCount;
    m_item = pPoint;
  }
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState((char *)&DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(&DAT_1438cc980, pPoints, false);
  return true;
}
}   // namespace f4m_1402970b0

// @f4 0x1402972b0
// TESRegionPointList::GetDistanceInsideAtMax   tesregionpointlist.cpp:182
namespace f4m_1402972c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402972c0 {
    uint8_t unknown0[44];
    int value;
};

// Reads the value through argument 1.
int TESRegionPointList_GetDistanceInsideAtMax(Owner_1402972c0* p) { return p->value; }
}   // namespace f4m_1402972c0

// @f4 0x1402972c0
// TESRegionPointList::SetDistanceInsideAtMax   tesregionpointlist.cpp:190
namespace f4m_1402972d0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1402972d0 {
    uint8_t unknown0[44];
    int value;
};

// Stores the incoming value into the object's field.
void TESRegionPointList_SetDistanceInsideAtMax(Owner_1402972d0* p, int value) { p->value = value; }
}   // namespace f4m_1402972d0

// @f4 0x140297660
// TESRegionPointList::RemoveRPL   tesregionpointlist.cpp:309
namespace f4m_140297670 {
// src: PC_PDB_2019 0x140297670
struct NiPoint2{float x,y;};class TESRegionPoint{public:NiPoint2 Point;};
extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Heap DAT_1438cc980;
void BSSimpleList_RemoveAll(BSSimpleList<TESRegionPoint*>*,bool,bool);void op_delete(void*);
class TESRegionPointList:public BSSimpleList<TESRegionPoint*>{public:void*pLastScaleResult;bool bOwnsPointMemory;NiPoint2 Minimums,Maximums;unsigned iDistanceInsideAtMax,iCount;TESRegionPoint*TESRegionPointList_Find(TESRegionPoint*,float);bool RemoveRPL(TESRegionPoint*,float);};
bool TESRegionPointList::RemoveRPL(TESRegionPoint*apPoint,float afMaxDelta){if(!apPoint)return false;BSSimpleList<TESRegionPoint*>*found=this;while(found){if(found->m_item==apPoint)break;found=found->m_pkNext;}if(!found)apPoint=TESRegionPointList_Find(apPoint,afMaxDelta);if(!apPoint)return false;
BSSimpleList<TESRegionPoint*>*next=m_pkNext;if(next||m_item){BSSimpleList<TESRegionPoint*>*current=this;BSSimpleList<TESRegionPoint*>*previous=current;while(current){if(current->m_item==apPoint)break;previous=current;current=current->m_pkNext;}if(current){if(current==this){if(next){m_pkNext=next->m_pkNext;m_item=next->m_item;next->m_pkNext=0;BSSimpleList_RemoveAll(next,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(next,false);}else m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;BSSimpleList_RemoveAll(current,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(current,false);}}}
--iCount;if(bOwnsPointMemory)op_delete(apPoint);Minimums.x=Minimums.y=FLT_MAX;Maximums.x=Maximums.y=-FLT_MAX;return true;}
}   // namespace f4m_140297670

// @f4 0x1402977e0
// TESRegionPointList::Clear   tesregionpointlist.cpp:336
namespace f4m_1402977f0 {
extern "C" void BSSimpleList_RemoveAll(void* self, void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1402977f0 {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint8_t unk18;
    uint8_t unk19[3];
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    uint8_t unk2c[4];
    uint32_t unk30;
};

extern "C" void TESRegionPointList_Clear(Cls_1402977f0* self)
{
    if (self->unk30 > 0) {
        do {
            void* rdi = self->unk08;
            void* rsi = self->unk00;
            if (rdi != nullptr) {
                void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
                self->unk08 = rax;
                void* rax2 = *reinterpret_cast<void**>(rdi);
                self->unk00 = rax2;
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8) = nullptr;
                BSSimpleList_RemoveAll(rdi, nullptr, nullptr);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
            } else {
                self->unk00 = nullptr;
            }
            --self->unk30;
            if (rsi != nullptr && self->unk18 != 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, rsi, false);
            }
        } while (self->unk30 > 0);
    }
    self->unk30 = 0;
    self->unk20 = 3.402823466e+38f;
    self->unk1c = 3.402823466e+38f;
    self->unk28 = -3.402823466e+38f;
    self->unk24 = -3.402823466e+38f;
}
}   // namespace f4m_1402977f0

// @f4 0x140297ad0
// TESRegionPointList::RecalculateExtents   tesregionpointlist.cpp:552
namespace f4m_140297ae0 {
struct S {
    char pad00[0x1c];
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
};

void TESRegionPointList_RecalculateExtents(S* self)
{
    self->f20 = 0x7f7fffff;
    self->f1c = 0x7f7fffff;
    self->f28 = 0xff7fffff;
    self->f24 = 0xff7fffff;
}
}   // namespace f4m_140297ae0

// @f4 0x140297b00
// TESRegionPointList::GetMinX   tesregionpointlist.cpp:467
namespace f4m_140297b10 {
extern float DAT_142c48d68;

struct Node {
    float x;
    float y;
};

struct List {
    Node* data;
    List* next;
    char pad0c[0xc];
    float bound;
};

float TESRegionPointList_GetMinX(List* self)
{
    float m = DAT_142c48d68;
    float b = self->bound;
    if (!(b >= m))
        return b;
    List* it = self;
    while (it) {
        Node* n = it->data;
        if (!n)
            break;
        float v = n->x;
        if (!(v >= m))
            m = v;
        it = it->next;
    }
    return m;
}
}   // namespace f4m_140297b10

// @f4 0x140297b40
// TESRegionPointList::GetMaxX   tesregionpointlist.cpp:489
namespace f4m_140297b50 {
extern const float DAT_142c4b1f4;
// src: reasoned cached maximum over an optional chain of scalar entries.
float GetMaximumLinkedScalar(const void *owner) {
  const uint8_t *data = static_cast<const uint8_t *>(owner);
  float maximum = DAT_142c4b1f4;
  float cached = *reinterpret_cast<const float *>(data + 0x24);
  if (cached > maximum)
    return cached;
  while (data) {
    const float *value = *reinterpret_cast<const float *const *>(data);
    if (!value)
      break;
    if (*value > maximum)
      maximum = *value;
    data = *reinterpret_cast<const uint8_t *const *>(data + 8);
  }
  return maximum;
}
}   // namespace f4m_140297b50

// @f4 0x140297b80
// TESRegionPointList::GetMinY   tesregionpointlist.cpp:511
namespace f4m_140297b90 {
extern float DAT_142c48d68;

struct Node {
    float x;
    float y;
};

struct List {
    Node* data;
    List* next;
    char pad10[0x10];
    float bound;
};

float TESRegionPointList_GetMinY(List* self)
{
    float m = DAT_142c48d68;
    float b = self->bound;
    if (!(b >= m))
        return b;
    List* it = self;
    while (it) {
        Node* n = it->data;
        if (!n)
            break;
        float v = n->y;
        if (!(v >= m))
            m = v;
        it = it->next;
    }
    return m;
}
}   // namespace f4m_140297b90

// @f4 0x140297bc0
// TESRegionPointList::GetMaxY   tesregionpointlist.cpp:533
namespace f4m_140297bd0 {
extern float DAT_142c4b1f4;

struct Node
{
    uint8_t unknown000[4];
    float unknown004;
};

struct Object
{
    Node* unknown000;
    Object* unknown008;
    uint8_t unknown010[0x18];
    float unknown028;
};

float TESRegionPointList_GetMaxY(Object* object)
{
    float best = DAT_142c4b1f4;
    float value = object->unknown028;
    if (value > best)
        return value;
    Object* current = object;
    do
    {
        Node* node = current->unknown000;
        if (!node)
            break;
        float item = node->unknown004;
        if (item > best)
            best = item;
        current = current->unknown008;
    } while (current);
    return best;
}
}   // namespace f4m_140297bd0

// @f4 0x140297f60
// TESRegionPointList::Copy   tesregionpointlist.cpp:650
namespace f4m_140297f70 {
// TESRegionPointList::Copy  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct TESRegionPoint;

struct NiPoint2
{
    float x;
    float y;
};

struct TESRegionPointList
{
    TESRegionPoint* m_item;
    TESRegionPointList* m_pkNext;
    void* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

TESRegionPoint* TESRegionPoint_Copy(TESRegionPoint* apPoint, void* apUnused);
char TESRegionPointList_Add(TESRegionPointList* apList, TESRegionPoint* apPoint, float afMaxDelta);
void* MemoryManager_Allocate(void* apBuffer, int aSize, int aAlign, bool aZero);
void MemoryManager_Deallocate(void* apBuffer, void* apPtr, bool aZero);
void MemoryManager_UpdateInitState(void* apBuffer, void* apFence);

TESRegionPointList* TESRegionPointList_Copy(TESRegionPointList* apSource, TESRegionPointList* apCopyInto)
{
    TESRegionPointList* destination = apCopyInto;
    if (apCopyInto == nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        TESRegionPointList* allocated = (TESRegionPointList*)MemoryManager_Allocate(DAT_1438cc980, 0x38, 0, false);
        if (allocated != nullptr)
        {
            destination = allocated;
            bool ownsMemory = apSource->bOwnsPointMemory;
            destination->m_item = nullptr;
            destination->m_pkNext = nullptr;
            destination->iDistanceInsideAtMax = 0x400;
            destination->iCount = 0;
            destination->Minimums.y = FLT_MAX;
            destination->Minimums.x = FLT_MAX;
            destination->bOwnsPointMemory = ownsMemory;
            destination->Maximums.y = -FLT_MAX;
            destination->Maximums.x = -FLT_MAX;
            destination->pLastScaleResult = nullptr;
        }
        else
        {
            destination = nullptr;
        }
    }
    for (TESRegionPointList* current = apSource; current != nullptr; current = current->m_pkNext)
    {
        if (destination->bOwnsPointMemory)
        {
            TESRegionPoint* copied = TESRegionPoint_Copy(current->m_item, nullptr);
            if (!TESRegionPointList_Add(destination, copied, 0.0f))
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, copied, false);
            }
        }
        else
        {
            TESRegionPointList_Add(destination, current->m_item, 0.0f);
        }
    }
    return destination;
}
}   // namespace f4m_140297f70

// @f4 0x140298080
// TESRegionPointList::Validate   tesregionpointlist.cpp:682
namespace f4m_140298090 {
struct NiPoint2 {
    float x;
    float y;
};

class TESRegionPoint {
public:
    static bool LineSegmentsIntersect(const TESRegionPoint* apP1, const TESRegionPoint* apP2,
                                      const TESRegionPoint* apP3, const TESRegionPoint* apP4);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    struct ScaleResult;

    bool Validate(bool abMinPointsTest) const;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    uint32_t iDistanceInsideAtMax;
    uint32_t iCount;
};

// src: PC_PDB_2019 0x140298090
bool TESRegionPointList::Validate(bool abMinPointsTest) const {
    if (abMinPointsTest && iCount < 3) {
        goto fail;
    }

    if (iCount >= 4) {
        const BSSimpleList<TESRegionPoint*>* pNode1 = this;
        const BSSimpleList<TESRegionPoint*>* pNode2 = m_pkNext;
        while (pNode2) {
            const BSSimpleList<TESRegionPoint*>* pNode3 = pNode2->m_pkNext;
            if (!pNode3) {
                break;
            }
            const BSSimpleList<TESRegionPoint*>* pNode4 = pNode3->m_pkNext;
            bool bDone = false;
            do {
                if (!pNode4) {
                    if (pNode1 != this) {
                        pNode4 = this;
                        bDone = true;
                    } else {
                        bDone = true;
                    }
                }
                if (pNode1 && pNode2 && pNode3 && pNode4) {
                    if (TESRegionPoint::LineSegmentsIntersect(pNode1->m_item, pNode2->m_item, pNode3->m_item, pNode4->m_item)) {
                        goto fail;
                    }
                }
                pNode3 = pNode4;
                if (pNode4) {
                    pNode4 = pNode4->m_pkNext;
                }
            } while (!bDone);
            pNode1 = pNode2;
            pNode2 = pNode2->m_pkNext;
        }
    }

    return true;
fail:
    return false;
}
}   // namespace f4m_140298090

// @f4 0x140298150
// TESRegionPointList::CanAddBetweenPoints   tesregionpointlist.cpp:697
namespace f4m_140298160 {
class NiPoint2
{
public:
    float x;
    float y;
};

class TESRegionPoint
{
public:
    static bool PointLiesOnLine(const TESRegionPoint* apLineStart, const TESRegionPoint* apLineEnd, const TESRegionPoint* apPoint, float afDelta);

    NiPoint2 Point;
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*>
{
public:
    struct ScaleResult;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afDelta) const;
    bool CanAddBetweenPoints(const TESRegionPoint* apPoint, float afDelta) const;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140298160
bool TESRegionPointList::CanAddBetweenPoints(const TESRegionPoint* apPoint, float afDelta) const
{
    const BSSimpleList<TESRegionPoint*>* pIter = this;
    if (!apPoint || !(afDelta >= 0.0f) || Find(const_cast<TESRegionPoint*>(apPoint), afDelta))
        return false;
    while (pIter && pIter->m_item)
    {
        const BSSimpleList<TESRegionPoint*>* pNext = pIter->m_pkNext;
        if (pNext && pNext->m_item)
        {
            if (TESRegionPoint::PointLiesOnLine(pIter->m_item, pIter->m_pkNext->m_item, apPoint, afDelta))
                return true;
        }
        else
        {
            if (TESRegionPoint::PointLiesOnLine(pIter->m_item, m_item, apPoint, afDelta))
                return true;
        }
        pIter = pIter->m_pkNext;
    }
    return false;
}
}   // namespace f4m_140298160

// @f4 0x1402981f0
// TESRegionPointList::SelfIntersects   tesregionpointlist.cpp:730
namespace f4m_140298200 {
// addr: 0x140298200
// src: public PC_PDB_2019 0x140298200

struct TESRegionPoint;

bool TESRegionPoint_LineSegmentsIntersect(const TESRegionPoint* p1, const TESRegionPoint* p2,
                   const TESRegionPoint* p3, const TESRegionPoint* p4);

typedef BSSimpleList<TESRegionPoint*> PointNode;

class TESRegionPointList : public PointNode
{
public:
    bool SelfIntersects(bool abClosePolygon) const;

private:
    void* pLastScaleResult;
    bool bOwnsPointMemory;
    float Minimums[2];
    float Maximums[2];
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

bool TESRegionPointList::SelfIntersects(bool abClosePolygon) const
{
    if (iCount < 4)
        return false;

    PointNode* next = m_pkNext;
    PointNode* first = (PointNode*)this;

    while (next != nullptr)
    {
        PointNode* second = next->m_pkNext;
        if (second == nullptr)
            break;

        PointNode* third = second->m_pkNext;
        bool wrapped = false;

        do
        {
            if (third == nullptr)
            {
                if (abClosePolygon && first != (PointNode*)this)
                {
                    third = (PointNode*)this;
                    wrapped = true;
                }
                else
                {
                    wrapped = true;
                }
            }

            if (first != nullptr && second != nullptr && third != nullptr &&
                TESRegionPoint_LineSegmentsIntersect(first->m_item, next->m_item, second->m_item, third->m_item))
                return true;

            second = third;
            if (third != nullptr)
                third = third->m_pkNext;
        } while (!wrapped);

        first = next;
        next = next->m_pkNext;
    }

    return false;
}
}   // namespace f4m_140298200

// @f4 0x1402987f0
// TESRegionPointList::SegmentIntersects   tesregionpointlist.cpp:950
namespace f4m_140298800 {
class NiPoint2 {
public:
    float x, y;
};

class TESRegionPoint {
public:
    NiPoint2 position;

    static bool LineSegmentsIntersect(const TESRegionPoint* start, const TESRegionPoint* end,
        const TESRegionPoint* edgeStart, const TESRegionPoint* edgeEnd);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    bool SegmentIntersects(const TESRegionPoint* start, const TESRegionPoint* end) const;

private:
    struct CachedScale;
    CachedScale* cachedScale;
    bool ownsPoints;
    NiPoint2 min, max;
    unsigned int edgeFalloff;
    unsigned int pointCount;
};

// src: PC_PDB_2019 0x140298800
bool TESRegionPointList::SegmentIntersects(const TESRegionPoint* start, const TESRegionPoint* end) const
{
    if (!start || !end || pointCount < 3)
        return false;

    const BSSimpleList<TESRegionPoint*>* node = this;
    do {
        const BSSimpleList<TESRegionPoint*>* next = node->m_pkNext;
        if (!next)
            next = this;
        if (TESRegionPoint::LineSegmentsIntersect(start, end, node->m_item, next->m_item))
            return true;
        node = next;
    } while (node != this);
    return false;
}
}   // namespace f4m_140298800

// @f4 0x1402989d0
// <lambda_0e671296c02f687274e2de47bd3e9482>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402989e0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0e671296_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402989e0

// @f4 0x140298a50
// <lambda_e10049c86b9d4766c0b5fc9628913aad>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140298a60 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e10049c8_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140298a60

// @f4 0x140298ae0
// <lambda_e9d86f48fd1022ba11aa9c51245cb88f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140298af0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e9d86f48_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140298af0

// @f4 0x140298b30
// <lambda_e9d86f48fd1022ba11aa9c51245cb88f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140298b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e9d86f48(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140298b40

// @f4 0x140298bb0
// <lambda_9278667ee9a10238c51f2caf53e9a602>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140298bc0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_9278667e_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140298bc0

// @f4 0x140298bd0
// <lambda_9278667ee9a10238c51f2caf53e9a602>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140298be0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9278667e(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140298be0

// @f4 0x140298c30
// TESRegionPointList::ScaleResult::ScaleResult
namespace f4m_140298c40 {
void TESRegionPoint_ctor_2(void* apThis);

void* TESRegionPointList_ScaleResult_ctor(void* apThis)
{
	TESRegionPoint_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140298c40

// @f4 0x140298c50
// BSSimpleList<TESRegionPoint *>::~BSSimpleList<TESRegionPoint *>   bssimplelist.inl:40
namespace f4m_140298c60 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140298c60

// @f4 0x140298cf0
// BSSimpleList<TESRegionPoint *>::`scalar deleting destructor'
namespace f4m_140298d00 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140298d00 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140298d00* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls140298d00* Cls140298d00::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140298d00

// @f4 0x140298d50
// BSSimpleList<TESRegionPoint *>::AddHead   bssimplelist.inl:93
namespace f4m_140298d60 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140298d60

// @f4 0x140298df0
// TESRegionPointList::Find   tesregionpointlist.h:85
namespace f4m_140298e00 {
// TESRegionPointList_Find_2: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* TESRegionPointList_Find();

bool TESRegionPointList_Find_2()
{
    return TESRegionPointList_Find() != 0;
}
}   // namespace f4m_140298e00

// @f4 0x140298e80
// BSSimpleList<TESRegionPoint *>::Remove   bssimplelist.inl:125
namespace f4m_140298e90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140298e90

// @f4 0x140298fb0
// BSSimpleList<TESRegionPoint *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140298fc0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    void* value;
    ListNode* next;
};

typedef void (*ReleaseNode)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* head, ReleaseNode releaseNode, void* context)
{
    while (head->next)
    {
        ListNode* following = head->next->next;
        head->next->next = 0;
        if (releaseNode)
        {
            releaseNode(head->next, context);
        }
        else
        {
            ListNode* node = head->next;
            if (node)
            {
                BSSimpleList_RemoveAll(node, 0, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, node, false);
            }
        }
        head->next = following;
    }
    head->value = 0;
}
}   // namespace f4m_140298fc0

// @f4 0x140299080
// BSSimpleList<TESRegionPoint *>::RemoveHead   bssimplelist.inl:190
namespace f4m_140299090 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void BSSimpleList_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_RemoveAll(node, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_140299090

// @f4 0x1429bf780
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bf790 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bf790
