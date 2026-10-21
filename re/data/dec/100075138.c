// ==== HandleGetOrderResult @ 100075138 ====

/* WARNING: Type propagation algorithm not settling */
/* WebSession::HandleGetOrderResult(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
WebSession::HandleGetOrderResult(WebSession *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  WebSession *pWVar1;
  undefined8 *******pppppppuVar2;
  size_t sVar3;
  bool bVar4;
  ulong uVar5;
  ulong uVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;
  STOREM *pSVar10;
  DlgStoreHint *pDVar11;
  GLXEvent *pGVar12;
  GLXEvent *pGVar13;
  WebSession *pWVar14;
  WebSession *pWVar15;
  undefined8 *******local_2d0;
  ulong uStack_2c8;
  ulong local_2c0;
  void *local_2b0;
  undefined8 uStack_2a8;
  long local_2a0;
  void *local_290;
  undefined8 uStack_288;
  long local_280;
  undefined **local_270;
  undefined8 local_268;
  undefined1 *puStack_260;
  undefined8 local_258;
  undefined8 uStack_250;
  undefined8 local_248;
  undefined2 local_240;
  undefined1 auStack_23c [260];
  char acStack_138 [200];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(int *)(param_2 + 8) != 0) goto LAB_1000755d0;
  pGVar13 = param_2 + 0x38;
  if ((char)param_2[0x4f] < '\0') {
    FUN_10000f614(&local_290,*(undefined8 *)(param_2 + 0x38),*(undefined8 *)(param_2 + 0x40));
  }
  else {
    uStack_288 = *(undefined8 *)(param_2 + 0x40);
    local_290 = *(void **)pGVar13;
    local_280 = *(long *)(param_2 + 0x48);
  }
  pGVar12 = param_2 + 0x50;
  if ((char)param_2[0x67] < '\0') {
    FUN_10000f614(&local_2b0,*(undefined8 *)(param_2 + 0x50),*(undefined8 *)(param_2 + 0x58));
  }
  else {
    uStack_2a8 = *(undefined8 *)(param_2 + 0x58);
    local_2b0 = *(void **)pGVar12;
    local_2a0 = *(long *)(param_2 + 0x60);
  }
  if ((char)param_2[0xa7] < '\0') {
    FUN_10000f614(&local_2d0,*(undefined8 *)(param_2 + 0x90),*(undefined8 *)(param_2 + 0x98));
  }
  else {
    uStack_2c8 = *(ulong *)(param_2 + 0x98);
    local_2d0 = *(undefined8 ********)(param_2 + 0x90);
    local_2c0 = *(ulong *)(param_2 + 0xa0);
  }
  if ((char)param_2[0x4f] < '\0') {
    if (*(long *)(param_2 + 0x40) == 0) goto LAB_100075228;
    pGVar13 = *(GLXEvent **)pGVar13;
LAB_10007521c:
    uVar7 = _atoi((char *)pGVar13);
  }
  else {
    if (param_2[0x4f] != (GLXEvent)0x0) goto LAB_10007521c;
LAB_100075228:
    uVar7 = 0;
  }
  if (((((((6 < uVar7 - 0x65 && 5 < uVar7 - 0xc9) && uVar7 != 0) && 9 < uVar7 - 0xd2) &&
        2 < uVar7 - 0xe1) && 1 < uVar7 - 0x12d) && (uVar7 & 0xfffffffe) != 0x130) &&
      (uVar7 & 0xfffffffc) != 500) {
    uVar7 = 0xffffffff;
  }
  pWVar1 = this + 0x548;
  pWVar15 = *(WebSession **)(this + 0x548);
  pWVar14 = pWVar1;
  if (pWVar15 != (WebSession *)0x0) {
    uVar5 = uStack_2c8;
    pppppppuVar2 = local_2d0;
    if (-1 < (long)local_2c0) {
      uVar5 = local_2c0 >> 0x38;
      pppppppuVar2 = &local_2d0;
    }
    do {
      while( true ) {
        pWVar14 = *(WebSession **)(pWVar15 + 0x20);
        uVar6 = *(ulong *)(pWVar15 + 0x28);
        if (-1 < (char)pWVar15[0x37]) {
          pWVar14 = pWVar15 + 0x20;
          uVar6 = (ulong)(byte)pWVar15[0x37];
        }
        sVar3 = uVar6;
        if (uVar5 <= uVar6) {
          sVar3 = uVar5;
        }
        iVar8 = _memcmp(pppppppuVar2,pWVar14,sVar3);
        bVar4 = uVar5 < uVar6;
        if (iVar8 != 0) {
          bVar4 = iVar8 < 0;
        }
        if (bVar4) break;
        iVar8 = _memcmp(pWVar14,pppppppuVar2,sVar3);
        bVar4 = uVar6 < uVar5;
        if (iVar8 != 0) {
          bVar4 = iVar8 < 0;
        }
        pWVar14 = pWVar15;
        if ((!bVar4) ||
           (pWVar15 = *(WebSession **)(pWVar15 + 8), pWVar14 = pWVar1, pWVar15 == (WebSession *)0x0)
           ) goto LAB_100075350;
      }
      pWVar15 = *(WebSession **)pWVar15;
      pWVar14 = pWVar1;
    } while (pWVar15 != (WebSession *)0x0);
  }
LAB_100075350:
  if (uVar7 == 900) {
    pSVar10 = *(STOREM **)PTR_s_instance_100f7dba0;
    if (pSVar10 == (STOREM *)0x0) {
      pSVar10 = operator_new(0x6f8);
      STOREM::STOREM(pSVar10);
      (**(code **)(*(long *)pSVar10 + 0x10))(pSVar10,0);
    }
    pDVar11 = *(DlgStoreHint **)(pSVar10 + 0x278);
    if ((char)param_2[0x67] < '\0') {
      pGVar12 = *(GLXEvent **)pGVar12;
    }
    DlgStoreHint::SetText(pDVar11,(char *)pGVar12);
    (**(code **)(*(long *)pDVar11 + 0x88))(pDVar11,0,1);
    FUN_100084440(this + 0x540,&local_2d0);
LAB_1000755b0:
    if (*(long *)(this + 0x550) == 0) {
      this[0x558] = (WebSession)0x0;
    }
  }
  else if (uVar7 == 0) {
    pcVar9 = (char *)CStringManager::GetString(0x85d);
    _sprintf(acStack_138,pcVar9);
    pSVar10 = *(STOREM **)PTR_s_instance_100f7dba0;
    if (pSVar10 == (STOREM *)0x0) {
      pSVar10 = operator_new(0x6f8);
      STOREM::STOREM(pSVar10);
      (**(code **)(*(long *)pSVar10 + 0x10))(pSVar10,0);
    }
    pDVar11 = *(DlgStoreHint **)(pSVar10 + 0x278);
    DlgStoreHint::SetText(pDVar11,acStack_138);
    (**(code **)(*(long *)pDVar11 + 0x88))(pDVar11,0,1);
    FUN_100084440(this + 0x540,&local_2d0);
    if (*(long *)(this + 0x550) == 0) {
      this[0x558] = (WebSession)0x0;
    }
    local_248 = 0;
    uStack_250 = 0;
    local_258 = 0;
    puStack_260 = (undefined1 *)0x0;
    local_268 = 0;
    local_240 = 0xf;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_270 = &PTR_FUN_100e709f8;
    CClientSession::SendPacket
              (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_270);
    local_270 = &PTR_FUN_100e709f8;
    if ((puStack_260 != (undefined1 *)0x0) && (puStack_260 != auStack_23c)) {
      operator_delete__(puStack_260);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  else if (*(int *)(this + 0x564) <= *(int *)(pWVar14 + 0x58)) {
    pSVar10 = *(STOREM **)PTR_s_instance_100f7dba0;
    if (pSVar10 == (STOREM *)0x0) {
      pSVar10 = operator_new(0x6f8);
      STOREM::STOREM(pSVar10);
      (**(code **)(*(long *)pSVar10 + 0x10))(pSVar10,0);
    }
    pDVar11 = *(DlgStoreHint **)(pSVar10 + 0x278);
    pcVar9 = (char *)CStringManager::GetString(0x860);
    DlgStoreHint::SetText(pDVar11,pcVar9);
    (**(code **)(*(long *)pDVar11 + 0x88))(pDVar11,0,1);
    FUN_100084440(this + 0x540,&local_2d0);
    goto LAB_1000755b0;
  }
  if ((long)local_2c0 < 0) {
    operator_delete(local_2d0);
  }
  if (local_2a0 < 0) {
    operator_delete(local_2b0);
  }
  if (local_280 < 0) {
    operator_delete(local_290);
  }
LAB_1000755d0:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
