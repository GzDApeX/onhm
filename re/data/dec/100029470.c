// ==== HandleLottoPrizeMessage @ 100029470 ====

/* WARNING: Removing unreachable block (ram,0x0001000296e4) */
/* CGameSession::HandleLottoPrizeMessage(INetPacket&) */

void __thiscall CGameSession::HandleLottoPrizeMessage(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  void *pvVar2;
  CTableCache *pCVar3;
  char *pcVar4;
  size_t sVar5;
  undefined1 **ppuVar6;
  ulong uVar7;
  undefined4 uVar8;
  ulong uVar9;
  ulong uVar10;
  undefined1 *local_3f0 [2];
  undefined8 local_3e0;
  Item aIStack_3d8 [256];
  ItemPrototype aIStack_2d8 [392];
  void *local_150;
  char local_139;
  void *local_128;
  char local_111;
  void *local_e8;
  char local_d1;
  void *local_c0;
  char local_a9;
  void *local_a8;
  void *local_a0;
  char local_68 [23];
  undefined1 local_51;
  
  ppuVar6 = local_3f0;
  local_68[0] = '\0';
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar10 = uVar7 + 2;
  uVar9 = *(ulong *)(param_1 + 0x28);
  if (uVar9 < uVar10) {
    local_51 = 0;
    uVar10 = uVar7;
  }
  else {
    uVar7 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar10;
    local_68[0] = '\0';
    local_51 = 0;
    if ((uVar7 != 0) && (uVar7 <= uVar9 - uVar10)) {
      pvVar2 = operator_new__(uVar7);
      if (uVar10 + uVar7 <= uVar9) {
        _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + uVar10),uVar7);
        *(ulong *)(param_1 + 0x18) = uVar10 + uVar7;
      }
      std::string::append(local_68,(ulong)pvVar2);
      operator_delete__(pvVar2);
      uVar10 = *(ulong *)(param_1 + 0x18);
      uVar9 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar7 = uVar10 + 4;
  if (uVar7 <= uVar9) {
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar1 = uVar10 + 8;
    uVar10 = uVar7;
    uVar7 = uVar1;
  }
  if (uVar9 < uVar7) {
    uVar8 = 0;
  }
  else {
    uVar8 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar7 = uVar7 + 4;
  }
  if (uVar7 <= uVar9) {
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  ItemPrototype::ItemPrototype(aIStack_2d8);
  pCVar3 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,uVar8,aIStack_2d8);
  Item::Item(aIStack_3d8);
  Item::LoadFromItemProto(aIStack_3d8,aIStack_2d8);
  pcVar4 = (char *)Item::GetName(aIStack_3d8);
  sVar5 = _strlen(pcVar4);
  if (sVar5 < 0x7ffffffffffffff7) {
    if (sVar5 < 0x17) {
      local_3e0 = CONCAT17((char)sVar5,(undefined7)local_3e0);
    }
    else {
      uVar10 = (sVar5 & 0x7ffffffffffffff8) + 8;
      uVar7 = 0x19;
      if (uVar10 != 0x18) {
        uVar7 = uVar10;
      }
      ppuVar6 = operator_new(uVar7);
      local_3e0 = uVar7 | 0x8000000000000000;
      local_3f0[0] = (undefined1 *)ppuVar6;
    }
    _memmove(ppuVar6,pcVar4,sVar5);
    *(undefined1 *)((long)ppuVar6 + sVar5) = 0;
    if ((long)local_3e0 < 0) {
      operator_delete(local_3f0[0]);
    }
    Item::~Item(aIStack_3d8);
    if (local_a8 != (void *)0x0) {
      local_a0 = local_a8;
      operator_delete(local_a8);
    }
    if (local_a9 < '\0') {
      operator_delete(local_c0);
    }
    if (local_d1 < '\0') {
      operator_delete(local_e8);
    }
    if (local_111 < '\0') {
      operator_delete(local_128);
    }
    if (local_139 < '\0') {
      operator_delete(local_150);
    }
    return;
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}
