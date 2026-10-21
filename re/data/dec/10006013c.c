// ==== HandleQuestShareMsg @ 10006013c ====

/* CGameSession::HandleQuestShareMsg(INetPacket&) */

void __thiscall CGameSession::HandleQuestShareMsg(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  byte bVar2;
  char *pcVar3;
  void *pvVar4;
  char *pcVar5;
  ulong uVar6;
  ulong uVar7;
  int unaff_w22;
  ulong uVar8;
  long lVar9;
  void *local_180;
  undefined8 uStack_178;
  long local_170;
  char local_167 [255];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_180 = (void *)0x0;
  uStack_178 = 0;
  local_170 = 0;
  local_167[0] = '\0';
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar7 = uVar6 + 4;
  uVar8 = *(ulong *)(param_1 + 0x28);
  if (uVar7 <= uVar8) {
    lVar9 = *(long *)(param_1 + 0x10);
    unaff_w22 = *(int *)(lVar9 + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar7;
    if (unaff_w22 == 0xe) {
      if (uVar6 + 8 <= uVar8) {
        iVar1 = *(int *)(lVar9 + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar6 + 8;
        param_1 = (INetPacket *)(ulong)(4 - iVar1);
      }
      if (*(IGM **)PTR_s_instance_100f7db78 != (IGM *)0x0) {
        IGM::OnShareQuestPlayerResponse(*(IGM **)PTR_s_instance_100f7db78,(int)param_1);
      }
      goto LAB_100060598;
    }
    if (unaff_w22 == 2) {
      uVar6 = uVar6 + 6;
      if (uVar8 < uVar6) {
        local_180 = (void *)0x0;
        local_170 = 0;
      }
      else {
        uVar7 = (ulong)*(ushort *)(lVar9 + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar6;
        local_180 = (void *)0x0;
        local_170 = 0;
        if ((uVar7 != 0) && (uVar7 <= uVar8 - uVar6)) {
          pvVar4 = operator_new__(uVar7);
          if (uVar6 + uVar7 <= uVar8) {
            _memcpy(pvVar4,(void *)(lVar9 + uVar6),uVar7);
            *(ulong *)(param_1 + 0x18) = uVar6 + uVar7;
          }
          std::string::append((char *)&local_180,(ulong)pvVar4);
          operator_delete__(pvVar4);
        }
      }
      pcVar5 = (char *)CStringManager::GetString(0x504);
      pcVar3 = local_167;
      _snprintf(local_167,0xff,pcVar5);
      lVar9 = *(long *)PTR_s_instance_100f7db78;
      if (lVar9 == 0) goto LAB_100060598;
    }
    else {
      uVar6 = uVar7;
      if (unaff_w22 != 1) goto LAB_100060194;
      lVar9 = *(long *)PTR_s_instance_100f7db78;
      if (lVar9 == 0) goto LAB_100060598;
      pcVar3 = (char *)CStringManager::GetString(0x503);
    }
    IGM::ReceiveMsg(lVar9,9,0,"",0,"",pcVar3,0,0xffffffff);
    goto LAB_100060598;
  }
LAB_100060194:
  uVar7 = uVar6 + 1;
  if (uVar8 < uVar7) {
LAB_1000601b0:
    if (unaff_w22 < 10) {
      if (unaff_w22 - 7U < 2) {
        pcVar3 = (char *)CStringManager::GetString(0x561);
      }
      else if (unaff_w22 == 6) {
        pcVar3 = (char *)CStringManager::GetString(0x565);
      }
      else {
        if (unaff_w22 != 9) goto LAB_10006055c;
        pcVar3 = (char *)CStringManager::GetString(0x564);
      }
      goto LAB_100060550;
    }
    if (0xb < unaff_w22) {
      if (unaff_w22 == 0xc) {
        pcVar3 = (char *)CStringManager::GetString(0x562);
      }
      else {
        if (unaff_w22 != 0xd) goto LAB_10006055c;
        pcVar3 = (char *)CStringManager::GetString(0x560);
      }
      goto LAB_100060550;
    }
    if (unaff_w22 == 10) {
      pcVar3 = (char *)CStringManager::GetString(0x563);
      goto LAB_100060550;
    }
    if (unaff_w22 == 0xb) {
      pcVar3 = (char *)CStringManager::GetString(0x55f);
      goto LAB_100060550;
    }
  }
  else {
    lVar9 = *(long *)(param_1 + 0x10);
    bVar2 = *(byte *)(lVar9 + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar7;
    if ((bVar2 & 1) != 0) goto LAB_1000601b0;
    uVar6 = uVar6 + 3;
    if (uVar8 < uVar6) {
      local_180 = (void *)0x0;
      local_170 = 0;
    }
    else {
      uVar7 = (ulong)*(ushort *)(lVar9 + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar6;
      local_180 = (void *)0x0;
      local_170 = 0;
      if ((uVar7 != 0) && (uVar7 <= uVar8 - uVar6)) {
        pvVar4 = operator_new__(uVar7);
        if (uVar6 + uVar7 <= uVar8) {
          _memcpy(pvVar4,(void *)(lVar9 + uVar6),uVar7);
          *(ulong *)(param_1 + 0x18) = uVar6 + uVar7;
        }
        std::string::append((char *)&local_180,(ulong)pvVar4);
        operator_delete__(pvVar4);
      }
    }
    if (unaff_w22 < 9) {
      if (6 < unaff_w22) {
        pcVar3 = (char *)CStringManager::GetString(0x4ff);
        goto LAB_100060550;
      }
      if (unaff_w22 == 3) {
        pcVar3 = (char *)CStringManager::GetString(0x505);
      }
      else {
        if (unaff_w22 != 4) {
          if (unaff_w22 != 6) goto LAB_10006055c;
          pcVar3 = (char *)CStringManager::GetString(0x507);
          goto LAB_100060550;
        }
        pcVar3 = (char *)CStringManager::GetString(0x506);
      }
      _snprintf(local_167,0xff,pcVar3);
      if (*(IGM **)PTR_s_instance_100f7db78 == (IGM *)0x0) goto LAB_100060598;
      IGM::OnShareQuestPlayerResponse(*(IGM **)PTR_s_instance_100f7db78,1);
      goto LAB_10006055c;
    }
    if (unaff_w22 < 0xb) {
      if (unaff_w22 == 9) {
        pcVar3 = (char *)CStringManager::GetString(0x502);
      }
      else {
        if (unaff_w22 != 10) goto LAB_10006055c;
        pcVar3 = (char *)CStringManager::GetString(0x501);
      }
    }
    else if (unaff_w22 == 0xb) {
      pcVar3 = (char *)CStringManager::GetString(0x4fd);
    }
    else if (unaff_w22 == 0xc) {
      pcVar3 = (char *)CStringManager::GetString(0x500);
    }
    else {
      if (unaff_w22 != 0xd) goto LAB_10006055c;
      pcVar3 = (char *)CStringManager::GetString(0x4fe);
    }
LAB_100060550:
    _snprintf(local_167,0xff,pcVar3);
  }
LAB_10006055c:
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",local_167,0,0xffffffff);
  }
LAB_100060598:
  if (local_170 < 0) {
    operator_delete(local_180);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
