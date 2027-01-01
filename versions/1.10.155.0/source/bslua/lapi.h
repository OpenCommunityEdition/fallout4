/* Only the paths of the #include lines were changed: they start at the root of the source tree. Licence: see the end of bslua/lua.h. */
/*
** $Id: lapi.h,v 2.8 2014/07/15 21:26:50 roberto Exp $
** Auxiliary functions from Lua API
** See Copyright Notice in lua.h
*/

#ifndef lapi_h
#define lapi_h


#include "bslua/llimits.h"
#include "bslua/lstate.h"

#define api_incr_top(L)   {L->top++; api_check(L->top <= L->ci->top, \
				"stack overflow");}

#define adjustresults(L,nres) \
    { if ((nres) == LUA_MULTRET && L->ci->top < L->top) L->ci->top = L->top; }

#define api_checknelems(L,n)	api_check((n) < (L->top - L->ci->func), \
				  "not enough elements in the stack")


#endif
