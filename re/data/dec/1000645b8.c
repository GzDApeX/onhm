// ==== HandleArenaResult @ 1000645b8 ====

/* CGameSession::HandleArenaResult(INetPacket&) */

void __thiscall CGameSession::HandleArenaResult(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  char *pcVar4;
  DlgPVPResultAnim *this_00;
  long lVar5;
  TimedEvent *pTVar6;
  undefined8 *puVar7;
  bool bVar8;
  uint uVar9;
  int iVar10;
  char acStack_238 [512];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  CArena::LoadPVPResultFromNetpack((CArena *)&IGM::s_arena,param_1);
  iVar3 = CArena::GetMyBattleResult((CArena *)&IGM::s_arena);
  iVar10 = 0x437;
  if (iVar3 == 1) {
    iVar10 = 0x436;
  }
  uVar9 = 0x3e1;
  if (iVar3 == 1) {
    uVar9 = 0x3e4;
  }
  iVar1 = 0x435;
  if (iVar3 != 0) {
    iVar1 = iVar10;
  }
  uVar2 = 0x3e5;
  if (iVar3 != 0) {
    uVar2 = uVar9;
  }
  pcVar4 = (char *)CStringManager::GetString(iVar1);
  _sprintf(acStack_238,pcVar4);
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgPVPResultAnim **)(*(long *)PTR_s_instance_100f7db78 + 0x5b0),
     this_00 != (DlgPVPResultAnim *)0x0)) {
    if (iVar3 == 0) {
      bVar8 = true;
    }
    else {
      if (iVar3 != 1) goto LAB_10006466c;
      bVar8 = false;
    }
    DlgPVPResultAnim::PlayAnim(this_00,bVar8);
  }
LAB_10006466c:
  CSoundUtility::PlaySoundItem(uVar2,(vector3d *)0x0,0,true,1.0);
  lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar5 == 0) {
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
      return;
    }
  }
  else {
    pTVar6 = operator_new(0x38);
    puVar7 = operator_new(0x20);
    *puVar7 = &PTR_FUN_100e71090;
    puVar7[1] = lVar5;
    puVar7[2] = Hero::ShowPVPResult;
    puVar7[3] = 0;
    *(long *)pTVar6 = lVar5;
    *(undefined8 **)(pTVar6 + 8) = puVar7;
    *(undefined4 *)(pTVar6 + 0x10) = 3;
    *(undefined2 *)(pTVar6 + 0x14) = 0;
    *(undefined8 *)(pTVar6 + 0x20) = 5000;
    *(undefined8 *)(pTVar6 + 0x18) = 5000;
    *(undefined2 *)(pTVar6 + 0x28) = 1;
    pTVar6[0x2a] = (TimedEvent)0x0;
    *(undefined8 *)(pTVar6 + 0x30) = 0;
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
      EventableObject::event_AddEvent((EventableObject *)(lVar5 + 0x6f8),pTVar6);
      return;
    }
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
