// ==== HandleSpellTeleport @ 100020030 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleSpellTeleport(INetPacket&) */

void CGameSession::HandleSpellTeleport(INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  Unit *this;
  Unit *pUVar4;
  ulonglong in_x1;
  ulonglong uVar5;
  long lVar6;
  ulong uVar7;
  ulong uVar8;
  int iVar9;
  byte unaff_w22;
  float fVar10;
  double in_d1;
  double dVar11;
  undefined4 unaff_s9;
  undefined4 unaff_s10;
  undefined4 unaff_s11;
  undefined **local_1d8;
  undefined4 local_1d0;
  undefined8 local_1c8;
  undefined4 local_1c0;
  undefined8 local_1b8;
  undefined4 local_1b0;
  float local_1ac [3];
  undefined8 local_1a0;
  undefined8 local_198;
  undefined8 *local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined2 local_170;
  undefined8 local_16c;
  int local_164;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar8 = *(ulong *)(in_x1 + 0x18);
  uVar1 = uVar8 + 8;
  uVar7 = *(ulong *)(in_x1 + 0x28);
  uVar5 = in_x1;
  if (uVar1 <= uVar7) {
    uVar5 = *(ulonglong *)(*(long *)(in_x1 + 0x10) + uVar8);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar8 = uVar1;
  }
  uVar1 = uVar8 + 4;
  if (uVar1 <= uVar7) {
    unaff_s9 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar8);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar8 + 8;
    uVar8 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar7) {
    unaff_s10 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar8);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar8 = uVar1;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar7) {
    unaff_s11 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar8);
    *(ulong *)(in_x1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar8 = uVar2;
  }
  if (uVar7 < uVar1) {
    dVar11 = NAN;
    uVar2 = uVar1;
  }
  else {
    fVar10 = *(float *)(*(long *)(in_x1 + 0x10) + uVar8);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    dVar11 = (double)(fVar10 * 57.295776) * _DAT_100d09460;
    uVar2 = uVar1 + 4;
    uVar8 = uVar1;
    in_d1 = _DAT_100d09460;
  }
  if (uVar2 <= uVar7) {
    iVar9 = *(int *)(*(long *)(in_x1 + 0x10) + uVar8);
    *(ulong *)(in_x1 + 0x18) = uVar2;
    unaff_w22 = iVar9 == 0;
    uVar8 = uVar2;
  }
  if ((uVar7 - uVar8 == 4) && (uVar8 + 4 <= uVar7)) {
    iVar9 = *(int *)(*(long *)(in_x1 + 0x10) + uVar8);
    *(ulong *)(in_x1 + 0x18) = uVar8 + 4;
  }
  else {
    iVar9 = 0;
  }
  puVar3 = PTR_s_instance_100f7dbe0;
  this = (Unit *)ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,uVar5);
  if (this != (Unit *)0x0) {
    local_1ac[1] = 0.0;
    dVar11 = (double)___sincos_stret(dVar11);
    local_1ac[0] = (float)dVar11 + (float)in_d1 * 0.0 + 0.0;
    local_1ac[2] = ((float)dVar11 * 0.0 - (float)in_d1) + 0.0;
    (**(code **)(*(long *)this + 0x48))(this,local_1ac,0);
    (**(code **)(*(long *)this + 0x78))(&local_1b8,this);
    local_1a0 = (undefined **)CONCAT44(unaff_s10,unaff_s9);
    local_198 = CONCAT44(local_198._4_4_,unaff_s11);
    (**(code **)(*(long *)this + 0x68))(this,&local_1a0);
    Unit::LandOnGround(this);
    if ((unaff_w22 & 1) == 0) {
      (**(code **)(*(long *)this + 0x78))(&local_1a0,this);
      local_1c8 = local_1b8;
      local_1c0 = local_1b0;
      local_1d8 = local_1a0;
      local_1d0 = (undefined4)local_198;
      Unit::PlayChargeEffects(this,&local_1c8,&local_1d8);
    }
    pUVar4 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
    if (this == pUVar4) {
      Hero::CancelAirAutorun((Hero *)this);
      lVar6 = *(long *)PTR_s_instance_100f7db88;
      *(undefined4 *)(lVar6 + 0x100) = unaff_s9;
      *(undefined4 *)(lVar6 + 0x104) = unaff_s10;
      *(undefined4 *)(lVar6 + 0x108) = unaff_s11;
      if (iVar9 != 0) {
        local_188 = 0;
        local_170 = 0x506;
        INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
        local_16c = *(undefined8 *)(this + 8);
        local_1a0 = &PTR_FUN_100e709f8;
        local_198 = 0x100;
        uStack_178 = 0xc;
        local_180 = 0xc;
        local_190 = &local_16c;
        local_164 = iVar9;
        CClientSession::SendPacket
                  (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_1a0);
        local_1a0 = &PTR_FUN_100e709f8;
        if ((local_190 != (undefined8 *)0x0) && (local_190 != &local_16c)) {
          operator_delete__(local_190);
        }
        INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
