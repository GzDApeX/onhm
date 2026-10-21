// ==== HandleItemEnchance @ 10004ff7c ====

/* CGameSession::HandleItemEnchance(INetPacket&) */

void __thiscall CGameSession::HandleItemEnchance(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  long lVar3;
  ulong uVar4;
  ulong uVar5;
  uint extraout_w10;
  uint uVar6;
  ulong uVar7;
  Item *this_00;
  int unaff_w21;
  int unaff_w22;
  
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar3 != 0) {
    uVar5 = *(ulong *)(param_1 + 0x18);
    uVar7 = uVar5 + 4;
    uVar4 = *(ulong *)(param_1 + 0x28);
    uVar6 = extraout_w10;
    if (uVar7 <= uVar4) {
      uVar6 = *(uint *)(*(long *)(param_1 + 0x10) + uVar5);
      *(ulong *)(param_1 + 0x18) = uVar7;
      uVar5 = uVar7;
    }
    uVar1 = uVar5 + 8;
    if (uVar1 <= uVar4) {
      uVar7 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar5);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar5 = uVar1;
    }
    if (((uVar6 < 0x1d1) &&
        (this_00 = *(Item **)(*(long *)(lVar3 + 0x8900) + (ulong)uVar6 * 8 + 0x70),
        this_00 != (Item *)0x0)) && (*(ulong *)(this_00 + 8) == uVar7)) {
      uVar7 = uVar5 + 4;
      if (uVar7 <= uVar4) {
        unaff_w21 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
        *(ulong *)(param_1 + 0x18) = uVar7;
        uVar1 = uVar5 + 8;
        uVar5 = uVar7;
        uVar7 = uVar1;
      }
      if (uVar7 <= uVar4) {
        unaff_w22 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
        *(ulong *)(param_1 + 0x18) = uVar7;
      }
      iVar2 = System::CurrentTimeMillis();
      Item::SetSpellProperty(this_00,unaff_w21,unaff_w22 + iVar2);
      return;
    }
  }
  return;
}
