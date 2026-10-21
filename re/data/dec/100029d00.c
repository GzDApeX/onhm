// ==== HandleRandDungeonQuitQueueResp @ 100029d00 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleRandDungeonQuitQueueResp(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleRandDungeonQuitQueueResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  undefined *puVar3;
  int iVar4;
  ObjectMgr *this_00;
  long lVar5;
  undefined8 uVar6;
  long *plVar7;
  CGameSession *pCVar8;
  
  puVar3 = PTR_s_instance_100f7db78;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    this_00 = *(ObjectMgr **)PTR_s_instance_100f7dbe0;
    this = (CGameSession *)0x0;
    if (this_00 != (ObjectMgr *)0x0) {
      uVar1 = *(long *)(param_1 + 0x18) + 4;
      if (*(ulong *)(param_1 + 0x28) < uVar1) {
        lVar5 = ObjectMgr::GetHero(this_00);
      }
      else {
        uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar1;
        lVar5 = ObjectMgr::GetHero(this_00);
        if ((uVar2 & 0xfffffffd) == 0) {
          if (uVar2 == 0 && lVar5 != 0) {
            uVar6 = CStringManager::GetString(0x70d);
            Hero::ReportError(uVar6,DAT_100fdade4,1,0);
          }
          iVar4 = CRandDungeon::IsMsgBoxShow((CRandDungeon *)&IGM::s_randDungeon,5);
          if (iVar4 != 0) {
            CRandDungeon::ShowMsgBox((CRandDungeon *)&IGM::s_randDungeon,5,0);
          }
          CRandDungeon::SetState((CRandDungeon *)&IGM::s_randDungeon,0);
          lVar5 = *(long *)puVar3;
          plVar7 = *(long **)(lVar5 + 0x3c0);
          pCVar8 = (CGameSession *)0x0;
          if (plVar7 != (long *)0x0) {
            pCVar8 = (CGameSession *)(**(code **)(*plVar7 + 0x88))(plVar7,0,1);
            lVar5 = *(long *)puVar3;
          }
          if (*(long *)(lVar5 + 0x358) == 0) {
            return pCVar8;
          }
          pCVar8 = (CGameSession *)
                   CRandDungeonDlg::InitRanDunBtnState
                             ((CRandDungeonDlg *)(*(long *)(lVar5 + 0x358) + 0x458));
          return pCVar8;
        }
      }
      if (lVar5 != 0) {
        uVar6 = CStringManager::GetString(0x70e);
        Hero::ReportError(uVar6,ram0x000100fdadf0,1,0);
      }
      plVar7 = *(long **)(*(long *)puVar3 + 0x3c0);
      this = (CGameSession *)0x0;
      if (plVar7 != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x000100029e40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        pCVar8 = (CGameSession *)(**(code **)(*plVar7 + 0x88))(plVar7,0,1);
        return pCVar8;
      }
    }
  }
  return this;
}
