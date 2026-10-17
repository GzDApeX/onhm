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



// ==== SendByGet @ 1007c5c54 ====

/* XPlayerLib::GLXWebComponent::SendByGet(std::string const&, std::map<std::string, std::string,
   std::less<std::string >, std::allocator<std::pair<std::string const, std::string > > >&, bool) */

void __thiscall
XPlayerLib::GLXWebComponent::SendByGet
          (GLXWebComponent *this,string *param_1,map *param_2,bool param_3)

{
  ulong uVar1;
  ulong uVar2;
  string sVar3;
  undefined8 uVar4;
  size_t sVar5;
  GLXWebComponent *pGVar6;
  long lVar7;
  undefined8 *****pppppuVar8;
  ulong uVar9;
  GLXWebComponent *pGVar10;
  GLXHttp *this_00;
  string *psVar11;
  undefined8 ****local_488;
  size_t sStack_480;
  undefined8 local_478;
  void *local_470;
  char acStack_468 [8];
  undefined2 local_460;
  undefined1 local_45e;
  char local_459;
  undefined **local_458 [2];
  undefined4 local_448;
  void *local_440 [2];
  char local_429;
  void *local_420;
  char local_409;
  void *local_408;
  char local_3f1;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((char)param_1[0x17] < '\0') {
    if (*(long *)(param_1 + 8) == 0) goto LAB_1007c5d00;
  }
  else if (param_1[0x17] == (string)0x0) {
LAB_1007c5d00:
    Log::trace("GLXWebComponent::No Url",3,"can\'t get web url.");
    FUN_10008058c(local_458,7,0);
    local_459 = '\x12';
    local_460 = 0x2e6c;
    acStack_468[0] = s_can_t_get_web_url__100cbd305[8];
    acStack_468[1] = s_can_t_get_web_url__100cbd305[9];
    acStack_468[2] = s_can_t_get_web_url__100cbd305[10];
    acStack_468[3] = s_can_t_get_web_url__100cbd305[0xb];
    acStack_468[4] = s_can_t_get_web_url__100cbd305[0xc];
    acStack_468[5] = s_can_t_get_web_url__100cbd305[0xd];
    acStack_468[6] = s_can_t_get_web_url__100cbd305[0xe];
    acStack_468[7] = s_can_t_get_web_url__100cbd305[0xf];
    local_470 = (void *)s_can_t_get_web_url__100cbd305._0_8_;
    local_45e = 0;
    std::string::operator=((string *)local_440,(string *)&local_470);
    if (local_459 < '\0') {
      operator_delete(local_470);
    }
    local_448 = 1;
    FUN_100792bd8(this,local_458);
    local_458[0] = &PTR_FUN_100e714e0;
    if (local_3f1 < '\0') {
      operator_delete(local_408);
    }
    if (local_409 < '\0') {
      operator_delete(local_420);
    }
    local_458[0] = &PTR_FUN_100e71030;
    if (local_429 < '\0') {
      operator_delete(local_440[0]);
    }
    uVar4 = 0;
    goto LAB_1007c605c;
  }
  uVar4 = InitHTTP(this);
  if ((int)uVar4 == 0) goto LAB_1007c605c;
  _bzero(local_458,0x400);
  sVar3 = param_1[0x17];
  uVar9 = (ulong)(byte)sVar3;
  if (param_3) {
    if ((char)sVar3 < '\0') {
      if ((*(ulong *)(param_1 + 8) < 7) ||
         (**(int **)param_1 != 0x70747468 || *(int *)((long)*(int **)param_1 + 3) != 0x2f2f3a70))
      goto LAB_1007c5e14;
      uVar9 = *(ulong *)(param_1 + 8);
      if (uVar9 < 7) {
                    /* WARNING: Subroutine does not return */
        FUN_10000f58c();
      }
      param_1 = *(string **)param_1;
    }
    else {
      psVar11 = param_1;
      if ((byte)sVar3 < 7) goto LAB_1007c5e24;
      if (*(int *)param_1 != 0x70747468 || *(int *)(param_1 + 3) != 0x2f2f3a70) goto LAB_1007c5e14;
    }
    uVar9 = uVar9 - 7;
    if (0x7ffffffffffffff6 < uVar9) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (uVar9 < 0x17) {
      local_478 = CONCAT17((char)uVar9,(undefined7)local_478);
      pppppuVar8 = &local_488;
    }
    else {
      uVar1 = (uVar9 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppppuVar8 = operator_new(uVar2);
      local_478 = uVar2 | 0x8000000000000000;
      local_488 = pppppuVar8;
      sStack_480 = uVar9;
    }
    _memmove(pppppuVar8,param_1 + 7,uVar9);
    *(undefined1 *)((long)pppppuVar8 + uVar9) = 0;
    _sprintf((char *)local_458,"https://%s");
    if ((long)local_478 < 0) {
      operator_delete(local_488);
    }
  }
  else {
LAB_1007c5e14:
    psVar11 = *(string **)param_1;
    if (-1 < (char)sVar3) {
      psVar11 = param_1;
    }
LAB_1007c5e24:
    _strcpy((char *)local_458,(char *)psVar11);
  }
  sVar5 = _strlen((char *)local_458);
  if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar5 < 0x17) {
    local_478 = CONCAT17((char)sVar5,(undefined7)local_478);
    pppppuVar8 = &local_488;
  }
  else {
    uVar9 = (sVar5 & 0x7ffffffffffffff8) + 8;
    uVar1 = 0x19;
    if (uVar9 != 0x18) {
      uVar1 = uVar9;
    }
    pppppuVar8 = operator_new(uVar1);
    local_478 = uVar1 | 0x8000000000000000;
    local_488 = pppppuVar8;
    sStack_480 = sVar5;
  }
  _memcpy(pppppuVar8,local_458,sVar5);
  *(undefined1 *)((long)pppppuVar8 + sVar5) = 0;
  std::string::operator=((string *)(this + 0x148),(string *)&local_488);
  pGVar10 = this + 0x160;
  if (pGVar10 != (GLXWebComponent *)param_2) {
    if (*(long *)(this + 0x170) == 0) {
      lVar7 = FUN_100080870(pGVar10,*(undefined8 *)(param_2 + 8),pGVar10);
      pGVar10 = this + 0x168;
      *(long *)(this + 0x168) = lVar7;
      if (lVar7 != 0) {
        *(GLXWebComponent **)(lVar7 + 0x10) = pGVar10;
        pGVar6 = *(GLXWebComponent **)pGVar10;
        goto joined_r0x0001007c5ef4;
      }
    }
    else {
      pGVar6 = (GLXWebComponent *)
               FUN_1000806f8(pGVar10,*(undefined8 *)(this + 0x168),*(undefined8 *)(param_2 + 8),
                             pGVar10);
      *(GLXWebComponent **)(this + 0x168) = pGVar6;
joined_r0x0001007c5ef4:
      if (pGVar6 == (GLXWebComponent *)0x0) {
        pGVar10 = this + 0x168;
      }
      else {
        do {
          pGVar10 = pGVar6;
          pGVar6 = *(GLXWebComponent **)pGVar10;
        } while (*(GLXWebComponent **)pGVar10 != (GLXWebComponent *)0x0);
      }
    }
    *(GLXWebComponent **)(this + 0x160) = pGVar10;
    *(undefined8 *)(this + 0x170) = *(undefined8 *)(param_2 + 0x10);
  }
  if ((long)local_478 < 0) {
    operator_delete(local_488);
  }
  std::string::assign((char *)(this + 0x128));
  if ((char)this[0x37] < '\0') {
    if (*(long *)(this + 0x28) != 0) goto LAB_1007c5f40;
LAB_1007c5f70:
    this_00 = *(GLXHttp **)(this + 0x90);
    sVar5 = _strlen((char *)local_458);
    if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar5 < 0x17) {
      local_478 = CONCAT17((char)sVar5,(undefined7)local_478);
      pppppuVar8 = &local_488;
    }
    else {
      uVar9 = (sVar5 & 0x7ffffffffffffff8) + 8;
      uVar1 = 0x19;
      if (uVar9 != 0x18) {
        uVar1 = uVar9;
      }
      pppppuVar8 = operator_new(uVar1);
      local_478 = uVar1 | 0x8000000000000000;
      local_488 = pppppuVar8;
      sStack_480 = sVar5;
    }
    _memcpy(pppppuVar8,local_458,sVar5);
    *(undefined1 *)((long)pppppuVar8 + sVar5) = 0;
    uVar4 = GLXHttp::SendByGet(this_00,(string *)&local_488,param_2);
  }
  else {
    if (this[0x37] == (GLXWebComponent)0x0) goto LAB_1007c5f70;
LAB_1007c5f40:
    sVar5 = _strlen((char *)local_458);
    if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar5 < 0x17) {
      local_478 = CONCAT17((char)sVar5,(undefined7)local_478);
      pppppuVar8 = &local_488;
    }
    else {
      uVar9 = (sVar5 & 0x7ffffffffffffff8) + 8;
      uVar1 = 0x19;
      if (uVar9 != 0x18) {
        uVar1 = uVar9;
      }
      pppppuVar8 = operator_new(uVar1);
      local_478 = uVar1 | 0x8000000000000000;
      local_488 = pppppuVar8;
      sStack_480 = sVar5;
    }
    _memcpy(pppppuVar8,local_458,sVar5);
    *(undefined1 *)((long)pppppuVar8 + sVar5) = 0;
    uVar4 = SendAuthenticatedRead(this,(string *)&local_488,param_2);
  }
  if ((long)local_478 < 0) {
    operator_delete(local_488);
  }
LAB_1007c605c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar4);
  }
  return;
}



// ==== HandleConsumedInfo @ 100040828 ====

/* CGameSession::HandleConsumedInfo(int, int, int, int, int, int, int, int, int, int, int, int, int,
   int, int, int) */

void CGameSession::HandleConsumedInfo
               (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
               int param_8,int param_9,int param_10,int param_11,int param_12,int param_13,
               int param_14,int param_15,int param_16)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  CGameSession *this;
  undefined8 uVar6;
  char *pcVar7;
  size_t sVar8;
  undefined8 ****ppppuVar9;
  CGameSession *pCVar10;
  WebSession *this_00;
  int iVar11;
  int iVar12;
  int in_stack_0000001c;
  int local_184;
  undefined8 local_180;
  undefined8 ***local_170;
  size_t sStack_168;
  undefined8 local_160;
  long local_70;
  
  this = (CGameSession *)(ulong)(uint)param_1;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_3 == 2) {
    if ((0 < *(int *)(this + 0x11774)) && (this[0x1177c] == (CGameSession)0x1)) {
      *(int *)(this + 0x11774) = *(int *)(this + 0x11774) + -1;
      this[0x1177c] = (CGameSession)0x0;
      if (param_2 != 0) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
          UnLockUiWhenFinishSubmitLastPurchase(SUB41(param_1,0),true,false,false,0,0,0,0,0);
          return;
        }
        goto LAB_100040d64;
      }
      if ((*(int *)(this + 0x11754) < param_4) ||
         ((param_4 == *(int *)(this + 0x11754) &&
          ((*(int *)(this + 0x11758) < param_5 ||
           ((param_5 == *(int *)(this + 0x11758) && (*(int *)(this + 0x1175c) < param_6)))))))) {
        _printf("CGameSession::HandleConsumedInfo: after submit: year:%d,month:%d,day:%d\n");
        local_180 = CONCAT44(1,param_4);
        iVar12 = param_6;
        local_184 = param_5;
      }
      else {
        local_180 = 0;
        local_184 = 0;
        iVar12 = 0;
      }
      iVar3 = *(int *)(this + 0x1176c);
      if (iVar3 < in_stack_0000001c) {
        _printf("CGameSession::HandleConsumedInfo: after submit: rune stone:%d\n");
        iVar11 = in_stack_0000001c - *(int *)(this + 0x1176c);
      }
      else {
        iVar11 = 0;
      }
      iVar4 = *(int *)(this + 0x11770);
      if (iVar4 < param_13) {
        _printf("CGameSession::HandleConsumedInfo: after submit: gold:%d\n");
      }
      UnLockUiWhenFinishSubmitLastPurchase
                (SUB41(param_1,0),true,SUB81((ulong)local_180 >> 0x20,0),iVar3 < in_stack_0000001c,
                 (uint)(iVar4 < param_13),(int)local_180,local_184,iVar12,iVar11);
      *(int *)(this + 0x11754) = param_4;
      *(int *)(this + 0x11758) = param_5;
      *(int *)(this + 0x1175c) = param_6;
      *(int *)(this + 0x1176c) = in_stack_0000001c;
      *(int *)(this + 0x11770) = param_13;
    }
  }
  else if (param_3 == 1) {
    _printf("LG::CGameSession::HandleConsumedInfo: errCode:%d\n");
    puVar5 = PTR_s_instance_100f7da58;
    if (param_2 == 0) {
      *(int *)(this + 0x11754) = param_4;
      *(int *)(this + 0x11758) = param_5;
      *(int *)(this + 0x1175c) = param_6;
      *(int *)(this + 0x1176c) = in_stack_0000001c;
      *(int *)(this + 0x11770) = param_13;
      _printf(
             "CGameSession::HandleConsumedInfo: current: year:%d,month:%d,day:%d,stone:%d,gold:%d\n"
             );
      ReCreateLobbySession(this,true);
      if ((*(long *)(this + 0x116e8) != 0) && (*(int *)(this + 0x117a4) == 1)) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
          SendGetLobbyInfo(this,(string *)(this + 0x11860),(string *)(this + 0x11878),
                           (string *)(this + 0x11890));
          return;
        }
        goto LAB_100040d64;
      }
      if ((char)this[0x11877] < '\0') {
        **(undefined1 **)(this + 0x11860) = 0;
        *(undefined8 *)(this + 0x11868) = 0;
      }
      else {
        this[0x11860] = (CGameSession)0x0;
        this[0x11877] = (CGameSession)0x0;
      }
      if ((char)this[0x1188f] < '\0') {
        **(undefined1 **)(this + 0x11878) = 0;
        *(undefined8 *)(this + 0x11880) = 0;
        if (-1 < (char)this[0x118bf]) goto LAB_100040ac0;
LAB_100040ae0:
        **(undefined1 **)(this + 0x118a8) = 0;
        *(undefined8 *)(this + 0x118b0) = 0;
      }
      else {
        this[0x11878] = (CGameSession)0x0;
        this[0x1188f] = (CGameSession)0x0;
        if ((char)this[0x118bf] < '\0') goto LAB_100040ae0;
LAB_100040ac0:
        this[0x118a8] = (CGameSession)0x0;
        this[0x118bf] = (CGameSession)0x0;
      }
      if (*(int *)(this + 0x117a4) == 1) {
        this_00 = *(WebSession **)PTR_s_instance_100f7da58;
        pcVar7 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
        sVar8 = _strlen(pcVar7);
        if (0x7ffffffffffffff6 < sVar8) {
LAB_100040d68:
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar8 < 0x17) {
          local_160 = CONCAT17((char)sVar8,(undefined7)local_160);
          ppppuVar9 = &local_170;
        }
        else {
          uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          ppppuVar9 = operator_new(uVar2);
          local_160 = uVar2 | 0x8000000000000000;
          local_170 = ppppuVar9;
          sStack_168 = sVar8;
        }
        _memmove(ppppuVar9,pcVar7,sVar8);
        *(undefined1 *)((long)ppppuVar9 + sVar8) = 0;
        WebSession::InitGetCharacterList(this_00,(string *)&local_170);
      }
      else if (*(int *)(this + 0x117a4) == 2) {
        pCVar10 = this + 0x658;
        if ((char)this[0x66f] < '\0') {
          pCVar10 = *(CGameSession **)pCVar10;
        }
        sVar8 = _strlen((char *)pCVar10);
        if (0x7ffffffffffffff6 < sVar8) goto LAB_100040d68;
        if (sVar8 < 0x17) {
          local_160 = CONCAT17((char)sVar8,(undefined7)local_160);
          ppppuVar9 = &local_170;
        }
        else {
          uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          ppppuVar9 = operator_new(uVar2);
          local_160 = uVar2 | 0x8000000000000000;
          local_170 = ppppuVar9;
          sStack_168 = sVar8;
        }
        _memmove(ppppuVar9,pCVar10,sVar8);
        *(undefined1 *)((long)ppppuVar9 + sVar8) = 0;
        HandleLobbyInfo(param_1,(string *)0x0,(ushort)&local_170,
                        (string *)(ulong)*(ushort *)(this + 0x670));
      }
      else {
        local_160 = local_160 & 0xffffffffffffff;
        local_170 = (undefined8 ***)((ulong)local_170 & 0xffffffffffffff00);
        HandleLobbyInfo(param_1,(string *)0x0,(ushort)&local_170,(string *)0x0);
      }
      if ((long)local_160 < 0) {
        operator_delete(local_170);
      }
    }
    else {
      pCVar10 = *(CGameSession **)PTR_s_instance_100f7da70;
      WebSession::GetWebDomain();
      uVar6 = WebSession::GetWebPort(*(WebSession **)puVar5);
      WebLog(pCVar10,0,param_2,&local_170,uVar6);
      if ((long)local_160 < 0) {
        operator_delete(local_170);
      }
      pcVar7 = (char *)CStringManager::GetString(0x208b);
      _sprintf((char *)&local_170,pcVar7);
      Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,(char *)&local_170,
                       *(long *)(this + 0x116e8) == 0,true,0,false);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
LAB_100040d64:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



