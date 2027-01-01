// The inline functions and templates of headers that the original's compiler wrote out for hknpBallGun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/queue/hkqueue.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

template hknpBodyId * hkAllocateChunk<hknpBodyId>(int, int);
template void hkDeallocateChunk<hknpBodyId>(hknpBodyId *, int, int);
template hkQueue<hknpBodyId>::hkQueue<hknpBodyId>();
template hkQueue<hknpBodyId>::~hkQueue<hknpBodyId>();
template void * hkQueue<hknpBodyId>::operator new(unsigned __int64);
template void hkQueue<hknpBodyId>::operator delete(void *, unsigned __int64);
template void hkQueue<hknpBodyId>::enqueue(hknpBodyId const &);
template int hkQueue<hknpBodyId>::getSize() const;
template void hkQueue<hknpBodyId>::increaseCapacity();
template hkBool hkQueue<hknpBodyId>::isEmpty() const;
template void hkQueue<hknpBodyId>::releaseMemory();
template void hkQueue<hknpBodyId>::setCapacity(int);
