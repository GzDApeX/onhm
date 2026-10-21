// ==== HandleSpellCooldown @ 10006cfa4 ====

/* CGameSession::HandleSpellCooldown(INetPacket&) */

void CGameSession::HandleSpellCooldown(INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  CCoolDownMgr *pCVar4;
  long in_x1;
  uint uVar5;
  uint uVar6;
  uint in_w3;
  uint in_w4;
  uint in_w5;
  uint in_w6;
  uint uVar7;
  ulong uVar8;
  long lVar9;
  ulong uVar10;
  uint unaff_w20;
  
  uVar10 = *(ulong *)(in_x1 + 0x18);
  uVar1 = uVar10 + 4;
  uVar8 = *(ulong *)(in_x1 + 0x28);
  uVar2 = uVar1;
  if (uVar1 <= uVar8) {
    lVar9 = *(long *)(in_x1 + 0x10);
    iVar3 = *(int *)(lVar9 + uVar10);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar10 + 8;
    if (iVar3 == 1) {
      if (uVar2 <= uVar8) {
        in_w3 = *(uint *)(lVar9 + uVar1);
        *(ulong *)(in_x1 + 0x18) = uVar2;
        uVar1 = uVar2;
        uVar2 = uVar10 + 0xc;
      }
      if (uVar2 <= uVar8) {
        in_w5 = *(uint *)(lVar9 + uVar1);
        *(ulong *)(in_x1 + 0x18) = uVar2;
        uVar1 = uVar2;
        uVar2 = uVar2 + 4;
      }
      if (uVar2 <= uVar8) {
        in_w4 = *(uint *)(lVar9 + uVar1);
        *(ulong *)(in_x1 + 0x18) = uVar2;
        uVar1 = uVar2;
        uVar2 = uVar2 + 4;
      }
      uVar10 = uVar2;
      if (uVar2 <= uVar8) {
        in_w6 = *(uint *)(lVar9 + uVar1);
        *(ulong *)(in_x1 + 0x18) = uVar2;
        uVar10 = uVar2 + 4;
        uVar1 = uVar2;
      }
      if (uVar10 <= uVar8) {
        uVar7 = *(uint *)(lVar9 + uVar1);
        *(ulong *)(in_x1 + 0x18) = uVar10;
        if (uVar7 != 0) {
          pCVar4 = *(CCoolDownMgr **)PTR_s_instance_100f7da68;
          uVar6 = 1;
          uVar5 = 1;
          goto LAB_10006d200;
        }
      }
      pCVar4 = *(CCoolDownMgr **)PTR_s_instance_100f7da68;
      uVar6 = 1;
      uVar5 = 0;
      uVar7 = in_w6;
LAB_10006d200:
      CCoolDownMgr::AddCoolDownEx(pCVar4,uVar6,uVar5,in_w3,in_w4,in_w5,uVar7);
      return;
    }
    uVar10 = uVar1;
    if (iVar3 == 2) {
      in_w5 = *(uint *)(lVar9 + uVar1);
      *(ulong *)(in_x1 + 0x18) = uVar2;
      pCVar4 = *(CCoolDownMgr **)PTR_s_instance_100f7da68;
      uVar6 = 2;
      uVar5 = 0;
      in_w3 = 0;
      in_w4 = in_w5;
      uVar7 = 0;
      goto LAB_10006d200;
    }
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar8) {
    in_w3 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar10);
    *(ulong *)(in_x1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar10 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar8) {
    in_w5 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar10);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar10 = uVar1;
  }
  if (uVar2 <= uVar8) {
    in_w4 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar10);
    *(ulong *)(in_x1 + 0x18) = uVar2;
    uVar10 = uVar2;
    uVar2 = uVar2 + 4;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar8) {
    unaff_w20 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar10);
    *(ulong *)(in_x1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar10 = uVar2;
  }
  if (uVar1 <= uVar8) {
    uVar7 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar10);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    if (uVar7 != 0) {
      pCVar4 = *(CCoolDownMgr **)PTR_s_instance_100f7da68;
      uVar6 = 1;
      goto LAB_10006d168;
    }
  }
  pCVar4 = *(CCoolDownMgr **)PTR_s_instance_100f7da68;
  uVar6 = 0;
  uVar7 = unaff_w20;
LAB_10006d168:
  CCoolDownMgr::AddCoolDownEx(pCVar4,0,uVar6,in_w3,in_w4,in_w5,uVar7);
  Hero::GetSlotBySpellID(*(Hero **)(param_1 + 0x5c0),unaff_w20);
  return;
}
