// The inline functions and templates of headers that the original's compiler wrote out for MoviePlayer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Movie;

#include "bsaudio/bsaudiomanager.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bsmovie/movieplayer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTGlobalEvent::Notify<BinkMovieStoppedPlayingEvent>(BinkMovieStoppedPlayingEvent const &);
template BSTArrayConstIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *>::BSTArrayConstIterator(BSTEventSink<BinkMovieStoppedPlayingEvent> *const *);
template BSTArrayIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *>::BSTArrayIterator(BSTEventSink<BinkMovieStoppedPlayingEvent> **);
template BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>::BSTEventSink();
template BSTArrayConstIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *>::~BSTArrayIterator();
template BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>::~BSTEventSink();
template bool BSTArrayConstIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *> const &) const;
template BSTEventSink<BinkMovieStoppedPlayingEvent> *& BSTArrayIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *> & BSTArrayIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *>::operator++();
template void BSTEventSource<BinkMovieStoppedPlayingEvent>::Notify(BinkMovieStoppedPlayingEvent const &);
template BSTArrayIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *> BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BinkMovieStoppedPlayingEvent> *> BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::end();
template struct Emit<bool (Movie::PlaybackSettings::*)(unsigned char) const, &Movie::PlaybackSettings::hasOptions>;
