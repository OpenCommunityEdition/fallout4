// The inline functions and templates of headers that the original's compiler wrote out for BGSMessageHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSSystemFile;
class __declspec(dllexport) BSUtilities;
namespace BSCoreMessage { struct __declspec(dllexport) Event; }
#endif

#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "bscore/bstevent.h"
#include "bsmain/bsutilities.h"
#include "bssystem/bssystemfile.h"
#endif

#ifdef BETAVERSION
template BSTEventSink<BSCoreMessage::Event>::~BSTEventSink<BSCoreMessage::Event>();
#endif
