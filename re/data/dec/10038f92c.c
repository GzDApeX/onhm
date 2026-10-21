// ==== UpdateSOSOption @ 10038f92c ====

/* PopupMenuOption::UpdateSOSOption(int) */

void PopupMenuOption::UpdateSOSOption(int param_1)

{
  uint uVar1;
  ulong uVar2;
  long lVar3;
  char *pcVar4;
  int iVar5;
  undefined8 uVar6;
  int iVar8;
  undefined1 auVar7 [16];
  char acStack_1b8 [256];
  char acStack_b8 [128];
  long local_38;
  
  uVar2 = (ulong)(uint)param_1;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(char *)(uVar2 + 0xd70) == '\x01') {
    lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    uVar1 = *(uint *)(lVar3 + 0x89e0);
    auVar7 = NEON_umull(CONCAT44(uVar1,uVar1),DAT_100d155a0,4);
    uVar6 = NEON_ushl(CONCAT44(auVar7._12_4_,auVar7._4_4_),DAT_100d155a8,4);
    auVar7 = NEON_umull(uVar6,0x444444504444445,4);
    iVar5 = (int)uVar6 + auVar7._4_4_ * -0x3c;
    iVar8 = (int)((ulong)uVar6 >> 0x20) + auVar7._12_4_ * -0x3c;
    if ((uVar1 < 3600000) && (iVar5 == 0 && iVar8 == 0)) {
      *(undefined1 *)(*(long *)(uVar2 + 0x730) + 0x103) = 0;
      *(undefined1 *)(uVar2 + 0xd70) = 0;
      if ((*(char *)(*(long *)PTR_s_instance_100f7dbd8 + 0x71) != '\x01') ||
         (*(char *)(*(long *)PTR_s_instance_100f7dbd8 + 0x69) == '\x01')) {
        *(undefined1 *)(*(long *)(uVar2 + 0x6d8) + 0x103) = 1;
        *(undefined1 *)(*(long *)(uVar2 + 0x6e0) + 0x103) = 1;
        *(undefined1 *)(*(long *)(uVar2 + 0x6e8) + 0x103) = 0;
        *(undefined1 *)(*(long *)(uVar2 + 0x6f0) + 0x103) = 0;
        *(undefined1 *)(uVar2 + 0x718) = 1;
      }
    }
    else {
      CStringManager::UniformTime(acStack_b8,0x80,-1,-1,-1,uVar1 / 3600000,iVar8,iVar5);
      pcVar4 = (char *)CStringManager::GetString(800);
      _sprintf(acStack_1b8,pcVar4);
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(uVar2 + 0x730),
                 acStack_1b8,0,0,0);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
