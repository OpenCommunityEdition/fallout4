// The inline functions and templates of headers that the original's compiler wrote out for hknpBallGun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpBallGun;
class __declspec(dllexport) hknpFirstPersonGun;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/queue/hkqueue.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpballgun.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/queue/hkqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

template hknpBodyId * hkAllocateChunk<hknpBodyId>(int, int);
template void hkDeallocateChunk<hknpBodyId>(hknpBodyId *, int, int);
template hkQueue<hknpBodyId>::hkQueue();
template hkQueue<hknpBodyId>::~hkQueue();
template void * hkQueue<hknpBodyId>::operator new(unsigned __int64);
template void hkQueue<hknpBodyId>::operator delete(void *, unsigned __int64);
template void hkEnum<hknpFirstPersonGun::Type, unsigned char>::operator=(hknpFirstPersonGun::Type);
template hknpFirstPersonGunBulletListener *& hkArrayBase<hknpFirstPersonGunBulletListener *>::operator[](int);
template void hkQueue<hknpBodyId>::enqueue(hknpBodyId const &);
template int hkArrayBase<hknpFirstPersonGunBulletListener *>::getSize() const;
template int hkQueue<hknpBodyId>::getSize() const;
template void hkQueue<hknpBodyId>::increaseCapacity();
template hkBool hkQueue<hknpBodyId>::isEmpty() const;
template void hkQueue<hknpBodyId>::releaseMemory();
template void hkQueue<hknpBodyId>::setCapacity(int);
