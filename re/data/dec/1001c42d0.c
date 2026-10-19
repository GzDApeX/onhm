// ==== AuctionSingleResp @ 1001c42d0 ====

/* DlgAuction::AuctionSingleResp(int) */

void __thiscall DlgAuction::AuctionSingleResp(DlgAuction *this,int param_1)

{
  long lVar1;
  undefined8 uVar2;
  char *pcVar3;
  undefined8 in_stack_ffffffffffffffa0;
  undefined4 in_stack_ffffffffffffffc0;
  uint in_stack_ffffffffffffffc8;
  uint in_stack_ffffffffffffffd0;
  undefined1 in_stack_ffffffffffffffd8;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (param_1 < 1) {
    if (param_1 == -1) {
      lVar1 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
      if (lVar1 != 0) {
        uVar2 = CStringManager::GetString(0x20a4);
        DlgMsgBox::ShowMsg(lVar1,uVar2,0,10,2,1,0,0,
                           CONCAT62((uint6)((ulong)in_stack_ffffffffffffffa0 >> 0x10) &
                                    0xffffffffff00,1),"","",0,0x10,DAT_100fe54b0,DAT_100fe54b0,0);
      }
    }
    else if ((param_1 == 0) && (lVar1 != 0)) {
      pcVar3 = (char *)CStringManager::GetString(0x525);
      Hero::ReportError(pcVar3,0);
    }
  }
  else {
    if (lVar1 != 0) {
      uVar2 = CStringManager::GetString(0x52a);
      Hero::ReportError(uVar2,DAT_100fe54cc,0,0);
    }
    CGameSession::SendGetAuctionOfTypeOrderByType
              ((uint)*(undefined8 *)PTR_s_instance_100f7da70,10,*(uint *)(this + 0x2d8),0,0,0,0,0,0,
               0,0,0,CONCAT31((int3)((uint)in_stack_ffffffffffffffc0 >> 8),1),
               in_stack_ffffffffffffffc8,in_stack_ffffffffffffffd0,(bool)in_stack_ffffffffffffffd8);
  }
  *(undefined8 *)(this + 0x2d8) = 0;
  return;
}
