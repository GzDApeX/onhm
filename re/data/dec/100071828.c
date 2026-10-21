// ==== SendPlayerTradeUpdate @ 100071828 ====

/* CGameSession::SendPlayerTradeUpdate() */

void __thiscall CGameSession::SendPlayerTradeUpdate(CGameSession *this)

{
  long lVar1;
  undefined **local_180;
  undefined8 local_178;
  undefined1 *puStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined2 local_150;
  undefined1 auStack_14c [260];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar1 = *(long *)(this + 0x5c0);
  if (lVar1 != 0) {
    *(undefined1 *)(lVar1 + 0x8990) = 0;
    *(undefined1 *)(lVar1 + 0x89d8) = 0;
    local_158 = 0;
    uStack_160 = 0;
    local_168 = 0;
    puStack_170 = (undefined1 *)0x0;
    local_178 = 0;
    local_150 = 0x688;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_180 = &PTR_FUN_100e709f8;
    FUN_100071940(lVar1 + 0x8920,&local_180);
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
    local_180 = &PTR_FUN_100e709f8;
    if ((puStack_170 != (undefined1 *)0x0) && (puStack_170 != auStack_14c)) {
      operator_delete__(puStack_170);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
