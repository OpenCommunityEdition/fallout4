// The inline functions and templates of headers that the original's compiler wrote out for hkbVariableBindingSetUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbVariableValueSet;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkbBindable;

#include "havok/behavior/behavior/variables/hkbvariablebindingsetutils.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include "havok/common/base/types/hkrefvariant.h"
#endif

bool (*phkMath_isFinite)(const float) = &hkMath::isFinite;
bool (*phkMath_clamp_bool_bool_bool)(bool, bool, bool) = &hkMath::clamp<bool, bool, bool>;
signed char (*phkMath_clamp_signed_char_signed_char_signed_char)(signed char, signed char, signed char) = &hkMath::clamp<signed char, signed char, signed char>;
short (*phkMath_clamp_short_short_short)(short, short, short) = &hkMath::clamp<short, short, short>;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template bool hkbVariableBindingSetUtils::checkIsFinite<signed char>(signed char);
template bool hkbVariableBindingSetUtils::checkIsFinite<short>(short);
template bool hkbVariableBindingSetUtils::checkIsFinite<int>(int);
template bool hkbVariableBindingSetUtils::checkIsFinite<bool>(bool);
template signed char hkbVariableValue::get<signed char>() const;
template short hkbVariableValue::get<short>() const;
template void hkbVariableValue::set<signed char>(signed char);
template void hkbVariableValue::set<short>(short);
template unsigned int hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags, signed char>::anyIsSet(signed char) const;
template hkbVariableBounds * hkArrayBase<hkbVariableBounds>::begin();
template hkbVariableInfo * hkArrayBase<hkbVariableInfo>::begin();
template signed char hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char, signed char>::convert(signed char *);
template signed char hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char, short>::convert(short *);
template signed char hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char, int>::convert(int *);
template signed char hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char, float>::convert(float *);
template short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short, signed char>::convert(signed char *);
template short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short, short>::convert(short *);
template short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short, int>::convert(int *);
template short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short, float>::convert(float *);
template int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, signed char>::convert(signed char *);
template int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, short>::convert(short *);
template int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, int>::convert(int *);
template int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, float>::convert(float *);
template float hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<float, signed char>::convert(signed char *);
template float hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<float, short>::convert(short *);
template float hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<float, int>::convert(int *);
template float hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<float, float>::convert(float *);
template bool hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<bool, signed char>::convert(signed char *);
template bool hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<bool, short>::convert(short *);
template bool hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<bool, int>::convert(int *);
template bool hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<bool, float>::convert(float *);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, signed char>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, signed char *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, short>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, short *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, int>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, int *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, float>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, float *, bool);
template bool hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, hkBool>::copy(hkbVariableValue &, int, hkBool *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<short, signed char>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, signed char *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<short, short>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, short *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<short, int>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, int *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<short, float>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, float *, bool);
template bool hkbVariableBindingSetUtils::VariableToMemberCopier<short, hkBool>::copy(hkbVariableValue &, int, hkBool *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<int, signed char>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, signed char *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<int, short>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, short *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<int, int>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, int *, bool);
template void hkbVariableBindingSetUtils::VariableToMemberCopier<int, float>::copy(hkbSyncVariableSetup &, hkbVariableValue &, int, float *, bool);
template bool hkbVariableBindingSetUtils::VariableToMemberCopier<int, hkBool>::copy(hkbVariableValue &, int, hkBool *, bool);
template bool hkbVariableBindingSetUtils::VariableToMemberCopier<bool, hkBool>::copy(hkbVariableValue &, int, hkBool *, bool);

#ifdef BETAVERSION
template hkRefVariant const & hkArrayBase<hkRefVariant>::operator[](int) const;
#endif
