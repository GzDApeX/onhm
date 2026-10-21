// ==== HandleQueryItemProtoRespon @ 10004e474 ====

/* CGameSession::HandleQueryItemProtoRespon(INetPacket&) */

void __thiscall CGameSession::HandleQueryItemProtoRespon(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  long lVar2;
  int in_w8;
  ulong uVar3;
  ulong uVar4;
  Hero *pHVar5;
  long lVar6;
  ItemPrototype aIStack_2b0 [392];
  void *local_128;
  char local_111;
  void *local_100;
  char local_e9;
  void *local_c0;
  char local_a9;
  void *local_98;
  char local_81;
  void *local_80;
  void *local_78;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar3 + 4;
  if (uVar4 <= *(ulong *)(param_1 + 0x28)) {
    in_w8 = *(int *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar3 = uVar4;
  }
  if (uVar3 + 8 <= *(ulong *)(param_1 + 0x28)) {
    uVar4 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar3 + 8;
  }
  puVar1 = PTR_s_instance_100f7db78;
  if (in_w8 == 0x2b) {
    lVar6 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x398);
    if (lVar6 == 0) {
      return;
    }
    (**(code **)(*(long *)(lVar6 + 0x4e8) + 0x18))(lVar6 + 0x4e8);
    lVar2 = Item::GetProto((Item *)(lVar6 + 0x4e8));
    if (lVar2 != 0) {
      lVar2 = Item::GetProto((Item *)(lVar6 + 0x4e8));
      if (*(int *)(lVar2 + 0xe8) != 0) {
        pHVar5 = *(Hero **)(this + 0x5c0);
        lVar2 = Item::GetProto((Item *)(lVar6 + 0x4e8));
        Hero::LoadSpellProto(pHVar5,*(uint *)(lVar2 + 0xe8));
      }
      lVar2 = Item::GetProto((Item *)(lVar6 + 0x4e8));
      if (*(int *)(lVar2 + 0x100) != 0) {
        pHVar5 = *(Hero **)(this + 0x5c0);
        lVar2 = Item::GetProto((Item *)(lVar6 + 0x4e8));
        Hero::LoadSpellProto(pHVar5,*(uint *)(lVar2 + 0x100));
      }
    }
    lVar6 = Item::GetProto((Item *)(lVar6 + 0x4e8));
    if (lVar6 == 0) {
      return;
    }
    FUN_100054800(aIStack_2b0,lVar6);
    local_68 = *(undefined4 *)(lVar6 + 0x248);
    local_54 = *(undefined4 *)(lVar6 + 0x25c);
    local_64 = *(undefined4 *)(lVar6 + 0x24c);
    local_50 = *(undefined4 *)(lVar6 + 0x260);
    local_60 = *(undefined4 *)(lVar6 + 0x250);
    local_4c = *(undefined4 *)(lVar6 + 0x264);
    local_5c = *(undefined4 *)(lVar6 + 0x254);
    local_48 = *(undefined4 *)(lVar6 + 0x268);
    local_58 = *(undefined4 *)(lVar6 + 600);
    local_44 = *(undefined4 *)(lVar6 + 0x26c);
    DlgGoodsDesc::ShowItemInfo(*(DlgGoodsDesc **)(*(long *)puVar1 + 0x398),aIStack_2b0);
  }
  else {
    if (in_w8 != 0x1c) {
      return;
    }
    lVar6 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 800);
    if (lVar6 == 0) {
      return;
    }
    *(ulong *)(lVar6 + 0x388) = uVar4;
    (**(code **)(*(long *)(lVar6 + 0x380) + 0x18))(lVar6 + 0x380);
    lVar2 = Item::GetProto((Item *)(lVar6 + 0x380));
    if (lVar2 != 0) {
      lVar2 = Item::GetProto((Item *)(lVar6 + 0x380));
      if (*(int *)(lVar2 + 0xe8) != 0) {
        pHVar5 = *(Hero **)(this + 0x5c0);
        lVar2 = Item::GetProto((Item *)(lVar6 + 0x380));
        Hero::LoadSpellProto(pHVar5,*(uint *)(lVar2 + 0xe8));
      }
      lVar2 = Item::GetProto((Item *)(lVar6 + 0x380));
      if (*(int *)(lVar2 + 0x100) != 0) {
        pHVar5 = *(Hero **)(this + 0x5c0);
        lVar2 = Item::GetProto((Item *)(lVar6 + 0x380));
        Hero::LoadSpellProto(pHVar5,*(uint *)(lVar2 + 0x100));
      }
    }
    lVar6 = Item::GetProto((Item *)(lVar6 + 0x380));
    if (lVar6 == 0) {
      return;
    }
    FUN_100054800(aIStack_2b0,lVar6);
    local_68 = *(undefined4 *)(lVar6 + 0x248);
    local_54 = *(undefined4 *)(lVar6 + 0x25c);
    local_64 = *(undefined4 *)(lVar6 + 0x24c);
    local_50 = *(undefined4 *)(lVar6 + 0x260);
    local_60 = *(undefined4 *)(lVar6 + 0x250);
    local_4c = *(undefined4 *)(lVar6 + 0x264);
    local_5c = *(undefined4 *)(lVar6 + 0x254);
    local_48 = *(undefined4 *)(lVar6 + 0x268);
    local_58 = *(undefined4 *)(lVar6 + 600);
    local_44 = *(undefined4 *)(lVar6 + 0x26c);
    DlgItemInfo::ShowItemInfo(*(DlgItemInfo **)(*(long *)puVar1 + 800),aIStack_2b0);
  }
  if (local_80 != (void *)0x0) {
    local_78 = local_80;
    operator_delete(local_80);
  }
  if (local_81 < '\0') {
    operator_delete(local_98);
  }
  if (local_a9 < '\0') {
    operator_delete(local_c0);
  }
  if (local_e9 < '\0') {
    operator_delete(local_100);
  }
  if (local_111 < '\0') {
    operator_delete(local_128);
  }
  return;
}
