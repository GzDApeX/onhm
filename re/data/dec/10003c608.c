// ==== SendPlayerState @ 10003c608 ====

/* CGameSession::SendPlayerState(int, Hero*, bool) */

void __thiscall
CGameSession::SendPlayerState(CGameSession *this,int param_1,Hero *param_2,bool param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined **local_190;
  undefined8 local_188;
  undefined1 *puStack_180;
  undefined8 uStack_178;
  undefined2 uStack_170;
  undefined6 local_16e;
  undefined2 uStack_168;
  undefined6 uStack_166;
  short sStack_160;
  undefined1 auStack_15c [260];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_166 = 0;
  sStack_160 = 0;
  uStack_168 = 0;
  uStack_170 = 0;
  local_16e = 0;
  uStack_178 = 0;
  puStack_180 = (undefined1 *)0x0;
  local_188 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_190 = &PTR_FUN_100e709f8;
  Unit::InitMoveInfo((Unit *)param_2,(MoveInfo *)(param_2 + 0x7f28));
  if (param_3) {
    uVar1 = param_1 & 0x7f8;
    uVar3 = uVar1 - 0xa0;
    if (uVar1 < 0xa8) {
      uVar3 = uVar1;
    }
    if (uVar3 - 0x28 < 0x28) goto LAB_10003c76c;
  }
  else {
    iVar2 = (**(code **)(*(long *)param_2 + 0x130))(param_2);
    uVar3 = 0x20;
    if (iVar2 == 0) {
      uVar3 = 0x28;
    }
  }
  uVar3 = uVar3 - 8 >> 3;
  if (uVar3 < 9) {
    if (uVar3 - 2 < 2) {
      sStack_160 = 0x223;
    }
    else {
      if (uVar3 == 0) goto LAB_10003c738;
      if (uVar3 == 4) {
        sStack_160 = 0x22a;
      }
    }
  }
  else if (uVar3 - 0xb < 2) {
LAB_10003c738:
    sStack_160 = 0x224;
  }
  else if (uVar3 == 9) {
    if ((param_1 & 7U) == 5) goto LAB_10003c738;
    sStack_160 = 0x22c;
  }
  else if (uVar3 == 0xd) {
    sStack_160 = 0x22b;
  }
  MoveInfo::write((MoveInfo *)(param_2 + 0x7f28),(INetPacket *)&local_190);
  if (sStack_160 != 0) {
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
    *(undefined4 *)(param_2 + 0x7f20) = 0;
    *(undefined4 *)(param_2 + 0x7f00) = 0;
  }
LAB_10003c76c:
  local_190 = &PTR_FUN_100e709f8;
  if ((puStack_180 != (undefined1 *)0x0) && (puStack_180 != auStack_15c)) {
    operator_delete__(puStack_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
