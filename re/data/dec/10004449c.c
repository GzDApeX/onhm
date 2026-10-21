// ==== HandleGetVIPQuestReward @ 10004449c ====

/* CGameSession::HandleGetVIPQuestReward(INetPacket&) */

void __thiscall CGameSession::HandleGetVIPQuestReward(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  undefined *puVar3;
  long lVar4;
  STOREM *pSVar5;
  ulong uVar6;
  ulong uVar7;
  ulong uVar8;
  int iVar9;
  uint uVar10;
  uint unaff_w21;
  int iVar11;
  int iVar12;
  uint uVar13;
  DlgVIPActiveness *this_00;
  int iVar14;
  float fVar15;
  
  uVar6 = *(ulong *)(param_1 + 0x28);
  uVar7 = *(ulong *)(param_1 + 0x18);
  if (uVar6 == uVar7) {
    iVar9 = 0;
    uVar10 = 0;
    uVar7 = 0;
  }
  else {
    uVar1 = uVar7 + 8;
    if (uVar1 <= uVar6) {
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar7 = uVar1;
    }
    uVar1 = uVar7 + 4;
    if (uVar6 < uVar1) {
      iVar9 = 0;
      uVar8 = uVar1;
      if (uVar1 <= uVar6) goto LAB_10004450c;
LAB_10004456c:
      uVar10 = 0;
      uVar1 = uVar8;
    }
    else {
      iVar9 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar8 = uVar7 + 8;
      uVar7 = uVar1;
      if (uVar6 < uVar8) goto LAB_10004456c;
LAB_10004450c:
      uVar10 = *(uint *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar8;
      uVar1 = uVar8 + 4;
      uVar7 = uVar8;
    }
    if (uVar1 <= uVar6) {
      unaff_w21 = *(uint *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar7 = uVar1;
      uVar1 = uVar1 + 4;
    }
    if (uVar6 < uVar1) {
      uVar7 = 0;
    }
    else {
      uVar7 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
    }
  }
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar4 == 0) {
    iVar11 = 1;
    iVar12 = 0x32;
    uVar13 = 1000;
    fVar15 = 1.0;
  }
  else {
    uVar13 = *(uint *)(lVar4 + 0x6e8);
    iVar11 = *(int *)(lVar4 + 0x6f0);
    if (uVar13 == 0) {
      fVar15 = 1.0;
    }
    else {
      fVar15 = (float)NEON_ucvtf(*(undefined4 *)(lVar4 + 0x6e4));
      fVar15 = fVar15 / (float)uVar13;
    }
    *(int *)(lVar4 + 0x6f0) = iVar9;
    iVar12 = 0x32 - (int)(fVar15 * 50.0 + 0.5);
    *(uint *)(lVar4 + 0x6e4) = uVar10;
    *(uint *)(lVar4 + 0x6e8) = unaff_w21;
  }
  puVar3 = PTR_s_instance_100f7dba0;
  lVar4 = *(long *)PTR_s_instance_100f7dba0;
  if (lVar4 == 0) {
    pSVar5 = operator_new(0x6f8);
    STOREM::STOREM(pSVar5);
    (**(code **)(*(long *)pSVar5 + 0x10))(pSVar5,0);
    lVar4 = *(long *)puVar3;
    if (lVar4 == 0) {
      pSVar5 = operator_new(0x6f8);
      STOREM::STOREM(pSVar5);
      (**(code **)(*(long *)pSVar5 + 0x10))(pSVar5,0);
      this_00 = *(DlgVIPActiveness **)(pSVar5 + 0x290);
      goto joined_r0x000100044644;
    }
  }
  this_00 = *(DlgVIPActiveness **)(lVar4 + 0x290);
joined_r0x000100044644:
  if ((this_00 != (DlgVIPActiveness *)0x0) &&
     (uVar6 = (DAT_100fd7430 - DlgVIPActiveness::s_VIPQuests >> 2) * -0x3333333333333333,
     uVar7 <= uVar6 && uVar6 - uVar7 != 0)) {
    *(undefined4 *)(DlgVIPActiveness::s_VIPQuests + uVar7 * 0x14 + 0x10) = 1;
    uVar7 = DlgVIPActiveness::GetPlayExpBarAnim(this_00);
    if ((uVar7 & 1) == 0) {
      DlgVIPActiveness::SetOldVipInfo(this_00,iVar12,iVar11,uVar13);
    }
    if (unaff_w21 != 0) {
      fVar15 = (float)uVar10 / (float)unaff_w21;
    }
    iVar14 = (int)(fVar15 * 50.0 + 0.5);
    iVar2 = 0x32 - iVar14;
    DlgVIPActiveness::SetNewVipInfo(this_00,iVar2,iVar9,unaff_w21);
    if ((iVar12 == 0x31 - iVar14 || iVar12 == iVar2) && iVar11 == iVar9) {
      DlgVIPActiveness::SetVIPLevel(this_00,iVar9);
      DlgVIPActiveness::SetExpBar(this_00,uVar10,unaff_w21);
    }
    else {
      DlgVIPActiveness::SetPlayExpBarAnim(this_00,true);
    }
    DlgVIPActiveness::RefreshPage(this_00);
    return;
  }
  return;
}
