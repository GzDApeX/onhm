// ==== SendLootBody @ 10004a780 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendLootBody(unsigned long long, bool) */

void __thiscall CGameSession::SendLootBody(CGameSession *this,ulonglong param_1,bool param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined **local_190;
  undefined8 local_188;
  ulonglong *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  ulonglong local_15c;
  undefined1 local_154;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_2) {
    puVar3 = &DAT_100fdb490;
    local_190 = (undefined **)&DAT_100fdb490;
    FUN_10000b79c(&local_190,DAT_100fdb490);
    DAT_100fdb490 = (undefined8 *)0x0;
    DAT_100fdb488 = &DAT_100fdb490;
    DAT_100fdb498 = 0;
    local_190 = (undefined **)&DAT_100fdb4a8;
    FUN_10000b79c(&local_190,DAT_100fdb4a8);
    DAT_100fdb4a8 = 0;
    DAT_100fdb4a0 = &DAT_100fdb4a8;
    DAT_100fdb4b0 = 0;
    PersonalLoot::PublicInteraction(param_1,true);
    if (param_1 != 0) {
      puVar1 = DAT_100fdb490;
      puVar4 = puVar3;
      if (DAT_100fdb490 != (undefined8 *)0x0) {
        do {
          while (puVar2 = puVar1, puVar3 = puVar2, param_1 < (ulong)puVar2[4]) {
            puVar1 = (undefined8 *)*puVar2;
            puVar4 = puVar2;
            if ((undefined8 *)*puVar2 == (undefined8 *)0x0) goto LAB_10004a868;
          }
          if (param_1 <= (ulong)puVar2[4]) goto LAB_10004a920;
          puVar1 = (undefined8 *)puVar2[1];
        } while ((undefined8 *)puVar2[1] != (undefined8 *)0x0);
        puVar4 = puVar2 + 1;
      }
LAB_10004a868:
      puVar2 = operator_new(0x30);
      puVar2[4] = param_1;
      puVar2[5] = DAT_100d096f8;
      *puVar2 = 0;
      puVar2[1] = 0;
      puVar2[2] = puVar3;
      *puVar4 = puVar2;
      if ((undefined8 *)*DAT_100fdb488 != (undefined8 *)0x0) {
        DAT_100fdb488 = (undefined8 *)*DAT_100fdb488;
      }
      FUN_10000b484(DAT_100fdb490,puVar2);
      DAT_100fdb498 = DAT_100fdb498 + 1;
LAB_10004a920:
      puVar2[5] = 0x271000000000;
    }
  }
  else {
    FUN_100051bd4(&DAT_100fdb488,param_1);
    if (DAT_100fdb5d8 == param_1) {
      DAT_100fdb5e8 = 0;
      DAT_100f83940 = 0xffffffff;
      DAT_100fdb5f0 = 0;
      DAT_100fdb5f8 = 0;
      DAT_100fdb5d8 = 0;
      DAT_100fdb5fa = 0;
      RefreshPersonalLootUI(false);
    }
  }
  local_178 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_160 = 0x300;
  local_190 = &PTR_FUN_100e709f8;
  local_188 = 0x100;
  uStack_168 = _UNK_100d094d8;
  local_170 = 9;
  local_180 = &local_15c;
  local_15c = param_1;
  local_154 = param_2;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
  local_190 = &PTR_FUN_100e709f8;
  if ((local_180 != (ulonglong *)0x0) && (local_180 != &local_15c)) {
    operator_delete__(local_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
