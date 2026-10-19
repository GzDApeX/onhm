// ==== UpdateTeamByPacket @ 100147cec ====

/* Team::UpdateTeamByPacket(INetPacket&) */

void __thiscall Team::UpdateTeamByPacket(Team *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  uint uVar3;
  long *plVar4;
  Team *pTVar5;
  char *pcVar6;
  void *pvVar7;
  uint uVar8;
  Team *pTVar9;
  ulong *puVar10;
  ulong uVar11;
  long lVar12;
  Team *pTVar13;
  Team *pTVar14;
  Team *pTVar15;
  ulong *local_190 [2];
  char local_179;
  ulong local_178;
  ulong **local_170;
  ulong *puStack_168;
  Team *local_160;
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar12 = *(long *)(param_1 + 0x18);
  uVar11 = lVar12 + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar11) {
    local_179 = '\x01';
    local_190[0] = (ulong *)CONCAT62(local_190[0]._2_6_,0x20);
    goto LAB_100148350;
  }
  uVar3 = *(uint *)(*(long *)(param_1 + 0x10) + lVar12);
  *(ulong *)(param_1 + 0x18) = uVar11;
  if (((uVar3 & 1) != 0) && (lVar12 + 0xcU <= *(ulong *)(param_1 + 0x28))) {
    *(undefined8 *)(this + 8) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar11);
    uVar11 = *(long *)(param_1 + 0x18) + 8;
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  if (((uVar3 >> 1 & 1) != 0) && (uVar11 + 4 <= *(ulong *)(param_1 + 0x28))) {
    *(undefined4 *)(this + 0x10) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
    uVar11 = *(long *)(param_1 + 0x18) + 4;
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  if (((uVar3 >> 2 & 1) != 0) && (uVar11 + 4 <= *(ulong *)(param_1 + 0x28))) {
    *(undefined4 *)(this + 0x14) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
    uVar11 = *(long *)(param_1 + 0x18) + 4;
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  if ((uVar3 >> 3 & 1) != 0) {
    if (*(ulong *)(param_1 + 0x28) < uVar11 + 4) {
      iVar2 = *(int *)this;
    }
    else {
      iVar2 = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
      *(int *)this = iVar2;
      *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
    }
    if (iVar2 != 0) {
      uVar8 = 0;
      pTVar14 = this + 0x38;
LAB_100147e30:
      local_178 = 0;
      uVar11 = *(long *)(param_1 + 0x18) + 8;
      if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
        local_178 = *(ulong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar11;
      }
      pTVar9 = *(Team **)pTVar14;
      for (pTVar13 = pTVar9; pTVar15 = pTVar14, pTVar13 != (Team *)0x0; pTVar13 = *(Team **)pTVar13)
      {
        while (*(ulong *)(pTVar13 + 0x20) <= local_178) {
          if (local_178 <= *(ulong *)(pTVar13 + 0x20)) {
            if (pTVar13 != pTVar14) goto joined_r0x000100147ed0;
            goto LAB_100147e9c;
          }
          pTVar13 = *(Team **)(pTVar13 + 8);
          if (pTVar13 == (Team *)0x0) goto LAB_100147e9c;
        }
      }
LAB_100147e9c:
      local_190[0] = *(ulong **)(this + 0x50);
      local_170 = local_190;
      puStack_168 = &local_178;
      local_160 = this + 0x48;
      if (local_190[0] < *(ulong **)(this + 0x58)) {
        *local_190[0] = local_178;
        puVar10 = local_190[0] + 1;
      }
      else {
        FUN_100015a00(&local_170);
        puVar10 = local_190[0];
      }
      *(ulong **)(this + 0x50) = puVar10;
      pTVar9 = *(Team **)(this + 0x38);
joined_r0x000100147ed0:
      do {
        uVar11 = local_178;
        pTVar13 = pTVar15;
        if (pTVar9 == (Team *)0x0) goto LAB_100147f08;
        while (pTVar5 = pTVar9, *(ulong *)(pTVar5 + 0x20) <= local_178) {
          if (local_178 <= *(ulong *)(pTVar5 + 0x20)) goto LAB_100147f78;
          pTVar9 = *(Team **)(pTVar5 + 8);
          if (*(Team **)(pTVar5 + 8) == (Team *)0x0) {
            pTVar15 = pTVar5 + 8;
            pTVar13 = pTVar5;
            goto LAB_100147f08;
          }
        }
        pTVar9 = *(Team **)pTVar5;
        pTVar15 = pTVar5;
      } while( true );
    }
LAB_100147fa8:
    *(int *)this = (int)*(undefined8 *)(this + 0x40);
  }
  if ((uVar3 >> 4 & 1) == 0) {
LAB_100148024:
    plVar4 = (long *)PTR_s_instance_100f7dbe0;
  }
  else {
    uVar11 = *(long *)(param_1 + 0x18) + 2;
    if (*(ulong *)(param_1 + 0x28) < uVar11) {
      uVar8 = 0;
      if (-1 < (char)this[0x2f]) goto LAB_100147fd8;
LAB_100147ffc:
      **(undefined1 **)(this + 0x18) = 0;
      *(undefined8 *)(this + 0x20) = 0;
    }
    else {
      uVar8 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar11;
      if ((char)this[0x2f] < '\0') goto LAB_100147ffc;
LAB_100147fd8:
      this[0x18] = (Team)0x0;
      this[0x2f] = (Team)0x0;
    }
    if ((uVar8 == 0) ||
       (uVar11 = (ulong)uVar8,
       (ulong)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)) < uVar11)) goto LAB_100148024;
    if ((char)this[0x2f] < '\0') {
      **(undefined1 **)(this + 0x18) = 0;
      *(undefined8 *)(this + 0x20) = 0;
    }
    else {
      this[0x18] = (Team)0x0;
      this[0x2f] = (Team)0x0;
    }
    pvVar7 = operator_new__(uVar11);
    uVar1 = *(long *)(param_1 + 0x18) + uVar11;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar7,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar11);
      *(ulong *)(param_1 + 0x18) = uVar1;
    }
    std::string::append((char *)(this + 0x18),(ulong)pvVar7);
    operator_delete__(pvVar7);
    plVar4 = (long *)PTR_s_instance_100f7dbe0;
  }
  local_190[0] = (ulong *)CONCAT62(local_190[0]._2_6_,0x20);
  local_179 = '\x01';
  PTR_s_instance_100f7dbe0 = (undefined *)plVar4;
  if ((uVar3 & 1) != 0) {
    local_179 = '\x01';
    lVar12 = ObjectMgr::GetHero((ObjectMgr *)*plVar4);
    if (lVar12 == 0) {
      uVar11 = *(ulong *)(this + 8);
    }
    else {
      uVar11 = *(ulong *)(this + 8);
      if (*(ulong *)(*plVar4 + 0x88) == uVar11) {
        pcVar6 = (char *)CStringManager::GetString(0x4d7);
        ObjectMgr::GetHero((ObjectMgr *)*plVar4);
        _snprintf((char *)&local_170,0xff,pcVar6);
        if (*(long *)PTR_s_instance_100f7db78 != 0) {
          IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",&local_170,0,0xffffffff);
        }
        goto LAB_10014821c;
      }
    }
    for (pTVar14 = *(Team **)(this + 0x38); pTVar14 != (Team *)0x0; pTVar14 = *(Team **)pTVar14) {
      while (*(ulong *)(pTVar14 + 0x20) <= uVar11) {
        if (uVar11 <= *(ulong *)(pTVar14 + 0x20)) {
          if (pTVar14 != this + 0x38) {
            pcVar6 = (char *)CStringManager::GetString(0x4d7);
            _snprintf((char *)&local_170,0xff,pcVar6);
            if (*(long *)PTR_s_instance_100f7db78 != 0) {
              IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",&local_170,0,0xffffffff)
              ;
            }
          }
          goto LAB_10014821c;
        }
        pTVar14 = *(Team **)(pTVar14 + 8);
        if (pTVar14 == (Team *)0x0) goto LAB_10014821c;
      }
    }
  }
LAB_10014821c:
  if ((uVar3 >> 1 & 1) != 0) {
    if (*(uint *)(this + 0x10) < 3) {
      CStringManager::GetString(*(int *)(&DAT_100d10e70 + (ulong)*(uint *)(this + 0x10) * 4));
      std::string::assign((char *)local_190);
    }
    pcVar6 = (char *)CStringManager::GetString(0x4d9);
    _snprintf((char *)&local_170,0xff,pcVar6);
    if (*(long *)PTR_s_instance_100f7db78 != 0) {
      IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",&local_170,0,0xffffffff);
    }
  }
  if ((uVar3 >> 2 & 1) != 0) {
    if (*(int *)(this + 0x14) - 3U < 4) {
      CStringManager::GetString(*(int *)(this + 0x14) + 0x1fe);
      std::string::assign((char *)local_190);
    }
    pcVar6 = (char *)CStringManager::GetString(0x4d8);
    _snprintf((char *)&local_170,0xff,pcVar6);
    if (*(long *)PTR_s_instance_100f7db78 != 0) {
      IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",&local_170,0,0xffffffff);
    }
  }
LAB_100148350:
  if (local_179 < '\0') {
    operator_delete(local_190[0]);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
LAB_100147f08:
  pTVar5 = operator_new(0xa0);
  *(ulong *)(pTVar5 + 0x20) = uVar11;
  *(undefined8 *)(pTVar5 + 0x30) = 0;
  *(undefined8 *)(pTVar5 + 0x28) = 0;
  *(undefined8 *)(pTVar5 + 0x40) = 0;
  *(undefined8 *)(pTVar5 + 0x38) = 0;
  *(undefined8 *)(pTVar5 + 0x50) = 0;
  *(undefined8 *)(pTVar5 + 0x48) = 0;
  *(undefined8 *)(pTVar5 + 0x60) = 0;
  *(undefined8 *)(pTVar5 + 0x58) = 0;
  *(undefined8 *)(pTVar5 + 0x70) = 0;
  *(undefined8 *)(pTVar5 + 0x68) = 0;
  *(undefined8 *)(pTVar5 + 0x80) = 0;
  *(undefined8 *)(pTVar5 + 0x78) = 0;
  *(undefined8 *)(pTVar5 + 0x90) = 0;
  *(undefined8 *)(pTVar5 + 0x88) = 0;
  *(undefined8 *)(pTVar5 + 0x98) = 0;
  *(undefined8 *)pTVar5 = 0;
  *(undefined8 *)(pTVar5 + 8) = 0;
  *(Team **)(pTVar5 + 0x10) = pTVar13;
  *(Team **)pTVar15 = pTVar5;
  if (**(long **)(this + 0x30) != 0) {
    *(long *)(this + 0x30) = **(long **)(this + 0x30);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x38),pTVar5);
  *(long *)(this + 0x40) = *(long *)(this + 0x40) + 1;
LAB_100147f78:
  FUN_1001483c8(pTVar5 + 0x28,param_1);
  uVar8 = uVar8 + 1;
  if (*(uint *)this <= uVar8) goto LAB_100147fa8;
  goto LAB_100147e30;
}
