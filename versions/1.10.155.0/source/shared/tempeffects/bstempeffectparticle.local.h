#pragma once
#include "bsmain/bsmodeldb.h"
#include "bsmain/iomanager.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSParticleObjectCloneTask;
class NiAVObject;
class NiNode;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class BGSParticleObjectCloneTask : public IOTask {
    BGSParticleObjectCloneTask(const BGSParticleObjectCloneTask &);
public:
    BGSParticleObjectCloneTask(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > & arHandle, unsigned int auiFlags);
    virtual ~BGSParticleObjectCloneTask();
    virtual bool Process();
    virtual void Run();
    virtual void Finish();
    const NiPointer<NiAVObject> & QClone() const;
    void SetFlags(unsigned int);
    bool QSourceAvailable() const;
    bool QAddedToBackgroundProcess() const;
    void MarkAsAddedToBackgroundProcess();
private:
    BGSParticleObjectCloneTask & operator=(const BGSParticleObjectCloneTask &);
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;  // 0x40
    unsigned int uiFlags;  // 0x48
    NiPointer<NiAVObject> spClone;  // 0x50
    unsigned int uiAdded;  // 0x58
};
