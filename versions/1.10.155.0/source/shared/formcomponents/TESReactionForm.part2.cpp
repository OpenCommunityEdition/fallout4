#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x1401655f0
// TESReactionForm::FreeReactionList   tesreactionform.cpp:82
namespace f4m_140165600 {
// addr: 0x140165600
// src: PC_PDB_2019 0x140165600 (TESReactionForm::FreeReactionList)
struct GROUP_REACTION_140165600 { static void operator delete(void* p); };
extern __declspec(thread) int32_t etMemContextS; // src: reasoned (memory context id)
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(char* mgr, uint32_t* state);
void MemoryManager_Deallocate(char* mgr, void* p, bool b);
struct ReactionList_140165600 : BSSimpleList<GROUP_REACTION_140165600*> {
  void BSSimpleList_RemoveAll(void* a, void* b);
  ~ReactionList_140165600() { BSSimpleList_RemoveAll(0, 0); }
  static void operator delete(void* p);
  void PopHead()
  {
    if (m_pkNext) {
      ReactionList_140165600* node = static_cast<ReactionList_140165600*>(m_pkNext);
      m_pkNext = node->m_pkNext;
      m_item = node->m_item;
      node->m_pkNext = 0;
      delete node;
    } else {
      m_item = 0;
    }
  }
};
struct MemCtxScope_140165600 { int32_t saved; MemCtxScope_140165600(int32_t v) { saved = etMemContextS; etMemContextS = v; } ~MemCtxScope_140165600() { etMemContextS = saved; } }; // src: reasoned
static inline void MemFree(void* p) { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); MemoryManager_Deallocate(&DAT_1438cc980, p, false); }
inline void GROUP_REACTION_140165600::operator delete(void* p) { MemFree(p); }
inline void ReactionList_140165600::operator delete(void* p) { MemFree(p); }
class TESReactionForm_140165600 {
public:
  void* vt0; ReactionList_140165600 m_reactionList; uint8_t m_cGroupFormType;
  void TESReactionForm_FreeReactionList();
};
void TESReactionForm_140165600::TESReactionForm_FreeReactionList()
{
  MemCtxScope_140165600 scope(0x62);
  while (m_reactionList.m_item) {
    delete m_reactionList.m_item;
    m_reactionList.PopHead();
  }
}
}   // namespace f4m_140165600

// @f4 0x140165840
// TESReactionForm::SetReaction   tesreactionform.cpp:1209
namespace f4m_140165850 {
extern __declspec(thread) unsigned int etMemContextS;
extern void op_delete(void *apPtr);
extern void BSSimpleList_Remove(void *self, struct GROUP_REACTION *const &item, void *apDeallocateFn, void *apArg);

struct MemoryContext {
  unsigned int previous;
  explicit MemoryContext(unsigned int id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

class TESForm;
struct GROUP_REACTION {
  TESForm *pForm;
  int iReaction;
  int iFightReaction;
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
  static void operator delete(void *p) { op_delete(p); }
};
typedef BSSimpleList<GROUP_REACTION *> ReactionList;
struct ReactionNode : ReactionList {
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
  explicit ReactionNode(GROUP_REACTION *item) {
    m_item = item;
    m_pkNext = 0;
  }
};

class TESReactionForm {
public:
  virtual ~TESReactionForm();
  ReactionList m_reactionList;
  unsigned char m_cGroupFormType;
  void SetReaction(TESForm *apForm, int aiReaction);
};

// src: PC_PDB_2019 0x140165850
void TESReactionForm::SetReaction(TESForm *apForm, int aiReaction) {
  MemoryContext scope(0x62);
  if (!apForm)
    return;
  for (ReactionList *iter = &m_reactionList; iter && iter->m_item; iter = iter->m_pkNext) {
    GROUP_REACTION *fr = iter->m_item;
    if (fr->pForm == apForm) {
      GROUP_REACTION *old = fr;
      if (aiReaction == 0 && fr->iFightReaction == 0) {
        BSSimpleList_Remove(&m_reactionList, fr, 0, 0);
        delete old;
      } else {
        fr->iReaction = aiReaction;
      }
      return;
    }
  }
  if (aiReaction) {
    GROUP_REACTION *fr = new GROUP_REACTION;
    fr->pForm = apForm;
    fr->iReaction = aiReaction;
    ReactionList *tail = &m_reactionList;
    while (tail->m_pkNext)
      tail = tail->m_pkNext;
    if (tail->m_item)
      tail->m_pkNext = new ReactionNode(fr);
    else
      tail->m_item = fr;
  }
}
}   // namespace f4m_140165850
