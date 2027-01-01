#include "f4_common.h"


// @f4 0x140292220
// TESRegionList::~TESRegionList   tesregionlist.cpp:74
namespace f4m_140292230 {
// Reference: saved FNV tesregionlist.cpp last-owner paired-cache teardown; target has eight pairs and an embedded list.
struct Cache {virtual ~Cache();};struct CachePair {Cache* first;Cache* second;};extern CachePair TESRegionList_pCachedData[8];extern unsigned TESRegionList_iOwnLists;
struct List_FUN_140292ec0 {void* first;void* last;~List_FUN_140292ec0();};
// src: original RTTI TESRegionList.
struct TESRegionList {virtual ~TESRegionList();List_FUN_140292ec0 regions;bool ownsCache;void TESRegionList_Clear();};
TESRegionList::~TESRegionList(){TESRegionList_Clear();if(ownsCache && --TESRegionList_iOwnLists==0){Cache* second=0;Cache* first=0;for(unsigned i=0;i<8;++i){first=TESRegionList_pCachedData[i].first;if(first){TESRegionList_pCachedData[i].first=0;delete first;}second=TESRegionList_pCachedData[i].second;if(second){TESRegionList_pCachedData[i].second=0;delete second;}}}}
}   // namespace f4m_140292230
