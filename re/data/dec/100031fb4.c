// ==== RequestAccountShop @ 100031fb4 ====

/* WARNING: Removing unreachable block (ram,0x0001000320fc) */
/* WARNING: Removing unreachable block (ram,0x00010003214c) */
/* WARNING: Removing unreachable block (ram,0x000100032198) */
/* WARNING: Removing unreachable block (ram,0x000100032200) */
/* CGameSession::RequestAccountShop(unsigned int, unsigned int, unsigned int) */

void __thiscall
CGameSession::RequestAccountShop(CGameSession *this,uint param_1,uint param_2,uint param_3)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 *puVar3;
  bool bVar4;
  undefined **local_190;
  undefined8 local_188;
  undefined4 *local_180;
  undefined8 local_178;
  long local_170;
  ulong uStack_168;
  undefined2 local_160;
  undefined4 local_15c;
  int iStack_158;
  uint uStack_154;
  uint uStack_150;
  uint uStack_14c;
  undefined2 uStack_148;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (DAT_100fdb1c4 == 0) {
    if (DAT_100fdb1f8 != '\0') {
      param_1 = 1;
      param_2 = DAT_100fdb1cc;
      param_3 = (uint)DAT_100fdb1d0;
    }
    if (param_1 == 1) {
      uVar2 = DAT_100fdb1e8;
      if (-1 < (char)DAT_100fdb1f0._7_1_) {
        uVar2 = (ulong)DAT_100fdb1f0._7_1_;
      }
      if ((uVar2 != 0x20 || param_2 != DAT_100fdb1cc) ||
         (bVar4 = param_3 != (uint)DAT_100fdb1d0, param_3 = (uint)DAT_100fdb1d0,
         DAT_100fdb1cc == 2 && bVar4)) goto LAB_1000322ec;
    }
    else if ((char)DAT_100fdb1f0._7_1_ < '\0') {
      *(undefined1 *)CONCAT71(DAT_100fdb1e0._1_7_,(undefined1)DAT_100fdb1e0) = 0;
      DAT_100fdb1e8 = 0;
    }
    else {
      DAT_100fdb1e0._0_1_ = 0;
      DAT_100fdb1f0._7_1_ = 0;
    }
    DAT_100fdb1c4 = 1;
    if (1 < DAT_100fdb1c0 + 1U) {
      DAT_100fdb1c4 = DAT_100fdb1c0 + 1;
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    uVar2 = DAT_100fdb1e8;
    if (-1 < (char)DAT_100fdb1f0._7_1_) {
      uVar2 = (ulong)DAT_100fdb1f0._7_1_;
    }
    local_15c = 1;
    local_160 = 0x70;
    local_178 = 0;
    local_188 = 0x100;
    local_190 = &PTR_FUN_100e709f8;
    DAT_100fdb1d8 = 0;
    uStack_168 = 0x16;
    uStack_148 = (undefined2)uVar2;
    local_170 = 0x16;
    uVar2 = uVar2 & 0xffff;
    DAT_100fdb1c0 = DAT_100fdb1c4;
    DAT_100fdb1c8 = param_1;
    DAT_100fdb1cc = param_2;
    DAT_100fdb1d0._0_4_ = param_3;
    local_180 = &local_15c;
    iStack_158 = DAT_100fdb1c4;
    uStack_154 = param_1;
    uStack_150 = param_2;
    uStack_14c = param_3;
    if (uVar2 != 0) {
      puVar3 = (undefined8 *)CONCAT71(DAT_100fdb1e0._1_7_,(undefined1)DAT_100fdb1e0);
      if (-1 < (char)DAT_100fdb1f0._7_1_) {
        puVar3 = &DAT_100fdb1e0;
      }
      uVar1 = uVar2 + 0x16;
      if (0x100 < uVar1) {
        (*(code *)PTR_FUN_100e70a10)(&local_190,uVar1);
      }
      if (uStack_168 < uVar1) {
        uStack_168 = uVar1;
      }
      _memcpy((void *)((long)local_180 + local_170),puVar3,uVar2);
      local_170 = local_170 + uVar2;
    }
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
    local_190 = &PTR_FUN_100e709f8;
    if ((local_180 != (undefined4 *)0x0) && (local_180 != &local_15c)) {
      operator_delete__(local_180);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
LAB_1000322ec:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
