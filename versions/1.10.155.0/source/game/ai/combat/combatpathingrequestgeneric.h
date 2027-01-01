#pragma once
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bstpathingfactory.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingrequest.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingRequest;
class BSPathingSolution;
class CombatCoveredPath;
class CombatNavmeshSearch;
class CombatPath;
class CombatPathBuilder;
class CombatPathBuilderOpen;
class CombatPathingRequestBuilder;
template <class T, class U, class V> class CombatPathT;
template <class T, class U> class CombatPathRequestGeneric;
template <class T, class U> class CombatPathingRequestGeneric;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class CombatSharedPathT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, class U>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    typedef T GoalPolicy;
    typedef U SearchPolicy;
    typedef CombatPathBuilderOpen Builder;
    CombatPathingRequestGeneric(const T & arGoalPolicy, const U & arSearchPolicy);
    CombatPathingRequestGeneric();
    virtual bool SetupSearch(CombatNavmeshSearch * apSearch);
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder * CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution);
    virtual void FinishedBuilding(CombatPathBuilder * apPathBuilder);
    T & QGoalPolicy();
    U & QSearchPolicy();
    virtual void CopyTo(BSPathingRequest * apRequest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    T GoalData;
    U SearchData;
};

template <class T, class U, class V>
class AutoRegisterCombatPathingRequestGenericPath : public AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<T, U>, V> >, public AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<T, U>, V> >, public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<T, U>, V> >, public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<T, U>, V> > {
};

template <class T, class U, class V>
class AutoRegisterCombatPathingRequestGeneric : public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<T, U>, BSPathingRequest, 64>, public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<T, U>, CombatPathingRequestBuilder>, public AutoRegisterCombatPathingRequestGenericPath<T, U, V> {
public:
    AutoRegisterCombatPathingRequestGeneric();
};
