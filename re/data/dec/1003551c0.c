// ==== DrawTeamMemberInMiniMap @ 1003551c0 ====

/* MapIndicator::DrawTeamMemberInMiniMap(gameswf::matrix const&) */

void __thiscall MapIndicator::DrawTeamMemberInMiniMap(MapIndicator *this,matrix *param_1)

{
  MapIndicator *pMVar1;
  undefined *puVar2;
  bool bVar3;
  long lVar4;
  long *plVar5;
  uint uVar6;
  long lVar7;
  long *plVar8;
  long *plVar9;
  undefined4 uVar10;
  undefined4 **local_a8;
  undefined4 local_a0;
  void *local_98;
  undefined4 *local_90;
  undefined4 *local_88;
  undefined8 local_80;
  undefined8 **local_78;
  void **local_70;
  undefined4 *local_68;
  
  local_98 = (void *)0x0;
  local_90 = (undefined4 *)0x0;
  local_88 = (undefined4 *)0x0;
  pMVar1 = this + 0x4d0;
  if (*(long *)(this + 0x4b8) != 0) {
    *(undefined1 *)(*(long *)(this + 0x4b8) + 0x103) = 0;
  }
  if (*(character **)pMVar1 != (character *)0x0) {
    (*(character **)pMVar1)[0x103] = (character)0x0;
  }
  if (*(long *)(this + 0x4c0) != 0) {
    *(undefined1 *)(*(long *)(this + 0x4c0) + 0x103) = 0;
  }
  if (*(long *)(this + 0x4d8) != 0) {
    *(undefined1 *)(*(long *)(this + 0x4d8) + 0x103) = 0;
  }
  if (*(long *)(this + 0x4c8) != 0) {
    *(undefined1 *)(*(long *)(this + 0x4c8) + 0x103) = 0;
  }
  if (*(long *)(this + 0x4e0) != 0) {
    *(undefined1 *)(*(long *)(this + 0x4e0) + 0x103) = 0;
  }
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  puVar2 = PTR_s_instance_100f7daa0;
  if (lVar4 != 0) {
    lVar7 = *(long *)(lVar4 + 0x8918);
    if (lVar7 == 0) {
      DrawElementInMiniMap
                (this,param_1,3,(vector *)&local_98,(character **)(this + 0x4b8),
                 (character **)pMVar1);
    }
    else {
      plVar8 = *(long **)(lVar7 + 0x30);
      if (plVar8 != (long *)(lVar7 + 0x38)) {
        do {
          if (2 < (ulong)(((long)local_90 - (long)local_98 >> 2) * -0x5555555555555555)) break;
          if (((plVar8[4] != *(ulonglong *)(lVar4 + 8)) && (*(char *)((long)plVar8 + 0x6d) != '\0'))
             && (plVar8[0xf] == *(long *)(lVar4 + 0x108))) {
            plVar5 = (long *)ObjectServer::GetUnit(*(ObjectServer **)puVar2,plVar8[4]);
            local_a8 = (undefined4 **)0x0;
            local_a0 = 0;
            if (plVar5 == (long *)0x0) {
              uVar10 = *(undefined4 *)((long)plVar8 + 0x84);
              local_a0 = (undefined4)plVar8[0x11];
              local_a8 = (undefined4 **)plVar8[0x10];
              uVar6 = (uint)*(ushort *)(plVar8 + 0xd);
            }
            else {
              (**(code **)(*plVar5 + 0x78))(&local_80,plVar5);
              uVar6 = *(uint *)((long)plVar5 + 0x1c4);
              local_a0 = local_78._0_4_;
              local_a8 = local_80;
              uVar10 = local_80._4_4_;
            }
            if (uVar6 == *(uint *)(lVar4 + 0x1c4)) {
              local_68 = local_90;
              local_80 = &local_68;
              local_78 = &local_a8;
              local_70 = &local_98;
              if (local_90 < local_88) {
                *local_90 = (int)local_a8;
                local_90[1] = uVar10;
                local_90[2] = local_a0;
                local_68 = local_90 + 3;
              }
              else {
                FUN_10012bfa0(&local_80);
              }
              local_90 = local_68;
            }
          }
          plVar5 = (long *)plVar8[1];
          plVar9 = plVar8;
          if ((long *)plVar8[1] == (long *)0x0) {
            do {
              plVar8 = (long *)plVar9[2];
              bVar3 = plVar9 != (long *)*plVar8;
              plVar9 = plVar8;
            } while (bVar3);
          }
          else {
            do {
              plVar8 = plVar5;
              plVar5 = (long *)*plVar8;
            } while ((long *)*plVar8 != (long *)0x0);
          }
        } while (plVar8 != (long *)(lVar7 + 0x38));
      }
      DrawElementInMiniMap
                (this,param_1,3,(vector *)&local_98,(character **)(this + 0x4b8),
                 (character **)pMVar1);
    }
  }
  if (local_98 != (void *)0x0) {
    local_90 = local_98;
    operator_delete(local_98);
  }
  return;
}
