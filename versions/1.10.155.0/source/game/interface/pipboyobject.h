#pragma once
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyprimitivethrottledvalue.h"
#include "game/interface/pipboyprimitivevalue.h"

class BSBinarySerializer;
class BSTArrayHeapAllocator;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace Json { class Value; }

class PipboyObject : public PipboyValue {
public:
    PipboyObject(PipboyValue *apParent);
    virtual ~PipboyObject();

    template <class T> T *GetMember(const BSFixedString &arName);
    template <class T> const T *GetMember(const BSFixedString &arName) const;
    template <class T> PipboyPrimitiveValue<T> *GetPrimitiveMember(const BSFixedString &arName);
    template <class T> const PipboyPrimitiveValue<T> *GetPrimitiveMember(const BSFixedString &arName) const;
    template <class T> T &CreateMember(const BSFixedString &arName);
    template <class T> PipboyPrimitiveValue<T> &CreateMember(const BSFixedString &arName, const T &aValue);

    template <class T>
    PipboyPrimitiveValue<T> &CreateMember(const BSFixedString &arName, const T &aValue, PipboyThrottleManager &arManager,
                                          const PipboyThrottleSettings<T> &arSettings);

    void RemoveMember(const BSFixedString &arName);
    void Clear();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value &arJson) const;
    virtual void SerializeChanges(BSBinarySerializer &arSerializer, bool abFullSerialize);
protected:
    virtual PipboyValue::SERIALIZATION_DATA_TYPE GetType() const { return SDT_OBJECT; }
private:
    void AddMember(const BSFixedString &arName, PipboyValue *apMember);
    void RecordRemovedMember(unsigned int auiRemovedMemberId);
    BSTHashMap<BSFixedString, PipboyValue *> MemberMap;
    BSTSet<unsigned int> AddedMemberIds;
    BSTArray<unsigned int> RemovedMemberIds;
    bool bNewlyCreated;
};

template <class T>
T *PipboyObject::GetMember(const BSFixedString &arName) {
    PipboyValue *pMember = nullptr;
    MemberMap.GetAt(arName, pMember);
    return BSBetaDyncast<T *>(pMember);
}

template <class T>
const T *PipboyObject::GetMember(const BSFixedString &arName) const {
    PipboyValue *pMember = nullptr;
    MemberMap.GetAt(arName, pMember);
    return BSBetaDyncast<const T *>(pMember);
}

template <class T>
PipboyPrimitiveValue<T> *PipboyObject::GetPrimitiveMember(const BSFixedString &arName) {
    PipboyValue *pMember = nullptr;
    MemberMap.GetAt(arName, pMember);
    return BSBetaDyncast<PipboyPrimitiveValue<T> *>(pMember);
}

template <class T>
const PipboyPrimitiveValue<T> *PipboyObject::GetPrimitiveMember(const BSFixedString &arName) const {
    PipboyValue *pMember = nullptr;
    MemberMap.GetAt(arName, pMember);
    return BSBetaDyncast<const PipboyPrimitiveValue<T> *>(pMember);
}

template <class T>
T &PipboyObject::CreateMember(const BSFixedString &arName) {
    T *pMember = new T(this);
    AddMember(arName, pMember);
    return *pMember;
}

template <class T>
PipboyPrimitiveValue<T> &PipboyObject::CreateMember(const BSFixedString &arName, const T &aValue) {
    PipboyPrimitiveValue<T> *pMember = new PipboyPrimitiveValue<T>(aValue, this);
    AddMember(arName, pMember);
    return *pMember;
}

template <class T>
PipboyPrimitiveValue<T> &PipboyObject::CreateMember(const BSFixedString &arName, const T &aValue, PipboyThrottleManager &arManager,
                                                    const PipboyThrottleSettings<T> &arSettings) {
    PipboyPrimitiveValue<T> *pMember = new PipboyPrimitiveThrottledValue<T>(arManager, aValue, this, arSettings);
    AddMember(arName, pMember);
    return *pMember;
}
