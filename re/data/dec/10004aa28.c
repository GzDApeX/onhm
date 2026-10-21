// ==== PublicInteraction @ 10004aa28 ====

/* PersonalLoot::PublicInteraction(unsigned long long, bool) */

void PersonalLoot::PublicInteraction(ulonglong param_1,bool param_2)

{
  long *plVar1;
  Creature *pCVar2;
  long lVar3;
  
  FUN_100051bd4(&DAT_100fdb488,param_1);
  if (param_2) {
    DAT_100fdb5e8 = 0;
    DAT_100f83940 = 0xffffffff;
    if ((((DAT_100fdb5d8 != param_1) && (lVar3 = *(long *)PTR_s_instance_100f7db78, lVar3 != 0)) &&
        (*(char *)(lVar3 + 0x7fc) == '\x01')) &&
       (plVar1 = *(long **)(lVar3 + 0x5f8), plVar1 != (long *)0x0)) {
      (**(code **)(*plVar1 + 0x88))(plVar1,0,0);
    }
    DAT_100fdb600 = 0;
    DAT_100fdb5d8 = param_1;
    pCVar2 = (Creature *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,param_1);
    if ((pCVar2 != (Creature *)0x0) && (((**(uint **)(pCVar2 + 0x18) ^ 0xffffffff) & 0x40a) != 0)) {
      pCVar2 = (Creature *)0x0;
    }
    DAT_100fdb5fa = Candidate(pCVar2);
    DAT_100fdb5f8 = 1;
  }
  else if (DAT_100fdb5d8 == param_1) {
    DAT_100fdb5e8 = 0;
    DAT_100f83940 = 0xffffffff;
    DAT_100fdb5f0 = 0;
    DAT_100fdb5f8 = 0;
    DAT_100fdb5d8 = 0;
    DAT_100fdb5fa = 0;
    RefreshPersonalLootUI(false);
    return;
  }
  return;
}
