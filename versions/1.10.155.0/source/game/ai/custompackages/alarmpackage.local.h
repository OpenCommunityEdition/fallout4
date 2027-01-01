#pragma once

class Actor;
class Crime;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class StopActorsRespondingToCrimeVisitor {
public:
    StopActorsRespondingToCrimeVisitor(Crime * apCrime);
    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & hActor);
private:
    Crime * pCrime;  // 0x0
};
