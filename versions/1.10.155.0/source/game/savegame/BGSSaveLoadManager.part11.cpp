// @f4 0x142a9cfc0
// LoadGameJob::`dynamic initializer for 'JList''   bgssaveloadmanager.cpp:1495
#include "f4_common.h"
#include <stdlib.h>
#include <new>
// src: PC_PDB_2019 0x142a9cfd0
class BSFixedString { public: BSFixedString(const char*) throw(); ~BSFixedString() throw(); };
class BSEventFlag;
namespace BSJobs { class JobList { public:
  JobList(const BSFixedString&, unsigned char, unsigned int, unsigned int, unsigned int, bool, ::BSEventFlag*, bool) throw();
  ~JobList() throw(); }; }
extern "C" char LoadGameJob_JList[];
extern "C" void LoadGameJob_destroy_JList(void);

void LoadGameJob_init_JList(void)
{
    BSJobs::JobList* p = (BSJobs::JobList*)LoadGameJob_JList;
    p->BSJobs::JobList::JobList(BSFixedString("LoadGameJobList"), (unsigned char)1, 1u, 1u, 0u, false, (::BSEventFlag*)0, false);
    atexit(LoadGameJob_destroy_JList);
}
