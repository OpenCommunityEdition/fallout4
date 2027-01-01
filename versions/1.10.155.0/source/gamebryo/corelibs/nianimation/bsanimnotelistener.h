#pragma once
#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class BSAnimNote;
class IBSAnimNoteReceiver;

class IBSAnimNoteReceiver {
public:
    virtual ~IBSAnimNoteReceiver();
    virtual void Update(BSAnimNote *) = 0;
};

class BSAnimNoteListener {
public:
    struct BSAnimReceiverType {
        BSAnimReceiverType(BSAnimNote::AnimNoteType aeNoteType, IBSAnimNoteReceiver *apReceiver) : eNoteType(aeNoteType), pReceiver(apReceiver) {}
        BSAnimNote::AnimNoteType eNoteType;
        IBSAnimNoteReceiver *pReceiver;
    };
    BSAnimNoteListener();
    ~BSAnimNoteListener();
    bool Register(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver *apReceiver);
    bool Unregister(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver *apReceiver);
    bool UnregisterAll();
    void Update(BSAnimNote *apNote);
protected:
    int Registered(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver *apReceiver);
    NiTPrimitiveArray<BSAnimReceiverType *> ReceiverA;
};
