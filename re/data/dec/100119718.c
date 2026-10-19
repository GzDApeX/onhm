// ==== UpdateSingleAuctionItem @ 100119718 ====

/* WARNING: Removing unreachable block (ram,0x000100119c74) */
/* WARNING: Removing unreachable block (ram,0x000100119af8) */
/* WARNING: Removing unreachable block (ram,0x000100119a10) */
/* WARNING: Removing unreachable block (ram,0x0001001199d0) */
/* WARNING: Removing unreachable block (ram,0x000100119ab8) */
/* WARNING: Removing unreachable block (ram,0x000100119c84) */
/* Hero::UpdateSingleAuctionItem(INetPacket&) */

void __thiscall Hero::UpdateSingleAuctionItem(Hero *this,INetPacket *param_1)

{
  ulong uVar1;
  void *pvVar2;
  ulong uVar3;
  ulong uVar4;
  uint uVar5;
  ulong uVar6;
  ulong unaff_x21;
  long lVar7;
  long lVar8;
  long lVar9;
  Item aIStack_1d0 [256];
  int local_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined4 local_a0;
  string local_98 [23];
  undefined1 local_81;
  string local_80 [23];
  undefined1 local_69;
  undefined4 local_68;
  
  FUN_10011b9a0(&local_d0);
  Item::Item(aIStack_1d0);
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar6 + 4;
  uVar3 = *(ulong *)(param_1 + 0x28);
  if (uVar4 <= uVar3) {
    local_d0 = *(int *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar1 = uVar6 + 8;
    uVar6 = uVar4;
    uVar4 = uVar1;
  }
  uVar1 = uVar4;
  if (uVar4 <= uVar3) {
    uStack_cc = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar1 = uVar4 + 4;
    uVar6 = uVar4;
  }
  if (uVar1 <= uVar3) {
    uStack_c8 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1;
    uVar1 = uVar1 + 4;
  }
  uVar4 = uVar1;
  if (uVar1 <= uVar3) {
    uStack_c4 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = uVar1 + 4;
    uVar6 = uVar1;
  }
  uVar1 = uVar4;
  if (uVar4 <= uVar3) {
    local_c0 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar1 = uVar4 + 4;
    uVar6 = uVar4;
  }
  uVar4 = uVar1;
  if (uVar1 <= uVar3) {
    local_bc = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = uVar1 + 4;
    uVar6 = uVar1;
  }
  if (uVar4 <= uVar3) {
    local_b8 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar6 = uVar4;
    uVar4 = uVar4 + 4;
  }
  uVar1 = uVar4;
  if (uVar4 <= uVar3) {
    local_b4 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar1 = uVar4 + 4;
    uVar6 = uVar4;
  }
  if (uVar1 <= uVar3) {
    local_b0 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1;
    uVar1 = uVar1 + 4;
  }
  uVar4 = uVar1;
  if (uVar1 <= uVar3) {
    uStack_ac = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = uVar1 + 4;
    uVar6 = uVar1;
  }
  if (uVar4 <= uVar3) {
    uStack_a8 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar6 = uVar4;
    uVar4 = uVar4 + 4;
  }
  uVar1 = uVar4;
  if (uVar4 <= uVar3) {
    uStack_a4 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar1 = uVar4 + 4;
    uVar6 = uVar4;
  }
  if (uVar1 <= uVar3) {
    local_a0 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1;
  }
  uVar4 = uVar6 + 2;
  if (uVar3 < uVar4) {
    uVar5 = 0;
    uVar4 = uVar6;
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
  }
  local_98[0] = (string)0x0;
  local_81 = 0;
  if ((uVar5 != 0) && (unaff_x21 = (ulong)uVar5, unaff_x21 <= uVar3 - uVar4)) {
    local_98[0] = (string)0x0;
    local_81 = 0;
    pvVar2 = operator_new__(unaff_x21);
    uVar4 = *(long *)(param_1 + 0x18) + unaff_x21;
    if (uVar4 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),unaff_x21);
      *(ulong *)(param_1 + 0x18) = uVar4;
    }
    std::string::append((char *)local_98,(ulong)pvVar2);
    operator_delete__(pvVar2);
    uVar4 = *(ulong *)(param_1 + 0x18);
    uVar3 = *(ulong *)(param_1 + 0x28);
  }
  uVar6 = uVar4 + 2;
  if (uVar3 < uVar6) {
    uVar5 = 0;
    uVar6 = uVar4;
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar6;
  }
  local_80[0] = (string)0x0;
  local_69 = 0;
  if ((uVar5 != 0) && (unaff_x21 = (ulong)uVar5, unaff_x21 <= uVar3 - uVar6)) {
    local_80[0] = (string)0x0;
    local_69 = 0;
    pvVar2 = operator_new__(unaff_x21);
    uVar4 = *(long *)(param_1 + 0x18) + unaff_x21;
    if (uVar4 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),unaff_x21);
      *(ulong *)(param_1 + 0x18) = uVar4;
    }
    std::string::append((char *)local_80,(ulong)pvVar2);
    operator_delete__(pvVar2);
    uVar6 = *(ulong *)(param_1 + 0x18);
    uVar3 = *(ulong *)(param_1 + 0x28);
  }
  uVar4 = uVar6 + 4;
  if (uVar4 <= uVar3) {
    local_68 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar6 = uVar4;
  }
  if (uVar6 + 8 <= uVar3) {
    unaff_x21 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar6 + 8;
  }
  if (0 < (int)*(uint *)(this + 0x7eb4)) {
    lVar9 = 0;
    lVar8 = 0x1248;
    lVar7 = 0x1240;
    do {
      if (*(int *)(this + lVar9 + 0x750) == local_d0) {
        *(ulong *)(this + lVar9 + 0x758) = CONCAT44(uStack_c4,uStack_c8);
        *(ulong *)(this + lVar9 + 0x750) = CONCAT44(uStack_cc,local_d0);
        *(ulong *)(this + lVar9 + 0x768) = CONCAT44(local_b4,local_b8);
        *(ulong *)(this + lVar9 + 0x760) = CONCAT44(local_bc,local_c0);
        *(ulong *)(this + lVar9 + 0x778) = CONCAT44(uStack_a4,uStack_a8);
        *(ulong *)(this + lVar9 + 0x770) = CONCAT44(uStack_ac,local_b0);
        *(undefined4 *)(this + lVar9 + 0x780) = local_a0;
        std::string::operator=((string *)(this + lVar9 + 0x788),local_98);
        std::string::operator=((string *)(this + lVar9 + 0x7a0),local_80);
        *(undefined4 *)(this + lVar9 + 0x7b8) = local_68;
        *(ulong *)(this + lVar8) = unaff_x21;
        (**(code **)(*(long *)(this + lVar7) + 0x18))(this + lVar7,param_1);
        break;
      }
      lVar8 = lVar8 + 0x100;
      lVar7 = lVar7 + 0x100;
      lVar9 = lVar9 + 0x70;
    } while ((ulong)*(uint *)(this + 0x7eb4) * 0x70 != lVar9);
  }
  Item::~Item(aIStack_1d0);
  return;
}
