// ==== RefreshNickShopQuote @ 10004bd08 ====

/* WARNING: Removing unreachable block (ram,0x00010004be38) */
/* CGameSession::RefreshNickShopQuote() */

void __thiscall CGameSession::RefreshNickShopQuote(CGameSession *this)

{
  undefined *puVar1;
  long lVar2;
  char *pcVar3;
  DlgBuy *this_00;
  undefined **local_180;
  undefined8 local_178;
  long *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  long local_14c;
  undefined4 local_144;
  undefined4 uStack_140;
  long local_48;
  
  puVar1 = PTR_s_instance_100f7dbe0;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (DAT_100fdb538 == '\x01') {
    lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (lVar2 != 0) {
      ObjectMgr::GetHero(*(ObjectMgr **)puVar1);
      pcVar3 = (char *)CStringManager::GetString(0x8b6);
      Hero::ReportError(pcVar3,0);
    }
    puVar1 = PTR_s_instance_100f7db78;
    if (DAT_100fdb540 == 0) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
        SendHelloNick(this);
        return;
      }
      goto LAB_10004bf18;
    }
    DAT_100fdb538 = '\x01';
    DAT_100fdb528 = DAT_100fdb520;
    lVar2 = *(long *)PTR_s_instance_100f7db78;
    if (lVar2 != 0) {
      this_00 = *(DlgBuy **)(lVar2 + 0x380);
      if (this_00 != (DlgBuy *)0x0) {
        this_00[0x261] = (DlgBuy)0x1;
        DlgBuy::ClearItem(this_00);
        lVar2 = *(long *)puVar1;
      }
      if (*(long *)(lVar2 + 0x398) != 0) {
        DlgGoodsDesc::_Close(SUB81(*(long *)(lVar2 + 0x398),0));
      }
    }
    local_168 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_150 = 0x324;
    local_180 = &PTR_FUN_100e709f8;
    local_178 = 0x100;
    local_14c = DAT_100fdb540;
    local_144 = 0x4e4b5031;
    uStack_158 = 0x10;
    uStack_140 = 3;
    local_160 = 0x10;
    local_170 = &local_14c;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
    local_180 = &PTR_FUN_100e709f8;
    if ((local_170 != (long *)0x0) && (local_170 != &local_14c)) {
      operator_delete__(local_170);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
LAB_10004bf18:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
