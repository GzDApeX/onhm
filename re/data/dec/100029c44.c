// ==== HandleRandDungeonEnterMapConfirm @ 100029c44 ====

/* CGameSession::HandleRandDungeonEnterMapConfirm(INetPacket&) */

void __thiscall
CGameSession::HandleRandDungeonEnterMapConfirm(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  undefined4 unaff_w20;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w20 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  puVar2 = PTR_s_instance_100f7db78;
  if (*(long *)PTR_s_instance_100f7db78 == 0) {
    SendRandDungeonEnterMapConfirmResp(*(CGameSession **)PTR_s_instance_100f7da70,false);
    DAT_100fd79e4 = 0xffffffff;
  }
  else {
    CRandDungeon::SetState((CRandDungeon *)&IGM::s_randDungeon,2);
    DAT_100fd7a50 = unaff_w20;
    CRandDungeon::ShowMsgBox((CRandDungeon *)&IGM::s_randDungeon,1,1);
    if (*(long *)(*(long *)puVar2 + 0x358) != 0) {
      CRandDungeonDlg::InitRanDunBtnState
                ((CRandDungeonDlg *)(*(long *)(*(long *)puVar2 + 0x358) + 0x458));
      return;
    }
  }
  return;
}
