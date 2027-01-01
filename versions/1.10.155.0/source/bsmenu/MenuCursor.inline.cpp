// The inline functions and templates of headers that the original's compiler wrote out for MenuCursor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MenuCursor;

#include "bscore/bstsingleton.h"
#include "bsmenu/menucursor.h"

template BSTSingletonSDM<MenuCursor, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MenuCursor>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<MenuCursor, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MenuCursor>::~BSTSingletonSDMOpStaticBuffer();
