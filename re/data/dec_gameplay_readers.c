// ==== LoadFromCreatePacket @ 1001046cc ====

/* WARNING: Type propagation algorithm not settling */
/* Creature::LoadFromCreatePacket(INetPacket&) */

void Creature::LoadFromCreatePacket(INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  undefined *puVar4;
  CTableCache *pCVar5;
  ulong uVar6;
  INetPacket *in_x1;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  long lVar10;
  undefined4 uVar11;
  undefined *puVar12;
  undefined4 unaff_w23;
  undefined4 unaff_w24;
  byte bVar13;
  undefined4 uVar14;
  undefined4 in_s1;
  undefined4 in_s2;
  undefined4 in_s3;
  undefined4 in_s4;
  undefined4 in_s5;
  undefined4 local_464;
  undefined4 uStack_460;
  undefined4 local_45c;
  undefined1 auStack_458 [1024];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  Unit::LoadFromCreatePacket((Unit *)param_1,in_x1);
  Object::SetU32Value((Object *)param_1,0x20,in_x1);
  Object::SetU32Value((Object *)param_1,0x21,in_x1);
  Object::SetU32Value((Object *)param_1,0x22,in_x1);
  Object::SetU32Value((Object *)param_1,0x23,in_x1);
  Object::SetU32Value((Object *)param_1,0x24,in_x1);
  Object::SetU32Value((Object *)param_1,0x25,in_x1);
  Object::SetU32Value((Object *)param_1,0x26,in_x1);
  Object::SetU32Value((Object *)param_1,0x27,in_x1);
  Object::SetU32Value((Object *)param_1,0x28,in_x1);
  Object::SetU32Value((Object *)param_1,0x29,in_x1);
  Object::SetU32Value((Object *)param_1,0x2a,in_x1);
  Object::SetU32Value((Object *)param_1,0x2b,in_x1);
  Object::SetU32Value((Object *)param_1,0x2c,in_x1);
  Object::SetU32Value((Object *)param_1,0x2d,in_x1);
  Object::SetU32Value((Object *)param_1,0x2e,in_x1);
  Object::SetU32Value((Object *)param_1,0x2f,in_x1);
  Object::SetU32Value((Object *)param_1,0x30,in_x1);
  Object::SetU32Value((Object *)param_1,0x31,in_x1);
  Object::SetU32Value((Object *)param_1,0x32,in_x1);
  Object::SetU32Value((Object *)param_1,0x33,in_x1);
  uVar7 = *(ulong *)(in_x1 + 0x18);
  uVar6 = uVar7 + 4;
  if (*(ulong *)(in_x1 + 0x28) < uVar6) {
    uVar14 = 0;
  }
  else {
    uVar14 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar8 = uVar7 + 8;
    uVar7 = uVar6;
    uVar6 = uVar8;
  }
  if (*(ulong *)(in_x1 + 0x28) < uVar6) {
    uVar11 = 0;
  }
  else {
    uVar11 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar6;
  }
  puVar12 = PTR_m_curLang_100f7d650;
  CDbStringMgr<String_Creature>::GetUtf8String
            (uVar14,auStack_458,*(undefined4 *)PTR_m_curLang_100f7d650);
  std::string::assign((char *)(param_1 + 0x1d8));
  CDbStringMgr<String_Creature>::GetUtf8String(uVar11,auStack_458,*(undefined4 *)puVar12);
  uVar14 = std::string::assign((char *)(param_1 + 0x6c0));
  uVar7 = *(ulong *)(in_x1 + 0x18);
  uVar6 = uVar7 + 4;
  uVar8 = *(ulong *)(in_x1 + 0x28);
  if (uVar6 <= uVar8) {
    uVar11 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar9 = uVar7 + 8;
    uVar7 = uVar6;
    uVar6 = uVar9;
  }
  uVar9 = uVar6;
  if (uVar6 <= uVar8) {
    uVar14 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar9 = uVar6 + 4;
    uVar7 = uVar6;
  }
  if (uVar9 <= uVar8) {
    in_s1 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar7 = uVar9;
    uVar9 = uVar9 + 4;
  }
  uVar6 = uVar9;
  if (uVar9 <= uVar8) {
    in_s2 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar6 = uVar9 + 4;
    uVar7 = uVar9;
  }
  if (uVar6 <= uVar8) {
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar7 = uVar6;
    uVar6 = uVar6 + 4;
  }
  uVar9 = uVar6;
  if (uVar6 <= uVar8) {
    unaff_w23 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar9 = uVar6 + 4;
    uVar7 = uVar6;
  }
  uVar6 = uVar9;
  local_464 = in_s3;
  if (uVar9 <= uVar8) {
    local_464 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar6 = uVar9 + 4;
    uVar7 = uVar9;
  }
  uStack_460 = in_s4;
  uVar9 = uVar6;
  if (uVar6 <= uVar8) {
    uStack_460 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar9 = uVar6 + 4;
    uVar7 = uVar6;
  }
  uVar6 = uVar9;
  if (uVar9 <= uVar8) {
    in_s5 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar6 = uVar9 + 4;
    uVar7 = uVar9;
  }
  uVar9 = uVar6;
  uVar1 = uVar6 + 4;
  if (uVar8 < uVar6) {
    uVar9 = uVar7;
    uVar1 = uVar6;
  }
  uVar7 = uVar1;
  uVar2 = uVar1 + 4;
  if (uVar8 < uVar1) {
    uVar7 = uVar9;
    uVar2 = uVar1;
  }
  uVar9 = uVar2;
  uVar3 = uVar2 + 4;
  if (uVar8 < uVar2) {
    uVar9 = uVar7;
    uVar3 = uVar2;
  }
  if (((uVar6 <= uVar8) || (uVar1 <= uVar8)) || (uVar2 <= uVar8)) {
    *(ulong *)(in_x1 + 0x18) = uVar9;
  }
  uVar6 = uVar3;
  if (uVar3 <= uVar8) {
    unaff_w24 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar9);
    *(ulong *)(in_x1 + 0x18) = uVar3;
    uVar6 = uVar3 + 4;
    uVar9 = uVar3;
  }
  if (uVar6 <= uVar8) {
    puVar12 = (undefined *)(ulong)*(uint *)(*(long *)(in_x1 + 0x10) + uVar9);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar9 = uVar6;
    uVar6 = uVar6 + 4;
  }
  if (uVar6 <= uVar8) {
    *(undefined4 *)(param_1 + 0x630) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar9);
    uVar9 = *(long *)(in_x1 + 0x18) + 4;
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar8 = *(ulong *)(in_x1 + 0x28);
  }
  uVar6 = uVar9 + 1;
  if (uVar6 <= uVar8) {
    param_1[0x6dc] = *(INetPacket *)(*(long *)(in_x1 + 0x10) + uVar9);
    lVar10 = *(long *)(in_x1 + 0x18);
    uVar9 = lVar10 + 1;
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar8 = *(ulong *)(in_x1 + 0x28);
    uVar6 = lVar10 + 2;
  }
  if (uVar6 <= uVar8) {
    param_1[0x6e8] = *(INetPacket *)(*(long *)(in_x1 + 0x10) + uVar9);
    uVar9 = *(long *)(in_x1 + 0x18) + 1;
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar8 = *(ulong *)(in_x1 + 0x28);
  }
  if (uVar9 + 4 <= uVar8) {
    *(undefined4 *)(param_1 + 0x69c) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar9);
    uVar9 = *(long *)(in_x1 + 0x18) + 4;
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar8 = *(ulong *)(in_x1 + 0x28);
  }
  uVar6 = uVar9 + 1;
  if (uVar8 < uVar6) {
    bVar13 = 0;
  }
  else {
    bVar13 = *(byte *)(*(long *)(in_x1 + 0x10) + uVar9);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar7 = uVar9 + 2;
    uVar9 = uVar6;
    uVar6 = uVar7;
  }
  if (uVar6 <= uVar8) {
    param_1[0x6dd] = *(INetPacket *)(*(long *)(in_x1 + 0x10) + uVar9);
    *(long *)(in_x1 + 0x18) = *(long *)(in_x1 + 0x18) + 1;
  }
  *(undefined4 *)(param_1 + 0x690) = uVar14;
  *(undefined4 *)(param_1 + 0x694) = in_s1;
  *(undefined4 *)(param_1 + 0x698) = in_s2;
  local_45c = in_s5;
  LocatableObject::SetPosition((LocatableObject *)param_1,(vector3d *)&local_464);
  puVar4 = PTR_s_instance_100f7da60;
  pCVar5 = DatabaseMgr::GetTable<CreatureAppearance>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  uVar6 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,uVar11,param_1 + 0x6a0);
  if ((uVar6 & 1) == 0) {
    System::Println("no appearance for creature entry %d.");
  }
  else {
    pCVar5 = DatabaseMgr::GetTable<CreaturePrototype>(*(DatabaseMgr **)puVar4);
    (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,uVar11,param_1 + 0x760);
    SetEmoteState((Creature *)param_1,(int)puVar12);
    *(undefined8 *)(param_1 + 0x750) = *(undefined8 *)(param_1 + 0x748);
  }
  *(undefined4 *)(param_1 + 0x3b8) = unaff_w23;
  *(undefined4 *)(param_1 + 0x6e4) = unaff_w24;
  if ((bVar13 & 1) != 0) {
    param_1[0x54] = (INetPacket)0x0;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== AddSpellToSlot @ 100115ccc ====

/* Hero::AddSpellToSlot(unsigned int, ActionBarSlot) */

void __thiscall Hero::AddSpellToSlot(Hero *this,uint param_1,ulong param_3)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  ulong uVar6;
  ulong uVar7;
  
  iVar1 = (int)param_3;
  if (param_1 < 6) {
    if ((param_3 & 0xff00000000) == 0) {
      piVar2 = *(int **)(this + 0x87a0);
      piVar4 = *(int **)(this + 0x87a8);
      if (piVar2 != piVar4) {
        uVar6 = (long)piVar4 + (-4 - (long)piVar2);
        uVar5 = (uint)uVar6;
        if ((~uVar5 & 0xc) != 0) {
          uVar7 = (ulong)((uVar5 >> 2) + 1) & 3;
          piVar3 = piVar2;
          do {
            piVar2 = piVar3 + 1;
            if (*piVar3 == iVar1) goto LAB_100115cdc;
            uVar7 = uVar7 - 1;
            piVar3 = piVar2;
          } while (uVar7 != 0);
        }
        if (0xb < uVar6) {
          do {
            if ((((*piVar2 == iVar1) || (piVar2[1] == iVar1)) || (piVar2[2] == iVar1)) ||
               (piVar2[3] == iVar1)) goto LAB_100115cdc;
            piVar2 = piVar2 + 4;
          } while (piVar2 != piVar4);
        }
      }
    }
    else {
LAB_100115cdc:
      *(int *)(this + (ulong)param_1 * 8 + 0x8650) = iVar1;
      this[(ulong)param_1 * 8 + 0x8654] = SUB81(param_3 >> 0x20,0);
      *(short *)(this + (ulong)param_1 * 8 + 0x8655) = (short)(param_3 >> 0x28);
      this[(ulong)param_1 * 8 + 0x8657] = SUB81(param_3 >> 0x38,0);
    }
  }
  return;
}



// ==== AddShortcutToSlot @ 100115d98 ====

/* Hero::AddShortcutToSlot(unsigned int, ActionBarSlot&) */

void __thiscall Hero::AddShortcutToSlot(Hero *this,uint param_1,ActionBarSlot *param_2)

{
  if (param_1 < 0x24) {
    *(undefined8 *)(this + (ulong)param_1 * 8 + 0x8680) = *(undefined8 *)param_2;
  }
  return;
}



// ==== SendSpellCast @ 100068dcc ====

/* CGameSession::SendSpellCast(unsigned int, unsigned long long) */

void __thiscall CGameSession::SendSpellCast(CGameSession *this,uint param_1,ulonglong param_2)

{
  long lVar1;
  ButtonSwitch *this_00;
  undefined **local_190;
  undefined8 local_188;
  uint *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  uint local_15c;
  ulonglong local_158;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar1 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if ((lVar1 != 0) && (*(char *)(lVar1 + 0x7fc) == '\x01')) {
    this_00 = *(ButtonSwitch **)(lVar1 + 600);
    if (this_00 != (ButtonSwitch *)0x0 &&
        *(DlgShortcutBar **)(lVar1 + 0x2a0) != (DlgShortcutBar *)0x0) {
      DlgShortcutBar::BeforeAttack(*(DlgShortcutBar **)(lVar1 + 0x2a0),param_1);
      ButtonSwitch::BeforeAttack(this_00,param_1);
    }
  }
  local_178 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_160 = 0x247;
  local_190 = &PTR_FUN_100e709f8;
  local_188 = 0x100;
  uStack_168 = 0xc;
  local_170 = 0xc;
  local_180 = &local_15c;
  local_15c = param_1;
  local_158 = param_2;
  LootPrizeRouting::SpellRequested(param_1,param_2);
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
  RuntimeSample::ObserveForwarded(param_1);
  local_190 = &PTR_FUN_100e709f8;
  if ((local_180 != (uint *)0x0) && (local_180 != &local_15c)) {
    operator_delete__(local_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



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



// ==== HandleSpellDamageLog @ 10006ac08 ====

/* CGameSession::HandleSpellDamageLog(INetPacket&) */

void __thiscall CGameSession::HandleSpellDamageLog(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined4 uVar2;
  int iVar3;
  CombatLog *pCVar4;
  ulonglong uVar5;
  Unit *this_00;
  ulong uVar6;
  ulonglong uVar7;
  int iVar8;
  uint uVar9;
  ulong uVar10;
  ulong uVar11;
  
  pCVar4 = operator_new(0x70);
  *(undefined8 *)(pCVar4 + 8) = 0;
  *(undefined8 *)pCVar4 = 0;
  *(undefined8 *)(pCVar4 + 0x18) = 0;
  *(undefined8 *)(pCVar4 + 0x10) = 0;
  uVar2 = System::GetAppTime();
  *(undefined4 *)(pCVar4 + 0x20) = uVar2;
  *(undefined4 *)(pCVar4 + 0x68) = 0;
  uVar11 = *(ulong *)(param_1 + 0x18);
  uVar6 = uVar11 + 8;
  uVar10 = *(ulong *)(param_1 + 0x28);
  if (uVar10 < uVar6) {
    uVar5 = 0;
  }
  else {
    uVar5 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulonglong *)(pCVar4 + 0x10) = uVar5;
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar11 + 0x10;
    uVar11 = uVar6;
    uVar6 = uVar1;
  }
  if (uVar10 < uVar6) {
    uVar7 = 0;
  }
  else {
    uVar7 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulonglong *)(pCVar4 + 8) = uVar7;
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar11 = uVar6;
  }
  uVar6 = uVar11 + 4;
  if (uVar10 < uVar6) {
    uVar9 = 0;
  }
  else {
    uVar9 = *(uint *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar11 + 8;
    uVar11 = uVar6;
    uVar6 = uVar1;
  }
  if (uVar10 < uVar6) {
    iVar3 = 0;
    uVar1 = uVar6;
  }
  else {
    iVar3 = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
    *(int *)pCVar4 = iVar3;
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar6 + 4;
    uVar11 = uVar6;
  }
  if (uVar10 < uVar1) {
    iVar8 = 0;
  }
  else {
    iVar8 = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
    *(int *)(pCVar4 + 4) = iVar8;
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar11 = uVar1;
  }
  if (uVar11 + 8 <= uVar10) {
    *(undefined8 *)(pCVar4 + 0x18) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar11 + 8;
  }
  DlgHUD::NotifyHeroDamageLog(uVar5,uVar7,iVar3,iVar8,true,uVar9);
  this_00 = (Unit *)ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,
                                       *(ulonglong *)(pCVar4 + 8));
  if (this_00 != (Unit *)0x0) {
    Unit::SetDefendResult(this_00,*(int *)pCVar4,*(ulonglong *)(pCVar4 + 0x10),300,0);
    Unit::DisplayCombatLog(this_00,pCVar4,true);
    if ((*(int *)pCVar4 == 0x14) &&
       (uVar6 = (**(code **)(*(long *)this_00 + 0x240))(this_00), (uVar6 & 1) == 0)) {
      iVar3 = Unit::GetSoundIDByState(this_00,8);
      Unit::Play3DSfx(this_00,iVar3,(vector3d *)0x0);
    }
  }
  operator_delete(pCVar4);
  return;
}



// ==== Init @ 1000f9bd4 ====

/* SpellCastTarget::Init(INetPacket&) */

void __thiscall SpellCastTarget::Init(SpellCastTarget *this,INetPacket *param_1)

{
  long lVar1;
  ulong uVar2;
  ulong uVar3;
  long lVar4;
  
  lVar1 = *(long *)(param_1 + 0x18);
  uVar2 = *(ulong *)(param_1 + 0x28);
  if (lVar1 + 4U <= uVar2) {
    *(undefined4 *)(this + 8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar1 = *(long *)(param_1 + 0x18) + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
  }
  if (lVar1 + 8U <= uVar2) {
    *(undefined8 *)this = *(undefined8 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar1 = *(long *)(param_1 + 0x18) + 8;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
  }
  uVar3 = lVar1 + 4;
  if (uVar2 < uVar3) {
    if (uVar3 <= uVar2) {
LAB_1000f9c74:
      *(undefined4 *)(this + 0x10) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
      lVar4 = *(long *)(param_1 + 0x18);
      lVar1 = lVar4 + 4;
      *(long *)(param_1 + 0x18) = lVar1;
      if (*(ulong *)(param_1 + 0x28) < lVar4 + 8U) {
        return;
      }
      goto LAB_1000f9c9c;
    }
  }
  else {
    *(undefined4 *)(this + 0xc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar3 <= uVar2) goto LAB_1000f9c74;
  }
  if (uVar2 < uVar3) {
    return;
  }
LAB_1000f9c9c:
  *(undefined4 *)(this + 0x14) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  return;
}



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



