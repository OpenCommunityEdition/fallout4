#pragma once
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAVObject;
class NiNode;
class TESObjectREFR;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class BSMagicShaderParticles {
public:
    BSMagicShaderParticles();
    ~BSMagicShaderParticles();
    void Load(const char * apSourceNIF, bool abForce);
    bool QReady() const;
    bool QHasData() const { return bHasData; }
    void SetFilter(bool (*)(NiAVObject *));
    void SetUseSizeAdjustments(bool abUseAdjustments) { bUseSizeAdjustments = abUseAdjustments; }
    void Apply(NiNode * apTarget, unsigned int auiBoneDepth);
    void Apply(TESObjectREFR * apTarget, unsigned int auiBoneDepth);
    void Update3D(NiNode & arNode);
    void Remove();
    void Stop();
    NiNode * QParticleRoot() const;
private:
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > spProtoSystem;  // 0x0
    NiPointer<NiNode> spParticlesRoot;  // 0x8
    bool bHasData;  // 0x10
    bool bAttached;  // 0x11
    bool bStopped;  // 0x12
    bool bUseSizeAdjustments;  // 0x13
    bool (*pFilter)(NiAVObject *);  // 0x18
};
