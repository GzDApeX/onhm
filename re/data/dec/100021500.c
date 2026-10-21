// ==== HandleCaptureResult @ 100021500 ====

/* CGameSession::HandleCaptureResult(INetPacket&) */

void __thiscall CGameSession::HandleCaptureResult(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined4 uVar2;
  long lVar3;
  char *pcVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  int unaff_w20;
  int iVar10;
  undefined1 auStack_138 [256];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w20 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar3 != 0) {
    if (unaff_w20 == 2) {
      uVar7 = *(ulong *)(param_1 + 0x18);
      uVar1 = uVar7 + 4;
      uVar8 = *(ulong *)(param_1 + 0x28);
      if (uVar8 < uVar1) {
        iVar10 = 2;
        uVar9 = uVar1;
        if (uVar1 <= uVar8) goto LAB_100021600;
LAB_1000216a8:
        uVar2 = 0;
      }
      else {
        iVar10 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar9 = uVar7 + 8;
        uVar7 = uVar1;
        if (uVar8 < uVar9) goto LAB_1000216a8;
LAB_100021600:
        uVar2 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar9;
      }
      CDbStringMgr<String_Creature>::GetUtf8String
                (uVar2,auStack_138,*(undefined4 *)PTR_m_curLang_100f7d650);
      if (iVar10 == 0) {
        pcVar4 = (char *)CStringManager::GetString(0x6be);
        _sprintf(&DAT_100fda92c,pcVar4);
        uVar5 = 1;
      }
      else {
        pcVar4 = (char *)CStringManager::GetString(0x6bc);
        _sprintf(&DAT_100fda92c,pcVar4);
        uVar5 = 9;
      }
      uVar6 = *(undefined8 *)PTR_s_instance_100f7db78;
      pcVar4 = "";
    }
    else {
      if (unaff_w20 != 1) {
        if (unaff_w20 == 0) {
          pcVar4 = (char *)CStringManager::GetString(0x6bb);
          if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
            Hero::ReportError(pcVar4,0);
            return;
          }
          goto LAB_100021788;
        }
        goto LAB_10002175c;
      }
      uVar5 = CStringManager::GetString(0x6ba);
      Hero::ReportError(uVar5,0xff00ffff,0,0);
      uVar1 = *(long *)(param_1 + 0x18) + 4;
      if (*(ulong *)(param_1 + 0x28) < uVar1) {
        uVar2 = 1;
      }
      else {
        uVar2 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar1;
      }
      CDbStringMgr<String_Creature>::GetUtf8String
                (uVar2,auStack_138,*(undefined4 *)PTR_m_curLang_100f7d650);
      pcVar4 = (char *)CStringManager::GetString(0x6bd);
      _sprintf(&DAT_100fda92c,pcVar4);
      uVar6 = *(undefined8 *)PTR_s_instance_100f7db78;
      uVar5 = 9;
      pcVar4 = (char *)0x0;
    }
    IGM::ReceiveMsg(uVar6,uVar5,0,"",0,"",&DAT_100fda92c,pcVar4,0xffffffff);
  }
LAB_10002175c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
LAB_100021788:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
