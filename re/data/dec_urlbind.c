// ==== ApplyPreferredLoginWebApi @ 10007cf40 ====

/* WebSession::ApplyPreferredLoginWebApi() */

void __thiscall WebSession::ApplyPreferredLoginWebApi(WebSession *this)

{
  ulong uVar1;
  ulong uVar2;
  long lVar3;
  int iVar4;
  size_t sVar5;
  undefined8 ***pppuVar6;
  uint uVar7;
  char *pcVar8;
  undefined8 **local_48;
  size_t local_40;
  undefined8 local_38;
  
  if (((*PTR_instance_100f7cea0 & 1) == 0) &&
     (iVar4 = ___cxa_guard_acquire(PTR_instance_100f7cea0), iVar4 != 0)) {
    XPlayerLib::ServerConfig::ServerConfig((ServerConfig *)PTR_instance_100f7ddc8);
    ___cxa_atexit(XPlayerLib::ServerConfig::~ServerConfig,PTR_instance_100f7ddc8,0x100000000);
    ___cxa_guard_release(PTR_instance_100f7cea0);
  }
  lVar3 = 0;
  if (*(int *)(this + 0x310) - 3U < 3) {
    lVar3 = (ulong)(*(int *)(this + 0x310) - 3U) + 1;
  }
  pcVar8 = (&PTR_s_https___b_api_worldofchaos_is_op_100e71398)[lVar3 * 7];
  sVar5 = _strlen(pcVar8);
  if (sVar5 < 0x7ffffffffffffff7) {
    if (sVar5 < 0x17) {
      local_38 = CONCAT17((char)sVar5,(undefined7)local_38);
      pppuVar6 = &local_48;
    }
    else {
      uVar1 = (sVar5 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppuVar6 = operator_new(uVar2);
      local_38 = uVar2 | 0x8000000000000000;
      local_48 = pppuVar6;
      local_40 = sVar5;
    }
    _memmove(pppuVar6,pcVar8,sVar5);
    *(undefined1 *)((long)pppuVar6 + sVar5) = 0;
    XPlayerLib::ServerConfig::m_isUCBuild = 1;
    uVar7 = (uint)(char)local_38._7_1_;
    sVar5 = local_40;
    if (-1 < (int)uVar7) {
      sVar5 = (ulong)local_38._7_1_;
    }
    if (sVar5 != 0) {
      std::string::operator=((string *)&XPlayerLib::ServerConfig::m_UCWebUrl,(string *)&local_48);
      uVar7 = (uint)local_38._7_1_;
    }
    if ((uVar7 >> 7 & 1) != 0) {
      operator_delete(local_48);
    }
    return;
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}



// ==== GetWebAPIUrl @ 1007a6d64 ====

/* XPlayerLib::ServerConfig::GetWebAPIUrl() */

undefined8 * XPlayerLib::ServerConfig::GetWebAPIUrl(void)

{
  undefined8 *puVar1;
  
  if (m_isUCBuild == '\x01') {
    puVar1 = m_UCWebUrl;
    if (-1 < DAT_100fd991f) {
      puVar1 = &m_UCWebUrl;
    }
    return puVar1;
  }
  puVar1 = (undefined8 *)GetValue("WebAPIURL");
  return puVar1;
}



// ==== SetWebAPIBaseUrl @ 1007a6eb0 ====

/* WARNING: Removing unreachable block (ram,0x0001007a74ec) */
/* WARNING: Removing unreachable block (ram,0x0001007a6fe8) */
/* WARNING: Removing unreachable block (ram,0x0001007a6fc8) */
/* WARNING: Removing unreachable block (ram,0x0001007a6fd8) */
/* WARNING: Removing unreachable block (ram,0x0001007a74a4) */
/* WARNING: Removing unreachable block (ram,0x0001007a7534) */
/* XPlayerLib::ServerConfig::SetWebAPIBaseUrl(char const*) */

void XPlayerLib::ServerConfig::SetWebAPIBaseUrl(char *param_1)

{
  size_t sVar1;
  char *pcVar2;
  char cVar3;
  ulong *puVar4;
  int iVar5;
  size_t sVar6;
  undefined8 *puVar7;
  int *piVar8;
  long lVar9;
  char *pcVar10;
  char *pcVar11;
  ulong uVar12;
  ulong uVar13;
  undefined1 local_160;
  undefined7 uStack_15f;
  char local_149;
  undefined2 local_148;
  undefined6 uStack_146;
  char local_131;
  void *local_130;
  undefined8 uStack_128;
  long local_120;
  void *local_118;
  void *local_110;
  undefined1 local_100;
  undefined7 uStack_ff;
  char local_e9;
  undefined2 local_e8;
  undefined6 uStack_e6;
  char local_d1;
  void *local_d0;
  undefined8 uStack_c8;
  long local_c0;
  void *local_b8;
  void *local_b0;
  undefined1 local_a0 [23];
  undefined1 local_89;
  undefined2 local_88 [11];
  undefined1 local_71;
  undefined8 *local_70;
  ulong uStack_68;
  undefined8 local_60;
  int *local_58;
  int *local_50;
  
  sVar6 = _strlen(param_1);
  if ((long)DAT_100fd9a18._7_1_ < 0) {
    puVar7 = m_webApiBaseUrl;
    uVar13 = DAT_100fd9a10;
    if (sVar6 == 0xffffffffffffffff) goto LAB_1007a7564;
  }
  else {
    if (sVar6 == 0xffffffffffffffff) {
LAB_1007a7564:
                    /* WARNING: Subroutine does not return */
      FUN_10000f58c();
    }
    puVar7 = &m_webApiBaseUrl;
    uVar13 = (long)DAT_100fd9a18._7_1_;
  }
  sVar1 = sVar6;
  if (uVar13 <= sVar6) {
    sVar1 = uVar13;
  }
  iVar5 = _memcmp(puVar7,param_1,sVar1);
  if (iVar5 == 0 && uVar13 == sVar6) {
    return;
  }
  std::string::assign((char *)&m_webApiBaseUrl);
  if (DAT_100fd9a18._7_1_ < '\0') {
    FUN_10000f614(&local_70,m_webApiBaseUrl,DAT_100fd9a10);
  }
  else {
    uStack_68 = DAT_100fd9a10;
    local_70 = m_webApiBaseUrl;
    local_60 = CONCAT17(DAT_100fd9a18._7_1_,(undefined7)DAT_100fd9a18);
  }
  local_71 = 1;
  local_88[0] = 0x2f;
  local_89 = 0;
  local_a0[0] = 0;
  XP_API_STRINGSPLIT((XPlayerLib *)&local_58,&local_70,local_88,local_a0);
  if (local_50 != local_58) {
    cVar3 = *(char *)((long)local_58 + 0x17);
    if (cVar3 < '\0') {
      if ((*(long *)(local_58 + 2) == 5) &&
         (**(int **)local_58 == 0x70747468 && (char)(*(int **)local_58)[1] == ':')) {
LAB_1007a7078:
        if (*(char *)((long)local_58 + 0x2f) < '\0') {
          if (*(long *)(local_58 + 8) == 0) goto LAB_1007a7090;
        }
        else if (*(char *)((long)local_58 + 0x2f) == '\0') {
LAB_1007a7090:
          std::string::operator=((string *)&m_webApiExHostUrl,(string *)(local_58 + 0xc));
        }
      }
      else if (*(long *)(local_58 + 2) == 6) {
        piVar8 = *(int **)local_58;
        goto LAB_1007a7034;
      }
    }
    else if (cVar3 == '\x05') {
      if (*local_58 == 0x70747468 && (char)local_58[1] == ':') goto LAB_1007a7078;
    }
    else {
      piVar8 = local_58;
      if (cVar3 == '\x06') {
LAB_1007a7034:
        if (*piVar8 == 0x70747468 && (short)piVar8[1] == 0x3a73) goto LAB_1007a7078;
      }
    }
  }
  std::string::operator=((string *)&m_webApiUrl,(string *)&m_webApiBaseUrl);
  if (DAT_100fd99a0._7_1_ < '\0') {
    FUN_10000f614(&local_d0,m_webApiPhpUrl,DAT_100fd9998);
  }
  else {
    uStack_c8 = DAT_100fd9998;
    local_d0 = m_webApiPhpUrl;
    local_c0 = CONCAT17(DAT_100fd99a0._7_1_,(undefined7)DAT_100fd99a0);
  }
  local_d1 = '\x01';
  local_e8 = 0x2f;
  local_e9 = '\0';
  local_100 = 0;
  XP_API_STRINGSPLIT((XPlayerLib *)&local_b8,&local_d0,&local_e8,&local_100);
  if (local_e9 < '\0') {
    operator_delete((void *)CONCAT71(uStack_ff,local_100));
  }
  if (local_d1 < '\0') {
    operator_delete((void *)CONCAT62(uStack_e6,local_e8));
  }
  if (local_c0 < 0) {
    operator_delete(local_d0);
  }
  if (local_b0 != local_b8) {
    pcVar2 = m_webApiUrl;
    if (-1 < (char)DAT_100fd9a37) {
      pcVar2 = (char *)&m_webApiUrl;
    }
    uVar13 = DAT_100fd9a28;
    if (-1 < (char)DAT_100fd9a37) {
      uVar13 = (ulong)DAT_100fd9a37;
    }
    if (uVar13 == 0) {
LAB_1007a7218:
      lVar9 = -1;
    }
    else {
      uVar12 = uVar13 & 3;
      if (uVar12 == 0) {
        pcVar10 = pcVar2 + uVar13;
        if (3 < uVar13) goto LAB_1007a71d4;
        goto LAB_1007a7218;
      }
      pcVar10 = pcVar2 + uVar13;
      do {
        pcVar10 = pcVar10 + -1;
        if (*pcVar10 == '/') goto LAB_1007a7234;
        uVar12 = uVar12 - 1;
      } while (uVar12 != 0);
      if (uVar13 < 4) goto LAB_1007a7218;
LAB_1007a71d4:
      pcVar10 = pcVar10 + -2;
      while( true ) {
        if (pcVar10[1] == '/') {
          pcVar10 = pcVar10 + 1;
          goto LAB_1007a7234;
        }
        if (*pcVar10 == '/') goto LAB_1007a7234;
        if (pcVar10[-1] == '/') break;
        if (pcVar10[-2] == '/') {
          pcVar10 = pcVar10 + -2;
          goto LAB_1007a7234;
        }
        pcVar11 = pcVar10 + -2;
        pcVar10 = pcVar10 + -4;
        if (pcVar11 == pcVar2) goto LAB_1007a7218;
      }
      pcVar10 = pcVar10 + -1;
LAB_1007a7234:
      lVar9 = (long)pcVar10 - (long)pcVar2;
    }
    if (lVar9 != uVar13 - 1) {
      std::string::append((char *)&m_webApiUrl);
    }
    puVar4 = (ulong *)*(ulong *)((long)local_b0 + -0x18);
    if (-1 < *(char *)((long)local_b0 + -1)) {
      puVar4 = (ulong *)((long)local_b0 + -0x18);
    }
    std::string::append((char *)&m_webApiUrl,(ulong)puVar4);
  }
  std::string::operator=((string *)&m_xplayerExHost,(string *)&m_webApiExHostUrl);
  std::string::operator=((string *)&m_xplayerUrl,(string *)&m_webApiBaseUrl);
  if (DAT_100fd9a00._7_1_ < '\0') {
    FUN_10000f614(&local_130,m_glliveUrl,DAT_100fd99f8);
  }
  else {
    uStack_128 = DAT_100fd99f8;
    local_130 = m_glliveUrl;
    local_120 = CONCAT17(DAT_100fd9a00._7_1_,(undefined7)DAT_100fd9a00);
  }
  local_131 = '\x01';
  local_148 = 0x2f;
  local_149 = '\0';
  local_160 = 0;
  XP_API_STRINGSPLIT((XPlayerLib *)&local_118,&local_130,&local_148,&local_160);
  if (local_149 < '\0') {
    operator_delete((void *)CONCAT71(uStack_15f,local_160));
  }
  if (local_131 < '\0') {
    operator_delete((void *)CONCAT62(uStack_146,local_148));
  }
  if (local_120 < 0) {
    operator_delete(local_130);
  }
  if (local_110 == local_118) goto LAB_1007a7478;
  pcVar2 = m_xplayerUrl;
  if (-1 < (char)DAT_100fd9af7) {
    pcVar2 = (char *)&m_xplayerUrl;
  }
  uVar13 = DAT_100fd9ae8;
  if (-1 < (char)DAT_100fd9af7) {
    uVar13 = (ulong)DAT_100fd9af7;
  }
  if (uVar13 == 0) {
LAB_1007a7408:
    lVar9 = -1;
  }
  else {
    uVar12 = uVar13 & 3;
    if (uVar12 == 0) {
      pcVar10 = pcVar2 + uVar13;
      if (3 < uVar13) goto LAB_1007a73c4;
      goto LAB_1007a7408;
    }
    pcVar10 = pcVar2 + uVar13;
    do {
      pcVar10 = pcVar10 + -1;
      if (*pcVar10 == '/') goto LAB_1007a7424;
      uVar12 = uVar12 - 1;
    } while (uVar12 != 0);
    if (uVar13 < 4) goto LAB_1007a7408;
LAB_1007a73c4:
    pcVar10 = pcVar10 + -2;
    while( true ) {
      if (pcVar10[1] == '/') {
        pcVar10 = pcVar10 + 1;
        goto LAB_1007a7424;
      }
      if (*pcVar10 == '/') goto LAB_1007a7424;
      if (pcVar10[-1] == '/') break;
      if (pcVar10[-2] == '/') {
        pcVar10 = pcVar10 + -2;
        goto LAB_1007a7424;
      }
      pcVar11 = pcVar10 + -2;
      pcVar10 = pcVar10 + -4;
      if (pcVar11 == pcVar2) goto LAB_1007a7408;
    }
    pcVar10 = pcVar10 + -1;
LAB_1007a7424:
    lVar9 = (long)pcVar10 - (long)pcVar2;
  }
  if (lVar9 != uVar13 - 1) {
    std::string::append((char *)&m_xplayerUrl);
  }
  puVar4 = (ulong *)*(ulong *)((long)local_110 + -0x18);
  if (-1 < *(char *)((long)local_110 + -1)) {
    puVar4 = (ulong *)((long)local_110 + -0x18);
  }
  std::string::append((char *)&m_xplayerUrl,(ulong)puVar4);
LAB_1007a7478:
  if (local_118 != (void *)0x0) {
    for (; local_118 != local_110; local_110 = (void *)((long)local_110 + -0x18)) {
    }
    local_110 = local_118;
    operator_delete(local_118);
  }
  if (local_b8 != (void *)0x0) {
    for (; local_b8 != local_b0; local_b0 = (void *)((long)local_b0 + -0x18)) {
    }
    local_b0 = local_b8;
    operator_delete(local_b8);
  }
  if (local_58 != (int *)0x0) {
    for (; local_58 != local_50; local_50 = local_50 + -6) {
    }
    local_50 = local_58;
    operator_delete(local_58);
  }
  return;
}



// ==== GetInstance @ 1007e37ac ====

/* XPlayerLib::Web::GetInstance() */

GLXWebComponent * XPlayerLib::Web::GetInstance(void)

{
  GLXWebComponent *this;
  
  this = operator_new(0x188);
  GLXWebComponent::GLXWebComponent(this);
  return this;
}



