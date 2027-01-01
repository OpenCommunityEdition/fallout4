#pragma once
#include "bscore/bstset.h"
#include "bssystem/bstsmartpointer.h"

class BSStorage;
class TESForm;
class TESObjectREFR;

namespace BSScript {
class ErrorLogger;
}

namespace GameScript {
namespace Internal {
class InventoryFilter;
}}

namespace GameScript {

namespace Internal {

class InventoryFilter : public BSIntrusiveRefCounted {
    InventoryFilter(const InventoryFilter &);
public:
    InventoryFilter();
    void AddFilter(const TESForm *apFilterForm);
    void RemoveFilter(const TESForm *apFilterForm);
    bool QHasFilters() const { return Filters.QSize() != 0; }
    bool PassesFilter(const TESForm *apBaseObject, const TESObjectREFR *apRefr) const;
    bool Save(BSStorage &arStorage) const;
    static bool SaveEmpty(BSStorage &arStorage);
    bool Load(const BSStorage &aStorage, unsigned short ausLoadVersion);
    void DumpEventInformationToLog(const char *apLinePrefix, BSScript::ErrorLogger &arLogger) const;
private:
    InventoryFilter &operator=(const InventoryFilter &);
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> Filters;
};

}  // namespace Internal

}  // namespace GameScript
