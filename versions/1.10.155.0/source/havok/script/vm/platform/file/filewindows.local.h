#pragma once
#include "havok/script/vm/lua.h"

namespace hkbInternal {

struct _iobuf;

struct HksFile {
    _iobuf * m_file;  // 0x0
    void * (*m_allocator)(void *, void *, unsigned __int64, unsigned __int64);  // 0x8
    void * m_allocatorUD;  // 0x10
};

void hksf_debugprintf(const char *, ...);
int hksf_patchFilename(char *, const char *);
HksFile * hksf_fopen(const char *, const char *, lua_Alloc, void *);
int hksf_fprintf(HksFile *, const char *, ...);
int hksf_vfprint(HksFile *, const char *, char *);
int hksf_fclose(HksFile *, bool);
int hksf_remove(const char *);
int hksf_rename(const char *, const char *);
void replace_with_slash(char *, char, char);
int hksf_mkdir(const char *);
int hksf_rmdir(const char *);
unsigned __int64 hksf_fileLength(HksFile *);
unsigned __int64 hksf_fwrite(const void *, unsigned __int64, unsigned __int64, HksFile *);
unsigned __int64 hksf_fread(void *, unsigned __int64, unsigned __int64, HksFile *);
int hksf_fflush(HksFile *);
HksFile * hksf_popen(const char *, const char *, lua_Alloc, void *);
HksFile * hksf_wrapFileHandle(_iobuf *, lua_Alloc, void *);
int hksf_feof(HksFile *);
void hksf_clearerr(HksFile *);
int hksf_pclose(HksFile *);
int hksf_fgetc(HksFile *);
int hksf_fseek(HksFile *, long, int);
int hksf_ftell(HksFile *);
int hksf_ungetc(int, HksFile *);
char * hksf_fgets(char *, int, HksFile *);
int hksf_readFloat(HksFile *, float *);
int hksf_ferror(HksFile *);
int hksf_setVbuf(HksFile *, char *, int, unsigned __int64);
HksFile * hksf_freopen(const char *, const char *, HksFile *);
HksFile * hksf_tmpfile(lua_Alloc, void *);
void hksf_debugvprintf(const char *, char *);

}  // namespace hkbInternal
