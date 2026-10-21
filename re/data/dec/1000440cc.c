// ==== HandleSubscribeVIP @ 1000440cc ====

/* CGameSession::HandleSubscribeVIP(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleSubscribeVIP(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  int iVar4;
  DlgStore *pDVar5;
  undefined8 uVar6;
  CGameSession *pCVar7;
  ulong uVar8;
  ulong uVar9;
  ulonglong uVar10;
  STOREM *pSVar11;
  undefined8 uVar12;
  DlgCreatePlayer *this_00;
  uint local_34;
  
  uVar8 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar8 + 4;
  uVar9 = *(ulong *)(param_1 + 0x28);
  if (uVar9 < uVar1) {
    iVar4 = 0;
  }
  else {
    iVar4 = *(int *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar8 + 8;
    uVar8 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= uVar9) {
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar8 = uVar1;
  }
  if (iVar4 == 2) {
    if (*(long *)PTR_s_instance_100f7db80 != 0) {
      if (*(long *)PTR_s_instance_100f7dba0 == 0) {
        pSVar11 = operator_new(0x6f8);
        STOREM::STOREM(pSVar11);
        (**(code **)(*(long *)pSVar11 + 0x10))(pSVar11,0);
        pDVar5 = *(DlgStore **)(pSVar11 + 0x240);
        this = (CGameSession *)0x0;
        if (pDVar5 != (DlgStore *)0x0) goto LAB_100044354;
      }
      else {
        pDVar5 = *(DlgStore **)(*(long *)PTR_s_instance_100f7dba0 + 0x240);
        if (pDVar5 != (DlgStore *)0x0) {
LAB_100044354:
          pCVar7 = (CGameSession *)DlgStore::ShowMsgToOpenStore(pDVar5,0,2);
          return pCVar7;
        }
        this = (CGameSession *)0x0;
      }
    }
  }
  else if (iVar4 == 1) {
    if (uVar9 < uVar8 + 8) {
      uVar10 = 0;
    }
    else {
      uVar10 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar8);
      *(ulong *)(param_1 + 0x18) = uVar8 + 8;
    }
    puVar3 = PTR_s_instance_100f7dba0;
    if ((*(long *)PTR_s_instance_100f7db80 != 0) &&
       (this_00 = *(DlgCreatePlayer **)(*(long *)PTR_s_instance_100f7db80 + 0x278),
       this_00 != (DlgCreatePlayer *)0x0)) {
      local_34 = 0;
      iVar4 = DlgCreatePlayer::GetPlayerVipInfo(this_00,uVar10,6,&local_34);
      if (iVar4 != 0) {
        DlgCreatePlayer::SetPlayerVipInfo(this_00,uVar10,param_1);
        pSVar11 = *(STOREM **)puVar3;
        if (pSVar11 == (STOREM *)0x0) {
          pSVar11 = operator_new(0x6f8);
          STOREM::STOREM(pSVar11);
          (**(code **)(*(long *)pSVar11 + 0x10))(pSVar11,0);
          pSVar11 = *(STOREM **)puVar3;
          if (pSVar11 == (STOREM *)0x0) {
            pSVar11 = operator_new(0x6f8);
            STOREM::STOREM(pSVar11);
            (**(code **)(*(long *)pSVar11 + 0x10))(pSVar11,0);
          }
        }
        uVar12 = *(undefined8 *)(pSVar11 + 0x268);
        iVar4 = 0x873;
        if (local_34 == 0) {
          iVar4 = 0x874;
        }
        uVar6 = CStringManager::GetString(iVar4);
        DlgMsgBox::ShowMsg(uVar12,uVar6,0,10,2,3,0,1,1,"","",0,0x10,DAT_100fdb150,DAT_100fdb150,0);
        SfxUI::Play2DSfx(0x2c,0,0);
      }
    }
    pSVar11 = *(STOREM **)puVar3;
    if (pSVar11 == (STOREM *)0x0) {
      pSVar11 = operator_new(0x6f8);
      STOREM::STOREM(pSVar11);
      (**(code **)(*(long *)pSVar11 + 0x10))(pSVar11,0);
      pSVar11 = *(STOREM **)puVar3;
      if (pSVar11 == (STOREM *)0x0) {
        pSVar11 = operator_new(0x6f8);
        STOREM::STOREM(pSVar11);
        (**(code **)(*(long *)pSVar11 + 0x10))(pSVar11,0);
      }
    }
    this = (CGameSession *)BaseMenu::CloseDialog((BaseMenu *)(pSVar11 + 8),9);
  }
  return this;
}
