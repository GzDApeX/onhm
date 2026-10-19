// ==== SendUseItem @ 10004b568 ====

/* CGameSession::SendUseItem(int, unsigned long long, SpellCastTarget&) */

void __thiscall
CGameSession::SendUseItem(CGameSession *this,int param_1,ulonglong param_2,SpellCastTarget *param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  long lVar3;
  Item *this_00;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined **local_1a0;
  undefined8 local_198;
  int *local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined2 local_170;
  int local_16c;
  ulonglong local_168;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_2 != 0) {
    puVar4 = &DAT_100fdb490;
    puVar1 = DAT_100fdb490;
    puVar5 = puVar4;
    if (DAT_100fdb490 != (undefined8 *)0x0) {
      do {
        while (puVar2 = puVar1, puVar4 = puVar2, param_2 < (ulong)puVar2[4]) {
          puVar1 = (undefined8 *)*puVar2;
          puVar5 = puVar2;
          if ((undefined8 *)*puVar2 == (undefined8 *)0x0) goto LAB_10004b5f8;
        }
        if (param_2 <= (ulong)puVar2[4]) goto LAB_10004b650;
        puVar1 = (undefined8 *)puVar2[1];
      } while ((undefined8 *)puVar2[1] != (undefined8 *)0x0);
      puVar5 = puVar2 + 1;
    }
LAB_10004b5f8:
    puVar2 = operator_new(0x30);
    puVar2[4] = param_2;
    puVar2[5] = DAT_100d096f8;
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = puVar4;
    *puVar5 = puVar2;
    if ((long *)*DAT_100fdb488 != (long *)0x0) {
      DAT_100fdb488 = (long *)*DAT_100fdb488;
    }
    FUN_10000b484(DAT_100fdb490,puVar2);
    DAT_100fdb498 = DAT_100fdb498 + 1;
LAB_10004b650:
    puVar2[5] = 0x271000000000;
  }
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if ((((lVar3 != 0) &&
       (this_00 = (Item *)ItemStorage::GetItemByGuid(*(ItemStorage **)(lVar3 + 0x8900),param_2),
       this_00 != (Item *)0x0)) && (lVar3 = Item::GetProto(this_00), lVar3 != 0)) &&
     (((byte)param_3[8] & 1) != 0)) {
    lVar3 = Item::GetProto(this_00);
    if (*(int *)(lVar3 + 0xec) == 1) {
      lVar3 = Item::GetProto(this_00);
      LootPrizeRouting::SpellRequested(*(uint *)(lVar3 + 0xe8),*(ulonglong *)param_3);
    }
    lVar3 = Item::GetProto(this_00);
    if (*(int *)(lVar3 + 0x104) == 1) {
      lVar3 = Item::GetProto(this_00);
      LootPrizeRouting::SpellRequested(*(uint *)(lVar3 + 0x100),*(ulonglong *)param_3);
    }
  }
  local_188 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_170 = 0x31b;
  local_1a0 = &PTR_FUN_100e709f8;
  local_198 = 0x100;
  uStack_178 = 0xc;
  local_180 = 0xc;
  local_190 = &local_16c;
  local_16c = param_1;
  local_168 = param_2;
  SpellCastTarget::Write(param_3,(INetPacket *)&local_1a0);
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a0);
  local_1a0 = &PTR_FUN_100e709f8;
  if ((local_190 != (int *)0x0) && (local_190 != &local_16c)) {
    operator_delete__(local_190);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
