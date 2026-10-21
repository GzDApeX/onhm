// ==== HandleObjectCombat @ 100024ab8 ====

/* CGameSession::HandleObjectCombat(INetPacket&) */

void __thiscall CGameSession::HandleObjectCombat(CGameSession *this,INetPacket *param_1)

{
  ushort uVar1;
  undefined *puVar2;
  bool bVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  long *plVar7;
  CombatLog *pCVar8;
  Unit *pUVar9;
  ulong uVar10;
  char *pcVar11;
  undefined8 uVar12;
  ulonglong uVar13;
  undefined8 uVar14;
  ulong uVar15;
  code *UNRECOVERED_JUMPTABLE_00;
  ulong uVar16;
  ulong uVar17;
  ulong uVar18;
  ulonglong uVar19;
  long lVar20;
  undefined1 uVar21;
  undefined1 auVar22 [16];
  
  uVar10 = *(long *)(param_1 + 0x18) + 8;
  if (*(ulong *)(param_1 + 0x28) < uVar10) {
    uVar19 = 0;
  }
  else {
    uVar19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar10;
  }
  puVar2 = PTR_s_instance_100f7daa0;
  uVar1 = *(ushort *)(param_1 + 0x30);
  auVar22 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar19);
  uVar13 = auVar22._8_8_;
  plVar7 = auVar22._0_8_;
  if (plVar7 == (long *)0x0) {
    return;
  }
  if (uVar1 < 0x13e) {
    if (uVar1 < 0x13c) {
      if (uVar1 == 0x13a) {
        uVar10 = *(long *)(param_1 + 0x18) + 8;
        if (*(ulong *)(param_1 + 0x28) < uVar10) {
          uVar13 = 0;
        }
        else {
          uVar13 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(ulong *)(param_1 + 0x18) = uVar10;
        }
        lVar20 = ObjectServer::GetUnit(*(ObjectServer **)puVar2,uVar13);
        if ((uVar13 == 0) && (uVar19 == *(ulonglong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88))) {
          ONHMTargetTracePersist("reason=recv_change_target_zero unit=%llu target=0");
        }
        if (lVar20 == 0) {
          if (uVar13 != 0) {
            return;
          }
          UNRECOVERED_JUMPTABLE_00 = *(code **)(*plVar7 + 0x200);
          lVar20 = 0;
        }
        else {
          UNRECOVERED_JUMPTABLE_00 = *(code **)(*plVar7 + 0x200);
        }
                    /* WARNING: Could not recover jumptable at 0x000100024e80. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*UNRECOVERED_JUMPTABLE_00)(plVar7,lVar20);
        return;
      }
      if (uVar1 != 0x13b) {
        return;
      }
      uVar19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
      lVar20 = ObjectServer::GetUnit(*(ObjectServer **)puVar2,uVar19);
      if (lVar20 != 0) {
        (**(code **)(*plVar7 + 0x200))(plVar7,lVar20);
      }
      UNRECOVERED_JUMPTABLE_00 = *(code **)(*plVar7 + 0x1d0);
    }
    else {
      if (uVar1 == 0x13c) {
        uVar18 = *(ulong *)(param_1 + 0x18);
        uVar10 = uVar18 + 8;
        if (uVar10 <= *(ulong *)(param_1 + 0x28)) {
          uVar13 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar18);
          *(ulong *)(param_1 + 0x18) = uVar10;
          uVar18 = uVar10;
        }
        if (*(ulong *)(param_1 + 0x28) < uVar18 + 4) {
          uVar5 = 0;
        }
        else {
          uVar5 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar18);
          *(ulong *)(param_1 + 0x18) = uVar18 + 4;
        }
        lVar20 = ObjectServer::GetUnit(*(ObjectServer **)puVar2,uVar13);
        if (lVar20 != 0) {
          (**(code **)(*plVar7 + 0x200))(plVar7,lVar20);
        }
                    /* WARNING: Could not recover jumptable at 0x000100024efc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(*plVar7 + 0x1d8))(plVar7,uVar5);
        return;
      }
      if (uVar1 != 0x13d) {
        return;
      }
      UNRECOVERED_JUMPTABLE_00 = *(code **)(*plVar7 + 0x198);
    }
                    /* WARNING: Could not recover jumptable at 0x000100024c00. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE_00)(plVar7);
    return;
  }
  if (0x13f < uVar1) {
    if (uVar1 != 0x140) {
      if (uVar1 == 0x142) {
        (**(code **)(*plVar7 + 400))(plVar7,1);
        if (plVar7[1] != *(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88)) {
          return;
        }
        bVar3 = true;
      }
      else {
        if (uVar1 != 0x143) {
          return;
        }
        (**(code **)(*plVar7 + 400))(plVar7,0);
        if (plVar7[1] != *(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88)) {
          return;
        }
        bVar3 = false;
      }
      DlgHUD::NotifyHeroCombatState(bVar3);
      return;
    }
    pCVar8 = operator_new(0x70);
    *(undefined8 *)(pCVar8 + 8) = 0;
    *(undefined8 *)pCVar8 = 0;
    *(undefined8 *)(pCVar8 + 0x18) = 0;
    *(undefined8 *)(pCVar8 + 0x10) = 0;
    uVar4 = System::GetAppTime();
    *(uint *)(pCVar8 + 0x20) = uVar4;
    *(uint *)(pCVar8 + 0x68) = 0;
    uVar18 = *(ulong *)(param_1 + 0x18);
    uVar10 = uVar18 + 8;
    uVar15 = *(ulong *)(param_1 + 0x28);
    if (uVar15 < uVar10) {
      uVar16 = uVar10;
      if (uVar15 < uVar10) goto LAB_100024f1c;
LAB_100024ca8:
      uVar19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar18);
      *(ulonglong *)(pCVar8 + 8) = uVar19;
      *(ulong *)(param_1 + 0x18) = uVar16;
      uVar10 = uVar16 + 8;
      uVar18 = uVar16;
    }
    else {
      *(undefined8 *)(pCVar8 + 0x10) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar18);
      *(ulong *)(param_1 + 0x18) = uVar10;
      uVar16 = uVar18 + 0x10;
      uVar18 = uVar10;
      if (uVar16 <= uVar15) goto LAB_100024ca8;
LAB_100024f1c:
      uVar19 = 0;
      uVar10 = uVar16;
    }
    if (uVar10 <= uVar15) {
      *(undefined8 *)(pCVar8 + 0x18) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar18);
      *(ulong *)(param_1 + 0x18) = uVar10;
      uVar18 = uVar10;
    }
    uVar10 = uVar18 + 4;
    if (uVar10 <= uVar15) {
      *(uint *)pCVar8 = *(uint *)(*(long *)(param_1 + 0x10) + uVar18);
      *(ulong *)(param_1 + 0x18) = uVar10;
      uVar16 = uVar18 + 8;
      uVar18 = uVar10;
      uVar10 = uVar16;
    }
    if (uVar10 <= uVar15) {
      *(uint *)(pCVar8 + 4) = *(uint *)(*(long *)(param_1 + 0x10) + uVar18);
      *(ulong *)(param_1 + 0x18) = uVar10;
      uVar18 = uVar10;
      uVar10 = uVar10 + 4;
    }
    if (uVar10 <= uVar15) {
      *(uint *)(pCVar8 + 0x24) = *(uint *)(*(long *)(param_1 + 0x10) + uVar18);
      *(ulong *)(param_1 + 0x18) = uVar10;
      uVar10 = uVar10 + 4;
    }
    if (uVar10 <= uVar15) {
      *(ulong *)(param_1 + 0x18) = uVar10;
    }
    puVar2 = PTR_s_instance_100f7dbe0;
    pUVar9 = (Unit *)ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,uVar19);
    ObjectMgr::GetUnit(*(ObjectMgr **)puVar2,*(ulonglong *)(pCVar8 + 0x10));
    lVar20 = *(long *)(*(long *)puVar2 + 0x88);
    if (pUVar9 != (Unit *)0x0) {
      Unit::SetDefendResult(pUVar9,*(uint *)pCVar8,*(ulonglong *)(pCVar8 + 0x10),300,0);
    }
    DlgHUD::NotifyHeroDamageLog
              (*(ulonglong *)(pCVar8 + 0x10),*(ulonglong *)(pCVar8 + 8),*(uint *)pCVar8,
               *(uint *)(pCVar8 + 4),false,0);
    if (((*(long *)(pCVar8 + 8) != lVar20) && (lVar20 != *(long *)(pCVar8 + 0x10))) &&
       (lVar20 != *(long *)(pCVar8 + 0x18))) goto LAB_100025468;
    goto LAB_100025440;
  }
  if (uVar1 != 0x13e) {
    if (uVar1 != 0x13f) {
      return;
    }
    uVar18 = *(ulong *)(param_1 + 0x18);
    uVar10 = uVar18 + 8;
    uVar15 = *(ulong *)(param_1 + 0x28);
    if (uVar10 <= uVar15) {
      uVar13 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar18);
      *(ulong *)(param_1 + 0x18) = uVar10;
      uVar18 = uVar10;
    }
    uVar10 = uVar18 + 4;
    if (uVar15 < uVar10) {
      uVar5 = 0;
      uVar16 = uVar10;
    }
    else {
      uVar5 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar18);
      *(ulong *)(param_1 + 0x18) = uVar10;
      uVar16 = uVar18 + 8;
      uVar18 = uVar10;
    }
    uVar21 = 0;
    if (uVar16 <= uVar15) {
      uVar21 = (undefined1)*(undefined4 *)(*(long *)(param_1 + 0x10) + uVar18);
      *(ulong *)(param_1 + 0x18) = uVar16;
    }
                    /* WARNING: Could not recover jumptable at 0x000100024e0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar7 + 0x1e0))(uVar21,plVar7,uVar13,uVar5);
    return;
  }
  pCVar8 = operator_new(0x70);
  *(undefined8 *)(pCVar8 + 8) = 0;
  *(undefined8 *)pCVar8 = 0;
  *(undefined8 *)(pCVar8 + 0x18) = 0;
  *(undefined8 *)(pCVar8 + 0x10) = 0;
  uVar4 = System::GetAppTime();
  *(uint *)(pCVar8 + 0x20) = uVar4;
  *(uint *)(pCVar8 + 0x68) = 0;
  uVar18 = *(ulong *)(param_1 + 0x18);
  uVar10 = uVar18 + 8;
  uVar15 = *(ulong *)(param_1 + 0x28);
  if (uVar10 <= uVar15) {
    *(undefined8 *)(pCVar8 + 0x10) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar18);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar16 = uVar18 + 0x10;
    uVar18 = uVar10;
    uVar10 = uVar16;
  }
  uVar16 = uVar10;
  if (uVar10 <= uVar15) {
    *(undefined8 *)(pCVar8 + 8) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar18);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar16 = uVar10 + 8;
    uVar18 = uVar10;
  }
  if (uVar16 <= uVar15) {
    *(undefined8 *)(pCVar8 + 0x18) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar18);
    *(ulong *)(param_1 + 0x18) = uVar16;
    uVar18 = uVar16;
  }
  uVar10 = uVar18 + 4;
  if (uVar15 < uVar10) {
    bVar3 = uVar15 < uVar10;
    uVar16 = uVar10;
    uVar17 = uVar10;
    uVar10 = uVar18;
    if (bVar3) goto LAB_1000250e8;
LAB_10002507c:
    *(uint *)(pCVar8 + 4) = *(uint *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar17;
    uVar16 = uVar17 + 4;
    if (uVar15 < uVar16) goto LAB_1000250f8;
LAB_100025098:
    *(uint *)(pCVar8 + 0x24) = *(uint *)(*(long *)(param_1 + 0x10) + uVar17);
    *(ulong *)(param_1 + 0x18) = uVar16;
    uVar10 = uVar16 + 4;
    uVar17 = uVar16;
    uVar16 = uVar10;
    if (uVar15 < uVar10) goto LAB_100025108;
LAB_1000250b4:
    iVar6 = *(int *)(*(long *)(param_1 + 0x10) + uVar17);
    *(ulong *)(param_1 + 0x18) = uVar16;
    bVar3 = iVar6 < 1;
  }
  else {
    *(uint *)pCVar8 = *(uint *)(*(long *)(param_1 + 0x10) + uVar18);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar16 = uVar18 + 8;
    uVar17 = uVar16;
    if (uVar16 <= uVar15) goto LAB_10002507c;
LAB_1000250e8:
    uVar17 = uVar10;
    if (uVar16 <= uVar15) goto LAB_100025098;
LAB_1000250f8:
    if (uVar16 <= uVar15) goto LAB_1000250b4;
LAB_100025108:
    bVar3 = false;
  }
  puVar2 = PTR_s_instance_100f7dbe0;
  ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,*(ulonglong *)(pCVar8 + 8));
  pUVar9 = (Unit *)ObjectMgr::GetUnit(*(ObjectMgr **)puVar2,*(ulonglong *)(pCVar8 + 0x10));
  lVar20 = *(long *)(*(long *)puVar2 + 0x88);
  if (pUVar9 != (Unit *)0x0) {
    if ((((bVar3) && (*(uint *)pCVar8 != 0xffffffff)) || (*(int *)(pUVar9 + 0x574) == 1)) &&
       (uVar10 = (**(code **)(*(long *)pUVar9 + 0x250))(pUVar9), (uVar10 & 1) == 0)) {
      StateManager::SetState(*(StateManager **)(pUVar9 + 0x498),0xa8,0);
    }
    uVar4 = *(uint *)pCVar8;
    if ((uVar4 >> 0xf & 1) == 0) {
      if (pUVar9[0x11c] == (Unit)0x0) {
        uVar12 = 0;
      }
      else {
        pcVar11 = (char *)(**(code **)(*(long *)pUVar9 + 0x2f0))(pUVar9,0xd,1);
        uVar12 = CSoundUtility::GetSoundItemByName(pcVar11,(SoundEntry *)0x0);
      }
      if (((int)uVar4 < 2) || (uVar4 == 2)) {
        uVar5 = 0;
LAB_100025250:
        StateManager::SetCustomState
                  (*(undefined8 *)(pUVar9 + 0x498),0x1000,0,0,0,0x96,0,uVar12,
                   *(undefined8 *)(pCVar8 + 8),uVar5);
        uVar12 = 2;
      }
      else {
        if (uVar4 == 5) {
          if (pUVar9[0x11c] == (Unit)0x1) {
            pcVar11 = (char *)(**(code **)(*(long *)pUVar9 + 0x2f0))(pUVar9,0xd,2);
            uVar5 = CSoundUtility::GetSoundItemByName(pcVar11,(SoundEntry *)0x0);
          }
          else {
            uVar5 = Unit::GetSoundIDByState(pUVar9,2);
          }
        }
        else {
          if (pUVar9[0x11c] == (Unit)0x1) {
            pcVar11 = (char *)(**(code **)(*(long *)pUVar9 + 0x2f0))(pUVar9,0xd,0);
            uVar5 = CSoundUtility::GetSoundItemByName(pcVar11,(SoundEntry *)0x0);
          }
          else {
            uVar5 = 0x20a;
          }
          if (uVar4 != 5) goto LAB_100025250;
        }
        StateManager::SetCustomState
                  (*(undefined8 *)(pUVar9 + 0x498),0x2000,0,0,0,0x96,0,uVar12,
                   *(undefined8 *)(pCVar8 + 8),uVar5);
        uVar12 = 0xd;
      }
      iVar6 = Unit::GetSoundIDByState(pUVar9,uVar12);
      Unit::Play3DSfx(pUVar9,iVar6,(vector3d *)0x0);
    }
    else {
      if (pUVar9[0x11c] == (Unit)0x0) {
        uVar12 = 0;
      }
      else {
        pcVar11 = (char *)(**(code **)(*(long *)pUVar9 + 0x2f0))(pUVar9,0xe,1);
        uVar12 = CSoundUtility::GetSoundItemByName(pcVar11,(SoundEntry *)0x0);
      }
      uVar4 = uVar4 & 0xffff7fff;
      if (((int)uVar4 < 2) || (uVar4 == 2)) {
        uVar5 = 0;
      }
      else {
        if (uVar4 == 5) {
          if (pUVar9[0x11c] == (Unit)0x1) {
            UNRECOVERED_JUMPTABLE_00 = *(code **)(*(long *)pUVar9 + 0x2f0);
            uVar14 = 2;
LAB_100025344:
            pcVar11 = (char *)(*UNRECOVERED_JUMPTABLE_00)(pUVar9,0xe,uVar14);
            uVar5 = CSoundUtility::GetSoundItemByName(pcVar11,(SoundEntry *)0x0);
            goto LAB_100025364;
          }
        }
        else if (pUVar9[0x11c] == (Unit)0x1) {
          UNRECOVERED_JUMPTABLE_00 = *(code **)(*(long *)pUVar9 + 0x2f0);
          uVar14 = 0;
          goto LAB_100025344;
        }
        uVar5 = Unit::GetSoundIDByState(pUVar9,2);
      }
LAB_100025364:
      StateManager::SetCustomState
                (*(undefined8 *)(pUVar9 + 0x498),0x1800,0,0,0,0x96,0,uVar12,
                 *(undefined8 *)(pCVar8 + 8),uVar5);
    }
  }
  DlgHUD::NotifyHeroDamageLog
            (*(ulonglong *)(pCVar8 + 0x10),*(ulonglong *)(pCVar8 + 8),*(uint *)pCVar8,
             *(uint *)(pCVar8 + 4),false,0);
  if (((*(long *)(pCVar8 + 8) != lVar20) && (lVar20 != *(long *)(pCVar8 + 0x10))) &&
     (lVar20 != *(long *)(pCVar8 + 0x18))) {
LAB_100025468:
    operator_delete(pCVar8);
    return;
  }
LAB_100025440:
  CombatLogMgr::AddCombatLog(*(CombatLogMgr **)PTR_s_instance_100f7da88,pCVar8);
  return;
}
