// ==== SetLeftTimeText @ 10024eed4 ====

/* DlgLeaderBoard::SetLeftTimeText() */

void __thiscall DlgLeaderBoard::SetLeftTimeText(DlgLeaderBoard *this)

{
  bool bVar1;
  bool bVar2;
  char *pcVar3;
  undefined8 in_x6;
  undefined8 in_x7;
  ulong uVar4;
  ulong uVar5;
  undefined8 local_78;
  undefined8 local_70;
  char acStack_68 [64];
  long local_28;
  
  local_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_78 = 0;
  local_70 = 0;
  CLeaderBoard::GetLeftTime
            (*(CLeaderBoard **)PTR_s_instance_100f7da78,*(ushort *)(this + 600),
             (int *)((long)&local_70 + 4),(int *)&local_70,(int *)((long)&local_78 + 4),
             (int *)&local_78);
  bVar1 = local_70._4_4_ != 0;
  bVar2 = (int)local_70 != 0;
  if (bVar1 || bVar2) {
    pcVar3 = (char *)CStringManager::GetString(0x751);
    uVar4 = local_70 & 0xffffffff;
    uVar5 = local_70 >> 0x20;
    _sprintf(acStack_68,pcVar3);
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x338),
               acStack_68,0,0,0,in_x6,in_x7,uVar5,uVar4);
    *(undefined1 *)(*(long *)(this + 0x338) + 0x103) = 1;
  }
  else {
    pcVar3 = (char *)CStringManager::GetString(0x752);
    uVar4 = local_78 >> 0x20;
    _sprintf(acStack_68,pcVar3);
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x340),
               acStack_68,0,0,0,in_x6,in_x7,uVar4);
    *(undefined1 *)(*(long *)(this + 0x338) + 0x103) = 0;
  }
  *(bool *)(*(long *)(this + 0x340) + 0x103) = !bVar1 && !bVar2;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
