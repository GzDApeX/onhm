// ==== HandleSpellStart @ 10006a214 ====

/* CGameSession::HandleSpellStart(INetPacket&) */

void __thiscall CGameSession::HandleSpellStart(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  Unit *this_00;
  long *plVar2;
  Unit *pUVar3;
  size_t sVar4;
  undefined4 uVar5;
  ulong uVar6;
  long lVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  ulong uVar11;
  ulonglong uVar12;
  uint uVar13;
  undefined4 uVar14;
  uint uVar15;
  ButtonSwitch *this_01;
  long lVar16;
  float fVar17;
  float local_2a4 [2];
  float local_29c;
  ulong local_298;
  float local_290;
  SpellCastTarget aSStack_288 [24];
  undefined4 local_270;
  ulong uStack_268;
  undefined8 local_260;
  undefined8 uStack_258;
  undefined8 uStack_250;
  undefined8 uStack_248;
  undefined8 local_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 local_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar8 = *(ulong *)(param_1 + 0x18);
  uVar10 = uVar8 + 8;
  uVar6 = *(ulong *)(param_1 + 0x28);
  if (uVar6 < uVar10) {
    uVar12 = 0;
    uVar10 = uVar8;
  }
  else {
    uVar12 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar10;
  }
  uVar8 = uVar10 + 4;
  if (uVar6 < uVar8) {
    uVar15 = 0;
    uVar9 = uVar10;
    uVar11 = uVar8;
    if (uVar8 <= uVar6) goto LAB_10006a294;
LAB_10006a2dc:
    uVar13 = 0;
    if (uVar6 < uVar11) goto LAB_10006a2ec;
LAB_10006a2b0:
    uVar14 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  else {
    uVar15 = *(uint *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar8;
    uVar11 = uVar10 + 8;
    uVar10 = uVar8;
    uVar9 = uVar8;
    if (uVar6 < uVar11) goto LAB_10006a2dc;
LAB_10006a294:
    uVar10 = uVar11;
    uVar13 = *(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar11 = uVar10 + 4;
    if (uVar11 <= uVar6) goto LAB_10006a2b0;
LAB_10006a2ec:
    uVar14 = 0;
  }
  LootPrizeRouting::SpellStarted(uVar12,uVar15,uVar13);
  Hero::LoadSpellProto(*(Hero **)(this + 0x5c0),uVar15);
  lVar7 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if ((lVar7 != 0) && (*(char *)(lVar7 + 0x7fc) == '\x01')) {
    this_01 = *(ButtonSwitch **)(lVar7 + 600);
    if (this_01 != (ButtonSwitch *)0x0 &&
        *(DlgShortcutBar **)(lVar7 + 0x2a0) != (DlgShortcutBar *)0x0) {
      DlgShortcutBar::AfterAttack(*(DlgShortcutBar **)(lVar7 + 0x2a0),uVar15);
      ButtonSwitch::AfterAttack(this_01,uVar15);
    }
  }
  SpellCastTarget::SpellCastTarget(aSStack_288);
  SpellCastTarget::Init(aSStack_288,param_1);
  this_00 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar12);
  if (this_00 == (Unit *)0x0) goto LAB_10006a624;
  plVar2 = (long *)Unit::GetTarget(this_00);
  if ((plVar2 != (long *)0x0) && (iVar1 = Unit::IsControledByAuraState(this_00), iVar1 != 0)) {
    (**(code **)(*(long *)this_00 + 0x78))(&local_270,this_00);
    (**(code **)(*plVar2 + 0x78))(local_2a4,plVar2);
    local_2a4[0] = local_2a4[0] - local_270;
    local_290 = local_29c - (float)uStack_268;
    local_298 = (ulong)(uint)local_2a4[0];
    fVar17 = local_2a4[0] * local_2a4[0] + 0.0 + local_290 * local_290;
    if (fVar17 != 0.0) {
      fVar17 = 1.0 / SQRT(fVar17);
      local_298 = CONCAT44(fVar17 * 0.0,local_2a4[0] * fVar17);
      local_290 = local_290 * fVar17;
    }
    (**(code **)(*(long *)this_00 + 0x48))(this_00,&local_298,0);
  }
  if (uVar13 != 0) {
    Unit::SetSpellCastTime(this_00,0,uVar13,1,uVar15);
  }
  lVar7 = Hero::GetSpellProto(*(Hero **)(this + 0x5c0),uVar15);
  pUVar3 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if ((this_00 == pUVar3) && (lVar7 != 0)) {
    uStack_88 = 0;
    local_90 = 0;
    uStack_78 = 0;
    uStack_80 = 0;
    uStack_a8 = 0;
    local_b0 = 0;
    uStack_98 = 0;
    uStack_a0 = 0;
    uStack_c8 = 0;
    local_d0 = 0;
    uStack_b8 = 0;
    uStack_c0 = 0;
    uStack_e8 = 0;
    local_f0 = 0;
    uStack_d8 = 0;
    uStack_e0 = 0;
    uStack_108 = 0;
    local_110 = 0;
    uStack_f8 = 0;
    uStack_100 = 0;
    uStack_128 = 0;
    local_130 = 0;
    uStack_118 = 0;
    uStack_120 = 0;
    uStack_148 = 0;
    local_150 = 0;
    uStack_138 = 0;
    uStack_140 = 0;
    uStack_168 = 0;
    local_170 = 0;
    uStack_158 = 0;
    uStack_160 = 0;
    uStack_188 = 0;
    local_190 = 0;
    uStack_178 = 0;
    uStack_180 = 0;
    uStack_1a8 = 0;
    local_1b0 = 0;
    uStack_198 = 0;
    uStack_1a0 = 0;
    uStack_1c8 = 0;
    local_1d0 = 0;
    uStack_1b8 = 0;
    uStack_1c0 = 0;
    uStack_1e8 = 0;
    local_1f0 = 0;
    uStack_1d8 = 0;
    uStack_1e0 = 0;
    uStack_208 = 0;
    local_210 = 0;
    uStack_1f8 = 0;
    uStack_200 = 0;
    uStack_218 = 0;
    local_220 = 0;
    uStack_238 = 0;
    local_240 = 0;
    uStack_228 = 0;
    uStack_230 = 0;
    uStack_258 = 0;
    local_260 = 0;
    uStack_248 = 0;
    uStack_250 = 0;
    uStack_268 = 0;
    _local_270 = 0;
    CDbStringMgr<String_Spell>::GetUtf8String
              (*(undefined4 *)(lVar7 + 0x2c),&local_270,0x200,*(undefined4 *)PTR_m_curLang_100f7d5c0
              );
    lVar16 = *(long *)(this + 0x5c0);
    sVar4 = _strlen((char *)&local_270);
    if (sVar4 < 0x80) {
      if (sVar4 != 0) {
LAB_10006a52c:
        _memcpy((void *)(lVar16 + 0x87c0),&local_270,sVar4);
      }
    }
    else {
      sVar4 = 0x7f;
      do {
        if (-0x41 < *(char *)((long)&local_270 + sVar4)) goto LAB_10006a52c;
        sVar4 = sVar4 - 1;
      } while (sVar4 != 0);
    }
    *(undefined1 *)(lVar16 + sVar4 + 0x87c0) = 0;
    uVar5 = 500;
    if (0 < *(int *)(lVar16 + 0x5c4)) {
      uVar5 = 0xffffffff;
    }
    *(undefined4 *)(lVar16 + 0x8840) = uVar5;
    lVar16 = *(long *)(this + 0x5c0);
    plVar2 = (long *)(lVar7 + 0x40);
    if (*(char *)(lVar7 + 0x57) < '\0') {
      plVar2 = (long *)*plVar2;
      if (*(char *)(lVar16 + 0x885f) < '\0') goto LAB_10006a59c;
LAB_10006a580:
      *(undefined1 *)(lVar16 + 0x8848) = 0;
      *(undefined1 *)(lVar16 + 0x885f) = 0;
    }
    else {
      if (-1 < *(char *)(lVar16 + 0x885f)) goto LAB_10006a580;
LAB_10006a59c:
      **(undefined1 **)(lVar16 + 0x8848) = 0;
      *(undefined8 *)(lVar16 + 0x8850) = 0;
    }
    if (plVar2 != (long *)0x0) {
      std::string::assign((char *)(lVar16 + 0x8848));
    }
LAB_10006a5b4:
    if ((*(int *)(lVar7 + 0x5c) == 0xf) &&
       ((0.0 < *(float *)(lVar7 + 0x80) || (0.0 < *(float *)(lVar7 + 0x78))))) {
      (**(code **)(*(long *)this_00 + 0x1d8))(this_00,0);
    }
    if (((uVar13 == 0) && (lVar7 != 0)) && ((*(byte *)(lVar7 + 0xda) >> 3 & 1) != 0))
    goto LAB_10006a624;
  }
  else if (lVar7 != 0) goto LAB_10006a5b4;
  _local_270 = 0;
  uStack_268 = uStack_268 & 0xffffffff00000000;
  SpellEffectMgr::AddSpellEffect
            (*(SpellEffectMgr **)PTR_s_instance_100f7db08,uVar12,uVar14,1,&local_270);
LAB_10006a624:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
