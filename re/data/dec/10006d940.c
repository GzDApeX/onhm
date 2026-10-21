// ==== HandleTalentActiveResp @ 10006d940 ====

/* CGameSession::HandleTalentActiveResp(INetPacket&) */

void __thiscall CGameSession::HandleTalentActiveResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 *puVar3;
  int iVar4;
  int iVar5;
  undefined8 *puVar6;
  CTableCache *pCVar7;
  ulong uVar8;
  long lVar9;
  ulong uVar10;
  uint uVar11;
  ulong unaff_x19;
  uint unaff_w20;
  int unaff_w22;
  undefined8 *puVar12;
  undefined8 *puVar13;
  undefined1 auStack_120 [12];
  int local_114;
  void *local_98;
  char local_81;
  
  uVar10 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar10 + 4;
  uVar8 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar8) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar10 + 8;
    uVar10 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar8) {
    unaff_w20 = *(uint *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar10 = uVar1;
  }
  if (uVar2 <= uVar8) {
    unaff_w22 = *(int *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar2;
    if (unaff_w22 == 0) {
      return;
    }
  }
  lVar9 = *(long *)(this + 0x5c0);
  uVar11 = (uint)unaff_x19;
  puVar3 = *(undefined8 **)(lVar9 + 0x8888);
  if (*(undefined8 **)(lVar9 + 0x8888) == (undefined8 *)0x0) {
    puVar12 = (undefined8 *)(lVar9 + 0x8888);
    puVar13 = (undefined8 *)(lVar9 + 0x8888);
  }
  else {
    do {
      while (puVar6 = puVar3, puVar12 = puVar6, *(uint *)((long)puVar6 + 0x1c) <= uVar11) {
        if (uVar11 <= *(uint *)((long)puVar6 + 0x1c)) goto LAB_10006da70;
        puVar3 = (undefined8 *)puVar6[1];
        if ((undefined8 *)puVar6[1] == (undefined8 *)0x0) {
          puVar13 = puVar6 + 1;
          goto LAB_10006da28;
        }
      }
      puVar3 = (undefined8 *)*puVar6;
      puVar13 = puVar6;
    } while ((undefined8 *)*puVar6 != (undefined8 *)0x0);
  }
LAB_10006da28:
  puVar6 = operator_new(0x28);
  *(uint *)((long)puVar6 + 0x1c) = uVar11;
  *(undefined4 *)(puVar6 + 4) = 0;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = puVar12;
  *puVar13 = puVar6;
  if (**(long **)(lVar9 + 0x8880) != 0) {
    *(long *)(lVar9 + 0x8880) = **(long **)(lVar9 + 0x8880);
  }
  FUN_10000b484(*(undefined8 *)(lVar9 + 0x8888),puVar6);
  *(long *)(lVar9 + 0x8890) = *(long *)(lVar9 + 0x8890) + 1;
LAB_10006da70:
  *(uint *)(puVar6 + 4) = unaff_w20;
  pCVar7 = DatabaseMgr::GetTable<Spell_Talent>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  if (pCVar7 == (CTableCache *)0x0) goto LAB_10006db3c;
  FUN_10006fc24(auStack_120);
  iVar4 = (**(code **)(*(long *)pCVar7 + 0x18))(pCVar7,unaff_x19,auStack_120);
  if (iVar4 != 0) {
    iVar4 = Hero::GetSkillsetIdByClassIndex(*(Hero **)(this + 0x5c0),0);
    if (iVar4 == local_114) {
      iVar4 = 0;
    }
    else {
      iVar4 = Hero::GetSkillsetIdByClassIndex(*(Hero **)(this + 0x5c0),1);
      if (iVar4 == local_114) {
        iVar4 = 1;
      }
      else {
        iVar4 = Hero::GetSkillsetIdByClassIndex(*(Hero **)(this + 0x5c0),2);
        if (iVar4 != local_114) goto LAB_10006db2c;
        iVar4 = 2;
      }
    }
    iVar5 = Hero::GetTalentUsedPointByClassIndex(*(Hero **)(this + 0x5c0),iVar4);
    Hero::SetTalentUsedPointByClassIndex(*(Hero **)(this + 0x5c0),iVar4,iVar5 + unaff_w22);
  }
LAB_10006db2c:
  if (local_81 < '\0') {
    operator_delete(local_98);
  }
LAB_10006db3c:
  if ((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0) &&
     (*(char *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x7fc) == '\x01')) {
    DlgTalent::SetTalentRank
              ((uint)*(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 0x3b0),uVar11,unaff_w20);
  }
  return;
}
