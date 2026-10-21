// ==== HandleArenaCountDown @ 100064200 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleArenaCountDown(INetPacket&) */

void __thiscall CGameSession::HandleArenaCountDown(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  char *pcVar3;
  size_t sVar4;
  undefined8 ****ppppuVar5;
  undefined8 uVar6;
  ulong uVar7;
  byte in_w9;
  int unaff_w19;
  undefined8 uVar8;
  undefined1 local_178;
  undefined7 uStack_177;
  char local_161;
  undefined8 ***local_160;
  size_t sStack_158;
  undefined8 local_150;
  char acStack_148 [256];
  long local_48;
  
  puVar2 = PTR_s_instance_100f7db78;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    uVar7 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar7 + 1;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      in_w9 = *(byte *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar7 = uVar1;
    }
    if (*(ulong *)(param_1 + 0x28) < uVar7 + 4) {
LAB_100064284:
      CArena::SetState((CArena *)&IGM::s_arena,4);
      DAT_100fd75c8 = unaff_w19 * -1000 + 30000;
      if (unaff_w19 < 6) {
        if (*(DlgNumAnim **)(*(long *)puVar2 + 0x490) != (DlgNumAnim *)0x0) {
          DlgNumAnim::SetNumAndShow(*(DlgNumAnim **)(*(long *)puVar2 + 0x490),unaff_w19);
        }
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
          GS_GamePlay::EnableClientControl
                    (*(char **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58));
          return;
        }
        goto LAB_100064564;
      }
      local_150 = local_150 & 0xffffffffffffff;
      local_160 = (undefined8 ***)((ulong)local_160 & 0xffffffffffffff00);
      local_161 = '\0';
      local_178 = 0;
      _sprintf(acStack_148,"%d");
      std::string::assign((char *)&local_160);
      GetHtmlStringNew(&local_160,&local_178,0xffffffff,0,_DAT_100fdba54,0);
      pcVar3 = (char *)CStringManager::GetString(0x42f);
      _sprintf(acStack_148,pcVar3);
      IGM::ReceiveMsg(*(undefined8 *)puVar2,9,0,"",0,"",acStack_148,"",0xffffffff);
      if (local_161 < '\0') {
        operator_delete((void *)CONCAT71(uStack_177,local_178));
      }
    }
    else {
      unaff_w19 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar7 + 4;
      if ((in_w9 & 1) != 0) {
        if (unaff_w19 < 1) {
          CArena::SetState((CArena *)&IGM::s_arena,5);
          uVar8 = *(undefined8 *)puVar2;
          uVar6 = CStringManager::GetString(0x430);
          IGM::ReceiveMsg(uVar8,9,0,"",0,"",uVar6,"",0xffffffff);
          goto LAB_100064534;
        }
        goto LAB_100064284;
      }
      TranslateTime(unaff_w19,acStack_148,0x100,0x10);
      sVar4 = _strlen(acStack_148);
      if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar4 < 0x17) {
        local_150 = CONCAT17((char)sVar4,(undefined7)local_150);
        ppppuVar5 = &local_160;
      }
      else {
        uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
        uVar7 = 0x19;
        if (uVar1 != 0x18) {
          uVar7 = uVar1;
        }
        ppppuVar5 = operator_new(uVar7);
        local_150 = uVar7 | 0x8000000000000000;
        local_160 = ppppuVar5;
        sStack_158 = sVar4;
      }
      _memcpy(ppppuVar5,acStack_148,sVar4);
      *(undefined1 *)((long)ppppuVar5 + sVar4) = 0;
      pcVar3 = (char *)CStringManager::GetString(0x457);
      _sprintf(acStack_148,pcVar3);
      IGM::ReceiveMsg(*(undefined8 *)puVar2,9,0,"",0,"",acStack_148,"",0xffffffff);
      GS_GamePlay::EnableClientControl
                (*(char **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58));
    }
    if ((long)local_150 < 0) {
      operator_delete(local_160);
    }
  }
LAB_100064534:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
LAB_100064564:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
