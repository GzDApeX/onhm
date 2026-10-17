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



