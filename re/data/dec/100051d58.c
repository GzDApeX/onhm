// ==== Interact @ 100051d58 ====

/* PersonalLoot::Interact(unsigned long long) */

void PersonalLoot::Interact(ulonglong param_1)

{
  int iVar1;
  long *plVar2;
  Creature *pCVar3;
  ulong uVar4;
  CGameSession *this;
  uchar uVar5;
  long lVar6;
  long *plVar7;
  ulonglong local_48;
  undefined1 uStack_39;
  ulonglong *local_38;
  
  local_48 = param_1;
  plVar2 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  pCVar3 = (Creature *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,param_1);
  if (pCVar3 == (Creature *)0x0) {
    pCVar3 = (Creature *)0x0;
  }
  else if (((**(uint **)(pCVar3 + 0x18) ^ 0xffffffff) & 0x40a) != 0) {
    pCVar3 = (Creature *)0x0;
  }
  if ((plVar2 != (long *)0x0) && (uVar4 = (**(code **)(*plVar2 + 0x240))(plVar2), (uVar4 & 1) == 0))
  {
    local_38 = &DAT_100fdb490;
    FUN_10000b79c(&local_38,DAT_100fdb490);
    DAT_100fdb490 = 0;
    DAT_100fdb488 = &DAT_100fdb490;
    DAT_100fdb498 = 0;
    local_38 = &DAT_100fdb4a8;
    FUN_10000b79c(&local_38,DAT_100fdb4a8);
    DAT_100fdb4a8 = 0;
    DAT_100fdb4a0 = &DAT_100fdb4a8;
    DAT_100fdb4b0 = 0;
    if ((DAT_100fdb5e0 == '\x01') &&
       (((pCVar3 != (Creature *)0x0 && (*(int *)(pCVar3 + 0x760) - 0xef8U < 0xd)) &&
        ((1 << (ulong)(*(int *)(pCVar3 + 0x760) - 0xef8U & 0x1f) & 0x1809U) != 0)))) {
      if (DAT_100fdb5e8 != param_1) {
        if (((DAT_100fdb5d8 != param_1) && (lVar6 = *(long *)PTR_s_instance_100f7db78, lVar6 != 0))
           && (*(char *)(lVar6 + 0x7fc) == '\x01')) {
          plVar2 = *(long **)(lVar6 + 0x5f8);
          plVar7 = *(long **)(lVar6 + 0x2d0);
          if (plVar2 != (long *)0x0) {
            (**(code **)(*plVar2 + 0x88))(plVar2,0,0);
          }
          if ((plVar7 != (long *)0x0) && (iVar1 = (**(code **)(*plVar7 + 0xa0))(plVar7), iVar1 != 0)
             ) {
            (**(code **)(*plVar7 + 0x88))(plVar7,0,0);
          }
        }
        DAT_100f83940 = 0xffffffff;
        DAT_100fdb5f0 = 0;
        DAT_100fdb5f8 = 0;
        DAT_100fdb60c = 0;
        local_38 = &local_48;
        DAT_100fdb5d8 = param_1;
        DAT_100fdb5e8 = param_1;
        lVar6 = FUN_100056b60(&DAT_100fdb548,&DAT_100fdb548,&DAT_100d09708,&local_38,&uStack_39);
        if (*(ulonglong *)(lVar6 + 0x30) == 0) {
          DAT_100f83940 = 3;
          *(undefined1 *)(lVar6 + 0x118) = 1;
          this = *(CGameSession **)PTR_s_instance_100f7da70;
          uVar5 = '\x03';
        }
        else {
          DAT_100f83940 = 4;
          this = *(CGameSession **)PTR_s_instance_100f7da70;
          uVar5 = '\x04';
        }
        CGameSession::SendPersonalLoot(this,uVar5,local_48,*(ulonglong *)(lVar6 + 0x30),0,0,0);
      }
    }
    else {
      DAT_100fdb5e8 = 0;
      DAT_100f83940 = 0xffffffff;
      DAT_100fdb5f0 = 0;
      DAT_100fdb5f8 = 0;
      CGameSession::SendLootBody(*(CGameSession **)PTR_s_instance_100f7da70,param_1,true);
      iVar1 = Candidate(pCVar3);
      if (iVar1 != 0) {
        DAT_100fdb604 = 0;
        DAT_100fdb605 = 0;
        DAT_100fdb608 = 0;
        DAT_100fdb5f0 = param_1;
      }
    }
  }
  return;
}
