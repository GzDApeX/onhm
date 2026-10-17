// refs to 0x10007d164:
//   from Entry Point  (no fn)
//   from 10118c773  (no fn)
//   from 10025415c  in LoadLocalConfig @ 100253e0c
//   from 100255ba0  in FUN_100255b58 @ 100255b58
//   from 100255e90  in StartLoginConnect @ 100255e38
//   from 100259fcc  in SelectFixedLoginNode @ 100259f38
//   from 1002b55a0  in SelectServer @ 1002b5520
//   from 1002b6514  in LoadLastServer @ 1002b649c
//   from 1003683fc  in Update @ 100367f3c
//   from 1002b540c  in Show @ 1002b52e0
// refs to 0x10007d18c:
//   from Entry Point  (no fn)
//   from 10118c774  (no fn)
//   from 100254170  in LoadLocalConfig @ 100253e0c
//   from 100255bb4  in FUN_100255b58 @ 100255b58
//   from 100255e9c  in StartLoginConnect @ 100255e38
//   from 100259fe0  in SelectFixedLoginNode @ 100259f38
//   from 100368414  in Update @ 100367f3c

// ==== LoadLocalConfig @ 100253e0c ====

/* WARNING: Type propagation algorithm not settling */
/* DlgLogin::LoadLocalConfig() */

void DlgLogin::LoadLocalConfig(void)

{
  char *pcVar1;
  char *pcVar2;
  string *psVar3;
  ulong uVar4;
  byte bVar5;
  bool bVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  long lVar10;
  undefined8 uVar11;
  char *pcVar12;
  size_t sVar13;
  undefined8 *******pppppppuVar14;
  short *******pppppppsVar15;
  ulong uVar16;
  long lVar17;
  string *psVar18;
  ulong uVar19;
  char local_10d0 [6];
  char acStack_10ca [2];
  char acStack_10c8 [6];
  undefined1 local_10c2;
  char local_10b9;
  undefined8 local_10b8;
  undefined8 uStack_10b0;
  undefined8 local_10a8;
  undefined8 *******local_10a0;
  size_t local_1098;
  undefined8 local_1090;
  undefined8 *******local_1088;
  size_t local_1080;
  undefined8 local_1078;
  short *******local_1070;
  long lStack_1068;
  undefined8 local_1060;
  char acStack_1058 [4096];
  long local_58;
  
  lVar10 = (*(code *)PTR____chkstk_darwin_100f7c490)();
  puVar7 = PTR_s_instance_100f7da58;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  iVar8 = WebSession::IsUnifiedCTotalTarget();
  if (iVar8 != 0) {
    local_1070 = (short *******)0x0;
    iVar8 = LGM::GetLocalConfig("preferred_login_node_b",(char *)&local_1070);
    if ((iVar8 == 0) || (iVar8 = _atoi((char *)&local_1070), iVar8 < 1)) {
      iVar8 = 1;
    }
    else {
      iVar9 = WebSession::GetUnifiedCNodeCount();
      if (iVar9 < iVar8) {
        iVar8 = 1;
      }
    }
    WebSession::SetPreferredLoginNode(*(WebSession **)puVar7,iVar8);
  }
  LGM::GetLocalConfig("addr",acStack_1058);
  pcVar1 = (char *)(lVar10 + 0x4b8);
  std::string::assign(pcVar1);
  FUN_10025abac(&local_1070,pcVar1);
  pcVar2 = (char *)(lVar10 + 0x4d0);
  if (*(char *)(lVar10 + 0x4e7) < '\0') {
    operator_delete(*(void **)pcVar2);
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2[4] = '\0';
    pcVar2[5] = '\0';
    pcVar2[6] = '\0';
    pcVar2[7] = '\0';
    *(undefined8 *)(lVar10 + 0x4d8) = 0;
    *(undefined8 *)(lVar10 + 0x4e0) = 0;
  }
  *(long *)(lVar10 + 0x4d8) = lStack_1068;
  *(short ********)pcVar2 = local_1070;
  *(long *)(lVar10 + 0x4e0) = local_1060;
  uVar11 = FUN_100256ae0();
  FUN_1002568a4(pcVar1,uVar11);
  local_1070 = (short *******)0x0;
  lStack_1068 = 0;
  local_1060 = 0;
  local_1088 = (undefined8 *******)0x0;
  local_1080 = 0;
  local_1078 = 0;
  local_10a0 = (undefined8 *******)0x0;
  local_1098 = 0;
  local_1090 = 0;
  LGM::GetLocalConfigValue("remember",(string *)&local_1070);
  LGM::GetLocalConfigValue("acct",(string *)&local_1088);
  LGM::GetLocalConfigValue("pass",(string *)&local_10a0);
  if (local_1060 < 0) {
    pppppppsVar15 = local_1070;
    if (lStack_1068 != 3) goto LAB_100253fb8;
LAB_100253f88:
    bVar6 = *(short *)pppppppsVar15 == 0x6579 && *(char *)((long)pppppppsVar15 + 2) == 's';
    if (-1 < *(char *)(lVar10 + 0x4ff)) goto LAB_100253fac;
LAB_100253fc4:
    **(undefined1 **)(lVar10 + 0x4e8) = 0;
    *(undefined8 *)(lVar10 + 0x4f0) = 0;
  }
  else {
    if (local_1060._7_1_ == '\x03') {
      pppppppsVar15 = (short *******)&local_1070;
      goto LAB_100253f88;
    }
LAB_100253fb8:
    bVar6 = false;
    if (*(char *)(lVar10 + 0x4ff) < '\0') goto LAB_100253fc4;
LAB_100253fac:
    *(undefined1 *)(lVar10 + 0x4e8) = 0;
    *(undefined1 *)(lVar10 + 0x4ff) = 0;
  }
  psVar3 = (string *)(lVar10 + 0x500);
  bVar5 = *(byte *)(lVar10 + 0x517);
  uVar16 = (ulong)bVar5;
  if ((char)bVar5 < '\0') {
    uVar19 = *(ulong *)(lVar10 + 0x508);
    psVar18 = *(string **)(lVar10 + 0x500);
    if (uVar19 != 0) goto LAB_100253ffc;
LAB_100254050:
    *psVar18 = (string)0x0;
    *(undefined8 *)(lVar10 + 0x508) = 0;
  }
  else {
    if (bVar5 != 0) {
      uVar19 = *(ulong *)(lVar10 + 0x508);
      psVar18 = psVar3;
LAB_100253ffc:
      if (-1 < (char)bVar5) {
        uVar19 = (ulong)bVar5;
      }
      if (uVar19 != 0) {
        uVar19 = 0;
        do {
          psVar18[uVar19] = (string)0x0;
          uVar19 = uVar19 + 1;
          uVar16 = (ulong)*(byte *)(lVar10 + 0x517);
          uVar4 = *(ulong *)(lVar10 + 0x508);
          if (-1 < (char)*(byte *)(lVar10 + 0x517)) {
            uVar4 = uVar16;
          }
        } while (uVar19 < uVar4);
      }
      if ((uint)uVar16 >> 7 != 0) {
        psVar18 = *(string **)psVar3;
        goto LAB_100254050;
      }
    }
    *(undefined1 *)(lVar10 + 0x500) = 0;
    *(undefined1 *)(lVar10 + 0x517) = 0;
  }
  if (bVar6) {
    pcVar12 = (char *)onhm_ios_login::AccountReference();
    sVar13 = _strlen(pcVar12);
    if ((long)local_1078._7_1_ < 0) {
      if (sVar13 != local_1080) goto LAB_1002540a8;
      pppppppuVar14 = local_1088;
      if (sVar13 == 0xffffffffffffffff) {
                    /* WARNING: Subroutine does not return */
        FUN_10000f58c();
      }
    }
    else {
      if (sVar13 != (long)local_1078._7_1_) goto LAB_1002540a8;
      pppppppuVar14 = &local_1088;
    }
    iVar8 = _memcmp(pppppppuVar14,pcVar12,sVar13);
    if (iVar8 == 0) {
      pcVar12 = (char *)onhm_ios_login::PasswordReference();
      sVar13 = _strlen(pcVar12);
      if ((long)local_1090._7_1_ < 0) {
        if (sVar13 != local_1098) goto LAB_1002540a8;
        pppppppuVar14 = local_10a0;
        if (sVar13 == 0xffffffffffffffff) {
                    /* WARNING: Subroutine does not return */
          FUN_10000f58c();
        }
      }
      else {
        if (sVar13 != (long)local_1090._7_1_) goto LAB_1002540a8;
        pppppppuVar14 = &local_10a0;
      }
      iVar8 = _memcmp(pppppppuVar14,pcVar12,sVar13);
      if (iVar8 == 0) {
        onhm_ios_login::Load((string *)(lVar10 + 0x4e8),psVar3);
      }
    }
  }
LAB_1002540a8:
  std::string::operator=((string *)(lVar10 + 0x518),(string *)(lVar10 + 0x4e8));
  std::string::operator=((string *)(lVar10 + 0x530),psVar3);
  lVar17 = *(long *)(lVar10 + 0x348);
  if (bVar6) {
    if (lVar17 != 0) {
      *(undefined1 *)(lVar17 + 0x103) = 1;
    }
    *(undefined1 *)(lVar10 + 0x5e8) = 1;
  }
  else {
    if (lVar17 != 0) {
      *(undefined1 *)(lVar17 + 0x103) = 0;
    }
    *(undefined1 *)(lVar10 + 0x5e8) = 0;
    std::string::assign(pcVar1);
    std::string::assign(pcVar2);
    std::string::assign((char *)(lVar10 + 0x4e8));
    std::string::assign((char *)psVar3);
    std::string::assign((char *)(lVar10 + 0x518));
    std::string::assign((char *)(lVar10 + 0x530));
  }
  iVar8 = WebSession::IsUnifiedCTotalTarget();
  if (iVar8 == 0) {
    std::string::assign(pcVar2);
    local_10b9 = '\x0e';
    local_10d0[0] = s_18_167_142_163_100c9187b[0];
    local_10d0[1] = s_18_167_142_163_100c9187b[1];
    local_10d0[2] = s_18_167_142_163_100c9187b[2];
    local_10d0[3] = s_18_167_142_163_100c9187b[3];
    local_10d0[4] = s_18_167_142_163_100c9187b[4];
    local_10d0[5] = s_18_167_142_163_100c9187b[5];
    acStack_10ca[0] = s_18_167_142_163_100c9187b[6];
    acStack_10ca[1] = s_18_167_142_163_100c9187b[7];
    acStack_10c8[0] = s_18_167_142_163_100c9187b[8];
    acStack_10c8[1] = s_18_167_142_163_100c9187b[9];
    acStack_10c8[2] = s_18_167_142_163_100c9187b[10];
    acStack_10c8[3] = s_18_167_142_163_100c9187b[0xb];
    acStack_10c8[4] = s_18_167_142_163_100c9187b[0xc];
    acStack_10c8[5] = s_18_167_142_163_100c9187b[0xd];
    local_10c2 = 0;
    uVar11 = FUN_100256ae0();
    FUN_100259344(&local_10b8,local_10d0,uVar11);
    if (*(char *)(lVar10 + 0x4cf) < '\0') {
      operator_delete(*(void **)pcVar1);
      pcVar1[0] = '\0';
      pcVar1[1] = '\0';
      pcVar1[2] = '\0';
      pcVar1[3] = '\0';
      pcVar1[4] = '\0';
      pcVar1[5] = '\0';
      pcVar1[6] = '\0';
      pcVar1[7] = '\0';
      *(undefined8 *)(lVar10 + 0x4c0) = 0;
      *(undefined8 *)(lVar10 + 0x4c8) = 0;
    }
    *(undefined8 *)(lVar10 + 0x4c0) = uStack_10b0;
    *(undefined8 *)pcVar1 = local_10b8;
    *(undefined8 *)(lVar10 + 0x4c8) = local_10a8;
    if (local_10b9 < '\0') {
      operator_delete((void *)CONCAT26(acStack_10ca,local_10d0));
    }
  }
  else {
    WebSession::GetPreferredWorldHost(*(WebSession **)puVar7);
    std::string::assign(pcVar2);
    uVar11 = WebSession::GetPreferredWorldPort();
    FUN_100259344(&local_10b8,pcVar2,uVar11);
    if (*(char *)(lVar10 + 0x4cf) < '\0') {
      operator_delete(*(void **)pcVar1);
      pcVar1[0] = '\0';
      pcVar1[1] = '\0';
      pcVar1[2] = '\0';
      pcVar1[3] = '\0';
      pcVar1[4] = '\0';
      pcVar1[5] = '\0';
      pcVar1[6] = '\0';
      pcVar1[7] = '\0';
      *(undefined8 *)(lVar10 + 0x4c0) = 0;
      *(undefined8 *)(lVar10 + 0x4c8) = 0;
    }
    *(undefined8 *)(lVar10 + 0x4c0) = uStack_10b0;
    *(undefined8 *)pcVar1 = local_10b8;
    *(undefined8 *)(lVar10 + 0x4c8) = local_10a8;
  }
  if (local_1090 < 0) {
    operator_delete(local_10a0);
  }
  if (local_1078 < 0) {
    operator_delete(local_1088);
  }
  if (local_1060 < 0) {
    operator_delete(local_1070);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== FUN_100255b58 @ 100255b58 ====

void FUN_100255b58(long param_1,onhm_ios_auth *param_2)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  onhm_ios_auth::ConfiguredLocalEndpoints(param_2);
  puVar1 = PTR_s_instance_100f7da58;
  WebSession::GetPreferredAuthBaseUrl(*(WebSession **)PTR_s_instance_100f7da58);
  std::string::assign((char *)(param_1 + 0x18));
  WebSession::GetPreferredUpdateUrl(*(WebSession **)puVar1);
  std::string::assign((char *)(param_1 + 0x30));
  WebSession::GetPreferredWorldHost(*(WebSession **)puVar1);
  std::string::assign((char *)(param_1 + 0x48));
  uVar2 = WebSession::GetPreferredWorldPort();
  *(undefined4 *)(param_1 + 0x60) = uVar2;
  return;
}



// ==== StartLoginConnect @ 100255e38 ====

/* WARNING: Type propagation algorithm not settling */
/* DlgLogin::StartLoginConnect() */

void __thiscall DlgLogin::StartLoginConnect(DlgLogin *this)

{
  string *this_00;
  string *this_01;
  ulong uVar1;
  DlgLogin DVar2;
  bool bVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined4 uVar6;
  char *pcVar7;
  undefined8 uVar8;
  size_t sVar9;
  long lVar10;
  char *******pppppppcVar11;
  string *psVar12;
  string *psVar13;
  undefined4 uVar14;
  DlgLogin *pDVar15;
  DlgLogin *pDVar16;
  DlgLogin *pDVar17;
  ulong uVar18;
  DlgLogin *pDVar19;
  ulong uVar20;
  Game *this_02;
  undefined4 uVar21;
  uint uVar22;
  ulong uVar23;
  undefined8 *puVar24;
  DlgLogin *pDVar25;
  char *******local_a0;
  char *******local_98;
  ulong uStack_90;
  undefined8 local_88;
  char *******local_80;
  ulong uStack_78;
  ulong local_70;
  
  if (this[0x549] != (DlgLogin)0x1) {
    return;
  }
  if (((byte)this[0x54a] & 1) != 0) {
    return;
  }
  this[0x54a] = (DlgLogin)0x1;
  this[0x548] = (DlgLogin)0x0;
  puVar24 = (undefined8 *)PTR_s_instance_100f7da58;
  pcVar7 = (char *)WebSession::GetPreferredWorldHost(*(WebSession **)PTR_s_instance_100f7da58);
  uVar8 = WebSession::GetPreferredWorldPort();
  FUN_100256c9c();
  sVar9 = _strlen(pcVar7);
  if (0x7ffffffffffffff6 < sVar9) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar9 < 0x17) {
    local_88 = CONCAT17((char)sVar9,(undefined7)local_88);
    pppppppcVar11 = (char *******)&local_98;
  }
  else {
    uVar23 = (sVar9 & 0x7ffffffffffffff8) + 8;
    uVar18 = 0x19;
    if (uVar23 != 0x18) {
      uVar18 = uVar23;
    }
    pppppppcVar11 = operator_new(uVar18);
    local_88 = uVar18 | 0x8000000000000000;
    local_98 = pppppppcVar11;
    uStack_90 = sVar9;
  }
  _memmove(pppppppcVar11,pcVar7,sVar9);
  *(char *)((long)pppppppcVar11 + sVar9) = '\0';
  FUN_100259344(&local_80,&local_98,uVar8);
  pDVar25 = this + 0x4b8;
  if ((char)this[0x4cf] < '\0') {
    operator_delete(*(void **)pDVar25);
    *(undefined8 *)pDVar25 = 0;
    *(undefined8 *)(this + 0x4c0) = 0;
    *(undefined8 *)(this + 0x4c8) = 0;
  }
  *(ulong *)(this + 0x4c0) = uStack_78;
  *(char ********)pDVar25 = local_80;
  *(ulong *)(this + 0x4c8) = local_70;
  if ((long)local_88 < 0) {
    operator_delete(local_98);
    DVar2 = this[0x4cf];
    if ((char)DVar2 < '\0') goto LAB_100255f80;
LAB_100255f5c:
    uVar23 = (ulong)(char)DVar2;
    uStack_78 = *(ulong *)(this + 0x4c0);
    local_80 = *(char ********)pDVar25;
    local_70 = *(ulong *)(this + 0x4c8);
LAB_100255f98:
    bVar3 = false;
    uVar18 = (ulong)(int)uVar23;
    pDVar16 = pDVar25;
  }
  else {
    DVar2 = this[0x4cf];
    if (-1 < (char)DVar2) goto LAB_100255f5c;
LAB_100255f80:
    FUN_10000f614(&local_80,*(undefined8 *)(this + 0x4b8),*(undefined8 *)(this + 0x4c0));
    uVar23 = (ulong)(char)this[0x4cf];
    if (-1 < (char)this[0x4cf]) goto LAB_100255f98;
    uVar18 = *(ulong *)(this + 0x4c0);
    bVar3 = true;
    pDVar16 = *(DlgLogin **)(this + 0x4b8);
  }
  if ((long)uVar18 < 1) {
LAB_100256050:
    uVar6 = 0x1d61;
    uVar20 = 0xffffffffffffffff;
  }
  else {
    uVar20 = uVar18 & 3;
    if (uVar20 == 0) {
      pDVar17 = pDVar16 + uVar18;
      if (3 < uVar18) goto LAB_100255ff4;
      goto LAB_100256050;
    }
    pDVar17 = pDVar16 + uVar18;
    do {
      pDVar17 = pDVar17 + -1;
      if (*pDVar17 == (DlgLogin)0x3a) goto LAB_100256070;
      uVar20 = uVar20 - 1;
    } while (uVar20 != 0);
    if (uVar18 < 4) goto LAB_100256050;
LAB_100255ff4:
    pDVar17 = pDVar17 + -2;
    while( true ) {
      if (pDVar17[1] == (DlgLogin)0x3a) {
        pDVar17 = pDVar17 + 1;
        goto LAB_100256070;
      }
      if (*pDVar17 == (DlgLogin)0x3a) goto LAB_100256070;
      if (pDVar17[-1] == (DlgLogin)0x3a) break;
      if (pDVar17[-2] == (DlgLogin)0x3a) {
        pDVar17 = pDVar17 + -2;
        goto LAB_100256070;
      }
      pDVar19 = pDVar17 + -2;
      pDVar17 = pDVar17 + -4;
      if (pDVar19 == pDVar16) goto LAB_100256050;
    }
    pDVar17 = pDVar17 + -1;
LAB_100256070:
    uVar6 = 0x1d61;
    uVar20 = 0xffffffffffffffff;
    if ((pDVar17 != pDVar16 + uVar18) &&
       (uVar18 = (long)pDVar17 - (long)pDVar16, uVar18 != 0xffffffffffffffff)) {
      if (bVar3) {
        uVar23 = *(ulong *)(this + 0x4c0);
        if (uVar23 <= uVar18) {
LAB_100256518:
                    /* WARNING: Subroutine does not return */
          FUN_10000f58c();
        }
        pDVar16 = *(DlgLogin **)pDVar25;
      }
      else {
        uVar23 = (ulong)(int)uVar23;
        pDVar16 = pDVar25;
        if (uVar23 <= uVar18) goto LAB_100256518;
      }
      uVar23 = uVar23 - (uVar18 + 1);
      if (0x7ffffffffffffff6 < uVar23) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (uVar23 < 0x17) {
        local_88 = CONCAT17((char)uVar23,(undefined7)local_88);
        pppppppcVar11 = (char *******)&local_98;
      }
      else {
        uVar20 = (uVar23 & 0x7ffffffffffffff8) + 8;
        uVar1 = 0x19;
        if (uVar20 != 0x18) {
          uVar1 = uVar20;
        }
        pppppppcVar11 = operator_new(uVar1);
        local_88 = uVar1 | 0x8000000000000000;
        local_98 = pppppppcVar11;
        uStack_90 = uVar23;
      }
      _memmove(pppppppcVar11,pDVar16 + uVar18 + 1,uVar23);
      *(char *)((long)pppppppcVar11 + uVar23) = '\0';
      pppppppcVar11 = local_98;
      if (-1 < (long)local_88) {
        pppppppcVar11 = (char *******)&local_98;
      }
      lVar10 = _strtol((char *)pppppppcVar11,(char **)&local_a0,0);
      uVar6 = (undefined4)lVar10;
      if (local_a0 <= pppppppcVar11) {
        uVar6 = 0x1d61;
      }
      if ((long)local_88 < 0) {
        operator_delete(local_98);
      }
      uVar23 = (ulong)(byte)this[0x4cf];
      uVar20 = uVar18;
    }
  }
  uVar22 = (uint)uVar23;
  if ((uVar22 >> 7 & 1) == 0) {
    pDVar15 = (DlgLogin *)(uVar23 & 0xff);
    pDVar16 = pDVar25;
    pDVar17 = pDVar25;
    pDVar19 = pDVar15;
    if ((DlgLogin *)0x5 < pDVar15) {
LAB_1002561a4:
      do {
        pDVar16 = _memchr(pDVar16,0x4c,(size_t)(pDVar15 + -5));
        puVar24 = (undefined8 *)PTR_s_instance_100f7da58;
        if (pDVar16 == (DlgLogin *)0x0) break;
        if (*(int *)pDVar16 == 0x62626f4c && *(short *)(pDVar16 + 4) == 0x3a79) {
          if (pDVar16 != pDVar17) goto LAB_100256210;
          if ((uVar22 >> 7 & 1) == 0) {
            sVar9 = uVar23 & 0xff;
            pDVar16 = pDVar25;
          }
          else {
            pDVar16 = *(DlgLogin **)(this + 0x4b8);
            sVar9 = *(size_t *)(this + 0x4c0);
          }
          pDVar17 = pDVar16 + sVar9;
          pDVar19 = pDVar17;
          if ((0 < (long)sVar9) &&
             (pDVar15 = _memchr(pDVar16,0x3a,sVar9), pDVar15 != (DlgLogin *)0x0)) {
            pDVar19 = pDVar15;
          }
          pDVar15 = (DlgLogin *)0x0;
          if (pDVar19 != pDVar17) {
            pDVar15 = pDVar19 + (1 - (long)pDVar16);
          }
          if ((uVar22 >> 7 & 1) == 0) {
            uVar18 = uVar23 & 0xff;
            pDVar16 = pDVar25;
          }
          else {
            pDVar16 = *(DlgLogin **)(this + 0x4b8);
            uVar18 = *(ulong *)(this + 0x4c0);
          }
          if ((long)uVar18 < 0xb) {
            uVar21 = 1;
            goto joined_r0x0001002561f0;
          }
          pDVar19 = pDVar16 + uVar18;
          pDVar17 = pDVar16;
          goto LAB_1002564a4;
        }
        pDVar15 = pDVar17 + ((long)pDVar19 - (long)(pDVar16 + 1));
        pDVar16 = pDVar16 + 1;
      } while (5 < (long)pDVar15);
      pDVar15 = (DlgLogin *)0x0;
      uVar21 = 0;
      goto joined_r0x0001002561f0;
    }
  }
  else {
    pDVar16 = *(DlgLogin **)(this + 0x4b8);
    pDVar15 = *(DlgLogin **)(this + 0x4c0);
    pDVar17 = pDVar16;
    pDVar19 = pDVar15;
    if (5 < (long)pDVar15) goto LAB_1002561a4;
  }
LAB_100256210:
  uVar21 = 0;
  pDVar15 = (DlgLogin *)0x0;
  goto joined_r0x0001002561f0;
  while( true ) {
    pDVar17 = pDVar17 + 1;
    uVar18 = (long)pDVar19 - (long)pDVar17;
    uVar21 = 1;
    if ((long)uVar18 < 0xb) break;
LAB_1002564a4:
    pDVar17 = _memchr(pDVar17,0x58,uVar18 - 10);
    puVar24 = (undefined8 *)PTR_s_instance_100f7da58;
    if (pDVar17 == (DlgLogin *)0x0) {
      uVar21 = 1;
      break;
    }
    if (*(long *)pDVar17 == 0x4c726579616c5058 && *(long *)(pDVar17 + 3) == 0x3a62694c72657961) {
      uVar14 = 1;
      if (pDVar17 == pDVar16) {
        uVar14 = 2;
      }
      uVar21 = 1;
      if (pDVar17 != pDVar19) {
        uVar21 = uVar14;
      }
      break;
    }
  }
joined_r0x0001002561f0:
  if ((uVar22 >> 7 & 1) == 0) {
    pDVar16 = (DlgLogin *)(uVar23 & 0xff);
    if (pDVar16 < pDVar15) {
LAB_100256508:
                    /* WARNING: Subroutine does not return */
      FUN_10000f58c();
    }
  }
  else {
    pDVar16 = *(DlgLogin **)(this + 0x4c0);
    if (pDVar16 < pDVar15) goto LAB_100256508;
    pDVar25 = *(DlgLogin **)pDVar25;
  }
  uVar23 = (long)pDVar16 - (long)pDVar15;
  if (uVar20 - (long)pDVar15 <= (ulong)((long)pDVar16 - (long)pDVar15)) {
    uVar23 = uVar20 - (long)pDVar15;
  }
  if (uVar23 < 0x7ffffffffffffff7) {
    if (uVar23 < 0x17) {
      local_88 = CONCAT17((char)uVar23,(undefined7)local_88);
      pppppppcVar11 = (char *******)&local_98;
    }
    else {
      uVar18 = (uVar23 & 0x7ffffffffffffff8) + 8;
      uVar20 = 0x19;
      if (uVar18 != 0x18) {
        uVar20 = uVar18;
      }
      pppppppcVar11 = operator_new(uVar20);
      local_88 = uVar20 | 0x8000000000000000;
      local_98 = pppppppcVar11;
      uStack_90 = uVar23;
    }
    _memmove(pppppppcVar11,pDVar25 + (long)pDVar15,uVar23);
    *(char *)((long)pppppppcVar11 + uVar23) = '\0';
    if ((long)local_70 < 0) {
      operator_delete(local_80);
    }
    puVar4 = PTR_s_instance_100f7da70;
    uStack_78 = uStack_90;
    local_80 = local_98;
    local_70 = local_88;
    CGameSession::SetLobbyMode(*(CGameSession **)PTR_s_instance_100f7da70,uVar21);
    pppppppcVar11 = local_80;
    if (-1 < (long)local_70) {
      pppppppcVar11 = (char *******)&local_80;
    }
    this_00 = (string *)(this + 0x4e8);
    psVar12 = this_00;
    if ((char)this[0x4ff] < '\0') {
      psVar12 = *(string **)this_00;
    }
    this_01 = (string *)(this + 0x500);
    psVar13 = this_01;
    if ((char)this[0x517] < '\0') {
      psVar13 = *(string **)this_01;
    }
    uVar23 = (**(code **)(**(long **)puVar4 + 0x18))
                       (*(long **)puVar4,pppppppcVar11,uVar6,psVar12,psVar13);
    puVar5 = PTR_s_instance_100f7db80;
    if ((uVar23 & 1) == 0) {
      if (*(char **)(*(long *)PTR_s_instance_100f7db80 + 600) != (char *)0x0) {
        InvalidateRuntimeGameSession(*(char **)(*(long *)PTR_s_instance_100f7db80 + 600));
      }
      CGameSession::LeaveLobby(*(CGameSession **)puVar4);
      WebSession::Reset((WebSession *)*puVar24);
      (**(code **)(**(long **)puVar4 + 0x20))();
      (**(code **)(**(long **)puVar5 + 0x38))(*(long **)puVar5,3,1);
      this_02 = *(Game **)PTR_s_instance_100f7db88;
      pcVar7 = (char *)CStringManager::GetString(0x20f6);
      Game::SetWarning(this_02,pcVar7,false,true,0,false);
    }
    else {
      std::string::operator=(this_00,(string *)(this + 0x518));
      std::string::operator=(this_01,(string *)(this + 0x530));
    }
    if ((long)local_70 < 0) {
      operator_delete(local_80);
    }
    return;
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}



// ==== SelectFixedLoginNode @ 100259f38 ====

/* DlgLogin::SelectFixedLoginNode(int, bool) */

void __thiscall DlgLogin::SelectFixedLoginNode(DlgLogin *this,int param_1,bool param_2)

{
  undefined *puVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  long local_38;
  
  puVar1 = PTR_s_instance_100f7da58;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  iVar2 = WebSession::IsUnifiedCTotalTarget();
  uVar3 = 0;
  if ((0 < param_1) && (iVar2 != 0)) {
    iVar2 = WebSession::GetUnifiedCNodeCount();
    if (iVar2 < param_1) {
      uVar3 = 0;
    }
    else {
      iVar2 = WebSession::GetPreferredLoginNode(*(WebSession **)puVar1);
      if (iVar2 != param_1) {
        InvalidateRuntimeGameSession((char *)this);
      }
      WebSession::SetPreferredLoginNode(*(WebSession **)puVar1,param_1);
      WebSession::GetPreferredWorldHost(*(WebSession **)puVar1);
      std::string::assign((char *)(this + 0x4d0));
      uVar3 = WebSession::GetPreferredWorldPort();
      FUN_100259344(&local_50,this + 0x4d0,uVar3);
      if ((char)this[0x4cf] < '\0') {
        operator_delete(*(void **)(this + 0x4b8));
      }
      *(undefined8 *)(this + 0x4c0) = uStack_48;
      *(undefined8 *)(this + 0x4b8) = local_50;
      *(undefined8 *)(this + 0x4c8) = local_40;
      if (param_2) {
        local_50 = 0;
        WebSession::GetPreferredLoginNode(*(WebSession **)puVar1);
        _sprintf((char *)&local_50,"%d");
        LGM::SetLocalConfig("preferred_login_node_b",(char *)&local_50);
        LGM::_SaveLocalConfig();
      }
      uVar3 = 1;
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(uVar3);
}



// ==== SelectServer @ 1002b5520 ====

/* DlgServerSelect::SelectServer(int, bool) */

void DlgServerSelect::SelectServer(int param_1,bool param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar1 = PTR_s_instance_100f7da58;
  iVar3 = WebSession::IsUnifiedCTotalTarget();
  if (iVar3 != 0) {
    iVar3 = WebSession::GetUnifiedCNodeCount();
    if ((((0 < iVar3) &&
         (iVar3 = WebSession::GetUnifiedCNodeIdAt(*(WebSession **)puVar1,(uint)param_2),
         puVar2 = PTR_s_instance_100f7db80, 0 < iVar3)) &&
        (*(DlgLogin **)(*(long *)PTR_s_instance_100f7db80 + 600) != (DlgLogin *)0x0)) &&
       (iVar3 = DlgLogin::SelectFixedLoginNode
                          (*(DlgLogin **)(*(long *)PTR_s_instance_100f7db80 + 600),iVar3,true),
       iVar3 != 0)) {
      *(uint *)((ulong)(uint)param_1 + 0x2d0) = (uint)param_2;
      WebSession::GetPreferredWorldHost(*(WebSession **)puVar1);
      std::string::assign((char *)((ulong)(uint)param_1 + 0x2d8));
                    /* WARNING: Could not recover jumptable at 0x0001002b55d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(**(long **)puVar2 + 0x38))(*(long **)puVar2,3,1);
      return;
    }
  }
  return;
}



// ==== LoadLastServer @ 1002b649c ====

/* DlgServerSelect::LoadLastServer() */

void __thiscall DlgServerSelect::LoadLastServer(DlgServerSelect *this)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  *(undefined4 *)(this + 0x2d0) = 0xffffffff;
  puVar1 = PTR_s_instance_100f7da58;
  iVar2 = WebSession::GetUnifiedCNodeCount();
  if (0 < iVar2) {
    iVar2 = 0;
    do {
      iVar3 = WebSession::GetUnifiedCNodeIdAt(*(WebSession **)puVar1,iVar2);
      iVar4 = WebSession::GetPreferredLoginNode(*(WebSession **)puVar1);
      if (iVar3 == iVar4) {
        *(int *)(this + 0x2d0) = iVar2;
        break;
      }
      iVar2 = iVar2 + 1;
      iVar3 = WebSession::GetUnifiedCNodeCount();
    } while (iVar2 < iVar3);
  }
  WebSession::GetPreferredWorldHost(*(WebSession **)puVar1);
  std::string::assign((char *)(this + 0x2d8));
  return;
}



// ==== Update @ 100367f3c ====

/* LGM::Update(int) */

void __thiscall LGM::Update(LGM *this,int param_1)

{
  LGM *pLVar1;
  uint uVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  byte bVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  ulong uVar11;
  undefined8 uVar12;
  Model *this_00;
  onhm_ios_auth *this_01;
  undefined8 *puVar13;
  char *pcVar14;
  undefined1 uVar15;
  long lVar16;
  WebSession *this_02;
  Game *this_03;
  void *local_2e8 [2];
  char local_2d1;
  void *local_2d0 [2];
  char local_2b9;
  void *local_2b8 [2];
  char local_2a1;
  void *local_2a0 [2];
  char local_289;
  undefined4 local_288;
  undefined8 local_280;
  undefined8 uStack_278;
  ulong local_270;
  undefined8 local_268;
  ulong local_260;
  undefined8 uStack_258;
  undefined8 uStack_250;
  undefined8 uStack_248;
  undefined8 local_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  ulong local_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 local_200;
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  undefined8 local_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 *local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  long local_78;
  
  puVar5 = PTR_s_instance_100f7db88;
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar11 = Game::IsInGame();
  puVar4 = PTR_s_instance_100f7db80;
  if ((uVar11 & 1) == 0) {
    iVar7 = *(int *)(this + 0x730);
    *(int *)(this + 0x730) = iVar7 + param_1;
    if ((300000 < iVar7 + param_1) && (*(undefined4 *)(this + 0x730) = 0, (_g_bIsCNBuild & 1) == 0))
    {
      GLLiveSession::InitGetPromo
                (*(GLLiveSession **)PTR_s_instance_100f7dae0,*(void **)puVar4,CallBackGLPromo);
    }
    if (*(long *)(this + 0x2d8) != 0) {
      DlgServerAnnounce::UpdateServerNewsIndicator();
    }
  }
  lVar16 = *(long *)(this + 0x6f8);
  if (lVar16 != 0) {
    bVar6 = Game::IsInGame();
    *(byte *)(lVar16 + 0x103) = bVar6 & IGM::s_isChangeOWOpen;
  }
  iVar7 = Game::IsInGame();
  if ((iVar7 == 0) &&
     ((((uVar11 = (**(code **)(**(long **)(this + 0x288) + 0xa0))(), (uVar11 & 1) != 0 ||
        (uVar11 = (**(code **)(**(long **)(this + 0x290) + 0xa0))(), (uVar11 & 1) != 0)) ||
       (uVar11 = (**(code **)(**(long **)(this + 0x298) + 0xa0))(), (uVar11 & 1) != 0)) ||
      ((iVar7 = (**(code **)(**(long **)(this + 0x2c8) + 0xa0))(), iVar7 != 0 &&
       (*(int *)(*(long *)(this + 0x2c8) + 0x2f4) == 0)))))) {
    if (_g_animStep != 0) {
      uVar15 = 1;
LAB_100368074:
      *(undefined1 *)(_g_animStep + 0x103) = uVar15;
    }
  }
  else if (_g_animStep != 0) {
    uVar15 = 0;
    goto LAB_100368074;
  }
  if (s_msgDelay != 0) {
    pLVar1 = this + 0x2a8;
    if (*(long *)PTR_s_instance_100f7dba0 != 0) {
      pLVar1 = (LGM *)(*(long *)PTR_s_instance_100f7dba0 + 0x268);
    }
    lVar16 = *(long *)pLVar1;
    if (lVar16 != 0) {
      if ((s_msgDelay & 0xffff) == 2) {
        uVar12 = CStringManager::GetString(0x58b);
        puVar13 = (undefined8 *)0x0;
LAB_100368234:
        DlgMsgBox::ShowMsg(lVar16,uVar12,puVar13,10,2,1,0,0,1,"","",0,0x10,DAT_100ff0140,
                           DAT_100ff0140,0);
      }
      else if ((s_msgDelay & 0xffff) == 1) {
        if ((_b_DataFull & 1) == 0) {
          puVar13 = operator_new(0x10);
          *puVar13 = &PTR_FUN_100e75ff0;
          puVar13[1] = Kicked;
          uVar12 = CStringManager::GetString(0x86a);
          goto LAB_100368234;
        }
        uStack_98 = 0;
        local_a0 = 0;
        uStack_88 = 0;
        uStack_90 = 0;
        uStack_b8 = 0;
        local_c0 = 0;
        uStack_a8 = 0;
        uStack_b0 = 0;
        uStack_d8 = 0;
        local_e0 = 0;
        uStack_c8 = 0;
        uStack_d0 = 0;
        uStack_f8 = 0;
        local_100 = 0;
        uStack_e8 = 0;
        uStack_f0 = 0;
        uStack_118 = 0;
        local_120 = 0;
        uStack_108 = 0;
        uStack_110 = 0;
        uStack_138 = 0;
        local_140 = 0;
        uStack_128 = 0;
        uStack_130 = 0;
        uStack_158 = 0;
        local_160 = 0;
        uStack_148 = 0;
        uStack_150 = 0;
        uStack_178 = 0;
        local_180 = 0;
        uStack_168 = 0;
        uStack_170 = 0;
        uStack_198 = 0;
        local_1a0 = 0;
        local_188 = 0;
        local_190 = (undefined8 *)0x0;
        uStack_1b8 = 0;
        local_1c0 = 0;
        uStack_1a8 = 0;
        uStack_1b0 = 0;
        uStack_1d8 = 0;
        local_1e0 = 0;
        uStack_1c8 = 0;
        uStack_1d0 = 0;
        uStack_1f8 = 0;
        local_200 = 0;
        uStack_1e8 = 0;
        uStack_1f0 = 0;
        uStack_218 = 0;
        local_220 = 0;
        uStack_208 = 0;
        uStack_210 = 0;
        uStack_238 = 0;
        local_240 = 0;
        local_228 = 0;
        uStack_230 = 0;
        uStack_258 = 0;
        local_260 = 0;
        uStack_248 = 0;
        uStack_250 = 0;
        uStack_278 = 0;
        local_280 = 0;
        local_268 = 0;
        local_270 = 0;
        GetSafeErrorMessage(s_msgDelay >> 0x10,&local_280,0x200);
        DlgMsgBox::ShowMsg(lVar16,&local_280,0,10,2,1,0,0,1,"","",0,0x10,DAT_100ff0140,DAT_100ff0140
                           ,0);
      }
      s_msgDelay = 0;
    }
  }
  lVar16 = *(long *)(*(long *)puVar4 + 0x278);
  if (((lVar16 != 0) && (uVar2 = *(uint *)(lVar16 + 0x4fc), -1 < (int)uVar2)) &&
     ((this_00 = *(Model **)(*(long *)puVar4 + (ulong)uVar2 * 8 + 0x700), this_00 != (Model *)0x0 &&
      (*(long *)(this_00 + 0x80) != 0)))) {
    Model::UpdateBlendAnim(this_00,0,false);
  }
  if (((_g_slpashIsOver & 1) == 0) && ((_g_gotProperLang & 1) != 0)) {
    (**(code **)(**(long **)puVar4 + 0x38))(*(long **)puVar4,0,1);
  }
  else if (((_g_slpashIsOver ^ 1 | _g_bCheckedVersion) & 1) == 0) {
    if ((*(RenderFX **)(this + 0x28) != (RenderFX *)0x0) &&
       (lVar16 = RenderFX::Find(*(RenderFX **)(this + 0x28),"LGM.login_panel"), lVar16 != 0)) {
      *(undefined1 *)(lVar16 + 0x103) = 0;
    }
    this_01 = (onhm_ios_auth *)(**(code **)(**(long **)(*(long *)puVar4 + 0x248) + 0xa0))();
    if (((ulong)this_01 & 1) == 0) {
      this_01 = (onhm_ios_auth *)(**(code **)(**(long **)puVar4 + 0x38))(*(long **)puVar4,1,1);
    }
    onhm_ios_auth::ConfiguredLocalEndpoints(this_01);
    puVar3 = PTR_s_instance_100f7da58;
    WebSession::GetPreferredAuthBaseUrl(*(WebSession **)PTR_s_instance_100f7da58);
    std::string::assign((char *)local_2d0);
    WebSession::GetPreferredUpdateUrl(*(WebSession **)puVar3);
    std::string::assign((char *)local_2b8);
    WebSession::GetPreferredWorldHost(*(WebSession **)puVar3);
    std::string::assign((char *)local_2a0);
    local_288 = WebSession::GetPreferredWorldPort();
    bVar6 = DAT_100ff023e;
    if (((DAT_100ff023e & 1) == 0) && ((DAT_100ff023d & 1) == 0)) {
      DAT_100ff023e = onhm_ios_auth::StartPolicyOnly((EndpointSnapshot *)local_2e8);
      bVar6 = 1;
      if ((DAT_100ff023e & 1) == 0) {
        DAT_100ff023d = 1;
        bVar6 = 0;
      }
    }
    local_268 = 0;
    local_260 = local_260 & 0xffffffff00000000;
    uStack_218 = 0;
    local_220 = 0;
    uStack_208 = 0;
    uStack_210 = 0;
    uStack_1f8 = 0;
    local_200 = 0;
    uStack_1e8 = 0;
    uStack_1f0 = 0;
    uStack_1d8 = 0;
    local_1e0 = 0;
    uStack_1c8 = 0;
    uStack_1d0 = 0;
    uStack_1b8 = 0;
    local_1c0 = 0;
    uStack_1a8 = 0;
    uStack_1b0 = 0;
    uStack_198 = 0;
    local_1a0 = 0;
    local_190 = &local_188;
    local_188 = 0;
    local_180 = 0;
    local_280 = 0;
    uStack_278 = 0;
    local_270 = local_270 & 0xffffffffffff0000;
    uStack_250 = 0;
    uStack_258 = 0;
    local_240 = 0;
    uStack_248 = 0;
    uStack_230 = 0;
    uStack_238 = 0;
    local_228 = local_228 & 0xffffffffffff0000;
    if ((bVar6 != 0) &&
       (iVar7 = onhm_ios_auth::PollPolicyOnly((EndpointSnapshot *)local_2e8,(Result *)&local_280),
       iVar7 != 0)) {
      DAT_100ff023e = 0;
      if (((int)local_280 == 1) &&
         ((((local_270 & 1) != 0 && ((int)local_260 == 0)) && ((local_270 & 0x100) == 0)))) {
        uVar11 = WebSession::AcceptIOSStartupPolicy(*(WebSession **)puVar3,(map *)&local_190);
        if ((uVar11 & 1) != 0) {
          _g_bCheckedVersion = 1;
          *(undefined4 *)(this + 0x734) = 3000;
          if (*(long **)(this + 0x240) != (long *)0x0) {
            (**(code **)(**(long **)(this + 0x240) + 0x18))();
            *(undefined8 *)(this + 0x240) = 0;
          }
          goto LAB_1003686e8;
        }
      }
      if (((int)local_260 == 1) && (iVar7 = WebSession::IsUnifiedCTotalTarget(), iVar7 != 0)) {
        uVar2 = DAT_100ff0240 + 1;
        DAT_100ff0240 = uVar2;
        uVar8 = WebSession::GetUnifiedCNodeCount();
        if (uVar2 < uVar8) {
          iVar9 = WebSession::GetPreferredLoginNode(*(WebSession **)puVar3);
          iVar10 = WebSession::GetUnifiedCNodeCount();
          iVar7 = 0;
          if (iVar10 != 0) {
            iVar7 = iVar9 / iVar10;
          }
          this_02 = *(WebSession **)puVar3;
          iVar7 = WebSession::GetUnifiedCNodeIdAt(this_02,iVar9 - iVar7 * iVar10);
          WebSession::SetPreferredLoginNode(this_02,iVar7);
          goto LAB_1003686e8;
        }
      }
      DAT_100ff023d = 1;
      pcVar14 = (char *)CStringManager::GetString(0x2105);
      if ((int)local_260 == 1) {
        pcVar14 = (char *)CStringManager::GetString(0x2101);
      }
      if ((int)local_260 == 3) {
        pcVar14 = (char *)CStringManager::GetString(0x2102);
      }
      Game::SetWarning(*(Game **)puVar5,pcVar14,false,true,0,false);
      DAT_100ff023c = 1;
    }
LAB_1003686e8:
    if ((DAT_100ff023d == 1) && ((DAT_100ff023c & 1) == 0)) {
      this_03 = *(Game **)puVar5;
      pcVar14 = (char *)CStringManager::GetString(0x20f9);
      Game::SetWarning(this_03,pcVar14,false,true,0,false);
      DAT_100ff023c = 1;
    }
    bVar6 = _g_bCheckedVersion;
    if ((_g_bCheckedVersion & 1) == 0) {
      BaseMenu::DoUpdate((BaseMenu *)(this + 8),param_1);
    }
    else {
      (**(code **)(**(long **)puVar4 + 0x38))(*(long **)puVar4,1,1);
      _g_bCheckedVersion = 1;
      *(undefined4 *)(this + 0x734) = 3000;
      GLXPlayerSereverConfig::s_isVerChecked = 0;
      if (*(long **)(this + 0x240) != (long *)0x0) {
        (**(code **)(**(long **)(this + 0x240) + 0x18))();
        *(undefined8 *)(this + 0x240) = 0;
      }
    }
    FUN_10025aab0(&local_280);
    if (local_289 < '\0') {
      operator_delete(local_2a0[0]);
    }
    if (local_2a1 < '\0') {
      operator_delete(local_2b8[0]);
    }
    if (local_2b9 < '\0') {
      operator_delete(local_2d0[0]);
    }
    if (local_2d1 < '\0') {
      operator_delete(local_2e8[0]);
    }
    if ((bVar6 & 1) == 0) goto LAB_1003682c4;
  }
  else if (((_g_slpashIsOver != 0) && ((_g_bCheckedVersion & 1) != 0)) &&
          ((_g_beforeLogin & 1) != 0)) {
    if (_s_allow3g < 0) {
      if (_s_errorWebConfig == '\x01') {
        _s_errorWebConfig = '\0';
        HandleUpdateGameResError(this);
      }
      else if (((byte)this[0x770] & 1) == 0) {
        this[0x770] = (LGM)0x1;
        local_280 = CONCAT44(local_280._4_4_,0xffffffff);
        UINetCheck::CheckNetWork
                  (*(int **)PTR_s_instance_100f7da50,(CallbackFuncBase *)&local_280,false,false);
        if ((int)local_280 == 2) {
          HandleUpdateGameResError(this);
          this[0x771] = (LGM)0x0;
        }
      }
    }
    else {
      if (DAT_100f848c4 == _s_allow3g) {
        if (((byte)this[0x770] & 1) != 0) {
          if (this[0x771] == (LGM)0x1) {
            UpdateGameRes(this);
          }
          goto LAB_1003685b4;
        }
      }
      else {
        this[0x770] = (LGM)0x0;
      }
      this[0x770] = (LGM)0x1;
      puVar13 = operator_new(0x28);
      *puVar13 = &PTR_FUN_100e8ff58;
      puVar13[1] = NetCheckCallback;
      puVar13[2] = 0;
      puVar13[3] = this;
      *(undefined4 *)(puVar13 + 4) = 0;
      UINetCheck::CheckNetWork
                (*(int **)PTR_s_instance_100f7da50,(CallbackFuncBase *)0x0,SUB81(puVar13,0),false);
    }
LAB_1003685b4:
    DAT_100f848c4 = _s_allow3g;
  }
  BaseMenu::DoUpdate((BaseMenu *)(this + 8),param_1);
LAB_1003682c4:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== Show @ 1002b52e0 ====

/* DlgServerSelect::Show(bool, bool) */

void DlgServerSelect::Show(bool param_1,bool param_2)

{
  DlgBase DVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  DlgBase *this;
  ulong uVar6;
  long lVar7;
  ulong uVar8;
  uint uVar9;
  long *plVar10;
  ulong uVar11;
  long lVar12;
  bool bVar13;
  
  puVar2 = PTR_s_instance_100f7da58;
  this = (DlgBase *)(ulong)param_1;
  if ((!param_2) || (uVar6 = WebSession::IsUnifiedCTotalTarget(), (uVar6 & 1) == 0)) {
    bVar13 = false;
    this[0x308] = (DlgBase)0x0;
    *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 0;
    goto LAB_1002b5494;
  }
  DVar1 = this[0x308];
  this[0x308] = (DlgBase)0x1;
  *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 1;
  lVar7 = *(long *)(this + 0x2b8);
  if (*(long *)(this + 0x2c0) - lVar7 != 0) {
    uVar6 = (*(long *)(this + 0x2c0) - lVar7 >> 4) * -0x5555555555555555;
    if ((uVar6 < 2) || ((int)(uVar6 - 1) == -1 || uVar6 - 1 >> 0x20 != 0)) {
      uVar8 = 0;
      uVar9 = 0;
    }
    else {
      uVar8 = uVar6 & 0x1fffffffe;
      uVar9 = (uint)uVar8;
      plVar10 = (long *)(lVar7 + 0x40);
      uVar11 = uVar8;
      do {
        lVar12 = *plVar10;
        *(undefined1 *)(plVar10[-6] + 0x103) = 0;
        *(undefined1 *)(lVar12 + 0x103) = 0;
        uVar11 = uVar11 - 2;
        plVar10 = plVar10 + 0xc;
      } while (uVar11 != 0);
      if (uVar6 - uVar8 == 0) goto LAB_1002b538c;
    }
    do {
      uVar9 = uVar9 + 1;
      *(undefined1 *)(*(long *)(lVar7 + uVar8 * 0x30 + 0x10) + 0x103) = 0;
      uVar8 = (ulong)uVar9;
    } while (uVar8 <= uVar6 && uVar6 - uVar8 != 0);
  }
LAB_1002b538c:
  (**(code **)(*(long *)this + 0xd0))(this);
  *(undefined4 *)(this + 0x2d0) = 0xffffffff;
  iVar3 = WebSession::GetUnifiedCNodeCount();
  if (0 < iVar3) {
    iVar3 = 0;
    do {
      iVar4 = WebSession::GetUnifiedCNodeIdAt(*(WebSession **)puVar2,iVar3);
      iVar5 = WebSession::GetPreferredLoginNode(*(WebSession **)puVar2);
      if (iVar4 == iVar5) {
        *(int *)(this + 0x2d0) = iVar3;
        break;
      }
      iVar3 = iVar3 + 1;
      iVar4 = WebSession::GetUnifiedCNodeCount();
    } while (iVar3 < iVar4);
  }
  WebSession::GetPreferredWorldHost(*(WebSession **)puVar2);
  std::string::assign((char *)(this + 0x2d8));
  if (((byte)DVar1 & 1) == 0) {
    this[0x309] = (DlgBase)0x0;
    *(int *)(this + 0x30c) = *(int *)(this + 0x30c) + 1;
    *(undefined8 *)(this + 0x338) = 0xffffffff00000000;
    this[0x340] = (DlgBase)0x0;
    *(undefined8 *)(this + 0x348) = 0;
    *(undefined8 *)(this + 0x350) = 0xffffffff00000000;
    this[0x358] = (DlgBase)0x0;
    *(undefined8 *)(this + 0x360) = 0;
    *(undefined8 *)(this + 0x368) = 0xffffffff00000000;
    this[0x370] = (DlgBase)0x0;
    *(undefined8 *)(this + 0x378) = 0;
    *(undefined8 *)(this + 0x380) = 0xffffffff00000000;
    this[0x388] = (DlgBase)0x0;
    *(undefined8 *)(this + 0x390) = 0;
    *(undefined8 *)(this + 0x398) = 0xffffffff00000000;
    this[0x3a0] = (DlgBase)0x0;
    *(undefined8 *)(this + 0x3a8) = 0;
    *(undefined8 *)(this + 0x3b0) = 0xffffffff00000000;
    this[0x3b8] = (DlgBase)0x0;
    *(undefined8 *)(this + 0x3c0) = 0;
  }
  (**(code **)(*(long *)this + 0x80))(this,0);
  bVar13 = true;
LAB_1002b5494:
  DlgBase::InitGamer(this,bVar13);
  DlgBase::PlayWindowOpenClose(this,bVar13);
  return;
}



