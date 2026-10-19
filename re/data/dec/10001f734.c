// ==== HandleCharacterLoadMap @ 10001f734 ====

/* WARNING: Type propagation algorithm not settling */
/* CGameSession::HandleCharacterLoadMap(INetPacket&) */

void __thiscall CGameSession::HandleCharacterLoadMap(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  undefined *puVar3;
  bool bVar4;
  int iVar5;
  CTableCache *pCVar6;
  Hero *this_00;
  undefined8 uVar7;
  undefined8 *******pppppppuVar8;
  ulong uVar9;
  long lVar10;
  ulong uVar11;
  ulong uVar12;
  uint uVar13;
  GameState *this_01;
  size_t sVar14;
  undefined4 unaff_s8;
  undefined4 unaff_s9;
  undefined4 unaff_s10;
  MapInfo aMStack_308 [48];
  void *local_2d8;
  char local_2c1;
  undefined8 *******local_2c0;
  size_t sStack_2b8;
  char local_2a9;
  undefined **local_288;
  undefined8 local_280;
  undefined2 *local_278;
  undefined8 local_270;
  undefined8 local_268;
  undefined8 uStack_260;
  undefined2 local_258;
  undefined2 local_254 [230];
  long local_88;
  
  local_88 = *(long *)PTR____stack_chk_guard_100f7c500;
  *(undefined1 *)(*(long *)PTR_s_instance_100f7da70 + 0x3fc) = 0;
  uVar12 = *(ulong *)(param_1 + 0x18) + 8;
  uVar9 = *(ulong *)(param_1 + 0x28);
  uVar11 = *(ulong *)(param_1 + 0x18);
  if (uVar12 <= uVar9) {
    *(ulong *)(param_1 + 0x18) = uVar12;
    uVar11 = uVar12;
  }
  uVar12 = uVar11 + 2;
  if (uVar9 < uVar12) {
    uVar13 = 0;
    uVar12 = uVar11;
  }
  else {
    uVar13 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar12;
  }
  uVar11 = uVar12 + 4;
  if (uVar11 <= uVar9) {
    unaff_s8 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar1 = uVar12 + 8;
    uVar12 = uVar11;
    uVar11 = uVar1;
  }
  uVar1 = uVar11;
  if (uVar11 <= uVar9) {
    unaff_s9 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar1 = uVar11 + 4;
    uVar12 = uVar11;
  }
  if (uVar1 <= uVar9) {
    unaff_s10 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  puVar3 = PTR_s_instance_100f7db88;
  this_01 = *(GameState **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  if ((((this_01 == (GameState *)0x0) ||
       (GS_GamePlay::CancelDelayedAuthorityRelocation((char *)this_01), *(int *)(this_01 + 8) != 5))
      || (*(long *)(this + 0x5c0) == 0)) || (*(uint *)(*(long *)(this + 0x5c0) + 0x1c4) != uVar13))
  {
    pCVar6 = DatabaseMgr::GetTable<MapInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    MapInfo::MapInfo(aMStack_308);
    iVar5 = (**(code **)(*(long *)pCVar6 + 0x18))(pCVar6,uVar13,aMStack_308);
    if (iVar5 != 0) {
      lVar10 = *(long *)puVar3;
      uVar2 = *(uint *)(lVar10 + 0x160);
      *(uint *)(lVar10 + 0x78) = uVar2;
      *(uint *)(lVar10 + 0x7c) = uVar13;
      pppppppuVar8 = local_2c0;
      sVar14 = sStack_2b8;
      if (-1 < (long)local_2a9) {
        pppppppuVar8 = &local_2c0;
        sVar14 = (long)local_2a9;
      }
      _memcpy((void *)(lVar10 + 0x80),pppppppuVar8,sVar14);
      *(undefined1 *)(lVar10 + 0x80 + sVar14) = 0;
      lVar10 = *(long *)puVar3;
      *(undefined4 *)(lVar10 + 0x100) = unaff_s8;
      *(undefined4 *)(lVar10 + 0x104) = unaff_s9;
      *(undefined4 *)(lVar10 + 0x108) = unaff_s10;
      _snprintf((char *)&local_288,0x200,
                "event=load_map_packet map_id=%d world=%s pos=%.2f,%.2f,%.2f");
      if ((this_01 == (GameState *)0x0) || (iVar5 = Game::IsInGame(), iVar5 == 0)) {
        bVar4 = false;
      }
      else {
        bVar4 = *(int *)(this_01 + 8) == 4 && uVar2 == uVar13;
      }
      lVar10 = *(long *)puVar3;
      *(bool *)(lVar10 + 0x75) = bVar4;
      *(uint *)(lVar10 + 0x160) = uVar13;
      ZoneMgr::Load(*(ZoneMgr **)PTR_s_instance_100f7dbc0);
      this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if (this_00 != (Hero *)0x0) {
        Hero::CancelAirAutorun(this_00);
        (**(code **)(*(long *)this_00 + 0x348))(this_00);
        (**(code **)(*(long *)this_00 + 0x68))(this_00,*(long *)puVar3 + 0x100);
        uVar7 = (**(code **)(*(long *)pCVar6 + 0x38))(pCVar6,uVar13);
        *(undefined8 *)(this_00 + 0x89e8) = uVar7;
      }
      if (this_01 != (GameState *)0x0) {
        GameState::SetSubstate(this_01,0);
      }
    }
    if (local_2a9 < '\0') {
      operator_delete(local_2c0);
    }
    if (local_2c1 < '\0') {
      operator_delete(local_2d8);
    }
  }
  else {
    local_270 = 0;
    local_258 = 0x4e;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_288 = &PTR_FUN_100e709f8;
    local_280 = 0x100;
    local_254[0] = (undefined2)*(undefined4 *)(*(long *)puVar3 + 0x160);
    uStack_260 = 2;
    local_268 = 2;
    local_278 = local_254;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_288);
    local_288 = &PTR_FUN_100e709f8;
    if ((local_278 != (undefined2 *)0x0) && (local_278 != local_254)) {
      operator_delete__(local_278);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_88) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
