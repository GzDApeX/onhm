// ==== ApplyServerInfo @ 10007ee9c ====

/* WebSession::ApplyServerInfo() */

void __thiscall WebSession::ApplyServerInfo(WebSession *this)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  long lVar4;
  size_t sVar5;
  WebSession *pWVar6;
  WebSession *pWVar7;
  bool bVar8;
  uint uVar9;
  ulong uVar10;
  long lVar11;
  char *pcVar12;
  WebSession *pWVar13;
  ulong uVar14;
  long *plVar15;
  ulong uVar16;
  WebSession *local_c8;
  ulong uStack_c0;
  undefined8 local_b8;
  WebSession *local_b0;
  ulong uStack_a8;
  undefined8 local_a0;
  WebSession *local_90;
  ulong uStack_88;
  undefined8 local_80;
  undefined1 uStack_69;
  WebSession **local_68;
  
  local_80._7_1_ = '\x06';
  pWVar13 = this + 0x508;
  local_90 = (WebSession *)CONCAT17(local_90._7_1_,0x726576726573);
  local_c8 = (WebSession *)&local_90;
  local_b0 = pWVar13;
  FUN_100083160(&local_b0,&local_90,&DAT_100d09a51,&local_c8,&local_68);
  if ((char)local_80._7_1_ < '\0') {
    operator_delete(local_90);
  }
  _s_cheatEnable = 0;
  local_80 = CONCAT17(7,(undefined7)local_80);
  local_90 = (WebSession *)0x6970615f707369;
  local_c8 = (WebSession *)&local_90;
  local_b0 = pWVar13;
  lVar4 = FUN_100083160(&local_b0,&local_90,&DAT_100d09a51,&local_c8,&local_68);
  lVar11 = (long)*(char *)(lVar4 + 0x4f);
  if (lVar11 < 0) {
    lVar11 = *(long *)(lVar4 + 0x40);
  }
  if ((long)local_80 < 0) {
    operator_delete(local_90);
  }
  if (lVar11 != 0) {
    if (((*PTR_instance_100f7cea0 & 1) == 0) &&
       (iVar3 = ___cxa_guard_acquire(PTR_instance_100f7cea0), iVar3 != 0)) {
      XPlayerLib::ServerConfig::ServerConfig((ServerConfig *)PTR_instance_100f7ddc8);
      ___cxa_atexit(XPlayerLib::ServerConfig::~ServerConfig,PTR_instance_100f7ddc8,0x100000000);
      ___cxa_guard_release(PTR_instance_100f7cea0);
    }
    uVar9 = *(int *)(*(long *)PTR_s_instance_100f7da58 + 0x310) - 3;
    lVar11 = 0;
    if (uVar9 < 3) {
      lVar11 = (ulong)uVar9 + 1;
    }
    pcVar12 = (&PTR_s_https___b_api_worldofchaos_is_op_100e71398)[lVar11 * 7];
    sVar5 = _strlen(pcVar12);
    if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar5 < 0x17) {
      local_80 = CONCAT17((char)sVar5,(undefined7)local_80);
      pWVar7 = (WebSession *)&local_90;
    }
    else {
      uVar1 = (sVar5 & 0x7ffffffffffffff8) + 8;
      uVar14 = 0x19;
      if (uVar1 != 0x18) {
        uVar14 = uVar1;
      }
      pWVar7 = operator_new(uVar14);
      local_80 = uVar14 | 0x8000000000000000;
      local_90 = pWVar7;
      uStack_88 = sVar5;
    }
    _memmove(pWVar7,pcVar12,sVar5);
    pWVar7[sVar5] = (WebSession)0x0;
    XPlayerLib::ServerConfig::m_isUCBuild = 1;
    uVar9 = (uint)(char)local_80._7_1_;
    uVar1 = uStack_88;
    if (-1 < (int)uVar9) {
      uVar1 = (ulong)local_80._7_1_;
    }
    if (uVar1 != 0) {
      std::string::operator=((string *)&XPlayerLib::ServerConfig::m_UCWebUrl,(string *)&local_90);
      uVar9 = (uint)local_80._7_1_;
    }
    if ((uVar9 >> 7 & 1) != 0) {
      operator_delete(local_90);
    }
  }
  local_80 = CONCAT17(7,(undefined7)local_80);
  local_90 = (WebSession *)0x7070616b636168;
  local_c8 = (WebSession *)&local_90;
  local_b0 = pWVar13;
  lVar4 = FUN_100083160(&local_b0,&local_90,&DAT_100d09a51,&local_c8,&local_68);
  lVar11 = (long)*(char *)(lVar4 + 0x4f);
  if (lVar11 < 0) {
    lVar11 = *(long *)(lVar4 + 0x40);
  }
  if ((long)local_80 < 0) {
    operator_delete(local_90);
  }
  if (lVar11 != 0) {
    local_a0 = CONCAT17(7,(undefined7)local_a0);
    local_b0 = (WebSession *)0x7070616b636168;
    local_68 = &local_b0;
    local_c8 = pWVar13;
    lVar11 = FUN_100083160(&local_c8,&local_b0,&DAT_100d09a51,&local_68,&uStack_69);
    if (*(char *)(lVar11 + 0x4f) < '\0') {
      FUN_10000f614(&local_90,*(undefined8 *)(lVar11 + 0x38),*(undefined8 *)(lVar11 + 0x40));
    }
    else {
      uStack_88 = *(ulong *)(lVar11 + 0x40);
      local_90 = *(WebSession **)(lVar11 + 0x38);
      local_80 = *(ulong *)(lVar11 + 0x48);
    }
    if ((long)local_a0 < 0) {
      operator_delete(local_b0);
    }
    local_b0 = (WebSession *)0x0;
    uStack_a8 = 0;
    local_a0 = 0;
    while( true ) {
      uVar1 = local_80;
      uVar14 = (ulong)(char)local_80._7_1_;
      if ((long)uVar14 < 0) break;
      if (local_80._7_1_ == '\0') goto LAB_10007f3f8;
      uVar16 = uVar14;
      pWVar13 = (WebSession *)&local_90;
LAB_10007f1e8:
      pWVar6 = _memchr(pWVar13,0x2c,uVar16);
      pWVar7 = pWVar13 + uVar16;
      if (pWVar6 != (WebSession *)0x0) {
        pWVar7 = pWVar6;
      }
      uVar9 = (int)pWVar7 - (int)pWVar13;
      lVar11 = (ulong)uVar9 << 0x20;
      if (pWVar7 == pWVar13 + uVar16 || uVar9 == 0xffffffff) {
        bVar8 = false;
        goto LAB_10007f3b8;
      }
      uVar10 = lVar11 >> 0x20;
      pWVar13 = local_90;
      uVar16 = uStack_88;
      if (-1 < (long)uVar1) {
        pWVar13 = (WebSession *)&local_90;
        uVar16 = uVar14;
      }
      if (uVar10 <= uVar16) {
        uVar16 = uVar10;
      }
      if (0x7ffffffffffffff6 < uVar16) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (uVar16 < 0x17) {
        local_b8 = CONCAT17((char)uVar16,(undefined7)local_b8);
        pWVar7 = (WebSession *)&local_c8;
      }
      else {
        uVar1 = (uVar16 & 0x7ffffffffffffff8) + 8;
        uVar14 = 0x19;
        if (uVar1 != 0x18) {
          uVar14 = uVar1;
        }
        pWVar7 = operator_new(uVar14);
        local_b8 = uVar14 | 0x8000000000000000;
        local_c8 = pWVar7;
        uStack_c0 = uVar16;
      }
      _memmove(pWVar7,pWVar13,uVar16);
      pWVar7[uVar16] = (WebSession)0x0;
      if ((long)local_a0 < 0) {
        operator_delete(local_b0);
      }
      uStack_a8 = uStack_c0;
      local_b0 = local_c8;
      local_a0 = local_b8;
      plVar15 = *(long **)(this + 0x530);
      if (plVar15 < *(long **)(this + 0x538)) {
        if ((long)local_b8 < 0) {
          FUN_10000f614(plVar15,local_c8,uStack_c0);
        }
        else {
          plVar15[2] = local_b8;
          plVar15[1] = uStack_c0;
          *plVar15 = (long)local_c8;
        }
        plVar15 = plVar15 + 3;
        *(long **)(this + 0x530) = plVar15;
      }
      else {
        plVar15 = (long *)FUN_10000f694(this + 0x528,&local_b0);
      }
      uVar1 = local_80;
      *(long **)(this + 0x530) = plVar15;
      uVar16 = lVar11 + 0x100000000 >> 0x20;
      uVar14 = (ulong)(char)local_80._7_1_;
      if ((long)uVar14 < 0) {
        uVar14 = uStack_88;
        pWVar13 = local_90;
        if (uStack_88 < uVar16) goto LAB_10007f454;
      }
      else {
        if (uVar14 < uVar16) {
LAB_10007f454:
                    /* WARNING: Subroutine does not return */
          FUN_10000f58c();
        }
        pWVar13 = (WebSession *)&local_90;
      }
      uVar10 = uVar14 - uVar16;
      if (uVar14 <= uVar14 - uVar16) {
        uVar10 = uVar14;
      }
      if (0x7ffffffffffffff6 < uVar10) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (uVar10 < 0x17) {
        local_b8 = CONCAT17((char)uVar10,(undefined7)local_b8);
        pWVar7 = (WebSession *)&local_c8;
      }
      else {
        uVar14 = (uVar10 & 0x7ffffffffffffff8) + 8;
        uVar2 = 0x19;
        if (uVar14 != 0x18) {
          uVar2 = uVar14;
        }
        pWVar7 = operator_new(uVar2);
        local_b8 = uVar2 | 0x8000000000000000;
        local_c8 = pWVar7;
        uStack_c0 = uVar10;
      }
      _memmove(pWVar7,pWVar13 + uVar16,uVar10);
      pWVar7[uVar10] = (WebSession)0x0;
      if ((long)uVar1 < 0) {
        operator_delete(local_90);
      }
      uStack_88 = uStack_c0;
      local_90 = local_c8;
      local_80 = local_b8;
    }
    if (uStack_88 != 0) {
      uVar16 = uStack_88;
      pWVar13 = local_90;
      if (0 < (long)uStack_88) goto LAB_10007f1e8;
      bVar8 = true;
LAB_10007f3b8:
      plVar15 = *(long **)(this + 0x530);
      if (plVar15 < *(long **)(this + 0x538)) {
        if (bVar8) {
          FUN_10000f614(plVar15,local_90,uStack_88);
        }
        else {
          plVar15[2] = local_80;
          plVar15[1] = uStack_88;
          *plVar15 = (long)local_90;
        }
        plVar15 = plVar15 + 3;
        *(long **)(this + 0x530) = plVar15;
      }
      else {
        plVar15 = (long *)FUN_10000f694(this + 0x528,&local_90);
      }
      *(long **)(this + 0x530) = plVar15;
    }
LAB_10007f3f8:
    if ((long)local_a0 < 0) {
      operator_delete(local_b0);
    }
    if ((long)local_80 < 0) {
      operator_delete(local_90);
    }
  }
  return;
}
