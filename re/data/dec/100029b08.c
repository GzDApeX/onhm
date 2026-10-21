// ==== HandleRandDungeonQueueResult @ 100029b08 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleRandDungeonQueueResult(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleRandDungeonQueueResult(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  undefined *puVar3;
  ObjectMgr *this_00;
  long lVar4;
  undefined8 uVar5;
  CGameSession *pCVar6;
  
  puVar3 = PTR_s_instance_100f7db78;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    this_00 = *(ObjectMgr **)PTR_s_instance_100f7dbe0;
    this = (CGameSession *)0x0;
    if (this_00 != (ObjectMgr *)0x0) {
      uVar1 = *(long *)(param_1 + 0x18) + 4;
      if (*(ulong *)(param_1 + 0x28) < uVar1) {
        lVar4 = ObjectMgr::GetHero(this_00);
      }
      else {
        iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar1;
        lVar4 = ObjectMgr::GetHero(this_00);
        if (iVar2 != 0) {
          if (lVar4 == 0) {
            return (CGameSession *)0x0;
          }
          uVar5 = CStringManager::GetString(0x70c);
          pCVar6 = (CGameSession *)Hero::ReportError(uVar5,ram0x000100fdadf0,1,0);
          return pCVar6;
        }
      }
      if (*(long *)(param_1 + 0x18) + 4U <= *(ulong *)(param_1 + 0x28)) {
        DAT_100fd79e8 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
      }
      DAT_100fd79e8 = DAT_100fd79e8 * 1000;
      if (lVar4 != 0) {
        uVar5 = CStringManager::GetString(0x70b);
        Hero::ReportError(uVar5,DAT_100fdade4,1,0);
      }
      this = (CGameSession *)CRandDungeon::SetState((CRandDungeon *)&IGM::s_randDungeon,1);
      if (*(long *)(*(long *)puVar3 + 0x358) != 0) {
        pCVar6 = (CGameSession *)
                 CRandDungeonDlg::InitRanDunBtnState
                           ((CRandDungeonDlg *)(*(long *)(*(long *)puVar3 + 0x358) + 0x458));
        return pCVar6;
      }
    }
  }
  return this;
}
