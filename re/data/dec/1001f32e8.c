// ==== OnMessageHandler @ 1001f32e8 ====

/* WARNING: Removing unreachable block (ram,0x0001001f3e50) */
/* WARNING: Removing unreachable block (ram,0x0001001f3e40) */
/* WARNING: Removing unreachable block (ram,0x0001001f3e6c) */
/* WARNING: Removing unreachable block (ram,0x0001001f3984) */
/* WARNING: Removing unreachable block (ram,0x0001001f3d1c) */
/* WARNING: Removing unreachable block (ram,0x0001001f3e60) */
/* WARNING: Type propagation algorithm not settling */
/* DlgChatControl::OnMessageHandler(ChatSystem::MessageType, unsigned long long, char const*,
   unsigned long long, char const*, char const*, char const*, int, unsigned int) */

byte DlgChatControl::OnMessageHandler
               (DlgChatControl *param_1,uint param_2,ulonglong param_3,char *param_4,
               ulonglong param_5,char *param_6,char *param_7,char *param_8,undefined8 param_9)

{
  undefined1 *puVar1;
  ulong uVar2;
  undefined4 *puVar3;
  ulong uVar4;
  DlgChatControl DVar5;
  bool bVar6;
  undefined *puVar7;
  ulong uVar8;
  int iVar9;
  long lVar10;
  size_t sVar11;
  undefined8 *******pppppppuVar12;
  ulong uVar13;
  undefined8 *******pppppppuVar14;
  ulonglong uVar15;
  long ******pppppplVar16;
  undefined4 uVar17;
  long ******pppppplVar18;
  long *******ppppppplVar19;
  long *******ppppppplVar20;
  byte bVar21;
  undefined8 *******local_268;
  undefined1 *puStack_260;
  undefined8 local_258;
  long *******local_250;
  long *******ppppppplStack_248;
  ulong local_240;
  void *local_238;
  undefined8 uStack_230;
  long local_228;
  long *******local_220;
  long *******ppppppplStack_218;
  ulong local_210;
  undefined1 auStack_200 [8];
  void *local_1f8;
  undefined8 local_1f0;
  long lStack_1e8;
  undefined4 local_1e0;
  undefined8 *local_1d8;
  undefined2 local_1d0;
  void *local_1c8;
  undefined8 uStack_1c0;
  long local_1b8;
  long *****ppppplStack_1b0;
  undefined4 local_1a8;
  void *local_1a0;
  void *pvStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined4 uStack_158;
  undefined4 uStack_154;
  undefined4 uStack_150;
  undefined8 uStack_14c;
  undefined8 *******local_140;
  undefined1 *puStack_138;
  ulong local_130;
  undefined4 local_128;
  undefined8 local_120;
  ulong local_118;
  ulong uStack_110;
  undefined1 local_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 *******local_e0;
  undefined8 uStack_d8;
  long local_d0;
  undefined8 local_c8;
  ulong local_c0;
  ulong local_b8;
  undefined8 *******local_b0;
  size_t sStack_a8;
  undefined8 local_a0;
  undefined8 *******local_98;
  size_t local_90;
  ulong local_88;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  param_1[0x368] = (DlgChatControl)0x0;
  puVar7 = PTR_s_instance_100f7dbe0;
  if (param_7 == (char *)0x0) {
    bVar21 = 0;
    goto LAB_1001f3de8;
  }
  lVar10 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (param_2 == 8) {
    iVar9 = _atoi(param_7);
    if (iVar9 < 0x16) {
      OnExpressionHandler(param_1,iVar9 + -1,param_3,param_4,param_5,param_6);
    }
    else {
      OnExpressionStringHandler(param_1,iVar9,param_3,param_4);
    }
    bVar21 = 1;
    goto LAB_1001f3de8;
  }
  uVar15 = *(ulonglong *)(lVar10 + 8);
  sVar11 = _strlen(param_7);
  if (0x7ffffffffffffff6 < sVar11) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar11 < 0x17) {
    local_a0 = CONCAT17((char)sVar11,(undefined7)local_a0);
    pppppppuVar12 = &local_b0;
  }
  else {
    uVar13 = (sVar11 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar13 != 0x18) {
      uVar2 = uVar13;
    }
    pppppppuVar12 = operator_new(uVar2);
    local_a0 = uVar2 | 0x8000000000000000;
    local_b0 = pppppppuVar12;
    sStack_a8 = sVar11;
  }
  _memcpy(pppppppuVar12,param_7,sVar11);
  *(undefined1 *)((long)pppppppuVar12 + sVar11) = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_b8 = 0;
  local_e0 = (undefined8 *******)0x0;
  uStack_d8 = 0;
  local_d0 = 0;
  if ((param_2 == 2) && (uVar15 == param_3)) {
    lVar10 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar7,param_5);
    if ((lVar10 != 0) || (param_6 != (char *)0x0)) {
      std::string::assign((char *)&local_c8);
    }
  }
  else {
    lVar10 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar7,param_3);
    param_5 = param_3;
    if ((lVar10 != 0) || (param_4 != (char *)0x0)) {
      std::string::assign((char *)&local_c8);
    }
  }
  uVar13 = local_c0;
  if (-1 < (long)local_b8) {
    uVar13 = local_b8 >> 0x38;
  }
  if ((param_5 == 0) || (uVar13 == 0)) {
    std::string::operator=((string *)&local_e0,(string *)&local_c8);
LAB_1001f3524:
    bVar6 = false;
  }
  else {
    if (((param_5 ^ 0xffffffffffffffff) & 0x20a00000000) != 0) {
      std::string::operator=((string *)&local_e0,(string *)&local_c8);
      goto LAB_1001f3524;
    }
    std::string::assign((char *)&local_e0);
    bVar6 = true;
  }
  local_140 = (undefined8 *******)0x0;
  puStack_138 = (undefined1 *)0x0;
  local_128 = 0;
  local_130 = 0;
  local_118 = 0;
  uStack_110 = 0;
  local_120 = 0;
  local_108 = 0;
  uStack_f8 = 0;
  local_100 = 0;
  uStack_e8 = 0;
  uStack_f0 = 0;
  local_1d8 = (undefined8 *)0x0;
  local_1f0 = 0;
  lStack_1e8 = 0;
  local_1f8 = (void *)0x0;
  local_1e0 = 0;
  local_1d0 = 1;
  uStack_1c0 = 0;
  local_1c8 = (void *)0x0;
  ppppplStack_1b0 = (long *****)0x0;
  local_1b8 = 0;
  local_1a8 = 0;
  pvStack_198 = (void *)0x0;
  local_1a0 = (void *)0x0;
  uStack_188 = 0;
  uStack_190 = 0;
  uStack_178 = 0;
  local_180 = 0;
  uStack_168 = 0;
  uStack_170 = 0;
  uStack_158 = 0;
  local_160 = 0;
  uStack_14c = 0;
  uStack_154 = 0;
  uStack_150 = 0;
  local_220 = (long *******)0x0;
  ppppppplStack_218 = (long *******)0x0;
  local_210 = 0;
  local_238 = (void *)0x0;
  uStack_230 = 0;
  local_228 = 0;
  std::string::assign((char *)&local_238);
  if (param_2 == 0xc) {
    _sprintf((char *)&local_98,"%d");
    if ((*param_8 == '\0') || (iVar9 = _strcmp(param_8,(char *)&local_98), iVar9 != 0)) {
      param_2 = 0xc;
      goto LAB_1001f35e8;
    }
    CStringManager::GetString(0x1ac);
    std::string::assign((char *)&local_238);
    uVar13 = LockerToolBar::IsItemMaskOff(*(LockerToolBar **)(param_1 + 0x2f8),DAT_100f841a4);
    if ((uVar13 & 1) == 0) {
      param_2 = 5;
      goto LAB_1001f35e8;
    }
LAB_1001f36bc:
    bVar21 = 0;
    goto joined_r0x0001001f36c4;
  }
LAB_1001f35e8:
  puVar3 = &DAT_100fd64d8;
  if (((param_3 ^ 0xffffffffffffffff) & 0x20affffffff) != 0) {
    puVar3 = &_g_textColor + param_2;
  }
  uVar17 = *puVar3;
  if ((((uint)param_9 < 0xc) && (param_2 - 5 < 2)) &&
     (iVar9 = DlgLanguageFilter::GetLanguageFilter(), iVar9 == 0)) goto LAB_1001f36bc;
  bVar21 = 0;
  switch((ulong)param_2) {
  case 0:
    if (uVar15 == param_3) {
      uVar17 = (&_g_textColor2)[param_2];
    }
    std::string::operator=((string *)&local_220,(string *)&local_e0);
    std::string::append((char *)&local_220);
    break;
  case 1:
  case 3:
  case 7:
  case 0xd:
    std::string::operator=((string *)&local_220,(string *)&local_e0);
    goto LAB_1001f38b4;
  case 2:
    if (uVar15 == param_3) {
      CStringManager::GetString(0x52f);
      std::string::assign((char *)&local_220);
      std::string::append((char *)&local_220);
    }
    goto LAB_1001f3890;
  case 4:
    if (param_3 != 0) {
      std::string::operator=((string *)&local_220,(string *)&local_e0);
      std::string::append((char *)&local_220);
      goto LAB_1001f39b8;
    }
    local_128 = uVar17;
    if ((long)local_210 < 0) {
      *(undefined1 *)local_220 = 0;
      ppppppplStack_218 = (long *******)0x0;
      if (-1 < (long)local_210) goto LAB_1001f3bc0;
      *(undefined1 *)local_220 = 0;
      ppppppplStack_218 = (long *******)0x0;
    }
    else {
LAB_1001f3bc0:
      local_220 = (long *******)((ulong)local_220 & 0xffffffffffffff00);
      local_210 = local_210 & 0xffffffffffffff;
    }
    goto LAB_1001f3a30;
  case 5:
    std::string::assign((char *)&local_220);
    iVar9 = std::string::compare((char *)&local_238);
    if (iVar9 != 0) {
      _sprintf((char *)&local_98,"[%s]");
      std::string::append((char *)&local_220);
    }
LAB_1001f3890:
    pppppppuVar12 = local_e0;
    if (-1 < local_d0) {
      pppppppuVar12 = &local_e0;
    }
    std::string::append((char *)&local_220,(ulong)pppppppuVar12);
LAB_1001f38b4:
    std::string::append((char *)&local_220);
    break;
  case 6:
    std::string::assign((char *)&local_220);
    CStringManager::GetString(0x58e);
    _sprintf((char *)&local_98,"[%s]");
    std::string::append((char *)&local_220);
    pppppppuVar12 = local_e0;
    if (-1 < local_d0) {
      pppppppuVar12 = &local_e0;
    }
    std::string::append((char *)&local_220,(ulong)pppppppuVar12);
    std::string::append((char *)&local_220);
    break;
  default:
    goto switchD_1001f3660_caseD_8;
  case 9:
  case 10:
  case 0xb:
    if ((long)local_210 < 0) {
      bVar6 = false;
      *(undefined1 *)local_220 = 0;
      ppppppplStack_218 = (long *******)0x0;
    }
    else {
      bVar6 = false;
      local_220 = (long *******)((ulong)local_220 & 0xffffffffffffff00);
      local_210 = local_210 & 0xffffffffffffff;
    }
    goto joined_r0x0001001f368c;
  case 0xc:
    local_98 = (undefined8 *******)0x0;
    local_90 = 0;
    local_88 = 0;
    if (param_8 != (char *)0x0) {
      std::string::assign((char *)&local_98);
    }
    if (CStringManager::m_nLanguage == 1) {
      FUN_10005e524(&local_250,&local_98," : ");
    }
    else {
      FUN_10005e524(&local_250,&local_98,": ");
    }
    if ((long)local_210 < 0) {
      operator_delete(local_220);
    }
    bVar6 = false;
    local_220 = local_250;
    ppppppplStack_218 = ppppppplStack_248;
    local_210 = local_240;
    goto joined_r0x0001001f368c;
  case 0xe:
    break;
  }
joined_r0x0001001f368c:
  if (param_3 == 0) {
    if ((long)local_210 < 0) {
      *(undefined1 *)local_220 = 0;
      ppppppplStack_218 = (long *******)0x0;
    }
    else {
      local_220 = (long *******)((ulong)local_220 & 0xffffffffffffff00);
      local_210 = local_210 & 0xffffffffffffff;
    }
LAB_1001f39b8:
    local_128 = uVar17;
    if (bVar6) goto LAB_1001f39c0;
  }
  else {
    local_128 = uVar17;
    if (bVar6) {
LAB_1001f39c0:
      local_1e0 = uVar17;
      if (param_9._4_4_ >= 2) {
        local_1e0 = 0xff0099ff;
      }
      local_1d0 = CONCAT11(local_1d0._1_1_,param_9._4_4_ < 2);
      local_128 = uVar17;
      std::string::operator=((string *)&local_1f8,(string *)&local_c8);
      ppppplStack_1b0 = (long *****)(param_5 << 0x20);
      local_1d8 = operator_new(0x20);
      uVar13 = local_118;
      *local_1d8 = &PTR_FUN_100e7f948;
      local_1d8[1] = HyperlinkCallback;
      local_1d8[2] = 0;
      local_1d8[3] = param_1;
      if (local_118 < uStack_110) {
        FUN_1001f4eac(local_118,auStack_200);
        local_118 = uVar13 + 0xc0;
      }
      else {
        local_118 = FUN_1001f5048(&local_120,auStack_200);
      }
    }
  }
LAB_1001f3a30:
  puVar7 = PTR_s_instance_100f7db10;
  local_98 = (undefined8 *******)0x0;
  local_90 = 0;
  local_88 = 0;
  local_250 = (long *******)&local_250;
  local_240 = 0;
  ppppppplStack_248 = local_250;
  uVar13 = TextParserImpl::Parse
                     (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_b0,
                      (string *)&local_98,(list *)&local_250);
  while (uVar8 = local_88, pppppppuVar12 = local_98, uVar2 = local_210, ppppppplVar20 = local_220,
        (uVar13 & 1) != 0) {
    std::string::operator=((string *)&local_b0,(string *)&local_98);
    uVar13 = TextParserImpl::Parse
                       (*(TextParserImpl **)puVar7,(string *)&local_b0,(string *)&local_98,
                        (list *)&local_250);
  }
  ppppppplVar19 = ppppppplStack_218;
  if (-1 < (long)local_210) {
    ppppppplVar19 = (long *******)(local_210 >> 0x38);
  }
  sVar11 = local_90;
  if (-1 < (long)local_88) {
    sVar11 = local_88 >> 0x38;
  }
  puVar1 = (undefined1 *)(sVar11 + (long)ppppppplVar19);
  if ((undefined1 *)0x7ffffffffffffff6 < puVar1) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (puVar1 < (undefined1 *)0x17) {
    local_258 = CONCAT17((char)puVar1,(undefined7)local_258);
    pppppppuVar14 = &local_268;
  }
  else {
    uVar13 = ((ulong)puVar1 & 0x7ffffffffffffff8) + 8;
    uVar4 = 0x19;
    if (uVar13 != 0x18) {
      uVar4 = uVar13;
    }
    pppppppuVar14 = operator_new(uVar4);
    local_258 = uVar4 | 0x8000000000000000;
    local_268 = pppppppuVar14;
    puStack_260 = puVar1;
  }
  if (-1 < (long)uVar8) {
    pppppppuVar12 = &local_98;
  }
  if (-1 < (long)uVar2) {
    ppppppplVar20 = (long *******)&local_220;
  }
  _memmove(pppppppuVar14,ppppppplVar20,(size_t)ppppppplVar19);
  _memmove((undefined1 *)((long)pppppppuVar14 + (long)ppppppplVar19),pppppppuVar12,sVar11);
  ((undefined1 *)((long)pppppppuVar14 + (long)ppppppplVar19))[sVar11] = 0;
  if ((long)local_130 < 0) {
    operator_delete(local_140);
  }
  puVar7 = PTR_s_instance_100f7db88;
  puStack_138 = puStack_260;
  local_140 = local_268;
  local_130 = local_258;
  for (ppppppplVar20 = ppppppplStack_248; (long ********)ppppppplVar20 != &local_250;
      ppppppplVar20 = (long *******)ppppppplVar20[1]) {
    pppppplVar18 = ppppppplVar20[2];
    if (*(int *)(pppppplVar18 + 1) == 0xe) {
      std::string::operator=((string *)&local_1f8,(string *)(pppppplVar18 + 2));
      ppppplStack_1b0 = pppppplVar18[6];
      local_1a8 = *(undefined4 *)(pppppplVar18 + 7);
      std::string::operator=((string *)&local_1c8,(string *)(pppppplVar18 + 0xb));
      pvStack_198 = local_1a0;
      if (0 < (int)((long)pppppplVar18[9] - (long)pppppplVar18[8] >> 2)) {
        FUN_1001f4d94(&local_1a0);
      }
      local_1d8 = operator_new(0x20);
      uVar13 = local_118;
      *local_1d8 = &PTR_FUN_100e7f948;
      local_1d8[1] = HyperlinkCallback;
      local_1d8[2] = 0;
      local_1d8[3] = param_1;
      if (((*(char *)(*(long *)puVar7 + 0x129) == '\x01') && (param_2 - 5 < 2)) &&
         ((int)ppppplStack_1b0 == 0xc)) {
        param_1[0x368] = (DlgChatControl)0x1;
      }
      if (local_118 < uStack_110) {
        FUN_1001f4eac(local_118,auStack_200);
        local_118 = uVar13 + 0xc0;
      }
      else {
        local_118 = FUN_1001f5048(&local_120,auStack_200);
      }
      (*(code *)(*pppppplVar18)[1])(pppppplVar18);
    }
  }
  if (local_240 != 0) {
    pppppplVar18 = local_250[1];
    pppppplVar16 = *ppppppplStack_248;
    pppppplVar16[1] = (long *****)pppppplVar18;
    *pppppplVar18 = (long *****)pppppplVar16;
    local_240 = 0;
    ppppppplVar20 = ppppppplStack_248;
    while ((long ********)ppppppplVar20 != &local_250) {
      ppppppplVar19 = (long *******)ppppppplVar20[1];
      operator_delete(ppppppplVar20);
      ppppppplVar20 = ppppppplVar19;
    }
  }
  local_98 = (undefined8 *******)((ulong)local_98 & 0xffffffffffffff00);
  local_88 = local_88 & 0xffffffffffffff;
  DVar5 = param_1[0x368];
  if (((byte)DVar5 & 1) == 0) {
    HyperlinkImpl::AddItem(*(HyperlinkImpl **)(param_1 + 0x308),(tag_TextItem *)&local_140);
    (**(code **)(**(long **)(param_1 + 0x308) + 0x90))();
  }
  if (local_240 != 0) {
    pppppplVar18 = local_250[1];
    pppppplVar16 = *ppppppplStack_248;
    pppppplVar16[1] = (long *****)pppppplVar18;
    *pppppplVar18 = (long *****)pppppplVar16;
    local_240 = 0;
    ppppppplVar20 = ppppppplStack_248;
    while ((long ********)ppppppplVar20 != &local_250) {
      ppppppplVar19 = (long *******)ppppppplVar20[1];
      operator_delete(ppppppplVar20);
      ppppppplVar20 = ppppppplVar19;
    }
  }
  bVar21 = (byte)DVar5 ^ 1;
switchD_1001f3660_caseD_8:
joined_r0x0001001f36c4:
  if (local_228 < 0) {
    operator_delete(local_238);
  }
  if ((long)local_210 < 0) {
    operator_delete(local_220);
  }
  if (local_1a0 != (void *)0x0) {
    pvStack_198 = local_1a0;
    operator_delete(local_1a0);
  }
  if (local_1b8 < 0) {
    operator_delete(local_1c8);
  }
  if (lStack_1e8 < 0) {
    operator_delete(local_1f8);
  }
  FUN_1001f4cd8(&local_140);
LAB_1001f3de8:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return bVar21;
}
