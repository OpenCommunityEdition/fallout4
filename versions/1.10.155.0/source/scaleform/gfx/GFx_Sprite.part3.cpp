#include "f4_common.h"


// @f4 0x14226c680
// Scaleform::GFx::Sprite::GotoFrame   gfx_sprite.cpp:1125
namespace f4m_14226c690 {
namespace Scaleform {
namespace GFx {
class Sprite;
class MovieImpl {
public:
  struct Methods {
    void *earlier[48];
    void *(*GetHeap)(MovieImpl *);
  } *methods;
  char movieData[56];
  void *heap;
};
struct RootNode {
  char state[16];
  MovieImpl *pMovie;
};
struct AvmSprite {
  struct Methods {
    void *base[27];
    void (*onFrame)(AvmSprite *, unsigned);
  } *methods;
};
struct AvmObject {
  struct Methods {
    void *base[2];
    AvmSprite *(*sprite)(AvmObject *);
  } *methods;
};
struct DisplayList {
  void MarkAllEntriesForRemoval(Sprite *, unsigned);
  void UnloadMarkedObjects(Sprite *);
};
extern void GFx_DisplayList_MarkAllEntriesForRemoval(void *, void *, unsigned),
    GFx_DisplayList_UnloadMarkedObjects(void *, void *);
class TimelineSnapshot {
  void *first, *last;
  unsigned pageCount;
  void *freeList, *pageHeap;
  void *elements;
  size_t size, capacity;
  void *arrayHeap;
  struct Links {
    Links *prev, *next;
  } list;
  Sprite *pOwnerSprite;
  unsigned Direction;

public:
  TimelineSnapshot(Sprite *owner, void *heap, unsigned dir)
      : first(0), last(0), pageCount(50), freeList(0), pageHeap(heap),
        elements(0), size(0), capacity(0), arrayHeap(heap), pOwnerSprite(owner),
        Direction(dir) {
    list.next = list.prev = &list;
  }
  ~TimelineSnapshot();
  void MakeSnapshot(void *, unsigned, unsigned);
  void ExecuteSnapshot(Sprite *);
};
extern void GFx_TimelineSnapshot_MakeSnapshot(TimelineSnapshot *, void *, unsigned, unsigned),
    GFx_TimelineSnapshot_ExecuteSnapshot(TimelineSnapshot *, Sprite *);
class Sprite {
public:
  virtual ~Sprite();
  char base[24];
  RootNode *root;
  unsigned objectData;
  int Depth;
  char displayState[58];
  unsigned short Flags;
  unsigned char miscFlags, AvmObjOffset;
  char children[106];
  DisplayList mDisplayList;
  char containerData[55];
  void *pDef;
  unsigned PlayStatePriv, CurrentFrame;
  bool IsFlagSet(unsigned bit) const { return (Flags >> bit) & 1; }
  unsigned frameCount() {
    struct Dispatch {
      void *prev[111];
      unsigned (*GetFrameCount)(Sprite *);
    };
    return (*reinterpret_cast<Dispatch **>(this))->GetFrameCount(this);
  }
  AvmSprite *avm() {
    AvmObject *v = reinterpret_cast<AvmObject *>(
        reinterpret_cast<char *>(this) + size_t(AvmObjOffset) * 4);
    return v->methods->sprite(v);
  }
  void ExecuteFrameTags(unsigned);
  virtual void GotoFrame(unsigned);
};
// src: PC_PDB_2019 0x14226c690
void Sprite::GotoFrame(unsigned targetFrameNumber) {
  if (!IsFlagSet(11) || (Flags & 0x1000) || Depth < -1)
    return;
  int bound = int(frameCount()) - 1;
  int f = int(targetFrameNumber) < bound ? int(targetFrameNumber) : bound;
  unsigned target = f < 0 ? 0 : f;
  if (target < CurrentFrame) {
    GFx_DisplayList_MarkAllEntriesForRemoval(&mDisplayList, this, target ? target - 1 : 0);
    if (target >= 1) {
      TimelineSnapshot snapshot(
          this, root->pMovie->methods->GetHeap(root->pMovie), 1);
      GFx_TimelineSnapshot_MakeSnapshot(&snapshot, pDef, 0, target - 1);
      CurrentFrame = target;
      GFx_TimelineSnapshot_ExecuteSnapshot(&snapshot, this);
    } else
      CurrentFrame = target;
    if (AvmObjOffset) {
      AvmSprite *v = avm();
      v->methods->onFrame(v, target);
    }
    ExecuteFrameTags(target);
    GFx_DisplayList_UnloadMarkedObjects(&mDisplayList, this);
  } else if (target > CurrentFrame) {
    if (target > 1 && target > CurrentFrame + 1) {
      TimelineSnapshot snapshot(this, root->pMovie->heap, 0);
      GFx_TimelineSnapshot_MakeSnapshot(&snapshot, pDef, CurrentFrame + 1, target - 1);
      if (AvmObjOffset)
        for (unsigned i = CurrentFrame + 1; i < target; i++) {
          AvmSprite *v = avm();
          v->methods->onFrame(v, i);
        }
      CurrentFrame = target;
      GFx_TimelineSnapshot_ExecuteSnapshot(&snapshot, this);
    } else
      CurrentFrame = target;
    if (AvmObjOffset) {
      AvmSprite *v = avm();
      v->methods->onFrame(v, target);
    }
    ExecuteFrameTags(target);
  }
  PlayStatePriv = 1;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14226c690

