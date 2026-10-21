// ==== MsgBoxCallback @ 100391db8 ====

/* CRandDungeon::MsgBoxCallback(void*) */

void __thiscall CRandDungeon::MsgBoxCallback(CRandDungeon *this,void *param_1)

{
  int iVar1;
  int iVar2;
  CGameSession *this_00;
  bool bVar3;
  long lVar4;
  
  *(undefined4 *)(this + 0x68) = 0xffffffff;
  iVar1 = *(int *)param_1;
  iVar2 = *(int *)this;
  if (iVar2 != 3) {
    if (iVar2 == 2) {
      if (iVar1 == 4) {
        this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
        bVar3 = false;
      }
      else {
        if (iVar1 != 2) {
          return;
        }
        *(undefined8 *)(this + 0x18) = 0xffffffffffffffff;
        *(undefined4 *)this = 3;
        if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
           (lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x358), lVar4 != 0)) {
          CRandDungeonDlg::InitRanDunBtnState((CRandDungeonDlg *)(lVar4 + 0x458));
        }
        this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
        bVar3 = true;
      }
      CGameSession::SendRandDungeonEnterMapConfirmResp(this_00,bVar3);
      *(undefined4 *)(this + 0x1c) = 0xffffffff;
      return;
    }
    if (iVar2 != 1) {
      return;
    }
  }
  if (iVar1 != 2) {
    return;
  }
  CGameSession::SendRandDungeonQuitQueue(*(CGameSession **)PTR_s_instance_100f7da70);
  return;
}
