// @f4 0x1406a03e0
// std::function<void __cdecl(Actor *,ActorValueInfo const &,float,float,Actor *)>::function<void __cdecl(Actor *,ActorValueInfo const &,float,float,Actor *)><void __cdecl(Actor *,ActorValueInfo const &,   functional:586
#include <functional>

class Actor;
class ActorValueInfo;

typedef void FnType(Actor*, const ActorValueInfo&, float, float, Actor*);

// src: PC_PDB_2019 0x1406a03f0
template std::function<FnType>::function(FnType&&);
