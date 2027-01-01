#include "f4_common.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"


// 1.10.163: 0x140cc9e10
namespace f4m_140cc9e10 {
// RadioManager (RadioManager.cpp): re-tune every enabled receiver that is tuned to a frequency to the best
// transmitter left. Map, entry and iterator layouts follow the matched siblings submitted/0x140cc10d0 and
// lost/0x140cc4c30; the caller (0x140cc10d0) passes the receiver map's storage and a visitor holding the old
// frequency.
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class K, class T> struct RadioMap {
  struct Entry {
    K key;
    T value;
    Entry *next;
  };
  struct Iterator {
    Entry *pCurrent;
    Entry *pEnd;
    bool Ready() const { return pCurrent >= pEnd || pCurrent->next != 0; }
    void Skip() {
      while (!Ready())
        ++pCurrent;
    }
    Iterator() {}
    Iterator &operator++() {
      do
        ++pCurrent;
      while (pCurrent < pEnd && !pCurrent->next);
      return *this;
    }
    bool operator!=(const Iterator &arOther) const { return pCurrent != arOther.pCurrent; }
  };
  struct Storage {
    unsigned int uiPad, uiCapacity, uiFree, uiGood;
    Entry *pSentinel;
    void *pAllocator;
    Entry *pEntries;
    Iterator begin() const {
      Entry *pFirst = pEntries;
      Iterator it;
      it.pCurrent = 0;
      it.pEnd = 0;
      if (pFirst) {
        it.pCurrent = pFirst;
        it.pEnd = pFirst + uiCapacity;
        it.Skip();
      }
      return it;
    }
    Iterator end() const {
      Iterator it;
      if (pEntries) {
        it.pCurrent = pEntries + uiCapacity;
        it.pEnd = it.pCurrent;
      } else {
        it.pCurrent = 0;
        it.pEnd = 0;
      }
      return it;
    }
  };
  void *pPolicy;
  Storage storage;
};

struct TransmitterData;
struct ReceiverData {
  char unk00[0x48];
  float fTunedFreq;
  float fRequestedFreq;
  char unk50[0xc];
  bool bEnabled;
};
struct FrequencyVisitor {
  const float &frequency;
};
// The transmitter lambda's captures, in capture order.
struct BestTransmitterClosure {
  ReceiverData *preceiver;
  float &fbestDiff;
  float &fbestFreq;
};

typedef RadioMap<ObjectRefHandle, ReceiverData *> ReceiverMap;
typedef RadioMap<ObjectRefHandle, TransmitterData *> TransmitterMap;
extern TransmitterMap DAT_1437895d0;
// <lambda_a8e809a9ecab1717c29c694da8329b76>::operator()
extern BSContainer::ForEachResult FUN_140cc6e50(const BestTransmitterClosure *self, const ObjectRefHandle &ahTransRef,
                                                TransmitterData *apTransData);
// `anonymous namespace'::ReceiverData::SetTunedFreq
extern void FUN_140cc38c0(ReceiverData *self, float afFreq);

// The transmitter map's ForEach with the lambda above, inlined at its one call.
static inline void ForEachTransmitter(const BestTransmitterClosure &arClosure) {
  TransmitterMap::Iterator it = DAT_1437895d0.storage.begin();
  TransmitterMap::Iterator itEnd = DAT_1437895d0.storage.end();
  BSContainer::ForEachResult eresult = BSContainer::kContinue;
  for (; it != itEnd && eresult == BSContainer::kContinue; ++it) {
    ObjectRefHandle htransRef = it.pCurrent->key;
    eresult = FUN_140cc6e50(&arClosure, htransRef, it.pCurrent->value);
  }
}

void FUN_140cc9e10(const ReceiverMap::Storage *apReceivers, const FrequencyVisitor &arVisitor) {
  ReceiverMap::Iterator it = apReceivers->begin();
  ReceiverMap::Iterator itEnd = apReceivers->end();
  for (; it != itEnd; ++it) {
    ReceiverData *preceiver = it.pCurrent->value;
    if (preceiver->bEnabled && preceiver->fTunedFreq == arVisitor.frequency) {
      float fbestFreq = 0.0f;
      float fbestDiff = 3.402823466e+38f;
      BestTransmitterClosure closure = {preceiver, fbestDiff, fbestFreq};
      ForEachTransmitter(closure);
      FUN_140cc38c0(preceiver, fbestFreq);
    }
  }
}
}   // namespace f4m_140cc9e10
