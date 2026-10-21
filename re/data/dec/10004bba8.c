// ==== SendHelloNick @ 10004bba8 ====

/* CGameSession::SendHelloNick() */

void __thiscall CGameSession::SendHelloNick(CGameSession *this)

{
  undefined *puVar1;
  DlgBuy *this_00;
  long lVar2;
  undefined **local_180;
  undefined8 local_178;
  undefined8 *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  undefined8 local_14c [32];
  long local_48;
  
  puVar1 = PTR_s_instance_100f7db78;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  DAT_100fdb538 = 1;
  DAT_100fdb540 = 0;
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
  local_150 = 0xa57;
  local_180 = &PTR_FUN_100e709f8;
  local_178 = 0x100;
  local_14c[0] = DAT_100d09700;
  uStack_158 = 8;
  local_160 = 8;
  local_170 = local_14c;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
  local_180 = &PTR_FUN_100e709f8;
  if ((local_170 != (undefined8 *)0x0) && (local_170 != local_14c)) {
    operator_delete__(local_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
