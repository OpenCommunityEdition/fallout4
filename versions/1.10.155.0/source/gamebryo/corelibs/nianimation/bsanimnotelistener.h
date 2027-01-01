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
        BSAnimReceiverType(BSAnimNote::AnimNoteType aeNoteType, IBSAnimNoteReceiver * apReceiver);
        BSAnimNote::AnimNoteType eNoteType;  // 0x0
        IBSAnimNoteReceiver * pReceiver;  // 0x8
    };
    BSAnimNoteListener();
    ~BSAnimNoteListener();
    bool Register(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver * apReceiver);
    bool Unregister(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver * apReceiver);
    bool UnregisterAll();
    void Update(BSAnimNote * apNote);
protected:
    int Registered(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver * apReceiver);
    NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType *> ReceiverA;  // 0x0
};
