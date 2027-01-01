#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "game/interface/pipboyvalue.h"

class BSBinarySerializer;
class BSFixedString;
class BSTArrayHeapAllocator;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace Json { class Value; }

class PipboyObject : public PipboyValue {
public:
    PipboyObject(PipboyValue * apParent);
    virtual ~PipboyObject();
    void RemoveMember(const BSFixedString & arName);
    void Clear();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value & arJson) const;
    virtual void SerializeChanges(BSBinarySerializer & arSerializer, bool abFullSerialize);
protected:
    virtual PipboyValue::SERIALIZATION_DATA_TYPE GetType() const;
private:
    void AddMember(const BSFixedString & arName, PipboyValue * apMember);
    void RecordRemovedMember(unsigned int auiRemovedMemberId);
    BSTHashMap<BSFixedString, PipboyValue *, BSTDefaultScatterTable> MemberMap;  // 0x18
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedMemberIds;  // 0x48
    BSTArray<unsigned int, BSTArrayHeapAllocator> RemovedMemberIds;  // 0x78
    bool bNewlyCreated;  // 0x90
};
