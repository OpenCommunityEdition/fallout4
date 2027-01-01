// The inline functions and templates of headers that the original's compiler wrote out for AnimationObjects.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectANIO;

#include "bsanimation/bsanimationstream.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/modelloader.h"
#include "shared/tesforms/objects/tesobjectanio.h"

template bool BGSLoadGameBuffer::LoadFormID<TESObjectANIO>(TESObjectANIO *&);
template bool IAnimationStreamRead::Read<unsigned int>(unsigned int &);
template bool IAnimationStreamWrite::Write<unsigned int>(unsigned int const &);
template NiPointer<QueuedAnimationObject>::NiPointer(NiPointer<QueuedAnimationObject> const &);
template NiPointer<QueuedAnimationObject>::NiPointer<QueuedAnimationObject>();
template NiPointer<QueuedAnimationObject>::~NiPointer<QueuedAnimationObject>();
template NiPointer<QueuedAnimationObject> & NiPointer<QueuedAnimationObject>::operator=(NiPointer<QueuedAnimationObject> const &);
template NiPointer<QueuedAnimationObject> & NiPointer<QueuedAnimationObject>::operator=(QueuedAnimationObject *);
template bool NiPointer<QueuedAnimationObject>::operator==(QueuedAnimationObject *) const;
template bool NiPointer<QueuedAnimationObject>::operator!=(QueuedAnimationObject *) const;
template QueuedAnimationObject * NiPointer<QueuedAnimationObject>::operator->() const;
template QueuedAnimationObject * NiPointer<QueuedAnimationObject>::Acquire(QueuedAnimationObject *);
template void NiPointer<QueuedAnimationObject>::Release(QueuedAnimationObject *);
