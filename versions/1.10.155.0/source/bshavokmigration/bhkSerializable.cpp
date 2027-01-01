#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkserializable.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "havok/common/base/object/hkreferencedobject.h"

namespace { extern BSSpinLock CloneCrit; }
#undef BS_FILE
#define BS_FILE "bhkSerializable.cpp"

NiImplementRTTI(bhkSerializable, NiObject);

void bhkSerializable::CloneCritUnlock() {
    CloneCrit.Unlock();
    hkReferencedObject::unlockAll();
}

bhkSerializable::~bhkSerializable() {
    bhkSerializable::KillCinfo(true);
}

void bhkSerializable::CopyMembers(bhkSerializable *pDest, NiCloningProcess &arCloneData) {
    NiObject::CopyMembers(pDest, arCloneData);
    bool bResult;
    hkSerializableCinfo &kCreateCinfo = CreateCinfo(bResult);
    pDest->Init(kCreateCinfo);
    KillCinfo(true);
}

void bhkSerializable::LoadBinary(NiStream &arStream) {
    NiObject::LoadBinary(arStream);
    LoadCInfo(arStream);
}

void bhkSerializable::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
    if (pInfo)
        Init(*pInfo);
}

bool bhkSerializable::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

void bhkSerializable::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
    bool bWriteCInfo = WriteCInfo(arStream);
    KillCinfo(bWriteCInfo);
}

void bhkSerializable::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 180);
    NiObject::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

void bhkSerializable::PostInit(const hkSerializableCinfo &arSerializableCinfo) {
    KillCinfo(true);
}
