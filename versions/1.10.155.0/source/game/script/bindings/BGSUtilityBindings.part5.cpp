// @f4 0x141452310
// GameScript::`anonymous namespace'::st_Utility_SetINIString   bgsutilitybindings.cpp:272
#include "f4_common.h"
#include "BSFixedString.h"
typedef uint64_t vfunc_t(...);

int BSsprintf(char *, unsigned __int64, char const *, ...);
void GameScript_st_Utility_SetINIString(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, uint8_t *a5);

extern uint8_t DAT_142d8dfc8;
extern uint8_t * SettingT_pCollection;
extern uint8_t * SettingT_pCollection_2;
void SettingT_InitCollection();

void SettingT_InitCollection_2();
uint8_t * SettingCollectionList_GetPtr(uint8_t *, char *);
uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);

uint8_t * Setting_op_assign(uint8_t *, char *);
uint32_t Setting_DataType(char *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

void GameScript_st_Utility_SetINIString(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, uint8_t *a5)
{
    uint32_t SVar1;
    char *v2;
    uint8_t *self;
    char *v3;
    struct { uint8_t **f0; char *f1; } m_s428;
    uint8_t s418[16];
    char s408 [1024];

    v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
    SettingT_InitCollection();
    self = SettingCollectionList_GetPtr((uint8_t *)SettingT_pCollection_2,v2);
    if (self == (uint8_t *)0x0) {
        v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
        SettingT_InitCollection_2();
        self = SettingCollectionList_GetPtr((uint8_t *)SettingT_pCollection,v2);
        if (self == (uint8_t *)0x0) {
            v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
            v3 = "INI setting \"%s\" does not exist";
            goto LAB_1414523d5;
        }
    }
    SVar1 = Setting_DataType(*(char **)(self + 0x10));
    if (SVar1 == 6) {
        v2 = ((char *)(((::BSFixedString *)(a5))->QString()));
        Setting_op_assign(self,v2);
        return;
    }
    v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
    v3 = "INI setting \"%s\" is not a string";
LAB_1414523d5:
    ::BSsprintf(s408, 0x400, (char const *)(v3), v2);
    BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s428.f0);
    m_s428.f0 = (uint8_t **)(&DAT_142d8dfc8);
    m_s428.f1 = s408;
    BSFixedString_ctor(s418);
    (*(vfunc_t *)(*(vfunc_t **)(*a1 + 0x1e0)))(a1,&m_s428.f0,a2,2);
    BSFixedString_dtor(s418);
    BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s428.f0);
    return;
}
