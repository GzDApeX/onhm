// ==== SendItemStorageUpgrade @ 10004afd8 ====

/* WARNING: Removing unreachable block (ram,0x00010004b060) */
/* CGameSession::SendItemStorageUpgrade(StorageType, unsigned int, unsigned int) */

void __thiscall
CGameSession::SendItemStorageUpgrade
          (CGameSession *this,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined **local_180;
  undefined8 local_178;
  undefined4 *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  undefined4 local_14c;
  undefined4 uStack_148;
  undefined4 uStack_144;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_168 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_150 = 0x310;
  local_180 = &PTR_FUN_100e709f8;
  local_178 = 0x100;
  uStack_158 = 0xc;
  local_160 = 0xc;
  local_170 = &local_14c;
  local_14c = param_2;
  uStack_148 = param_4;
  uStack_144 = param_3;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
  local_180 = &PTR_FUN_100e709f8;
  if ((local_170 != (undefined4 *)0x0) && (local_170 != &local_14c)) {
    operator_delete__(local_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
