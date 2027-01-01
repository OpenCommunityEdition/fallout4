// The inline functions and templates of headers that the original's compiler wrote out for MagicTarget.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) EnchantmentItem;
class __declspec(dllexport) AlchemyItem;

#include "shared/magic/alchemyitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgslocalizedstring.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template AlchemyItem * BSBetaDyncast<AlchemyItem *, MagicItem *>(MagicItem *);
template struct Emit<float (AlchemyItem::Data::*)() const, &AlchemyItem::Data::QAddictionChance>;
template struct Emit<const BGSLocalizedString & (AlchemyItem::Data::*)() const, &AlchemyItem::Data::QAddictionName>;
