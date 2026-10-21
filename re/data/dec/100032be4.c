// ==== UpdateAccountShop @ 100032be4 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::UpdateAccountShop(unsigned int) */

void __thiscall CGameSession::UpdateAccountShop(CGameSession *this,uint param_1)

{
  long lVar1;
  undefined **local_170;
  undefined8 local_168;
  undefined4 *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  undefined4 local_13c;
  undefined4 uStack_138;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((DAT_100fdb1c4 != 0) && (DAT_100fdb1d8 = DAT_100fdb1d8 + param_1, 0x752 < DAT_100fdb1d8 >> 4))
  {
    DAT_100fdb1c4 = 0;
    DAT_100fdb1f8 = DAT_100fdb1c8 == 1;
    if (DAT_100fdb1c8 != 2) {
      if (DAT_100fdb1cc == 2) {
        local_158 = 0;
        local_140 = 0xa61;
        INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
        local_170 = &PTR_FUN_100e709f8;
        local_168 = 0x100;
        uStack_148 = _UNK_100d09578;
        local_13c = 3;
        uStack_138 = (undefined4)DAT_100fdb1d0;
        local_150 = 8;
        local_160 = &local_13c;
        HandleBuyChatSticker(this,(INetPacket *)&local_170);
        local_170 = &PTR_FUN_100e709f8;
        if ((local_160 != (undefined4 *)0x0) && (local_160 != &local_13c)) {
          operator_delete__(local_160);
        }
        INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
      }
      else if (((DAT_100fdb1cc == 1) && (*(long *)PTR_s_instance_100f7db80 != 0)) &&
              (lVar1 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278), lVar1 != 0)) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
          DlgCreatePlayer::UnlockLastCharacterFailedWithError((int)lVar1);
          return;
        }
        goto LAB_100032d78;
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
LAB_100032d78:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
