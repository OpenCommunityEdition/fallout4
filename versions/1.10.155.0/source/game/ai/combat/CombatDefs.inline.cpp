// The inline functions and templates of headers that the original's compiler wrote out for CombatDefs.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatRange;

#include "game/ai/combat/combatdefs.h"

template CombatFlagsT<short>::CombatFlagsT(short);
template bool CombatFlagsT<short>::Check(short) const;
template bool CombatFlagsT<char>::CheckAll(char) const;
template bool CombatFlagsT<short>::CheckAll(short) const;
template bool CombatFlagsT<int>::CheckAll(int) const;
template void CombatFlagsT<char>::Clear();
template void CombatFlagsT<short>::Clear();
template void CombatFlagsT<int>::Clear();
template char CombatFlagsT<char>::GetMasked(char) const;
template short CombatFlagsT<short>::GetMasked(short) const;
template char CombatFlagsT<char>::GetValue(unsigned int, char) const;
template short CombatFlagsT<short>::GetValue(unsigned int, short) const;
template short CombatFlagsT<short>::QFlags() const;
template int CombatFlagsT<int>::QFlags() const;
template void CombatFlagsT<char>::SetValue(unsigned int, char, char);
template void CombatFlagsT<short>::SetValue(unsigned int, short, short);
