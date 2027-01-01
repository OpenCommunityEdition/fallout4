#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "game/interface/pipboyvalue.h"

class BSBinarySerializer;
class BSTArrayHeapAllocator;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace Json { class Value; }

class PipboyArray : public PipboyValue {
public:
    PipboyArray(PipboyValue * apParent);
    virtual ~PipboyArray();
    unsigned int GetSize() const;
    void RemoveElement(unsigned int aiIndex);
    void Clear();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value & arJson) const;
    virtual void SerializeChanges(BSBinarySerializer & arSerializer, bool abFullSerialize);
protected:
    virtual PipboyValue::SERIALIZATION_DATA_TYPE GetType() const;
private:
    void AddElement(PipboyValue * apElement);
    void InsertElement(PipboyValue * apElement, int aiIndex);
    void SetElement(unsigned int aiIndex, PipboyValue * apElement);
    void RecordRemovedElement(unsigned int auiRemovedElementId);
    BSTArray<PipboyValue *, BSTArrayHeapAllocator> Elements;  // 0x18
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedElementsIds;  // 0x30
    BSTArray<unsigned int, BSTArrayHeapAllocator> RemovedElementIds;  // 0x60
    bool bNewlyCreated;  // 0x78
};
