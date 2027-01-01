// The inline functions and templates of headers that the original's compiler wrote out for PipboyPlayerInfoData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscompanion/bsbinaryserializer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyvalue.h"
#include "sdk/jsoncpp/include/json/json.h"

template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::Add<int, float>(int, float);
template void BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::ConstructItems<int, float>(unsigned int, unsigned int, int, float);
template PipboyArray & PipboyArray::CreateElement<PipboyArray>();
template PipboyPrimitiveValue<char> & PipboyObject::CreateMember<char>(BSFixedString const &, char const &);
template PipboyPrimitiveValue<char> * PipboyObject::GetMember<PipboyPrimitiveValue<char>>(BSFixedString const &);
template unsigned __int64 BSBinarySerializer::Serialize<char>(char const &);
template PipboyPrimitiveValue<char>::PipboyPrimitiveValue(char, PipboyValue *);
template PipboyPrimitiveValue<char>::~PipboyPrimitiveValue<char>();
template PipboyPrimitiveValue<char> & PipboyPrimitiveValue<char>::operator=(char);
template void PipboyPrimitiveValue<char>::OnValueChanged();
template void PipboyPrimitiveValue<char>::Serialize(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<char>::Serialize(Json::Value &) const;
template void PipboyPrimitiveValue<char>::SerializeChanges(BSBinarySerializer &, bool);
