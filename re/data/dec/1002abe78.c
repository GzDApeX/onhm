// ==== _InitText @ 1002abe78 ====

/* DlgSelRanDungeonProf::_InitText() */

void __thiscall DlgSelRanDungeonProf::_InitText(DlgSelRanDungeonProf *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  char *pcVar3;
  int iVar4;
  undefined8 uVar5;
  long lVar6;
  ulong uVar7;
  char acStack_148 [256];
  long local_48;
  
  puVar1 = PTR_s_instance_100f7db78;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (DAT_100fd7a30 == 1) {
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x288),
               *(undefined8 *)(this + (long)DAT_100fd7a50 * 8 + 0x2b8),0,0,0);
    lVar6 = *(long *)puVar1;
    uVar5 = *(undefined8 *)(this + 600);
    uVar2 = CStringManager::GetString(0x71f);
    BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
    lVar6 = *(long *)puVar1;
    uVar5 = *(undefined8 *)(this + 0x260);
    uVar2 = CStringManager::GetString(0x720);
    BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
    lVar6 = *(long *)puVar1;
    uVar5 = *(undefined8 *)(this + 0x298);
    uVar2 = CStringManager::GetString(0x721);
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
      BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
      return;
    }
    goto LAB_1002ac148;
  }
  if (DAT_100fd7a30 == 3) {
    lVar6 = *(long *)PTR_s_instance_100f7db78;
    uVar5 = *(undefined8 *)(this + 600);
    uVar2 = CStringManager::GetString(0x718);
    BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
    if (DAT_100fd79d8 == 2) {
      uVar7 = (ulong)DAT_100fd79dc;
      if ((-1 < (int)DAT_100fd79dc) &&
         ((int)DAT_100fd79dc < (int)((ulong)(DAT_100fd7a40 - DAT_100fd7a38) >> 5))) {
        pcVar3 = (char *)CStringManager::GetString(0x71e);
        iVar4 = *(int *)(DAT_100fd7a38 + uVar7 * 0x20 + 8);
        goto LAB_1002ac034;
      }
    }
    else {
      pcVar3 = (char *)CStringManager::GetString(0x71e);
      iVar4 = 0x700;
      if (DAT_100fd79d8 != 0) {
        iVar4 = 0x701;
      }
LAB_1002ac034:
      CStringManager::GetString(iVar4);
      _sprintf(acStack_148,pcVar3);
    }
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x260),acStack_148,0,0,0);
    lVar6 = *(long *)puVar1;
    uVar5 = *(undefined8 *)(this + 0x298);
    uVar2 = CStringManager::GetString(3);
    BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
    lVar6 = *(long *)puVar1;
    uVar5 = *(undefined8 *)(this + 0x280);
    uVar2 = CStringManager::GetString(0x719);
    BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
    lVar6 = *(long *)puVar1;
    uVar5 = *(undefined8 *)(this + 0x288);
    uVar2 = CStringManager::GetString(0x71a);
    BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
    lVar6 = *(long *)puVar1;
    uVar5 = *(undefined8 *)(this + 0x290);
    uVar2 = CStringManager::GetString(0x71b);
    BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
LAB_1002ac148:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
