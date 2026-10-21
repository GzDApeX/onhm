// ==== SendHelloProfiteer @ 10004b990 ====

/* WARNING: Removing unreachable block (ram,0x00010004bae4) */
/* CGameSession::SendHelloProfiteer(unsigned long long) */

void __thiscall CGameSession::SendHelloProfiteer(CGameSession *this,ulonglong param_1)

{
  undefined *puVar1;
  DlgBuy DVar2;
  long lVar3;
  DlgBuy *this_00;
  undefined **local_190;
  undefined8 local_188;
  ulonglong *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  ulonglong local_15c;
  undefined4 uStack_154;
  undefined4 uStack_150;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar3 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,param_1);
  puVar1 = PTR_s_instance_100f7db78;
  if ((lVar3 == 0) || (((**(uint **)(lVar3 + 0x18) ^ 0xffffffff) & 0x40a) != 0)) {
    DVar2 = (DlgBuy)0x0;
  }
  else {
    DVar2 = (DlgBuy)(*(int *)(lVar3 + 0x760) == 0xa34);
  }
  DAT_100fdb528 = DAT_100fdb520;
  lVar3 = *(long *)PTR_s_instance_100f7db78;
  DAT_100fdb538 = DVar2;
  DAT_100fdb540 = param_1;
  if (lVar3 != 0) {
    this_00 = *(DlgBuy **)(lVar3 + 0x380);
    if (this_00 != (DlgBuy *)0x0) {
      this_00[0x261] = DVar2;
      DlgBuy::ClearItem(this_00);
      lVar3 = *(long *)puVar1;
    }
    if (*(long *)(lVar3 + 0x398) != 0) {
      DlgGoodsDesc::_Close(SUB81(*(long *)(lVar3 + 0x398),0));
    }
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  uStack_168 = 8;
  local_170 = 8;
  if ((bool)DVar2) {
    uStack_154 = 0x4e4b5031;
    uStack_168 = 0x10;
    uStack_150 = 3;
    local_170 = 0x10;
  }
  local_160 = 0x324;
  local_178 = 0;
  local_188 = 0x100;
  local_190 = &PTR_FUN_100e709f8;
  local_180 = &local_15c;
  local_15c = param_1;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
  local_190 = &PTR_FUN_100e709f8;
  if ((local_180 != (ulonglong *)0x0) && (local_180 != &local_15c)) {
    operator_delete__(local_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
