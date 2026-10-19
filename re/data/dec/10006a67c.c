// ==== HandleSpellGo @ 10006a67c ====

/* CGameSession::HandleSpellGo(INetPacket&) */

void __thiscall CGameSession::HandleSpellGo(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  Unit *pUVar7;
  CTableCache *pCVar8;
  ulong uVar9;
  SpellEffect *this_00;
  ulong uVar10;
  ulong uVar11;
  uint uVar12;
  undefined4 uVar13;
  ulonglong uVar14;
  ButtonSwitch *this_01;
  DlgBusinessSkills *this_02;
  ulonglong uVar15;
  long lVar16;
  uint uVar17;
  uint uVar18;
  float fVar19;
  float fVar20;
  undefined8 uVar21;
  SpellEffectMgr *pSVar22;
  undefined8 local_168;
  float local_160;
  undefined8 local_158;
  float local_150;
  undefined8 local_148;
  undefined4 local_140;
  undefined4 uStack_13c;
  char local_129;
  void *local_128;
  char local_111;
  uint local_f8;
  SpellVisual aSStack_f0 [32];
  int local_d0;
  void *local_c0;
  char local_a9;
  void *local_a8;
  char local_91;
  SpellCastTarget aSStack_90 [12];
  undefined8 local_84;
  undefined4 local_7c;
  
  SpellCastTarget::SpellCastTarget(aSStack_90);
  uVar11 = *(ulong *)(param_1 + 0x18);
  uVar9 = uVar11 + 8;
  uVar10 = *(ulong *)(param_1 + 0x28);
  if (uVar10 < uVar9) {
    uVar14 = 0;
    uVar9 = uVar11;
  }
  else {
    uVar14 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar9;
  }
  uVar11 = uVar9 + 4;
  if (uVar10 < uVar11) {
    uVar12 = 0;
  }
  else {
    uVar12 = *(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar1 = uVar9 + 8;
    uVar9 = uVar11;
    uVar11 = uVar1;
  }
  if (uVar10 < uVar11) {
    uVar13 = 0;
  }
  else {
    uVar13 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar9 = uVar11;
    uVar11 = uVar11 + 4;
  }
  pSVar22._0_4_ = (SpellEffectMgr *)0x0;
  if (uVar11 <= uVar10) {
                    /* WARNING: Load size is inaccurate */
    pSVar22._0_4_ = *(SpellEffectMgr **)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  lVar16 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if ((lVar16 != 0) && (*(char *)(lVar16 + 0x7fc) == '\x01' && uVar12 != 0)) {
    this_01 = *(ButtonSwitch **)(lVar16 + 600);
    if (this_01 != (ButtonSwitch *)0x0 &&
        *(DlgShortcutBar **)(lVar16 + 0x2a0) != (DlgShortcutBar *)0x0) {
      DlgShortcutBar::AfterAttack(*(DlgShortcutBar **)(lVar16 + 0x2a0),uVar12);
      ButtonSwitch::AfterAttack(this_01,uVar12);
    }
    this_02 = *(DlgBusinessSkills **)(lVar16 + 0x4a8);
    if ((this_02 != (DlgBusinessSkills *)0x0) &&
       (iVar5 = (**(code **)(*(long *)this_02 + 0xa0))(this_02), iVar5 != 0)) {
      DlgBusinessSkills::onSpellSuccess(this_02,uVar12);
    }
  }
  SpellCastTarget::Init(aSStack_90,param_1);
  uVar9 = *(long *)(param_1 + 0x18) + 1;
  if (*(ulong *)(param_1 + 0x28) < uVar9) {
    uVar17 = 0;
  }
  else {
    uVar17 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar9;
  }
  pUVar7 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar14);
  if (pUVar7 == (Unit *)0x0) {
    uVar9 = *(ulong *)(param_1 + 0x28);
    if (uVar17 != 0) {
      uVar10 = *(ulong *)(param_1 + 0x18);
      do {
        uVar11 = uVar10 + 8;
        if (uVar11 <= uVar9) {
          *(ulong *)(param_1 + 0x18) = uVar11;
          uVar10 = uVar11;
        }
        uVar17 = uVar17 - 1;
      } while (uVar17 != 0);
    }
  }
  else {
    Unit::SetSpellCastTime(pUVar7,0,0,1,uVar12);
    SpellVisual::SpellVisual(aSStack_f0);
    puVar3 = PTR_s_instance_100f7da60;
    pCVar8 = DatabaseMgr::GetTable<SpellVisual>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    uVar9 = (**(code **)(*(long *)pCVar8 + 0x18))(pCVar8,uVar13,aSStack_f0);
    puVar4 = PTR_s_instance_100f7db08;
    if ((uVar9 & 1) == 0) {
      if (local_91 < '\0') {
        operator_delete(local_a8);
      }
      if (local_a9 < '\0') {
        operator_delete(local_c0);
        return;
      }
      return;
    }
    local_148 = local_84;
    local_140 = local_7c;
    iVar5 = SpellEffectMgr::AddSpellEffect
                      (*(SpellEffectMgr **)PTR_s_instance_100f7db08,uVar14,uVar13,2,&local_148);
    if (uVar17 != 0) {
      if (local_d0 == 0) {
        do {
          uVar9 = *(long *)(param_1 + 0x18) + 8;
          if (*(ulong *)(param_1 + 0x28) < uVar9) {
            uVar21 = 0;
          }
          else {
            uVar21 = *(undefined8 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
            *(ulong *)(param_1 + 0x18) = uVar9;
          }
          local_148 = 0;
          local_140 = 0;
          SpellEffectMgr::AddSpellEffect(*(SpellEffectMgr **)puVar4,uVar21,uVar13,3,&local_148);
          uVar17 = uVar17 - 1;
        } while (uVar17 != 0);
      }
      else {
        SpellVisualEffect::SpellVisualEffect((SpellVisualEffect *)&local_148);
        pCVar8 = DatabaseMgr::GetTable<SpellVisualEffect>(*(DatabaseMgr **)puVar3);
        uVar9 = (**(code **)(*(long *)pCVar8 + 0x18))(pCVar8,local_d0,&local_148);
        if ((uVar9 & 1) == 0) {
          uVar9 = *(ulong *)(param_1 + 0x18);
          do {
            uVar10 = uVar9 + 8;
            if (uVar10 <= *(ulong *)(param_1 + 0x28)) {
              *(ulong *)(param_1 + 0x18) = uVar10;
              uVar9 = uVar10;
            }
            uVar17 = uVar17 - 1;
          } while (uVar17 != 0);
        }
        else {
          (**(code **)(*(long *)pUVar7 + 0x78))(&local_158,pUVar7);
          if (*(char **)(pUVar7 + 0x80) == (char *)0x0) {
            uVar21 = NEON_fmov(0x3f800000,4);
            local_158 = CONCAT44((float)((ulong)local_158 >> 0x20) + (float)((ulong)uVar21 >> 0x20),
                                 (float)local_158 + (float)uVar21);
            fVar20 = 1.0;
            fVar19 = local_150;
          }
          else {
            Model::GetChildSceneNodeOffset(*(char **)(pUVar7 + 0x80));
            local_158 = CONCAT44((float)((ulong)local_168 >> 0x20) +
                                 (float)((ulong)local_158 >> 0x20),
                                 (float)local_168 + (float)local_158);
            fVar19 = local_160;
            fVar20 = local_150;
          }
          local_150 = fVar19 + fVar20;
          uVar12 = 0;
          do {
            uVar9 = *(long *)(param_1 + 0x18) + 8;
            if (*(ulong *)(param_1 + 0x28) < uVar9) {
              uVar15 = 0;
            }
            else {
              uVar15 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
              *(ulong *)(param_1 + 0x18) = uVar9;
            }
            lVar16 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar15);
            if (lVar16 != 0 && iVar5 != 0) {
              if (local_f8 == 0) {
                local_f8 = 1;
              }
              uVar18 = 0;
              do {
                this_00 = (SpellEffect *)
                          SpellEffectMgr::GetSpellEffect(*(SpellEffectMgr **)puVar4,iVar5);
                local_168 = local_158;
                local_160 = local_150;
                iVar6 = SpellEffectMgr::AddMissileEffect
                                  (pSVar22._0_4_,*(undefined8 *)puVar4,uVar14,uVar15,uVar13,
                                   &local_168);
                SpellEffect::AttachMissileEffect(this_00,iVar6);
                uVar18 = uVar18 + 1;
              } while (uVar18 < local_f8);
            }
            uVar12 = uVar12 + 1;
          } while (uVar12 != uVar17);
        }
        if (local_111 < '\0') {
          operator_delete(local_128);
        }
        if (local_129 < '\0') {
          operator_delete((void *)CONCAT44(uStack_13c,local_140));
        }
      }
    }
    if (local_91 < '\0') {
      operator_delete(local_a8);
    }
    if (local_a9 < '\0') {
      operator_delete(local_c0);
    }
    uVar9 = *(ulong *)(param_1 + 0x28);
  }
  uVar10 = *(long *)(param_1 + 0x18) + 1;
  if (uVar10 <= uVar9) {
    bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    uVar12 = (uint)bVar2;
    *(ulong *)(param_1 + 0x18) = uVar10;
    if (bVar2 != 0) {
      do {
        uVar11 = uVar10 + 8;
        if (uVar11 <= uVar9) {
          *(ulong *)(param_1 + 0x18) = uVar11;
          uVar10 = uVar11;
        }
        uVar12 = uVar12 - 1;
      } while (uVar12 != 0);
    }
  }
  return;
}
