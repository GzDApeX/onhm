// ==== HandleConsumedInfo @ 100073ac8 ====

/* WebSession::HandleConsumedInfo(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
WebSession::HandleConsumedInfo(WebSession *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  int *piVar1;
  uint uVar2;
  void *pvVar3;
  void *pvVar4;
  uint uVar5;
  undefined *puVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  WebSession *pWVar18;
  GLXEvent *pGVar19;
  DlgCreatePlayer *this_00;
  undefined8 uVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  long lVar25;
  DlgLogin *this_01;
  undefined8 uVar26;
  long lVar27;
  ulong uVar28;
  long lVar29;
  int in_stack_ffffffffffffff08;
  int iVar30;
  int in_stack_ffffffffffffff10;
  int in_stack_ffffffffffffff18;
  int local_e0;
  void *local_d8;
  void *local_d0;
  undefined8 uStack_c8;
  long local_c0;
  void *local_b0;
  undefined8 uStack_a8;
  long local_a0;
  int local_98;
  undefined8 local_94;
  undefined8 local_8c;
  int local_84;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  
  puVar7 = PTR_s_instance_100f7db70;
  lVar29 = *(long *)(this + 0x40);
  iVar14 = *(int *)(lVar29 + 0x60);
  if ((*(uint *)(param_2 + 8) & 0xfffffffe) == 2) {
    if (iVar14 != 1) {
LAB_100073b0c:
      InitGetConsumedInfo(this,lVar29 + 0x18,iVar14);
      return;
    }
  }
  else if (*(uint *)(param_2 + 8) == 4 && iVar14 != 1) goto LAB_100073b0c;
  local_80 = 0;
  local_78 = 0;
  local_70 = 0;
  local_98 = 0;
  local_94 = 0;
  local_8c = 0;
  local_84 = 0;
  pWVar18 = (WebSession *)
            CharactersTransferGold::SetAccountGold
                      (*(CharactersTransferGold **)PTR_s_instance_100f7db70,0);
  iVar13 = GetErrorCode(pWVar18,param_2);
  puVar6 = PTR_s_instance_100f7da70;
  if (iVar13 != 0) {
    CGameSession::HandleConsumedInfo
              ((int)*(undefined8 *)PTR_s_instance_100f7da70,iVar13,(uint)(iVar14 == 1),0,0,0,0,0,0,0
               ,0,0,0,in_stack_ffffffffffffff08,in_stack_ffffffffffffff10,in_stack_ffffffffffffff18)
    ;
    if (iVar14 == 1) {
      if (((*(long *)PTR_s_instance_100f7db80 != 0) &&
          (this_01 = *(DlgLogin **)(*(long *)PTR_s_instance_100f7db80 + 600),
          this_01 != (DlgLogin *)0x0)) &&
         (iVar14 = DlgLogin::IsLoginAttemptInFlight(this_01), iVar14 != 0)) {
        DlgLogin::InvalidateRuntimeGameSession((char *)this_01);
      }
      ReturnToLogin((void *)0x0);
      return;
    }
    if (iVar14 != 3) {
      return;
    }
    CGameSession::HandleBindGoldOnPlayerResp
              (*(CGameSession **)puVar6,iVar13,*(ulonglong *)(lVar29 + 0x70),
               (string *)(lVar29 + 0x30));
    return;
  }
  lVar25 = *(long *)(param_2 + 0x70);
  if (*(long *)(param_2 + 0x78) != lVar25) {
    lVar27 = 0;
    uVar28 = 0;
    do {
      piVar1 = (int *)(lVar25 + lVar27);
      CharactersTransferGold::SetCharacterGold
                (*(CharactersTransferGold **)puVar7,(long)*piVar1,(string *)(piVar1 + 0x14),
                 piVar1[0x21]);
      uVar28 = uVar28 + 1;
      lVar25 = *(long *)(param_2 + 0x70);
      lVar27 = lVar27 + 0x90;
    } while (uVar28 < (ulong)((*(long *)(param_2 + 0x78) - lVar25 >> 4) * -0x71c71c71c71c71c7));
  }
  pvVar3 = *(void **)(param_2 + 0x88);
  pvVar4 = *(void **)(param_2 + 0x90);
  uVar28 = (long)pvVar4 - (long)pvVar3;
  if (uVar28 == 0) {
    local_d8 = (void *)0x0;
  }
  else {
    if ((long)uVar28 < 0) {
                    /* WARNING: Subroutine does not return */
      FUN_10000b98c();
    }
    local_d8 = operator_new(uVar28);
    _memcpy(local_d8,pvVar3,uVar28);
  }
  uVar5 = *(uint *)(param_2 + 0xa0);
  uVar2 = uVar5;
  if ((int)uVar5 < 4) {
    uVar2 = 3;
  }
  iVar13 = 0;
  if (uVar2 < 6) {
    iVar13 = 5 - uVar2;
  }
  if ((_g_bIsCNBuild & 1) != 0) {
    _s_RuneRate = (int)*(double *)(param_2 + 0x110);
  }
  if ((char)param_2[0xef] < '\0') {
    FUN_10000f614(&local_b0,*(undefined8 *)(param_2 + 0xd8),*(undefined8 *)(param_2 + 0xe0));
  }
  else {
    uStack_a8 = *(undefined8 *)(param_2 + 0xe0);
    local_b0 = *(void **)(param_2 + 0xd8);
    local_a0 = *(long *)(param_2 + 0xe8);
  }
  if ((char)param_2[0x107] < '\0') {
    FUN_10000f614(&local_d0,*(undefined8 *)(param_2 + 0xf0),*(undefined8 *)(param_2 + 0xf8));
  }
  else {
    uStack_c8 = *(undefined8 *)(param_2 + 0xf8);
    local_d0 = *(void **)(param_2 + 0xf0);
    local_c0 = *(long *)(param_2 + 0x100);
  }
  pGVar19 = param_2 + 0xa8;
  if ((char)param_2[0xbf] < '\0') {
    pGVar19 = *(GLXEvent **)pGVar19;
  }
  iVar15 = _atoi((char *)pGVar19);
  pGVar19 = param_2 + 0xc0;
  if ((char)param_2[0xd7] < '\0') {
    pGVar19 = *(GLXEvent **)pGVar19;
  }
  iVar16 = _atoi((char *)pGVar19);
  pWVar18 = (WebSession *)
            CharactersTransferGold::SetAccountGold(*(CharactersTransferGold **)puVar7,iVar16);
  if (pvVar4 != pvVar3) {
    DlgStore::s_unlockCharacterCost = 0;
    if (((int)uVar5 < 5) && ((int)(uVar2 - 3) < (int)(uVar28 >> 4))) {
      DlgStore::s_unlockCharacterCost =
           *(undefined4 *)((long)local_d8 + (ulong)(uVar2 - 3) * 0x10 + 8);
    }
    DlgBase::g_arrIsDataGot = 1;
    _s_enableADBanner = iVar15 < 1 && *(int *)((long)local_d8 + 4) == 3;
    DlgStore::s_heroStone = iVar15;
    if (*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x180) != 0) {
      this_00 = *(DlgCreatePlayer **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x180) + 0x278);
      pWVar18 = (WebSession *)0x0;
      if (this_00 != (DlgCreatePlayer *)0x0) {
        pWVar18 = (WebSession *)DlgCreatePlayer::SetLastCharacterLocked(this_00,iVar13);
      }
    }
  }
  pWVar18 = (WebSession *)
            ConvertTime(pWVar18,(string *)&local_b0,(int *)((long)&local_70 + 4),(int *)&local_70,
                        (int *)((long)&local_78 + 4),(int *)&local_78,(int *)((long)&local_80 + 4),
                        (int *)&local_80);
  ConvertTime(pWVar18,(string *)&local_d0,&local_84,(int *)((long)&local_8c + 4),(int *)&local_8c,
              (int *)((long)&local_94 + 4),(int *)&local_94,&local_98);
  iVar11 = local_84;
  iVar15 = local_98;
  iVar21 = (int)local_70;
  iVar13 = local_70._4_4_;
  iVar23 = (int)local_78;
  iVar12 = local_78._4_4_;
  iVar24 = (int)local_80;
  iVar17 = local_80._4_4_;
  iVar10 = local_8c._4_4_;
  iVar9 = local_94._4_4_;
  iVar22 = (int)local_8c;
  iVar8 = (int)local_94;
  local_e0 = local_80._4_4_;
  iVar30 = local_98;
  CGameSession::HandleConsumedInfo
            ((int)*(undefined8 *)PTR_s_instance_100f7da70,0,iVar14,local_70._4_4_,(int)local_70,
             local_78._4_4_,(int)local_78,local_80._4_4_,(int)local_80,local_8c._4_4_,local_94._4_4_
             ,local_98,iVar16,local_98,(int)lVar29,(int)this);
  puVar7 = PTR_s_instance_100f7db70;
  if (*(int *)(param_2 + 0x10c) < 0xb) {
    if (iVar13 == 0) {
      iVar17 = 1;
      iVar22 = iVar12;
      goto LAB_10007404c;
    }
    if ((iVar13 <= iVar11) &&
       ((iVar11 != iVar13 ||
        ((iVar21 <= iVar10 &&
         ((iVar10 != iVar21 ||
          ((iVar12 <= iVar22 &&
           ((iVar12 != iVar22 ||
            ((iVar23 <= iVar9 &&
             ((iVar23 != iVar9 || ((iVar17 <= iVar8 && ((iVar17 != iVar8 || (iVar24 <= iVar30)))))))
             ))))))))))))) {
      iVar17 = 1;
      iVar22 = iVar12;
      goto LAB_10007404c;
    }
  }
  else if ((iVar13 == 0) ||
          ((iVar13 <= iVar11 &&
           ((iVar11 != iVar13 ||
            ((iVar21 <= iVar10 &&
             ((iVar10 != iVar21 ||
              ((iVar12 <= iVar22 &&
               ((iVar12 != iVar22 ||
                ((iVar23 <= iVar9 &&
                 ((iVar23 != iVar9 ||
                  ((iVar17 <= iVar8 && ((iVar17 != iVar8 || (iVar24 <= iVar30))))))))))))))))))))))
  {
    iVar13 = iVar11 + 1;
    iVar17 = 2;
    local_e0 = iVar8;
    iVar21 = iVar10;
    iVar23 = iVar9;
    iVar24 = iVar30;
    goto LAB_10007404c;
  }
  iVar17 = 2;
  iVar22 = iVar12;
LAB_10007404c:
  DlgStore::CallBackExpiredTime
            (iVar17,iVar13,iVar21,iVar22,iVar23,local_e0,iVar24,iVar11,iVar10,iVar9,iVar30,iVar15,
             iVar16);
  if (iVar14 == 3) {
    uVar26 = *(undefined8 *)(lVar29 + 0x70);
    uVar20 = CharactersTransferGold::GetAccountGold(*(CharactersTransferGold **)puVar7);
    InitSendTransferCoins(this,lVar29 + 0x18,uVar26,uVar20,lVar29 + 0x30,0);
  }
  if (local_c0 < 0) {
    operator_delete(local_d0);
  }
  if (local_a0 < 0) {
    operator_delete(local_b0);
  }
  if (local_d8 != (void *)0x0) {
    operator_delete(local_d8);
  }
  return;
}
