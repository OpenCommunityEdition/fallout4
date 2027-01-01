#pragma once
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"

class AITargetContext;
class AIWorldLocationContext;
class BSFixedString;
class IAIWorldLocation;
class ObjectListIterInterface;
class TESBoundObject;
class TESObjectREFR;
class TESQuest;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {
};

class AITargetContext {
    AITargetContext(const AITargetContext &);
public:
    AITargetContext(TESObjectREFR & arUser, const TESQuest * apQuest);
    TESObjectREFR & QUser();
    const TESQuest * QQuest() const;
private:
    const AITargetContext & operator=(const AITargetContext &);
protected:
    TESObjectREFR & rUser;  // 0x0
    const TESQuest * pQuest;  // 0x8
};

class IAITarget : public IPackageDataAIWorldLocationHandle {
public:
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefOrContainer(AITargetContext &) const = 0;
    virtual TESBoundObject * GetObjectA(AITargetContext &) const = 0;
    virtual unsigned int GetAcquireType() const = 0;
    virtual bool IsValidTarget(AITargetContext &, const TESObjectREFR &) const = 0;
    virtual bool GetHasFurtherTargets() const = 0;
    virtual void AdvanceToNextTarget() = 0;
    virtual int GetCount() const = 0;
    virtual ObjectListIterInterface * GetIterInterface();
    virtual ~IAITarget();
    virtual const IAIWorldLocation * AllocateLocation(AIWorldLocationContext &) const = 0;
    static const BSFixedString & QTypeS();
};
