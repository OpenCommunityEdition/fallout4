#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class BSIRagdollContactListenerModifierSingleton;
class BSRagdollContactListenerModifier;
class hkBool;
class hkbContext;

class BSIRagdollContactListenerModifierSingleton {
protected:
    virtual ~BSIRagdollContactListenerModifierSingleton();
private:
    virtual void ModifyListenerAttachmentImpl(const hkbContext &, BSRagdollContactListenerModifier &, bool) = 0;
    virtual bool ShouldBodiesCollideImpl(unsigned int, unsigned int) = 0;
public:

    static void ModifyListenerAttachment(const hkbContext &a0, BSRagdollContactListenerModifier &a1, bool a2);

    static bool ShouldBodiesCollide(unsigned int a0, unsigned int a1);

    static hkBool QInitialized() { return pInstanceS != nullptr; }
private:
    BSIRagdollContactListenerModifierSingleton(const BSIRagdollContactListenerModifierSingleton &);
protected:
    BSIRagdollContactListenerModifierSingleton();
    static void SetInstance(BSIRagdollContactListenerModifierSingleton * apInstance) { pInstanceS = apInstance; }
private:
    BSIRagdollContactListenerModifierSingleton & operator=(const BSIRagdollContactListenerModifierSingleton &);
    static BSIRagdollContactListenerModifierSingleton * pInstanceS;
};
