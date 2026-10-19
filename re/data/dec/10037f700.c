// ==== QueryData @ 10037f700 ====

/* CPageBid::QueryData() */

void __thiscall CPageBid::QueryData(CPageBid *this)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  long *plVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  undefined1 unaff_w21;
  uint unaff_w22;
  undefined4 in_stack_ffffffffffffffc0;
  uint in_stack_ffffffffffffffc8;
  
  FUN_1002c3ba8(this + 0x4b0);
  if (*(long *)(this + 0x358) != 0) {
    *(undefined1 *)(*(long *)(this + 0x358) + 0x103) = 0;
    *(undefined8 *)(this + 0x358) = 0;
  }
  uVar11 = *(uint *)(this + 0x7e0);
  uVar4 = *(uint *)(this + 0x7e4);
  uVar9 = uVar4;
  if ((int)uVar4 < (int)uVar11) {
    *(uint *)(this + 0x7e0) = uVar4;
    *(uint *)(this + 0x7e4) = uVar11;
    uVar9 = uVar11;
    uVar11 = uVar4;
  }
  uVar4 = 0;
  if (uVar11 != 1) {
    uVar4 = uVar11;
  }
  bVar2 = 0 < (int)uVar9;
  bVar1 = (int)uVar11 <= (int)uVar9;
  uVar12 = 3;
  if (!bVar2 || !bVar1) {
    uVar12 = 0;
    uVar9 = 0;
  }
  uVar5 = *(uint *)(this + 0xda8);
  *(uint *)(this + 0x7e8) = uVar5;
  uVar6 = *(uint *)(this + 0x1180);
  if ((int)uVar5 < 1) {
    uVar6 = 0;
  }
  uVar13 = 0xb;
  uVar3 = uVar5;
  if ((int)uVar5 < 1) {
    uVar13 = 0;
    uVar3 = 0;
  }
  *(uint *)(this + 0x7ec) = uVar6;
  uVar10 = 0xc;
  if ((int)uVar6 < 1) {
    uVar10 = 0;
  }
  uVar7 = *(uint *)(this + 0x7f0);
  CGameSession::SendGetAuctionOfTypeOrderByType
            ((uint)*(undefined8 *)PTR_s_instance_100f7da70,2,uVar4,uVar12,uVar9,uVar13,uVar3,uVar10,
             uVar6 & ((int)uVar6 >> 0x1f ^ 0xffffffffU),uVar7 & ((int)uVar7 >> 0x1f ^ 0xffffffffU),0
             ,*(int *)(this + 0x7c0) * 0x19 - 0x19,
             CONCAT31((int3)((uint)in_stack_ffffffffffffffc0 >> 8),this[0x7f8]),
             in_stack_ffffffffffffffc8,unaff_w22,(bool)unaff_w21);
  if ((((0 < (int)uVar7) || (0 < (int)uVar5 || (bVar2 && bVar1 || uVar11 < 0x80000000))) ||
      (0 < (int)uVar6)) && (*(int *)(this + 0x1198) == 1)) {
    *(undefined4 *)(this + 0x1198) = 2;
  }
  plVar8 = *(long **)(this + 0x1190);
  if (plVar8 == (long *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00010037f86c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*plVar8 + 0x10))(plVar8,0xffffffffffffffff);
  return;
}
