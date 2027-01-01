#pragma once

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
    static void ModifyListenerAttachment(const hkbContext &, BSRagdollContactListenerModifier &, bool);
    static bool ShouldBodiesCollide(unsigned int, unsigned int);
    static hkBool QInitialized();
private:
    BSIRagdollContactListenerModifierSingleton(const BSIRagdollContactListenerModifierSingleton &);
protected:
    BSIRagdollContactListenerModifierSingleton();
    static void SetInstance(BSIRagdollContactListenerModifierSingleton * apInstance);
private:
    BSIRagdollContactListenerModifierSingleton & operator=(const BSIRagdollContactListenerModifierSingleton &);
    static BSIRagdollContactListenerModifierSingleton * pInstanceS;
};
