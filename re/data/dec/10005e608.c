// ==== HandleUnitDead @ 10005e608 ====

/* CGameSession::HandleUnitDead(INetPacket&) */

void __thiscall CGameSession::HandleUnitDead(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  float fVar3;
  int iVar4;
  long *plVar5;
  ulong uVar6;
  long lVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  ulong uVar10;
  ulong uVar11;
  uint uVar12;
  DlgFloatTip *pDVar13;
  CPhysics *this_00;
  long lVar14;
  byte bVar15;
  byte bVar16;
  undefined4 uVar17;
  float fVar18;
  float fVar19;
  undefined1 auStack_98 [4];
  float local_94;
  int local_8c [3];
  undefined8 local_80;
  float local_78;
  
  local_80 = 0;
  local_78 = 0.0;
  uVar11 = *(ulong *)(param_1 + 0x18);
  uVar6 = uVar11 + 8;
  uVar10 = *(ulong *)(param_1 + 0x28);
  if (uVar10 < uVar6) {
    uVar9 = 0;
    uVar6 = uVar11;
  }
  else {
    uVar9 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar6;
  }
  uVar11 = uVar6 + 4;
  fVar19 = 0.0;
  if (uVar10 < uVar11) {
    fVar18 = 0.0;
  }
  else {
    fVar18 = *(float *)(*(long *)(param_1 + 0x10) + uVar6);
    local_80 = (ulong)(uint)fVar18;
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar1 = uVar6 + 8;
    uVar6 = uVar11;
    uVar11 = uVar1;
  }
  if (uVar11 <= uVar10) {
    fVar19 = *(float *)(*(long *)(param_1 + 0x10) + uVar6);
    local_80 = CONCAT44(fVar19,(undefined4)local_80);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar6 = uVar11;
    uVar11 = uVar11 + 4;
  }
  if (uVar11 <= uVar10) {
    local_78 = *(float *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  fVar3 = local_78;
  plVar5 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar9);
  if (plVar5 == (long *)0x0) {
    return;
  }
  uVar6 = (**(code **)(*plVar5 + 0x240))();
  puVar2 = PTR_s_instance_100f7dbe0;
  if ((uVar6 & 1) == 0) {
    local_8c[0] = 0;
    local_8c[1] = 0;
    local_8c[2] = 0;
    this_00 = *(CPhysics **)PTR_s_instance_100f7dbc8;
    (**(code **)(*plVar5 + 0x78))(auStack_98,plVar5);
    if (fVar19 <= local_94) {
      fVar19 = local_94;
    }
    uVar17 = CPhysics::GetHeight(this_00,fVar18,fVar3,fVar19 + 2.0,*(uint *)((long)plVar5 + 0x1c4),
                                 (vector3d *)0x0,(Entity *)(plVar5 + 4),(WATER_INFO *)local_8c,
                                 (_Intersect_Info *)0x0);
    iVar4 = local_8c[1];
    if (local_8c[2] != 3 || local_8c[0] < 2) {
      iVar4 = uVar17;
    }
    local_80 = CONCAT44(iVar4,(undefined4)local_80);
    (**(code **)(*plVar5 + 0x68))(plVar5,&local_80);
    (**(code **)(*plVar5 + 0x218))(plVar5);
    if (plVar5[1] == *(long *)(*(long *)puVar2 + 0x88)) {
      RuntimeSample::ResetClientState();
    }
  }
  uVar6 = *(ulong *)(param_1 + 0x28);
  uVar10 = *(ulong *)(param_1 + 0x18);
  if (uVar6 == uVar10) {
    lVar14 = 0;
    uVar17 = 0;
    bVar15 = 0;
LAB_10005e7f0:
    bVar16 = 0;
  }
  else {
    uVar11 = uVar10 + 8;
    if (uVar6 < uVar11) {
      lVar14 = 0;
      uVar11 = uVar10;
    }
    else {
      lVar14 = *(long *)(*(long *)(param_1 + 0x10) + uVar10);
      *(ulong *)(param_1 + 0x18) = uVar11;
    }
    uVar10 = uVar11 + 4;
    if (uVar6 < uVar10) {
      uVar17 = 0;
      uVar10 = uVar11;
    }
    else {
      uVar17 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
      *(ulong *)(param_1 + 0x18) = uVar10;
    }
    uVar11 = uVar10 + 1;
    if (uVar11 <= uVar6) {
      bVar15 = *(byte *)(*(long *)(param_1 + 0x10) + uVar10);
      *(ulong *)(param_1 + 0x18) = uVar11;
      uVar1 = uVar10 + 2;
      uVar10 = uVar11;
      uVar11 = uVar1;
      if (uVar1 <= uVar6) goto LAB_10005e87c;
      goto LAB_10005e7f0;
    }
    bVar15 = 0;
    if (uVar6 < uVar11) goto LAB_10005e7f0;
LAB_10005e87c:
    bVar16 = *(byte *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
  if (lVar7 == 0) {
    return;
  }
  if (plVar5[1] == *(long *)(lVar7 + 8)) {
    *(long *)(lVar7 + 0x7ed8) = lVar14;
    *(undefined4 *)(lVar7 + 0x7ee0) = uVar17;
    *(byte *)(lVar7 + 0x7ee4) = bVar15;
    *(byte *)(lVar7 + 0x7ee5) = bVar16;
    if (IGM::s_arena != 5) {
      return;
    }
    if ((bVar15 & 1) == 0) {
      return;
    }
    if ((bVar16 & 1) == 0) {
      return;
    }
    if (*(long *)PTR_s_instance_100f7db78 == 0) {
      uVar12 = 0x3e3;
      goto LAB_10005e964;
    }
    pDVar13 = *(DlgFloatTip **)(*(long *)PTR_s_instance_100f7db78 + 0x488);
    uVar12 = 0x3e3;
    if (pDVar13 == (DlgFloatTip *)0x0) goto LAB_10005e964;
    iVar4 = 0x459;
  }
  else {
    if (lVar14 != *(long *)(lVar7 + 8)) {
      return;
    }
    if (IGM::s_arena != 5) {
      return;
    }
    if ((bVar15 & 1) == 0) {
      return;
    }
    if ((bVar16 & 1) == 0) {
      return;
    }
    if (*(long *)PTR_s_instance_100f7db78 == 0) {
      uVar12 = 0x3e2;
      goto LAB_10005e964;
    }
    pDVar13 = *(DlgFloatTip **)(*(long *)PTR_s_instance_100f7db78 + 0x488);
    uVar12 = 0x3e2;
    if (pDVar13 == (DlgFloatTip *)0x0) goto LAB_10005e964;
    iVar4 = 0x458;
  }
  uVar8 = CStringManager::GetString(iVar4);
  DlgFloatTip::SetTextAndShow(pDVar13,uVar8,DAT_100fdb7f0);
LAB_10005e964:
  CSoundUtility::PlaySoundItem(uVar12,(vector3d *)0x0,0,true,1.0);
  return;
}
